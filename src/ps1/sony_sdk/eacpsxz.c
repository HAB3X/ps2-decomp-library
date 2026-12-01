/* eacpsxz: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.7.
static void CdReadyHandler(unsigned char intr, unsigned char *result)
{
    CDReadyScratch scratch;
#define hdr   scratch.hdr
#define sub   scratch.sub
#define pos   scratch.pos
#define gpctx scratch.gpctx
    void          *madr;
    int           done;
    /* oracle hoists ONE base pointer to ctx+0x20 (the Ghidra-named `D_80146CE4` -- the read-state
     * sub-struct curLen/remLen/curOff/curDst, same fields CD_Read models via an identical local)
     * ONCE at function entry and holds it in a callee-saved reg ($s0) for the WHOLE function --
     * used both for curLen/remLen/curOff/curDst (positive offsets) AND, in several spots that
     * precede the CdGetSector/CdPosToInt calls, to reach Cdinfo itself via a NEGATIVE -0x20 byte
     * offset off that SAME base (RS_Cdinfo below) instead of re-deriving &Cdinfo.  Once the fn
     * passes the CdGetSector cluster, the oracle switches to a FRESH, separately-materialized
     * &Cdinfo (the plain `Cdinfo` macro already models this) for the match/no-match + "done" +
     * advance: logic -- so only the EARLY Cdinfo touches (case2's ringIdx==-1 arm, the intr==1
     * flag tests, and case5's two arms) route through RS_Cdinfo; everything past CdGetSector stays
     * on the flat macro. */
    CDReadState *rs = (void *)&Cdinfo.curLen;
#define RS_Cdinfo (*(volatile int *)((char *)rs - 0x20))

    CdReadyCallback(0);                   /* disarm while we run */
    done = 0;

    if ((*result & 0x10) != 0) {          /* shell open / hard error -> hand off to the recovery task */
        deltimer(CD_timerfunc);
        addsystemtask(CD_systaskfunc, 0, 0);
        return;
    }

    switch (intr) {
    case 2:                               /* CdlComplete */
        if (CD_ringIdx == -1) {
            CD_ringIdx = 0;
            RS_Cdinfo |= 2;
        }
        goto advance;

    case 1:
        /* intr == 1 : CdlDataReady -- a sector is in the drive buffer */
        if ((RS_Cdinfo & 1) != 0) {
            if ((RS_Cdinfo & 4) != 0) {      /* stop requested (CD_Stopread) */
                done = 1;
                RS_Cdinfo &= ~4;
            } else {
                madr = (RS_Cdinfo & 8) ? (void *)CD_sectorCache : rs->curDst;
                CdGetSector(hdr, 3);          /* 12-byte sector address header */
                CdGetSector(madr, 0x200);     /* 0x800 bytes of user data */
                CdGetSector(sub, 0x46);       /* trailing bytes */
                CdDataSync(0);
                if (CdPosToInt(hdr) != CD_cachedSector) {     /* wrong sector -> retry up to 4 ring slots */
                    CD_ringIdx++;
                    CD_curSector = CD_cachedSector;
                    if (CD_ringIdx < 4) {
                        CD_info |= 2;
                    } else {
                        CD_ringIdx = -1;
                        /* the CdlPause issue is spelled OUT-OF-LINE in BOTH ring-overflow arms
                         * (here + case 5): the oracle DUPLICATES the `a0=9,a1=0,a2=0` setup in each
                         * and cross-jump-merges only the shared `jal CdControl` tail.  A shared
                         * com/param/result trio + `goto issue` merges the setup too (-3 insns). */
                        CdControl(0x09, 0, 0);
                        CdReadyCallback(CdReadyHandler);
                        return;
                    }
                } else {                      /* the sector we were expecting */
                    CD_timeout = timerhz[0] * 6;
                    if ((CD_info & 8) != 0) {  /* partial -> copy the wanted slice out of the cache */
                        CD_info &= ~8;
                        CD_info |= 0x10;
                        blockmove(&CD_sectorCache[rs->curOff], rs->curDst, rs->curLen);
                        rs->curOff = 0;
                    }
                    if (rs->remLen > 0) {     /* advance to the next chunk/sector (oracle: fall-through,
                                                  same block-order-inverted shape as CD_Read) */
                        rs->curDst = (char *)rs->curDst + rs->curLen;
                        if (rs->remLen < 0x800) { rs->curLen = rs->remLen; CD_info |= 8; }
                        else                    { rs->curLen = 0x800; }
                        rs->remLen -= rs->curLen;
                    } else {
                        done = 1;
                    }
                }
                goto cdrh_doneTest;
            }
        }
        /* 🔴 REAL CFG BUG FIXED (w65-a1, 04Q class-d / 11C class): branch word 65
         * -- ours `j +104` vs retail `j +99`.  Retail's STOP-REQUESTED arm
         * (Cdinfo & 4, i.e. CD_Stopread) does NOT jump to the `done` test: it
         * falls into this CdFlush/CdSync block, the same one the "not reading"
         * path (`beqz (Cdinfo & 1)` above) branches to.  Our nested if/else sent
         * it straight to the done test, so a read aborted mid-flight never
         * flushed the drive FIFO nor waited for the command to settle -- the
         * next CdControl then ran against a dirty FIFO.  Same 300 instructions
         * either way, which is why every gate was green: only the jump WORD
         * differs.  The goto above is the literal expression of retail's CFG. */
        CdFlush();
        CdSync(0, 0);
cdrh_doneTest:

        if (done) {                       /* request satisfied -> fire the completion callback */
            CD_info &= ~1;
            CD_timeout = 0;
            CD_lastSector = CD_cachedSector;
            deltimer(CD_timerfunc);
            if (CD_completionCallback != 0) {
                /* methodology-§3.12 lever #16 (hold-global-addr-across-call): the oracle parks
                 * &g_currentthread in a CALLEE-SAVED reg ($s0) across savegp/the callback/restoregp
                 * and stores through it twice; a bare `g_currentthread = N` on both sides
                 * rematerializes the address with a fresh `lui $at` per store (+2 insns). */
                int *curThread = g_currentthread;
                *curThread = 2;
                savegp(gpctx);
                CD_completionCallback(1);
                restoregp(gpctx[0]);
                *curThread = 0;
            }
        }
        goto advance;

    case 5: {
        CD_ctx_t *ctx = (CD_ctx_t *)((char *)rs - 0x20);
        /* only CdlDiskError while actively reading is interesting */
        if ((ctx->info & 1) == 0)
            goto advance;
        CdControl(0x01, 0, &hdr[0].minute);   /* CdlNop -- read the drive status */
        ctx->ringIdx++;
        ctx->curSector = ctx->cachedSector;
        if (ctx->ringIdx < 4) {
            ctx->info |= 2;
            goto advance;
        }
        ctx->ringIdx = -1;
        CdControl(0x09, 0, 0);                /* CdlPause -- duplicated setup, see case 1 */
        CdReadyCallback(CdReadyHandler);
        return;
    }

    default:
        goto advance;
    }

advance:
    CD_cachedSector++;
    if ((CD_info & 2) != 0) {
        CD_info &= ~2;                     /* clear in-progress */
        CD_info &= ~0x10;                  /* clear copied */
        CD_info |= 1;                      /* mark reading */
        if (CD_cachedSector != CD_curSector) {   /* seek to the requested sector */
            CdFlush();
            CdSync(0, 0);
            CD_cachedSector = CD_curSector;
            CdIntToPos(CD_curSector, pos);
            CdControl(0x1B, pos, result);
        }
    }
    if ((CD_info & 1) != 0 || (CD_cachedSector - CD_lastSector < 0x15)) {
        CdReadyCallback(CdReadyHandler);  /* still streaming / within prefetch window -> re-arm */
        return;
    }
    /* prefetched too far past the last delivered sector -> rewind the read head */
    CD_cachedSector = CD_lastSector;
    CdIntToPos(CD_lastSector, pos);
    CdControl(0x1B, pos, result);          /* CdlReadN */
    CdReadyCallback(CdReadyHandler);       /* re-install ourselves */
}
