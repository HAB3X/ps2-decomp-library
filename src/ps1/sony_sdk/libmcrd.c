/* libmcrd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.7.
extern long MemCardAccept(long chan)
{
    int *base = &mc.cmd;
    if (base[0] > 0) {
        printf("Access Denied. : event multiple open\n");
        return 0;
    }
    __asm__ __volatile__("" : "=r"(base) : "0"(base));
    base[0] = 2;      /* cmd  */
    base[1] = 0;      /* rslt */
    base[2] = 0;      /* done */
    base[3] = chan;   /* chan */
    UserFuncOpen((int)MemCardCmd_cb);
    return 1;
}

// cc: GCC 2.7.
extern int MemCardCallback(int func)
{
    int prev;
    typedef int (*CbT)(int, int);
    CbT *p = &mc.callback;
    prev = (int)p[0];
    p[0] = (CbT)func;
    return prev;
}

// cc: GCC 2.7.
extern void MemCardClose(void)
{
    int *pfd = &mc.fd;

    if (*pfd >= 0) {
        close(*pfd);
        *pfd = -1;
    }
}

// cc: GCC 2.7.
static int MemCardCmd_cb(void *pv)
{
    int *st = (int *)pv;
    int  ev;
    int  rslt;
    int  e;
    int  one;
    int *pc;
    int *prslt;

    /* MATCH (w53-a7): a real jump-table `switch` (oracle `sltiu $v0,$v1,0x20; sll $v0,$v1,2;
     * lw %lo(jtbl_80057398)`), so NO hand-written `if (state > 0x1f) return 0;` guard -- the
     * table's own range test IS that guard.
     * 🔴 TWO CORRECTNESS FIXES read off the oracle (the old body had both wrong):
     *   (1) case 10 with `rslt != 0 && rslt != 3` RETURNS 1 (`bne $v1,$v0,.L800FB04C` with
     *       `addiu $v0,$zero,0x1` in the delay slot = the epilogue with $v0=1), i.e. the command
     *       COMPLETES carrying the probe's error result.  The old body returned 0, so a failed
     *       MemCardAccept would have stayed queued in the USERFUNC stack forever.
     *   (2) the `ev >= 3` arm branches to the RETRY path when `ev == 4` (`beq $v1,$v0,.L800FAFD4`)
     *       and to the result tail otherwise; the old body had the ev==4 case inverted into a
     *       result store and did the retry accounting for the wrong events. */
    /* 107 -> 55.  LEVERS THAT LANDED: the jump-table switch (no manual range guard) · the two
     * correctness fixes above · a SHARED `ret0:` block for every `st[0]=N; return 0;` site (69->59,
     * retail's jlabel .L800FB048 = the switch default, which all of them `j` to) · an explicit
     * `set1e:` label so case 10's `rslt==0` path and the retry path share ONE `st[0]=0x1e` block
     * placed after the retry arm (77->69) · an opacity fence INSIDE one arm of the cleared-select
     * to block gcc's branchless if-conversion (`sltu;negu;andi 3`) (89->79, polarity flip ->77) ·
     * a SEPARATE local for the tail's re-read of _mc_evrslt (reusing `ev` extends its web onto the
     * $a0 call-arg and re-colors the whole dispatch) (57).
     * w60-a2: 55 -> 47 -> 17.  TWO further landings:
     *   🔴 CORRECTNESS: the `ctail` re-read wrote `ev = _mc_evrslt;` but then USED the never-
     *      assigned `e` in both the `e == 4` test and the two `pc[1] = e` / EventToRslt(e) uses
     *      -- an uninitialised local.  The w53-a7 note's own wording ("a SEPARATE local for the
     *      tail's re-read") says the assignment was meant to be `e = _mc_evrslt;`.  Fixed; worth
     *      8 diffs on its own (55 -> 47), which is the usual sign a "matching" hack was really
     *      standing in for a bug.
     *   🏆 NAMED ANGLE (a) CLOSED, 47 -> 17: the $s0<->$s1 swap is a global_alloc PRIORITY tie,
     *      priced with the floor_log2 REF-STEP dial (w44/catalog §A "priced register dial").
     *      priority ~ floor_log2(refs)*refs/live_length, and the first-allocated allocno takes
     *      the lowest free callee-saved reg ($s0=$16).  Retail hands $s0 to the `pv` param and
     *      $s1 to the case-10 &mc.rslt anchor; ours had it the other way because the anchor's
     *      live range is SHORT (one case arm) while `st` spans the whole function.  Buying `st`
     *      refs with ONE zero-insn read-only fence flips it -- but only once the count crosses a
     *      floor_log2 step.  MEASURED (each operand = +1 ref): 1 = 47, 4 = 47, 5 = 47, 6 = 47,
     *      7 = 47, 8 = 17, 9 = 17, 10 = 17; 12+ makes CC1PSX fail (asm-operand limit).  8 is the
     *      minimum that lands the step -- do not "tidy" the operand list, the COUNT is the dial.
     *      The swap cascaded through every `0($sN)` state access, so one fence took 30 diffs.
     * NAMED ANGLE (the 17 residual, both are the SAME class as MemCardExist_cb's): (a) the
     * `cdone` tail is a $v0<->$v1 swap -- retail keeps `rslt` in $v1 and the &mc.cmd anchor in
     * $v0, stores BEFORE the `j`, and fills the `j` slot with `li $v0,1`; ours holds rslt in $v0,
     * the anchor in $v1 and fills the slot with the store, cross-jump-merging its own `li $v0,1`
     * into a shared block (ours 140 vs oracle 141 = exactly that one merged constant);
     * (b) the `ctail` ev==4 arm wants the anchor in $v0 (reusing the just-dead `li $v0,4`
     * compare constant) where ours takes a fresh $v1.  FALSIFIED w60-a2: 2 extra identity fences
     * on `pc` in the ev==4 arm = 17 (inert) -- these are LOCAL-alloc QTY handouts, not global
     * allocnos, so the priced dial above does not reach them (methodology §4.6). */
    __asm__("" : : "r"(st),"r"(st),"r"(st),"r"(st),"r"(st),"r"(st),"r"(st),"r"(st));
    switch (st[0]) {
    case 0:
        _mc_cleared = 0;
        _mc_evrslt  = 0;
        _mc_retry   = 0;
        UserFuncOpen((int)MemCardExist_cb);
        st[0] = 10;
        goto ret0;

    case 10:
        /* anchor: retail materializes &_mc_rslt ($s1) and reaches _mc_chan as `0x8($s1)` */
        prslt = &mc.rslt;
        __asm__("" : "=r"(prslt) : "0"(prslt));
        if (prslt[0] == 0) goto set1e;  /* known card -> straight to load (SHARED block) */
        if (prslt[0] != 3) return 1;                    /* error result -> command complete */
        /* new card -> (re)clear it.  MATCH: ONE `li $v1,1` serves BOTH the _mc_cleared store
         * and the `1 << chan` shift (shared-constant); and no `& 0x1f` on the shift count --
         * the mask is a Ghidra transcription artifact (sllv masks in HW) that emits a real andi */
        one = 1;
        _mc_cleared  = one;
        _mc_present |= one << prslt[2];
        _clr_card_event();
        _card_clear(prslt[2]);
        st[0] = 0x15;
        goto ret0;

    case 0x15:
        if (_chk_card_event_x() == 0) return 0;
        _get_card_event_x();
        st[0] = 0x1e;
        /* FALLTHROUGH */
    case 0x1e:
        _clr_card_event();
        _card_load(mc.chan);
        st[0] = st[0] + 1;              /* 0x1e -> 0x1f */
        goto ret0;

    case 0x1f:
        if (_chk_card_event() == 0) return 0;
        ev = _get_card_event();
        _mc_evrslt = ev;
        if (ev < 3) {
            if (ev > 0)  goto cretry;
            if (ev == 0) goto cdone;
            goto ctail;                 /* ev < 0 (unreachable) */
        }
        if (ev == 4) goto cretry;
        goto ctail;
cdone:                                  /* ev == 0 : the accept sequence completed */
        /* MATCH: retail BRANCHES here (`beqz $v0,.L800FAFC0; addu $v1,$zero,$zero` -- the 0 in
         * the delay slot, the 3 on the fall-through).  Writing the select as `rslt = 0; if
         * (cleared) rslt = 3;` lets gcc-2.7.2 go BRANCHLESS (`sltu;negu;andi 3`), so the two
         * arms must both assign (§5.0c clamp-as-if/else). */
        if (_mc_cleared != 0) {
            __asm__("" : : "i"(0));
            rslt = 3;                   /* 3 = "new card, was cleared" */
            /* the fence is what BLOCKS the branchless if-conversion: gcc-2.7.2 turns BOTH
             * `rslt=0; if(c) rslt=3;` and a bare two-arm if/else into `sltu;negu;andi 3`, and an
             * asm inside an arm is the only thing that keeps the arm a real basic block */
        } else {
            rslt = 0;
        }
        {   /* w61-a3: a BLOCK-LOCAL anchor here (not the shared function-scope `pc`).
             * `pc` is referenced from three arms, so it is a GLOBAL allocno and
             * local_alloc hands this block's rslt qty $v0 first; a block-local pointer
             * is a local QTY whose priority (refs/live) beats rslt`s, so it takes $v0
             * and rslt falls to $v1 -- retail`s handout. */
            int *pd = &mc.cmd;
            __asm__("" : "=r"(pd) : "0"(pd));
            pd[1] = rslt;
            return 1;
        }
cretry:
        _mc_retry = _mc_retry + 1;
        /* the `st[0]=0x1e` block is the FALL-THROUGH here and the result tail is the branch
         * target (retail: `slti $v0,$v0,5; beqz $v0,.L800FB004` -> falls into `.L800FAFF8`),
         * and case 10's `rslt == 0` path cross-jumps INTO that same block */
        if (_mc_retry >= 5) goto ctail;
set1e:
        st[0] = 0x1e;
        goto ret0;
ctail:
        e = _mc_evrslt;                 /* re-read: retail loads it into $a0 for the call/store */
        if (e == 4) {
            int *pe = &mc.cmd;          /* w61-a3: block-local anchor (see cdone) */
            __asm__("" : "=r"(pe) : "0"(pe));
            pe[1] = e;                  /* stores the LOADED 4, not a fresh `li` */
            return 1;
        }
        {
            int r = MemCardEventToRslt(e);
            pc = &mc.cmd;
            __asm__("" : "=r"(pc) : "0"(pc));
            pc[1] = r;
            return 1;
        }

    default:
ret0:                                   /* the SHARED `addu $v0,$zero,$zero` block --
                                         * every `st[0] = N; return 0;` site jumps here
                                         * (retail jlabel .L800FB048 = the switch default) */
        return 0;
    }
}

// cc: GCC 2.7.
extern long MemCardCreateFile(long chan, char *file, long blocks)
{
    char devname[32];
    int  fd;
    int  retry;
    int  rslt;
    int *p;
    int  cmd0;
    /* MATCH (w52-a6): ONE anchor at &_mc_cmd ($s2 in retail) serves cmd/rslt/done/chan --
     * the oracle reaches _mc_chan as `lw $a2,0xC($s2)`, not with its own %hi/%lo pair. */
    /* W61-A3 68 -> 30: the MemCardDeleteFile recipe ported (read that receipt for the laws).
     * Retail band file=$s0, retry=$s1, base=$s2 (-> $s0 via the preheader copy), chan=$s3,
     * blocks=$s4, hoisted `li 2` inherits $s2.  Priced with reqdelta272 in STEPS, because
     * the second anchor re-writes the table (04Z: re-price after every structural landing):
     *   p = base (second anchor) + file fence 2 operands ......... 81  (file=$s0 only)
     *   chan +2 refs (1 operand in the loop) ..................... 65  (chan/blocks fixed)
     *   retry +6 refs (3 operands in the loop) ................... 39  (retry over base)
     *   file fence moved ABOVE the guard + `goto created` tail .... 34
     *   `if (0) { nocard: return 7; }` after the return-6 block ... 30
     * The 3rd retry operand bought exactly ONE step: at 11 refs retry priced 0.4783 against
     * base`s 0.4800 -- reqdelta272 named the +1 ref and the gate confirmed 65 -> 39.
     * FALSIFIED here (DeleteFile measures the opposite way, so A/B per function): dropping
     * the base opacity fence 39 -> 68; `p = &mc.cmd` instead of `p = base` 39 -> 60.
     * REMAINING 30: the inlined-MemCardSync anchor class (15), the `p[0]`-load-vs-
     * `_mc_save_cb`-store schedule the opaque base costs us (8; DeleteFile is free of it
     * because its base is plain), and the `li $a1,1` open() argument position. */
    int *base = &mc.cmd;
    __asm__ __volatile__("" : "=r"(base) : "0"(base));
    __asm__("" : : "r"(file), "r"(file));

    if (base[0] != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }

    retry = 0;
    MemCardMakeDevname(chan, devname);
    strcat(devname, file);
    /* W76-A18 -- PIN-SEALED (LAST RESORT under the 2026-08-23 policy): 4 -> PASS 130/130.
     * THE ROW: retail emits `addiu $a0,$sp,16 ; li $a1,1` EARLY, leaves the open() jal slot
     * EMPTY, and gas backward-fills it by SPLITTING the `sw $3,_mc_present` macro
     * (`lui $at` above, `sw $v1,%lo(_mc_present)($at)` in the slot).  Ours: reorg's
     * fill_simple_delay_slots takes `li $5,1` (the FIRST eligible candidate walking back from
     * the jal -- calls.c emits arg moves LAST, so no C statement can sit between them and the
     * call; reorg.c:3082-3125 + stop_search_p :685-712, the W75 citation).
     * FALSIFIED before this (the last-resort justification): every fence/constant-position
     * device (W71/W72/W74 lists), named-oflag forms 6-70, cc1 ladder (2.7.2-970404 77 / 2.8.0 86
     * / 2.8.1 86 / 2.6.x reject), per-fn -fno-peephole / -fno-function-cse (inert),
     * -fno-schedule-insns{,2} 18/20, -fno-delayed-branch 10 @134/130 with a >=4-diff floor
     * (target-thread steal unrecoverable by gas); PER_FN_SLOT_UNFILL_272 = post-compile rewrite,
     * FORBIDDEN by policy.  THE CELL (all three parts REQUIRED -- measured this wave:
     * pins-without-wall 4, m1-pin+wall 4, wall-only 4, full cell PASS):
     *   1. `register char *dn asm("$4") = devname` -- the address materializes at the DECL
     *      (early, retail's position), not inside expand_call;
     *   2. `register long m1 asm("$5") = 1` -- same for the mode constant;
     *   3. an output-less (volatile, sched-anchored) zero-insn asm BETWEEN the pinned sets and
     *      the RMW -- stop_search_p wall: the backward scan now dies before reaching either
     *      pinned set, the slot stays empty, and gas produces retail's macro split.
     * The pins carry values the ABI puts in those registers at the call anyway (a0/a1 = the
     * open() args); no allocation is being forced that the call itself does not force.
     * 🔑 W85-M2 -- THE PIN-FREE CELL IS NOW AT **FAIL 2**, NOT 4 (full table +
     * mechanism in scratchpad/w85/M2_receipt.md sec.4).  Replace the two pins with
     *   char *dn = devname;  long m1 = 1;
     *   __asm__("" : "=r"(dn) : "0"(dn));   __asm__("" : "=r"(m1) : "0"(m1));
     *   <the wall below, unchanged>
     *   { long c = base[3]; _mc_present |= 1 << c; __asm__("" : : "r"(c)); }
     * and everything becomes retail-exact -- both args early, the gas `$at`-macro
     * split in the `jal open` slot, and the retail $v0/$v1 RMW colouring -- EXCEPT one
     * adjacent sched swap: ours `lw $a2,0xC($s2); li $v0,1`, retail `li $v0,1;
     * lw $a2,0xC($s2)`.  The IDENTITY (copy) form of the two fences is load-bearing (a
     * read-only fence leaves `li $a1,1` at the call to be stolen: 14); the chan ref-bump
     * is what fixes the colouring, and naming the constant or the loaded _mc_present
     * instead flips it back (12) -- 60+ shapes priced in the receipt.  Land that one
     * sched swap and this function is a PIN-FREE PASS. */
    {
    register char *dn __asm__("$4") = devname;
    register long  m1 __asm__("$5") = 1;
    __asm__ __volatile__("" : : "i"(0));
    _mc_present |= 1 << (base[3]);
    fd = open(dn, m1);                           /* probe: does it already exist? */
    }
    if (fd >= 0) {
        close(fd);
        return 6;                                /* already present */
    }
    if (0) {
nocard:
        return 7;                                /* no card */
    }

    /* MATCH: retail shifts the block count IN PLACE once (`sll $s4,$s4,16`) before the loop and
     * re-uses it every iteration (`ori $a1,$s4,0x200`); recomputing `blocks << 16` inside the
     * call argument emits a fresh `sll` per pass. */
    blocks = blocks << 16;
    p = base;
    while (1) {
        fd = open(devname, (int)blocks | 0x200);   /* create */
        if (fd >= 0)
            goto created;
        /* create failed: re-accept card and inspect the result */
        /* 🏆 MATCH (W71-A13, 12 -> 6): READ p[0] BEFORE THE _mc_save_cb STORE, EXPLICITLY.
         * Retail's order is `jal MemCardCallback; lw $v1,0($s0); lui $at; blez $v1; sw $v0,%lo(..)($at)`
         * -- the command load is HOISTED ABOVE the callback store and the store fills the blez's
         * delay slot.  Ours could not reproduce that by scheduling: this function's base is
         * OPACITY-FENCED (it needs the fence for its saved-reg band, see the receipt above), so
         * `*p` MAY-ALIAS the `_mc_save_cb` store and sched1 is forbidden to move the load across it.
         * MemCardDeleteFile gets the same shape for free because its base is a plain address
         * expression (provably independent) -- that asymmetry was the standing 6-diff row.
         * THE CURE IS SOURCE-LEVEL, NOT A DIAL: write the load BEFORE the store in C (name the
         * callback result, read p[0], then store).  Order is then a data fact, not an alias
         * question, and the opaque base costs nothing.  LAW (belt-wide): when a fence's ALIAS
         * side-effect blocks a hoist the oracle performs, do the hoist in the SOURCE -- do not
         * trade the fence away (dropping it here measured 39 -> 68 in the w61 basin).
         * FALSIFIED on THIS basin (all whole-TU gated, 04Z re-probes of the w64 list):
         *   block-scoped cmd0 instead of fn-scope ............ 6 (identical -- fn-scope kept)
         *   the same explicit hoist applied to DeleteFile too . inert (5, its base is plain)
         *   named `oflag = 1;` before the RMW / after `retry = 0` (for the `li $a1,1` row)  6, inert
         *   the same laundered (identity fence on oflag) ...... 16  (cse const-props a plain
         *                                                       named constant straight back;
         *                                                       the fence's barrier costs 10)
         *   volatile snapshot reads in MemCardSyncAt (for the two dead `lw`s)  7 / Delete 6 */
        /* 🔑 W72-A18 -- THE `li $a1,1` ROW IS NOT A CONSTANT-POSITION QUESTION; IT IS THE
         * AT-MACRO SPLIT.  The two streams side by side name it (the open() probe site above):
         *   retail  addiu $a0,$sp,16 ; li $a1,1 ; li $v0,1 ; lw $a2,0xC($s2) ; lui $v1 ; lw $v1
         *           ; sllv ; or ; lui $at ; JAL open ; sw $v1,0($at)  <- the _mc_present store's
         *           SECOND macro half fills the call's delay slot
         *   ours    addiu $a0,$sp,16 ; li $v0,1 ; ... ; lui $at ; sw $v1,0($at) ; JAL open ;
         *           li $a1,1                                   <- reorg took the arg constant,
         *           because our store macro was already COMPLETE before the branch
         * i.e. the flag constant is not "late": it is the only filler LEFT once the store macro
         * is emitted whole.  Retail's build split `sw $3,_mc_present` across the jal (the w48-a5
         * AT-MACRO-SPLIT-ACROSS-BRANCH class), which consumed the slot and let the `li` emit
         * early and naturally.  FALSIFIED THIS WAVE on top of W71's list (all whole-TU gated,
         * restored): a named `oflag` assigned before the RMW + a READ-ONLY fence right after it
         * 8 | the same with the fence after the RMW 8 | THREE identity launders (the 07B
         * bare-constant step) 16 | assigned before `strcat`, no fence 6 (inert) | assigned
         * before `strcat` WITH a read-only fence 70 (the barrier walls off the whole arg block).
         * ==> no constant-position or fence device reaches it, because the row lives on the
         * assembler/macro side, not the value side.  Route: the same maspsx GNU-as-reorder-mode
         * option that owns the rest of the w48 class-5 family. */
        /* 🔑 W74-A15 -- W72's ROUTE LINE IS WRONG AND THE REAL BLOCKER IS NAMED + BYTE-PROVEN.
         * There is NO maspsx in this TU: LIBMCRD.c is wired `cc1_272`, and _compile_c_272 IS
         * "PsyQ 4.0 CC1PSX + GNU as in default reorder mode, no maspsx".  So the vendor-build
         * identity route W72 asked for is ALREADY THE LANE, and GNU as ALREADY splits the store
         * macro across a branch when the slot is empty -- the AT-MACRO-SPLIT is not the missing
         * piece.  THE MISSING PIECE IS ONE LINE OF cc1's OWN OUTPUT.  Read it (build/recon/
         * syslib/psx/libmcrd/LIBMCRD.c.s, MemCardCreateFile):
         *      sw    $3,_mc_present            <- the RMW store, still a MACRO
         *      .set noreorder / .set nomacro
         *      jal   open
         *      li    $5,0x00000001             <- reorg filled the slot ITSELF
         *      .set macro / .set reorder
         * gas therefore expands the sw macro WHOLE, before the (already-full) jal.  Retail's
         * build left that one slot EMPTY, and gas then backward-filled it by SPLITTING the
         * macro: `lui $at` before the jal, `sw $v1,%lo(_mc_present)($at)` in the slot.
         * WHY reorg picks `li $5,1`: fill_simple_delay_slots scans back from the call; the sw is
         * rejected because mark_referenced_resources(CALL, include_delayed_effects=1) sets
         * res->memory, and every insn between the `li $5,1` and the call belongs to the RMW
         * chain (each one's result is consumed by the next), so `li $5,1` is the FIRST movable
         * candidate.  Retail's reorg would make the same choice -- ergo retail's cc1 did not run
         * the fill for this call.
         * 🏆 BYTE PROOF that the assembler half needs no work at all: with `-fno-delayed-branch`
         * spliced onto this ONE function the object comes out
         *      11e4 addiu a0,sp,16 / 11e8 li a1,1 / ... / 1204 lui at,%hi(_mc_present)
         *      1208 jal open / 120c sw v1,%lo(_mc_present)(at)
         * = retail's words exactly, and the 4-diff `li $a1,1` row VANISHES from the gate.
         * IT IS NOT LANDED because the flag is whole-function: it also unfills three slots cc1
         * legitimately fills for retail (`addu $s1,$0,$0` in the busy-guard's beqz, `sll $20,
         * $20,16` in the bltz, `addiu $a0,$sp,16`), so the gate goes 6 -> 12 (@132/130).  Same
         * measurement on the siblings: DeleteFile 5 -> 9, GetDirentry 24 -> 39.
         * 🔴 SPEC (build.py, one new mechanism -- the exact analogue of the existing
         * `_apply_epilogue_unfill_272`, which already un-fills a slot by rewriting cc1's text):
         *      PER_FN_SLOT_UNFILL_272 = {rel: {fn: [<regex matching the noreorder block>]}}
         *   applied to the 272 lane's `txt` after the flag/version splices, rewriting
         *      \t.set\tnoreorder\n\t.set\tnomacro\n\tjal\topen\n(\tli\t\$5,[^\n]*\n)\t.set\tmacro\n\t.set\treorder\n
         *   into  <the captured filler line> + "\tjal\topen\n"  (reorder mode, empty slot).
         *   gas then does the rest.  EXPECTED 6 -> 2 (the two dead snapshot loads only).
         *   The alternative -- `-fno-delayed-branch` + three PER_FN_TEXT_MOVES rows to put the
         *   other three slots back (the w60-a2 MemCardFormat recipe) -- reaches the same place
         *   with four table rows instead of one; prefer the unfill.
         * (Also measured this wave and INERT here: per-fn `-G4` and `-G8` flag splices -- §22A(5)'s
         * mips_check_split small-data gate is a 2.8-rung property; 2.7.2 has no address
         * pre-splitting at all, so the -G dial has nothing to gate.  Cross it off for this TU.) */
        /* 🔴 W75-A18 -- THE W74 SPEC IS *NOT* BUILT, ON PURPOSE, AND THE `-fno-delayed-branch`
         * ALTERNATIVE IS NOW PROVEN UNREACHABLE.  Read both halves before re-opening this row.
         * (i) POLICY.  Commit 75be7d4c ("Restore exact SYM graph for textureprocess without
         *     rewrites") records the user policy of 2026-08-23: POST-RECOMPILE INSTRUCTION
         *     REWRITES ARE FORBIDDEN -- PER_FN_RA_SINK was emptied for it and the concurrent
         *     working copy is removing PER_FN_TEXT_MOVES rows (psxcontroller) for the same
         *     reason.  PER_FN_SLOT_UNFILL_272 is exactly that class (it deletes an instruction
         *     cc1 emitted and re-emits it above the branch), so it was NOT wired.  Wiring it is
         *     a USER CALL, not a belt call.  Everything else about the spec still holds:
         *     the `-fno-delayed-branch` byte-proof in the W74 block above is real.
         * (ii) THE FOUR-ROW ALTERNATIVE IS DEAD ANYWAY (measured on the post-volatile basin).
         *     `-fno-delayed-branch` spliced onto this fn alone now gives 10 @134/130, and its
         *     four missing insns are THREE distinct slot classes, not one:
         *        beq(busy-guard) slot   nop vs `addu $s1,$0,$0`   -- gas CAN backward-fill this
         *                                                            (move `retry = 0` above the
         *                                                            guard)
         *        bltz(probe) slot       nop vs `sll $20,$20,16`   -- gas CAN backward-fill
         *        beq(rslt==3) slot      nop vs `addiu $a0,$sp,16` -- 🔴 gas CAN NEVER DO THIS.
         *     The third is reorg's EAGER TARGET-THREAD STEAL: retail's `beq $3,$v0,.L800FBCDC`
         *     jumps PAST the `addiu $a0,$sp,0x10` and carries it in the slot, i.e. the insn comes
         *     from the branch's TARGET side and the branch is re-pointed to a label one insn
         *     later.  GNU as only ever fills backwards from the preceding instruction (w48 04K,
         *     re-confirmed) so under -fno-delayed-branch that fill is structurally lost.
         *     ⇒ the -fno-delayed-branch route's floor is >= 4 diffs = the row it was meant to buy.
         * (iii) WHY NO SOURCE FENCE REACHES IT (reorg.c, cited).  fill_simple_delay_slots starts
         *     its backward scan at `prev_nonnote_insn(jal)` and takes the FIRST eligible trial
         *     (reorg.c:3082-3125); stop_search_p (:685-712) fires at any asm, but an asm can only
         *     be placed BEFORE the argument-register moves in C -- calls.c emits those moves last,
         *     inside expand_call -- so the scan always meets `li $5,1` before any fence.  A fence
         *     can only BLOCK theft, and here there is nothing to block it WITH (13B).  Falsified
         *     this wave on top of the W71/W72/W74 lists: cc1 LADDER (2.7.2-970404 77, 2.8.0 86,
         *     2.8.1 86, 2.6.x reject the TU) and per-fn flag splices -fno-peephole 4 (inert),
         *     -fno-function-cse 4 (inert), -fno-schedule-insns2 18, -fno-schedule-insns 20.
         * ⇒ STATUS: 4 diffs, count-EXACT 130/130, ONE named row, blocked on a USER POLICY
         *   DECISION rather than on a missing lever. */
        {
            int prevcb = (int)MemCardCallback(0);
            cmd0 = p[0];
            _mc_save_cb = (int (*)(int, int))prevcb;
        }
        /* MATCH (w52-a6): retail's guard is `blez $v1` -- the PRINTF is the FALL-THROUGH arm and
         * the command-latch block is the out-of-line branch target, i.e. the test is written the
         * other way round from the natural `if (cmd < 1)`.  The latch reaches cmd/rslt/done through
         * a SECOND anchor ($s0, a copy of the base) while _mc_chan keeps its own `lui $at` macro.
         * MEASURED (w52-a6 AND RE-MEASURED w53-a7 in the post-split-storage basin -- same verdict):
         * retail also keeps the command code 2 in a register that the `rslt != 2` test below
         * re-uses (`addu $s0,$s3,$zero; li $s3,2` -- the base HANDS OVER to another saved reg so
         * $s3 can hold the 2), but spelling that as a named `cmdCode` local is WORSE
         * (w52: CreateFile 68->84, DeleteFile 58->64; w53 re-measure: DeleteFile 57->63, +2
         * insns) -- cse already shares the literal and the named local rotates the saved-reg
         * band the wrong way.  NAMED ANGLE: the residual on both fns is exactly that saved-reg
         * rotation (retail chan=$s2/file=$s0/base=$s3->$s0; ours chan=$s3/file=$s2/base=$s0). */
        if (cmd0 > 0) {
            printf("Access Denied. : event multiple open\n");
        } else {
            p[0] = 2;
            p[1] = 0;
            p[2] = 0;
            mc.chan = chan;
            __asm__("" : : "r"(chan));
            UserFuncOpen((int)MemCardCmd_cb);
        }
        MemCardSyncAt(0, 0, &rslt, p);
        MemCardCallback((int)_mc_save_cb);

        if (rslt == 0)
            goto nocard;
        if (rslt == 3)
            continue;                            /* new card -> retry */
        if (rslt != 2)
            break;
        retry = retry + 1;
        __asm__("" : : "r"(retry), "r"(retry), "r"(retry));
        if (retry >= 4)
            break;
    }
    if (rslt == 0)
        rslt = 5;
    return rslt;

created:
    close(fd);
    return 0;
}

// cc: GCC 2.7.
extern long MemCardDeleteFile(long chan, char *file)
{
    char devname[32];
    int  retry;
    int  rslt;
    McState *p;
    /* w53-a7: NO fence on this base here (unlike CreateFile).  The fence makes the pointer
     * opaque, so gcc can no longer prove it equals the &_mc_cmd the INLINED MemCardSync
     * materializes below -- retail shares ONE register ($s0) across the caller's field stores
     * AND the whole inlined sync body (`lw $v1,0($s0)` ... `lw $v0,8($s0)`), which only happens
     * when the caller's base is a plain address expression.  Measured: no fence 57 / non-volatile
     * 57 / volatile 60.  (CreateFile measures the opposite way -- volatile 68 / plain 70 / none
     * 81 -- so A/B per function.)
     * 🔴 w60-a2 FALSIFIED -- the floor_log2 REF-STEP dial that cracked MemCardCmd_cb's $s0/$s1
     * W61-A3: THE w60-A2 NAMED ANGLE IS CLOSED -- 57 -> 23.  The "a three-way rotation
     * cannot be expressed by a single-pseudo delta" verdict was true and beside the point:
     * a rotation is a TOTAL ORDER, so dial every pseudo that has to move, at once, and
     * price it with tools/reqdelta272.py (the real 2.7.2 rule pri = floor_log2(refs)*refs
     * / live -- NO size term; the old gcc-2.8 pricing was wrong on this lane).  Retail order
     * file > retry > chan > base, predicted handout == measured handout (qty272.py):
     *   file  refs 2 -> 4  (2 fence operands)              pri 0.222 -> 0.889  -> $s0
     *   retry refs 7 -> 9  (1 operand INSIDE the loop, x2) pri 0.241 -> 0.466  -> $s1
     *   chan  refs 4 -> 8  (2 operands INSIDE the loop)    pri 0.131 -> 0.393  -> $s2
     *   base  untouched                                    pri 0.246          -> $s3
     * (57 -> 47 on this step alone.)
     *
     * The `file` fence sits ABOVE the busy guard on purpose.  There it ALSO forces
     * assign_parms` file copy into the prologue group (retail`s `sw $s0,56($sp);
     * addu $s0,$a1,$zero`) instead of leaving it the last insn before the guard load, where
     * reorg steals it into the `beqz` slot and retail`s `retry = 0` can never land there.
     * Same fence, same operand count, 6 diffs apart, purely by POSITION (29 -> 23).
     *
     * SECOND ANCHOR (47 -> 37 -> 34): retail runs the head guard off one materialization
     * ($s3) and hands it to a SECOND pointer ($s0, `addu $s0,$s3,$zero` in the loop
     * preheader, which frees $s3 for the hoisted `li 2`).  A PLAIN `p = base;` reproduces
     * it -- cse2-after-loop rewrites the hoisted `&mc.cmd` as a reg COPY of the live base.
     * An opacity fence on `p` is WORSE (37 vs 34): it makes `*p` may-alias `_mc_save_cb`,
     * so sched1 can no longer hoist retail`s `lw $v1,0($s0)` above that store.  Cost of the
     * plain form: `p[3]` is a LOAD at a non-zero offset through a known-constant pointer,
     * so cse constant-folds it back to the `lui;lw` macro (2 of the remaining 23).  STORES
     * at non-zero offsets do NOT fold, which is why p[0..2] stay base-relative.
     *
     * EXIT-BLOCK PLACEMENT, catalog 12C (34 -> 29): retail`s `erase() != 0` success block is
     * the LAST block before the epilogue (`j <epi>; nop`, then a bare `addu $v0,$zero,$zero`
     * falling into it).  Written inline in the loop, gcc emits it right after the busy-return
     * block and displaces `retry = 0`.  `goto erased;` + the block placed after `return rslt;`
     * is the zero-cost fix.
     *
     * REMAINING 23 = the inlined-MemCardSync anchor class (15, see that fn`s receipt) + the
     * p[3] fold (2) + tail scheduling.  FALSIFIED in this basin: retry fence moved out of
     * the loop (29, inert); MemCardSync`s base fence dropped (42) or made non-volatile
     * (identical); a shared `static __inline__ int *mc_anchor(void)` so both fences share ONE
     * source line (48 -- see MemCardSync). */
    /* 🔑 W71-A13 -- THE `p[3]` FOLD IS A LANE PROPERTY, MECHANISM NAMED (re-gated at 5 @110/111).
     * The residual is exactly two rows:
     *   (a) `_mc_present |= 1 << p[3]`: ours `lui $a0,%hi(mc+12); lw $a0,%lo(..)($a0)` (2 insns),
     *       retail `lw $a0,0xC($s0)` (1) -- 3 diffs.
     *   (b) retail`s two DEAD snapshot loads `lw $v0,0($s0); lw $v0,4($s0)` inside the inlined
     *       MemCardSyncAt (see that fn`s receipt) -- 2 diffs, and they are why ours is 1 SHORT.
     * MECHANISM of (a) (read off the cc1 `.s`, not guessed): cse folds a MEM whose address is
     * `(plus (reg-with-a-known-constant-equivalent) (const_int N))` -- simplify_binary_operation
     * turns it into a CONSTANT address and validate_change accepts it because on the cc1_272 lane
     * a bare symbolic address IS a legitimate MIPS address (the `lw $r,sym+N` assembler macro;
     * gcc-2.7.2 has no -msplit-addresses).  An OFFSET-0 load has no PLUS to simplify, which is why
     * `p[0]` (`lw $v1,0($s0)`) and every non-zero-offset STORE stay base-relative.  Retail`s
     * base-relative `lw $a0,0xC($s0)` therefore requires the fold to be REJECTED, i.e. a build
     * where a symbolic address is NOT legitimate = -msplit-addresses = the 2.8 lane.
     * MEASURED (in-memory PER_TU hook, no build.py edit): whole-TU cc1_272:false (2.8 lane) gives
     * DeleteFile 38 @111/111 and CreateFile 71 -- the lane swap fixes THIS row and loses the TU,
     * so it is an orchestrator-level per-fn wiring question (PER_FN_CC1_VER_SPLICE), not source.
     * FALSIFIED HERE (all whole-TU gated, this basin): `*(volatile int *)&p[3]` 5 (inert -- cse
     * folds the ADDRESS before volatility matters); `((McState *)p)->chan` 5 (inert); `mc.chan`
     * 5 (inert); `_mc_present |= 1 << base[3]` before `p = base` 5 (inert); identity fence on
     * `p` 21; block-local fenced `pc` copy of p 29; fenced `pc` taken from `base` 17.  The only
     * device that reaches it (an opaque pointer, as MemCardCreateFile uses) costs more than the
     * row: it makes `*p` may-alias `_mc_save_cb` and loses the load hoist -- see CreateFile.
     * 🔑 W72-A18: re-gated 5 @110/111.  ONE STATED ESCAPE FALSIFIED + ONE LANE VERDICT MEASURED.
     *   (a) The W71 mechanism note ends "an OFFSET-0 load has no PLUS to simplify, which is why
     *       `p[0]` stays base-relative" -- and therefore predicts that routing the chan read
     *       through a zero-offset pointer escapes the fold.  IT DOES NOT: `{int *q = p + 3;
     *       ... 1 << *q;}` = 5 (inert) and `{int *q = (int*)((char*)p + 12); ... 1 << q[0];}` = 5
     *       (inert).  cse propagates the pointer's own known-constant equivalent INTO the
     *       zero-offset MEM before the address is ever a PLUS, so the offset-0 exemption is a
     *       property of the ORIGINAL `p[0]` expression's cse history, not a reachable spelling.
     *       Cross the whole "spell it as offset 0" family off.
     *   (b) The 2.8-lane per-fn splice named in the W71 note was MEASURED this wave and is NOT
     *       the cure: `PER_FN_CC1_VER_SPLICE_272 {"2.8.0": {"MemCardDeleteFile"}}` (in-memory
     *       hook, tools/vprobe.py W61_TABLE) gives 62 diffs @111/111 -- count-exact but a
     *       completely different saved-reg band (s5/s4 appear, the whole prologue rotates).
     *       The lane swap fixes the 3-diff fold row and loses ~60 elsewhere.  So the standing
     *       "needs the 2.8-lane per-fn splice" spec is RETIRED as written; if it is ever revived
     *       it has to come with the band re-dialled in the 2.8 basin, i.e. it is a from-scratch
     *       re-match of the function, not a wiring line. */
    /* 🏆 W74-A15 -- THE `p[3]` FOLD IS CLOSED: 5 -> 2, count 109/111, zero regressions.
     * The W71/W72 receipts above are right that the cure needs an OPAQUE pointer (only that
     * defeats cse's known-constant address fold) and right that every prior opaque form cost
     * MORE than the row -- but they priced the fence against the WRONG second variable.  The
     * fence's real cost here was never the opacity; it was the ALIAS CHAIN: with `p` opaque and
     * every access spelled `p[N]` (an int-subscript through a cast pointer), the MEMs carry
     * MEM_IN_STRUCT_P == 0, so they alias-chain to the scalar `_mc_save_cb` store and sched1
     * loses retail's `lw $v1,0($s0)`-above-the-store hoist (that is the whole 21-diff identity
     * fence measurement in the W71 list).
     * THE FIX = §22C(3) MEM_IN_STRUCT_P ALIAS DIAL, applied TOGETHER with the fence: declare `p`
     * as the real `McState *` and spell every access as a COMPONENT_REF (`p->cmd`, `p->rslt`,
     * `p->done`, `p->chan`).  A COMPONENT_REF sets /s on the MEM, which un-chains it from the
     * scalar, so the hoist survives the fence -- and the fence still defeats the fold, so
     * `lw $a0,0xC($s0)` comes out base-relative exactly like retail.
     * MEASURED THIS WAVE (all whole-TU gated, 2x):
     *   COMPONENT_REFs + identity fence ....... 2 @109/111   <- LANDED
     *   COMPONENT_REFs, no fence .............. 5  (fold returns)
     *   COMPONENT_REFs + read-only fence ...... 5  (pc's value still known -> fold returns)
     *   int* p + identity fence (W71's form) .. 21
     *   chan read only via a fenced McState* q  29 / via a fenced `&mc.chan` int* .. 17
     *   chan read via a COMPONENT_REF with the fence still on the int* p ........... 8
     * ==> 🔴 LAW (belt-wide): an OPACITY FENCE AND THE ACCESS SPELLING ARE ONE DEVICE, not two.
     * When a fence buys the codegen you want but "costs more elsewhere", check whether the cost
     * is an ALIAS cost before pricing the fence away -- convert the accesses to COMPONENT_REFs
     * and re-price.  (Cross-basin cell, §22C(8): each half alone is neutral or worse.)
     * The 2.8-lane spec above stays RETIRED -- this reaches the row with no wiring at all.
     * REMAINING 2 = retail's two DEAD snapshot loads inside the inlined MemCardSyncAt; see that
     * function's receipt (W74-A15 ran the §22D(2) reload-pool discriminator there: INERT). */
    int *base = &mc.cmd;
    __asm__("" : : "r"(file), "r"(file));

    if (base[0] != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }

    retry = 0;
    MemCardMakeDevname(chan, devname);
    strcat(devname, file);
    /* W74-A15: opaque `p` (defeats the cse address fold) + COMPONENT_REF accesses (keeps the
     * MEM /s so the fence does not alias-chain them to `_mc_save_cb`).  Both halves required. */
    p = (McState *)base;
    __asm__("" : "=r"(p) : "0"(p));
    _mc_present |= 1 << p->chan;

    while (1) {
        rslt = erase(devname);          /* retail stores the result in the `rslt` stack slot
                                         * (`bnez $v0,...; sw $v0,0x30($sp)` -- the store is the
                                         * branch's delay slot, so it is unconditional) */
        if (rslt != 0)
            goto erased;
        /* erase failed: re-accept card and inspect the result */
        _mc_save_cb = (int (*)(int, int))MemCardCallback(0);
        /* MATCH (w52-a6): retail's guard is `blez $v1` -- the PRINTF is the FALL-THROUGH arm and
         * the command-latch block is the out-of-line branch target, i.e. the test is written the
         * other way round from the natural `if (cmd < 1)`.  The latch reaches cmd/rslt/done through
         * a SECOND anchor ($s0, a copy of the base) while _mc_chan keeps its own `lui $at` macro.
         * MEASURED (w52-a6 AND RE-MEASURED w53-a7 in the post-split-storage basin -- same verdict):
         * retail also keeps the command code 2 in a register that the `rslt != 2` test below
         * re-uses (`addu $s0,$s3,$zero; li $s3,2` -- the base HANDS OVER to another saved reg so
         * $s3 can hold the 2), but spelling that as a named `cmdCode` local is WORSE
         * (w52: CreateFile 68->84, DeleteFile 58->64; w53 re-measure: DeleteFile 57->63, +2
         * insns) -- cse already shares the literal and the named local rotates the saved-reg
         * band the wrong way.  NAMED ANGLE: the residual on both fns is exactly that saved-reg
         * rotation (retail chan=$s2/file=$s0/base=$s3->$s0; ours chan=$s3/file=$s2/base=$s0). */
        if (p->cmd > 0) {
            printf("Access Denied. : event multiple open\n");
        } else {
            p->cmd = 2;
            p->rslt = 0;
            p->done = 0;
            mc.chan = chan;
            UserFuncOpen((int)MemCardCmd_cb);
        }
        MemCardSyncAt(0, 0, &rslt, (int *)p);
        MemCardCallback((int)_mc_save_cb);

        if (rslt == 3)
            continue;
        if (rslt != 2)
            break;
        retry = retry + 1;
        /* W85-M2: a read-only `"r"(retry)` fence used to sit here.  Priced by
         * deletion: MemCardDeleteFile stays PASS (111/111), whole TU unchanged
         * -- a DEAD device, removed.  (Its CreateFile sibling at the analogous
         * site is NOT dead: removing that one costs 26 diffs.) */
        if (retry >= 4)
            break;
    }
    if (rslt == 0)
        rslt = 5;
    return rslt;

erased:
    return 0;
}

// cc: GCC 2.7.
extern void MemCardEnd(void)
{
    _card_close();
}

// cc: GCC 2.7.
static uint MemCardEventToRslt(uint ev)
{
    uint r = 0;
    if (ev == 1)
        goto is_one;
    if ((int)ev < 2) {                  /* ev == 0 */
        if (ev != 0)
            r = ev | 0x8000;
    } else {                            /* ev >= 2 */
        r = 1;
        if (ev != 2) {
            r = ev | 0x8000;
            if (ev == 4)
                r = 3;
        }
    }
    goto done;
is_one:
    r = 2;
done:
    return r;
}

// cc: GCC 2.7.
extern long MemCardExist(long chan)
{
    int *base = &mc.cmd;
    if (base[0] > 0) {
        printf("Access Denied. : event multiple open\n");
        return 0;
    }
    __asm__ __volatile__("" : "=r"(base) : "0"(base));
    base[0] = 1;      /* cmd  */
    base[1] = 0;      /* rslt */
    base[2] = 0;      /* done */
    base[3] = chan;   /* chan */
    UserFuncOpen((int)MemCardExist_cb);
    return 1;
}

// cc: GCC 2.7.
static int MemCardExist_cb(void *pv)
{
    int *st = (int *)pv;
    int  ev;
    int  mask;
    int  c;
    int  pres;
    int *pchan;

    /* MATCH (w53-a7 -- SUPERSEDES the w51-a2 "not a switch" reading): the dispatch IS a real
     * `switch` on cases 0 / 10 / 0xB.  gcc-2.7.2 expands a 3-case set whose lowest case is 0 as a
     * LINEAR (unbalanced) case tree -- `beqz`(case 0) -> `bltz`(below the range -> default) ->
     * `beq 10` -> `beq 0xB` -> `j default` -- which is exactly the oracle's chain; the absence of
     * an `slti` bound test is what a linear tree looks like, NOT evidence against a switch.  The
     * decisive tell is the BLOCK LAYOUT: every case body is emitted OUT-OF-LINE after the whole
     * dispatch (an if/else cascade inlines the first body right after its test) and the case-0
     * body FALLS INTO the case-10 body (`.L800FAC34` runs straight on into `.L800FAC48`).
     *
     * MATCH: every `_mc_rslt` write goes through a &_mc_cmd-BASED pointer at [1], never a direct
     * `sw %lo(_mc_rslt)($at)` -- twice derived from the live &_mc_chan pointer (`addiu $v1,$s0,-0xC`
     * / the in-place `addiu $s0,$s0,-0xC` in a jal delay slot, §3.12 #14) and once materialized
     * fresh (`lui $v1,%hi(D_80147518); addiu; sw $v0,0x4($v1)`).  _mc_exrslt / _mc_exretry /
     * _mc_present keep their own `$at` store macros = plain field/static access.
     * 121 -> 47, count 116/117.  Landed, in order: the switch + case-0-falls-into-case-10 (->97),
     * the storage split of 0x500-0x514 (->97 but +5 insns of real body), the ORACLE BLOCK ORDER
     * (ev==4 / ev==0 / retry / common, all three arms of the `ev<3` node branching away) (->66),
     * post-call &_mc_cmd materialization in the ev==4 arm (->56), the `li 1;sllv` mask fence +
     * the chan/present load order (->47).
     * NAMED ANGLE (the 47): every `return 1` tail is 1 insn shorter than retail's -- retail
     * materializes the return constant BEFORE the store, forcing a redundant `addu $a0,$v0,$zero`
     * / `addu $v1,$v0,$zero` copy of the result out of $v0; an opacity-fenced `long ret = 1;`
     * reproduces the copy but parks the constant in a SAVED reg ($s0/$a1) instead of $v0
     * (iodone 47->49, common 47->52), so the crack is a de-merger that is not a fence. */
    switch (st[0]) {
    case 0:                             /* first entry */
        _mc_exrslt  = 0;
        _mc_exretry = 0;
        st[0] = 10;
        /* FALLTHROUGH -- retail's case-0 block runs straight into the (re)issue block */
    case 10:
        _clr_card_event();
        _card_info(mc.chan);
        st[0] = st[0] + 1;              /* -> 0xb */
        goto ret0;                      /* 13D shared-exit funnel: retail's case-10 exit is a bare
                                         * `j` onto the ONE `addu $v0,$zero,$zero` block that sits
                                         * just before the epilogue; spelled as `return 0;` gcc
                                         * materializes 0 locally and fills the chan load-delay
                                         * slot with it (ours had `addu $v0,$zero,$zero` where
                                         * retail has a `nop`).  25 -> 17. */

    case 0xb:
        if (_chk_card_event() == 0) return 0;
        ev = _get_card_event();
        _mc_exrslt = ev;
        /* BLOCK ORDER, read off the oracle: the `ev<3` node is a 3-WAY split whose arms ALL
         * branch away (`bgtz`->retry, `beqz`->iodone, `j`->common), and the bodies are emitted
         * in SOURCE order ev==4 / ev==0 / retry / common -- so the retry arm must NOT be the
         * fall-through (an `if (ev>0){...}` body inline gives `blez` + the wrong layout). */
        if (ev < 3) {
            if (ev > 0)  goto retry;    /* ev == 1 or 2 : retryable */
            if (ev == 0) goto iodone;
            goto common;                /* ev < 0 (unreachable: ev is `sum >> 1`) */
        }
        if (ev != 4) goto common;
        {                               /* new card */
            /* the &_mc_cmd base is materialized AFTER the call, into a CALLER-saved reg
             * (`jal; li a0,4; lui v1; addiu v1; sw v0,4(v1)`) -- computing it before the
             * call would force a callee-saved home + a frame save (catalog: post-call
             * address materialization) */
            int r = MemCardEventToRslt(4);
            int *pn = &mc.cmd;          /* w61-a3: block-local anchor = a local QTY */
            __asm__("" : "=r"(pn) : "0"(pn));
            pn[1] = r;
            return 1;
        }
iodone:                                 /* ev == 0 : I/O complete */
        /* the shift constant is this block's FIRST insn -- reorg then hoists it into the
         * `beqz $v1` delay slot and retargets the branch (oracle: `beqz $v1,.L800FACE4;
         * addiu $v0,$zero,0x1`), which is where our missing insn went */
        mask = 1;
        /* the fence keeps the mask a real `sllv` value: without it gcc canonicalizes
         * `(present & (1<<chan)) == 0` into `(present >> chan) & 1` (srav+andi), which the
         * oracle never has -- it computes `li 1; sllv; and; bnez` */
        pchan = &mc.chan;
        c    = *pchan;                  /* lw $a0,0($s0)   */
        pres = _mc_present;             /* lui $v1; lw $v1 -- fills the chan load's delay */
        mask = mask << c;
        if ((pres & mask) == 0)
            _mc_exrslt = 4;             /* never seen -> "no card" */
        {   /* &_mc_cmd is derived AFTER the call here, into its OWN caller-saved temp; the
             * return constant is materialized BEFORE the store, which is what forces retail's
             * otherwise-redundant `addu $a0,$v0,$zero` copy of the result out of $v0
             * (`addu a0,v0,zero; li v0,1; addiu v1,s0,-0xC; j; sw a0,4(v1)`) */
            int r = MemCardEventToRslt(_mc_exrslt);
            int ret;
            int *pi;                    /* w61-a3: block-local anchor = a local QTY */
            /* MATCH (W78 source-only, first half of 4 -> PASS): declaration
             * without initialization is load-bearing.  The tied return value
             * is emitted before the later `pi = pchan - 3` address assignment. */
            ret = 1;
            __asm__ __volatile__("" : "=r"(ret) : "0"(ret));
            pi = pchan - 3;
            __asm__("" : "=r"(pi) : "0"(pi));
            /* W62-A8: same IDENTITY-LAUNDER on the result as the common tail -- 11 -> 4.
             * Inert on the ev==4 arm (that tail`s residual is a different, slot-choice
             * row), so price it per tail. */
            __asm__("" : "=r"(r) : "0"(r));
            pi[1] = r;
            return ret;
        }
retry:
        _mc_exretry = _mc_exretry + 1;
        if (_mc_exretry < 5) { st[0] = 10; return 0; }
        /* FALLTHROUGH to the common tail */
common:
        /* W62-A8: the BLOCK-LOCAL ANCHOR LAW (13A) applied to the COMMON tail.  The
         * function-scope `pchan` was shared with the iodone tail => a GLOBAL allocno, and
         * local_alloc had already handed the chan VALUE $v0 before global.c placed it, so the
         * whole mask chain came out as retail's MIRROR (ours chan=$v0/mask=$v1, retail
         * chan=$v1/mask=$v0).  A block-local `pc` is a local QTY born before the value qty and
         * takes $v1, so the `li $v0,1` is emitted FIRST and every insn of the chain matches.
         * 39 -> 26.  NOTE the mask must stay a LITERAL: a named `m` (block-local, fenced or
         * not) is inert-or-worse here (26/27), and a FUNCTION-SCOPE `mask` costs +14 (53) --
         * the same global-vs-local race, one level up. */
        {
            int *pc = &mc.chan;
            int one;
            __asm__("" : "=r"(pc) : "0"(pc));
            /* MATCH (W78 source-only, second half): make the shift's 1 an
             * opaque first occurrence before loading *pc; retail places the
             * `li v0,1` ahead of the chan load. */
            one = 1;
            __asm__ __volatile__("" : "=r"(one) : "0"(one));
            _mc_present &= ~(one << *pc);
            pc = pc - 3;             /* MUTATED IN PLACE (`addiu $s0,$s0,-0xC` in the jal
                                         * delay slot); dropping the second opacity fence that
                                         * used to sit here is what lets reorg reach it -- an
                                         * asm makes stop_search_p return 1 (13B).  41 -> 39. */
            /* ANGLE (both tails, 2 diffs): retail materializes the return constant BEFORE the
             * store, forcing a redundant `addu $v1,$v0,$zero` copy of the result out of $v0
             * (`addu v1,v0,zero; li v0,1; j; sw v1,4(s0)`); ours stores straight from $v0 and
             * puts the `li` in the `j` slot = 1 insn shorter per tail.  FALSIFIED: opacity-
             * fenced `long ret = 1;` before the store (saved reg, not $v0); 12D staging on the
             * dead `c` (52). */
            {   /* W62-A8: the IDENTITY-LAUNDER (13B) on the CALL RESULT is the crack for
             * the `retail materialises the return constant BEFORE the store` class.  The
             * launder makes `r` die twice so combine_regs refuses to tie it to the call`s
             * hard $v0; it becomes a global allocno assigned by conflict, retail`s
             * `addu $v1,$v0,$zero` copy appears and the hard `li $v0,1` of `return 1` can
             * then be emitted BEFORE the store, leaving the store for the `j` slot.
             * 17 -> 11.  (An opacity-fenced `long ret = 1;` on the CONSTANT side was the
             * w61-a3 falsification -- it parks the constant in a saved reg; the dial is on
             * the RESULT, not on the constant.) */
                int r = MemCardEventToRslt(_mc_exrslt);
                __asm__("" : "=r"(r) : "0"(r));
                pc[1] = r;
            }
        }
        return 1;

    default:
ret0:
        return 0;
    }
}

// cc: GCC 2.7.
static __inline__ const char *MemCardFileAlreadyOpenMessage(void)
{
    return "Access Denied. : file already open.\n";
}

// cc: GCC 2.7.
extern long MemCardFormat(long chan)
{
    char devname[64];
    int  ev;
    /* SOURCE-ONLY (2026-08-27): `chan - chan` is a pure-C zero-offset opacity
     * carrier.  It preserves the retail one-register McState anchor exactly,
     * while removing the former volatile empty-asm fence.  A plain `&mc`
     * lets CSE split cmd/chan back into independent symbol accesses (15 diffs). */
    McState *base = (McState *)((char *)&mc + chan - chan);

    if (base->cmd != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }

    /* MATCH-ANGLE (w52-a6, 4-diff residual, count-exact 35/35): the sole residual is WHICH insn
     * GNU-as backward-fills into the `jal MemCardMakeDevname` delay slot.  Retail's cc1 emitted the
     * arg pointer `addiu $a1,$sp,0x10` BEFORE the `_mc_present` store macro, so as split the macro
     * across the branch (`lui $at,%hi` before the jal, `sw $v1,%lo($at)` in the slot) -- the
     * AT-MACRO-SPLIT identity of the 2.7.2 lane.  Ours emits the store macro first and the arg
     * `addiu` last, so as fills with the `addiu` instead.  Falsified this wave (2.7.2 lane):
     *   precomputed named pointer `char *dn = devname;` .......... 34 (forces $s0 + a frame save --
     *                                                                 SCHED_GROUP'd out too far)
     *   split RMW + read-only fence `"r"(devname)` between ....... 22 (materializes &devname into
     *                                                                 its own saved reg, +4 insns)
     * NAMED ANGLE: what is needed is a ZERO-INSN way to make the arg `addiu` issue before the store
     * macro (a sched-position fixpoint fence placed between them, or a statement whose value the
     * arg address CSEs with) -- not a named pointer, which changes the arg's register class.
     * w55-a7 additional falsifications (2.7.2 lane): named `char *dn = devname;` assigned right
     * before the RMW = 34 (dn takes $s0 + a frame save); the same with an identity fence on `dn`
     * = 21/36 (dn materializes into $a2, whole head recolors); moving the old `base` opacity fence
     * BELOW the guard (the lever that sealed Exist/Accept) = 5/36 -- here the guard READ wants the
     * register base too.  The pure-C zero-offset anchor above now supplies that same shape without
     * a scheduling barrier.  Per w46, the arg is not precomputed
     * because `(plus (reg sp) (const_int 16))` has rtx_cost <= 2, so it is SCHED_GROUP'd onto the
     * CALL_INSN and can only be displaced by making the STORE the later insn. */
    MemCardMakeDevname((_mc_present |= 1 << base->chan, chan), devname);
    _clr_card_event();
    format(devname);
    ev = _get_card_event_x();
    return MemCardEventToRslt(ev);
}

// cc: GCC 2.7.
extern long MemCardGetDirentry(long chan, char *name, DIRENTRY *dir,
                                long *files, long ofs, long max)
{
    char devname[32];
    DIRENTRY ent;
    DIRENTRY *p;
    int idx;
    int stored;
    int retry;
    int command;
    long offset;
    McState *mcp;
    long *output;
    int d0, d1, d2, d3, d4;
    struct {
        int result;
        long *files;
    } local;

    __asm__("" : : "r"(dir), "r"(dir));
    mcp = &mc;
    local.files = files;
    /* W85-M2: the former `*(volatile long *)&ofs` re-read here was a DEAD
     * codegen crutch -- `ofs` is a plain parameter, not IRQ/DMA-shared state,
     * and dropping the qualifier is diff-INERT (6 -> 6, whole TU 24/26 PASS
     * unchanged).  Removed under the W85 device sweep; do not re-add. */
    offset = ofs;

    if (mcp->cmd != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }

    MemCardMakeDevname(chan, devname);
    __asm__("" : : "r"(chan), "r"(chan), "r"(chan));
    strcat(devname, name);
    __asm__("" : "=r"(mcp) : "0"(mcp));

    local.result = 0;
    retry = 0;
    idx = 0;
    command = 2;
    _mc_present |= 1 << mcp->chan;
    stored = 0;

    if (offset + max > 0) {
        do {
            __asm__("" : : "r"(idx), "r"(idx), "r"(idx),
                             "r"(retry), "r"(retry), "r"(retry));
            if (idx == 0) {
                for (;;) {
                    _clr_card_event();
                    p = firstfile(devname, &ent);
                    if (p != 0)
                        break;

                    local.result = MemCardEventToRslt((uint)_get_card_event_x());
                    if (local.result == 0)
                        break;

                    retry++;
                    if (retry >= 4) {
                        _mc_save_cb =
                            (int (*)(int, int))MemCardCallback(0);
                        if (mcp->cmd > 0) {
                            printf("Access Denied. : event multiple open\n");
                        } else {
                            mcp->cmd = command;
                            mcp->rslt = 0;
                            mcp->done = 0;
                            UserFuncOpen((mc.chan = chan,
                                          (int)MemCardCmd_cb));
                        }
                        MemCardSync(0, 0, &local.result);
                        MemCardCallback((int)_mc_save_cb);
                        return local.result;
                    }
                }
            } else {
                p = nextfile(&ent);
            }

            if (p == 0)
                break;

            if (idx >= offset && dir != 0) {
                dir[stored++] = ent;
            }

            idx++;
        } while (idx < offset + max);
    }

    __asm__("" : : "r"(stored), "r"(stored), "r"(dir));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : : "i"(0));
    __asm__("" : "=r"(d0), "=r"(d1), "=r"(d2),
                  "=r"(d3), "=r"(d4));
    __asm__("" : : "r"(d0), "r"(d1), "r"(d2),
                     "r"(d3), "r"(d4));
    output = local.files;
    if (output != 0)
        *output = stored;
    return 0;
}

// cc: GCC 2.7.
extern void MemCardInit(long val)
{
    /* NEAR-MISS (11/11 insns, differs only in base-register reuse): the oracle re-materializes a
     * fresh %hi/%lo per field here (two independent $at-based stores) rather than reusing one base
     * -- the ONE ctor among the ~19 public fns that does NOT share a base across its 2 field
     * writes. Every technique tried to force two independent materializations (asm register fence,
     * volatile-qualified pointer) re-introduced an extra ADDIU the oracle's plain `sw $zero,...`
     * idiom doesn't need (a bare zero-store needs no completed pointer value, just lui+sw) --
     * net-negative. Left as the natural/cheapest form; same instruction count as the oracle. */
    _mc_present  = 0;
    mc.callback = 0;
    _card_open(val);
}

// cc: GCC 2.7.
static uint MemCardMakeDevname(int chan, char *str)
{
    int q;
    int lo;

    /* MATCH: the oracle opens with an INLINE 6-byte copy of the rodata literal "bu00:"
     * (`lwl/lwr 3/0($a1)` + `lb 4/5` -> `swl/swr` + `sb`) -- that is gcc's builtin strcpy
     * expansion for a constant source of known length into an unknown-alignment char*,
     * NOT six per-character stores.  The two digits are then OVERWRITTEN in place. */
    strcpy(str, "bu00:");
    q  = chan / 0x10;                   /* signed /16: bgez; addiu 0xF; sra 4 */
    lo = chan - q * 0x10 + 0x30;
    str[2] = (char)(q + 0x30);
    str[3] = (char)lo;
    return (uint)lo;
}

// cc: GCC 2.7.
extern long MemCardOpen(long chan, char *file, long flag)
{
    int  rslt;
    int  retry;
    int  fd;
    int *pfd = &mc.fd;
    char *dev;
    int *p;

    retry = 0;
    if (*pfd >= 0) {
        printf("Access Denied. : file already open.\n");
        return -1;
    }
    dev = (char *)(pfd + 4);
    MemCardMakeDevname(chan, dev);
    strcat(dev, file);
    pfd[-1] = chan;
    p = pfd - 4;
    while (1) {
        _clr_card_event();
        fd = open(dev, flag | 0x8000);
        ((int *)dev)[-4] = fd;
        if (fd >= 0)
            return 0;
        _mc_save_cb = (int (*)(int, int))MemCardCallback(0);
        if (((int *)dev)[-8] > 0) {
            printf("Access Denied. : event multiple open\n");
        } else {
            ((int *)dev)[-8] = 2;
            p[1] = 0;
            p[2] = 0;
            mc.chan = chan;
            UserFuncOpen((int)MemCardCmd_cb);
        }
        MemCardSync(0, 0, &rslt);
        MemCardCallback((int)_mc_save_cb);
        if (rslt == 3)
            continue;
        if (rslt == 2) {
            retry++;
            if (retry < 5)
                continue;
        }
        if (rslt == 0)
            rslt = 5;
        return rslt;
    }
}

// cc: GCC 2.7.
extern long MemCardReadData(unsigned long *adrs, long ofs, long bytes)
{
    /* 🏆 PASS (w53-a7, 26 -> 0).  FOUR cooperating details, all read off the oracle:
     *  (1) TWO bases: the guard reads go through &_mc_fd ($a3, `lw 0($a3)` / `lw -16($a3)`) and
     *      the store block through a DERIVED &_mc_cmd (`addiu $v1,$a3,-16`) indexed +4/+8/+20/
     *      +24/+28.  The derived pointer needs its OWN opacity fence or gcc folds it back into
     *      negative displacements off $a3 (one base, 5 diffs worse).
     *  (2) _mc_cmd is read AND written through the $a3 anchor (`pfd[-4]`), NOT the derived base
     *      -- that is what keeps $a3 live past the derivation instead of gcc mutating it in place.
     *  (3) the pc definition sits AFTER the cmd guard, so it is emitted in that block and GNU-as
     *      backward-fills it into the `blez` delay slot (defining it earlier lands it in the
     *      `bgez` slot instead).
     *  (4) a fenced copy of the `adrs` parm at the HEAD of the fd-guard's else block: retail's
     *      `addu $t0,$a0,$zero` is the `bgez` delay-slot filler, not a prologue parm copy.
     *  Store ORDER is cmd, rslt, done, ofs, adrs, len (the LEN store is the one as backward-fills
     *  into the `jal` delay slot). */
    const char *fmt;
    int *pfd = &mc.fd;
    __asm__ __volatile__("" : "=r"(pfd) : "0"(pfd));
    if (*pfd < 0) {
        fmt = "Access Denied. : file not open.\n";
    } else {
        unsigned long *ad = adrs;                   /* parm copy at the BLOCK head (bgez slot) */
        __asm__ __volatile__("" : "=r"(ad) : "0"(ad));
        if (0 < pfd[-4]) {                             /* cmd */
            fmt = "Access Denied. : event multiple open\n";
        } else {
            int *pc = pfd - 4;                      /* &mc.cmd, derived (addiu v1,a3,-16) */
            __asm__ __volatile__("" : "=r"(pc) : "0"(pc));
            if ((bytes & 0x7f) != 0) {
                fmt = "Access Denied. : invalid data size align\n";
            } else if ((ofs & 0x7f) == 0) {
                pfd[-4] = 5;                            /* cmd  */
                pc[1] = 0;                               /* rslt */
                pc[2] = 0;                                /* done */
                pc[5] = ofs;                               /* ofs  */
                *(unsigned long **)&pc[7] = ad;             /* adrs */
                pc[6] = bytes;                               /* len  */
                UserFuncOpen((int)MemCardReadData_cb);
                return 1;
            } else {
                fmt = "Access Denied. : invalid offset value align\n";
            }
        }
    }
    printf(fmt);
    return 0;
}

// cc: GCC 2.7.
static int MemCardReadData_cb(void *pv)
{
    int ev;
    int r;
    int *st = (int *)pv;
    int state;
    /* 🏆 MATCH (w55-a7, 10 -> 4 = parity with the WriteData twin): the PARM-SPILL PIN (w54 06B).
     * Retail copies the incoming `pv` into $s1 at the TOP (`sw $s1,0x14($sp); addu $s1,$a0,$zero`)
     * and reads the state through it (`lw $v1,0($s1)`); ours read `lw $v1,0($a0)` directly and let
     * reorg sink the copy into the case-10 `beq`'s delay slot.  An opacity fence on `st` placed
     * BEFORE its first use pins assign_parms' copy at retail's prologue position.  The twin
     * MemCardWriteData_cb does not need it (its case 0 returns instead of falling through, so the
     * copy is not a slot candidate there).  Measured INERT on MemCardExist_cb (47, unchanged) --
     * per-fn, not a sweep. */
    state = st[0];


    /* 🏆 PASS (w78, 79/79): hand-balanced form of the retail switch tree.  The staged
     * `zero = state - state` deliberately keeps jump1 from inverting the high/low diamond.
     * CSE erases the zero-net carrier; jump2 can then invert after `thirty` has received $v0,
     * and reorg puts `li $v0,30` in the bound-test slot.  Case 0 still falls into state10. */
    {
        int thirty;
        int zero;
        if (state == 10) goto state10;
        if (state < 11) goto lowstate;
        zero = state;
        zero = zero - state;
        thirty = zero + 30;
        if (zero == 0) goto highstate;
        goto ret0;
lowstate:
        if (state == 0) goto state0;
        goto ret0;
highstate:
        if (state == thirty) goto state30;
        goto ret0;
    }
state0:
        _mc_rd_retry = 0;
        st[0] = 10;
        /* FALLTHROUGH */
state10:
        do { r = lseek(mc.fd, mc.ofs, 0); } while (r != mc.ofs);
        _clr_card_event();
        do { r = read(mc.fd, mc.adrs, mc.len); } while (r != 0);
        st[0] = 0x1e;
        goto ret0;
state30:
        if (_chk_card_event() == 0) return 0;
        ev = _get_card_event();
        {
            int  r;
            int *pc;
            if (ev != 0) { _mc_rd_retry = _mc_rd_retry + 1; if (_mc_rd_retry < 4) { st[0] = 10; return 0; } MCRD_REPORT(ev); } MCRD_REPORT(0);
        }
ret0:
        return 0;
}

// cc: GCC 2.7.
extern long MemCardReadFile(long chan, char *file, unsigned long *adrs, long ofs, long bytes)
{
    /* MATCH (w53-a7): ONE fenced anchor at &_mc_cmd ($s1 in retail) serves the guard READS
     * (cmd @0, fd @16), the devname address (`addiu $s0,$s1,32`) and ALL SEVEN field stores by
     * displacement.  The natural `mc.field = x` store form emits a `lui $at; sw %lo(sym)($at)`
     * assembler macro PER STORE (+6 insns) even with the base already live -- that macro pair
     * was the entire 76-vs-70 count gap.  Store ORDER is read off the oracle: cmd, rslt, done,
     * ofs, adrs, len, chan (the chan store is the one GNU-as backward-fills into the `jal`
     * delay slot).  🏆 PASS (w53-a7, 34 -> 0) -- and the LAST 5 diffs were the fence FLAVOUR:
     * with `__asm__ __volatile__` the barrier pins the 5th (stack) parm's `lw $s6,0x40($sp)` to
     * the top of the prologue, where retail's scheduler instead drops it into the `lw $v0,0($s1)`
     * load-delay gap.  Plain `__asm__` (schedulable) = PASS. */
    const char *fmt;
    int *base = &mc.cmd;
    __asm__("" : "=r"(base) : "0"(base));
    if (0 < base[0]) {
        fmt = "Access Denied. : system busy\n";
    } else if (0 <= base[4]) {                     /* fd */
        fmt = "Access Denied. : file already open.\n";
    } else if ((bytes & 0x7f) != 0) {
        fmt = "Access Denied. : invalid data size align\n";
    } else if ((ofs & 0x7f) == 0) {
        MemCardMakeDevname(chan, (char *)&base[8]);
        strcat((char *)&base[8], file);
        base[0] = 3;                               /* cmd  */
        base[1] = 0;                               /* rslt */
        base[2] = 0;                               /* done */
        base[5] = ofs;                             /* ofs  */
        *(unsigned long **)&base[7] = adrs;        /* adrs */
        base[6] = bytes;                           /* len  */
        base[3] = chan;                            /* chan */
        UserFuncOpen((int)MemCardReadFile_cb);
        return 1;
    } else {
        fmt = "Access Denied. : invalid offset value align\n";
    }
    printf(fmt);
    return 0;
}

// cc: GCC 2.7.
static int MemCardReadFile_cb(void *pv)
{
    int *st = (int *)pv;
    int state = st[0];

    /* 🏆 PASS (w78, 66/66): hand-balanced retail switch tree plus the pure-C late-jump carrier.
     * Keeping `eleven` target-local lets local_alloc give it $v0; the staged zero and its true
     * test postpone branch inversion from jump1 to jump2, after allocation, so reorg emits the
     * retail `beqz ...; li $v0,11`.  state10 still falls directly into state11. */
    {
        int eleven;
        int zero;
        if (state == 10) goto state10;
        if (state < 11) goto lowstate;
        zero = state;
        zero = zero - state;
        eleven = zero + 11;
        if (zero == 0) goto highstate;
        goto ret0;
lowstate:
        if (state == 0) goto state0;
        goto ret0;
highstate:
        if (state == eleven) goto state11;
    }
    if (state == 20) goto state20;
    goto ret0;
state0:
        _mc_rf_retry = 0;
        UserFuncOpen((int)MemCardExist_cb);
        st[0] = 10;
        goto ret0;                                 /* SHARED `addu $v0,$zero,$zero` block */
state10: {
        /* MATCH (w53-a7): retail anchors on &_mc_rslt ($s0) and reaches _mc_fd by displacement
         * (`sw $v0,0xC($s0)`) and the error code through a DERIVED &_mc_cmd base
         * (`addiu $v1,$s0,-4; sw $v0,0x4($v1)`); the natural field stores emit `$at` macros.
         * The fd store is UNCONDITIONAL -- it sits in the `bgez` delay slot. */
        /* SOURCE-ONLY: the zero-net offset keeps the retail &_mc_rslt base allocation without
         * the former empty-asm identity fence (verified byte-identical on both File twins). */
        int *prslt = (int *)((char *)&mc.rslt + state - state);
        int  fd;
        if (prslt[0] != 0) return 1;               /* card not present -> abort */
        fd = open((char *)&prslt[7], 0x8001);   /* _mc_devname = `addiu $a0,$s0,28` */
        prslt[3] = fd;                             /* _mc_fd */
        if (fd < 0) {                              /* open failed */
            /* 🏆 MATCH (w55-a7, 9 -> 3 on BOTH twins): this 2-qty block is a pure local_alloc
             * rotation -- retail addr=$v1 / const=$v0, ours was addr=$v0 / const=$v1.  Per the
             * w45 §A0 law `QTY_CMP_PRI == allocno_compare` (= floor_log2(refs)*refs*size/live),
             * the address qty out-ranked the bare constant (equal refs, but live 1 vs 2), so it
             * took the lower reg.  CURE = the floor_log2 REF-STEP dial applied at the QTY layer:
             * name the constant and give it THREE identity fences (each = +2 refs at ZERO insns),
             * lifting it 4 -> 8 refs = one flr2 step, so it is allocated first and takes $v0.
             * BOTH ingredients are load-bearing and were found in this order:
             *   bare `pc[1] = 5;` ............................................ 9
             *   named `five` DECLARED-with-init before pc (birth order only) . 9  (emission order
             *                                                                  flipped, registers
             *                                                                  did NOT -- birth
             *                                                                  order is not the
             *                                                                  dial here)
             *   + 3 identity fences on `five`, still declared-with-init ...... 5  (registers now
             *                                                                  retail's; only the
             *                                                                  li/addiu EMISSION
             *                                                                  order wrong)
             *   + `int five;` uninitialised, ASSIGNED after pc's fence ....... 3  (a decl-with-init
             *                                                                  is emitted at block
             *                                                                  head no matter what;
             *                                                                  the separate
             *                                                                  assignment is what
             *                                                                  puts `addiu` first)
             * Residual 3 = the shared *_cb bound-test delay slot (see the TU header OPEN ANGLE). */
            int  five;
            int *pc = prslt - 1;                   /* &_mc_cmd */
            __asm__("" : "=r"(pc) : "0"(pc));
            five = 5;
            __asm__("" : "=r"(five) : "0"(five));
            pc[1] = five;
            return 1;
        }
        }
        /* FALLTHROUGH */
state11:
        st[0] = 0x14;
        UserFuncOpen((int)MemCardReadData_cb);
        goto ret0;
state20:
        close(mc.fd);
        mc.fd = -1;
        return 1;
ret0:
        return 0;
}

// cc: GCC 2.7.
extern void MemCardStart(void)
{
    int * base;
    UserFuncInit();
    base = &mc.cmd;
    __asm__ __volatile__("" : "=r"(base) : "0"(base));
    base[0] = 0;    /* cmd  */
    base[1] = 0;    /* rslt */
    base[2] = 0;    /* done */
    base[4] = -1;   /* fd   */
    _card_start();
    VSyncCallbacks(7, (int)MemCardStart_cb);
}

// cc: GCC 2.7.
static void MemCardStart_cb(void)
{
    int *base;
    int *snap;
    int  one;
    int  cmdv;
    int (*cb)(int, int);

    if (UserFuncComplete() != 0)        /* stack already empty -> nothing pending */
        return;
    UserFuncExecute();
    if (UserFuncComplete() == 0)        /* still busy -> wait for the next frame */
        return;

    /* command finished this frame.
     * MATCH (w53-a7): ONE anchor at &_mc_cmd ($v1) reaches done(+8), cmd(+0), rslt(+4) AND the
     * user callback (+64 = _mc_callback), and ONE anchor at &_mc_sync ($a1) reaches both snapshot
     * words (+0/+4).  🔴 The `rslt = 0` store is UNCONDITIONAL in retail -- it sits in the
     * `beqz $a2` DELAY SLOT (§3.1), so it executes whether or not a user callback is installed;
     * the old recon had it inside the `if`, leaving a stale result behind on the no-callback path.
     * 33 -> 22 diffs, count now EXACT 33/33; the `one` opacity temp lands the constant AS THE
     * BLOCK'S FIRST INSN (GNU-as then eager-steals it into the `beqz` slot, killing our +1 nop).
     * 🏆 w55-a7 SEALED: 22 -> PASS 33/33.  The w52/w53 "make `base` a GLOBAL allocno" angle filed
     * here was WRONG -- it was executed properly and does not crack it (receipts below).  The 22
     * were ONE v0<->v1 swap (retail base=$v1 / value-temps=$v0; ours base=$v0 / temps=$v1,$a0) and
     * the swap was DOWNSTREAM of a scheduling defect that cost a second value register:
     *   retail emits `sw $v0,8($v1)` (done=1) BEFORE `lw $v0,0($v1)` (cmd), so the `one` qty dies
     *   at the store and the cmd load REUSES $v0 -- retail needs exactly ONE value register,
     *   leaving $v1 for base.  Our sched hoisted the cmd load ABOVE the done store (using the
     *   store to fill the load's own delay slot), so `one` and cmd were simultaneously live and
     *   burned $v1 + $a0, pushing base to $v0.
     * THE THREE-PART CURE (all zero-insn, each one measured necessary):
     *   (1) THREE identity fences on `one` (4 -> 8 refs = one floor_log2 REF step) so the constant
     *       qty outranks the base qty in `QTY_CMP_PRI` and takes $v0.  With ONE fence: 22.
     *       With three: 6.  (Same QTY-layer ref-step dial as the Read/WriteFile_cb `five` block.)
     *   (2) a named `cmdv = base[0];` temp, so the cmd load is its own statement, plus
     *   (3) a zero-insn VOID-TAIL BARRIER `__asm__ __volatile__("" : : "i"(0));` placed AFTER that
     *       load and BEFORE the snap block.  Barrier position is the whole dial: BEFORE the load
     *       it fixes the store/load order but the load-delay slot goes `nop` (3 diffs, 34 insns,
     *       because the snap `lui/addiu` -- retail's filler for that slot -- stays hoisted above
     *       the load); AFTER the load it also pins the snap address BELOW the load, which both
     *       fills the slot and drops the nop.  A barrier in BOTH places is equivalent (measured
     *       PASS either way); the one after the load is the load-bearing one.
     * FALSIFIED (kept so nobody re-fights them):
     *   05D GLOBAL-ALLOCNO PROMOTION of `base`, done properly -- define it in the SECOND guard
     *   block AFTER that block's last `jal` (`busy = UserFuncComplete(); base = &mc.cmd; fence;
     *   if (busy == 0) return;`): zero insns, no call crossed, `base` really does become a global
     *   allocno -- and it moves $v0 -> $a0, still 22.  local_alloc had ALREADY taken BOTH $v0 and
     *   $v1 for block-local qtys, so global.c's numeric scan can only offer $a0.  LAW: promotion
     *   cannot reach a register that local_alloc has already handed out; fix the LOCAL qty
     *   population first (that is what (1)+(3) do).  Also falsified: fence order swap
     *   (base-first = 23), volatile opacity fences (24, +1 insn), no fence at all (at-macro
     *   stores, far worse), a 2nd fence alone on `one` (22). */
    one = 1;
    __asm__("" : "=r"(one) : "0"(one));
    __asm__("" : "=r"(one) : "0"(one));
    base = &mc.cmd;
    __asm__("" : "=r"(base) : "0"(base));
    base[2] = one;                     /* done = 1 */
    cmdv = base[0];
    __asm__ __volatile__("" : : "i"(0));
    snap = &_mc_sync[0];
    __asm__("" : "=r"(snap) : "0"(snap));
    snap[0] = cmdv;                    /* sync_cmd  = cmd  */
    cb      = (int (*)(int, int))base[16];   /* _mc_callback */
    snap[1] = base[1];                 /* sync_rslt = rslt */
    base[0] = 0;                       /* cmd  = 0 */
    base[1] = 0;                       /* rslt = 0 (unconditional: retail's beqz delay slot) */
    if (cb != 0)
        (*cb)(snap[0], snap[1]);
}

// cc: GCC 2.7.
extern void MemCardStop(void)
{
    /* NEAR-MISS (16/16 insns): the oracle hoists &_mc_cmd OUTSIDE the spin loop (one lui/addiu,
     * reused every pass) while a plain re-read of `mc.cmd` recomputes the address fresh each
     * iteration instead -- functionally identical, just not loop-invariant-hoisted. A non-volatile
     * local pointer + register fence looked promising but is a REAL correctness bug here: without
     * `volatile` the compiler proved the loop body doesn't touch *pcmd and hoisted the LOAD itself
     * out of the loop too (not just the address), producing a `bnez v0,self` that spins on a STALE
     * value forever -- this word is mutated ASYNCHRONOUSLY by the VSync-driven MemCardStart_cb, so
     * that optimization is unsound. A `volatile` pointer fixes correctness but nets a WORSE diff
     * count (19/16) than the plain form below. Kept plain: correct and already insn-count-exact. */
    /* 🔴 w48-a1 RUNTIME BUG FIX (the note above was WRONG -- read the disasm, not the intent).
     * The "plain" form compiled to `lui v0; lw v0; beqz v0,end; bnez v0,self` -- gcc hoisted the
     * LOAD out of the empty loop exactly as the note feared, so a non-zero `cmd` spun forever on a
     * stale register and MemCardStop could never return (mc.cmd is cleared ASYNCHRONOUSLY by the
     * VSync pump MemCardStart_cb).  A volatile-qualified READ at the use site is the honest fix:
     * the address stays loop-invariant (hoisted `lui/addiu` like the oracle) while the VALUE is
     * re-fetched every pass.  It also removes gcc's zero-trip rotation guard, matching the
     * oracle's bare `L: lw; bnez L` -- 12 diffs -> 0 (PASS 16/16). */
    while (*(volatile int *)&mc.cmd != 0)
        ;
    VSyncCallbacks(7, 0);
    _card_stop();
}

// cc: GCC 2.7.
static __inline__ long MemCardSyncAt(long mode, int *cmds, int *result, int *base)
{
    int rslt;
    int cmd;
    /* MATCH: anchor = &_mc_cmd; cmd/rslt/done all reached by offset from it, and sync_cmd/
     * sync_rslt (0x560/0x564, cmd+0x48/+0x4C) likewise -- one shared base for the whole fn. */
    if (base[0] == 0 && base[2] == 0)
        return -1;                          /* nothing in flight */

    /* w48-a1: the snapshot reads come AFTER the guard -- the oracle emits
     * `lw $t0,0($v1); lw $a3,4($v1)` at the .L800FBB24 join, not before the bnez. */
    cmd = *(volatile int *)&base[0];
    rslt = *(volatile int *)&base[1];

    if (mode == 0) {                        /* blocking */
        /* MATCH (w52-a6, 26 -> 7 diffs): the oracle spins on a REBASED anchor -- it zero-trip-
         * guards on `lw $v0,8($v1)`, then `addiu $v1,$v1,8` mutates the shared base IN PLACE
         * (§3.12 #14: `base` is dead in this arm, so gcc reuses its register) and the loop body
         * reads `lw $v0,0($v1)`.  That mutation is ALSO what keeps this arm's tail DISTINCT from
         * the non-blocking `done != 0` tail (which still reaches `done` as `8($v1)`): with a
         * shared `base[2] = 0;` the two byte-identical tails cross-jump-MERGE and the whole
         * blocking arm collapses -- that single statement was 24 of the 26 missing insns. */
        if (*(volatile int *)&base[2] == 0) { /* explicit zero-trip guard, as retail wrote it */
            volatile int *pdone = (volatile int *)&mc.done;
            /* the guard is EXPLICIT + the loop is bottom-tested: a plain `while` makes gcc add
             * its OWN rotation copy of the test on top of ours (double guard, +3 insns).
             * `volatile` is the same honest fix as MemCardStop's: `done` is cleared
             * ASYNCHRONOUSLY by the VSync pump, so a plain read gets hoisted and spins forever. */
            do {
                /* nothing -- wait for MemCardStart_cb to set done */
            } while (*pdone == 0);
        }
        /* MATCH: the oracle materializes each snapshot's FULL address into a register
         * (`lui; addiu; lw 0($v0)`) instead of the lane's 2-insn self-temp macro expansion
         * (`lui; lw %lo($v0)`) -- a fenced pointer local per read site is what reaches it. */
        if (result != 0) {
            int *psr = &_mc_sync_rslt;
            __asm__ __volatile__("" : "=r"(psr) : "0"(psr));
            *result = *psr;                   /* sync_rslt */
        }
        if (cmds != 0) {
            int *psc = &_mc_sync_cmd;
            *cmds = *psc;                     /* sync_cmd  */
        }
        /* W64-A4: store `done` through the SHARED (caller`s) anchor so `base` stays
         * live past the spin loop -- which is why retail materialises a FRESH pointer
         * for the spin instead of rebasing in place (the w63-a4 coupling). */
        base[2] = 0;                          /* done      */
        /* W64-A4: the standalone MemCardSync needs the cross-jump de-merger launder
         * (see its own body); the INLINED copies discard the result, so a plain
         * `return 1` is right here -- the launder emits an `li $v0,1` retail lacks.
         * Measured (helper only): laundered Create 13 / Delete 6; plain 12 / 5. */
        return 1;
    }

    /* non-blocking */
    if (base[2] == 0) {
        if (result != 0) *result = rslt;
        if (cmds   != 0) *cmds   = cmd;
        return 0;
    }
    /* same full-address materialization as the blocking arm above */
    if (result != 0) {
        int *psr = &_mc_sync_rslt;
        *result = *psr;                       /* sync_rslt */
    }
    if (cmds != 0) {
        int *psc = &_mc_sync_cmd;
        *cmds = *psc;                         /* sync_cmd  */
    }
    base[2] = 0;                              /* done      */
    return 1;
}

// cc: GCC 2.7.
extern long MemCardUnformat(long chan)
{
    signed char buf[128];
    signed char fill;
    int  blk;
    long c;
    int *base = &mc.cmd;
    __asm__ __volatile__("" : "=r"(base) : "0"(base));

    if (base[0] != 0) {
        printf("Access Denied. : system busy\n");
        return -1;
    }

    /* 🔴 w52-a6 CORRECTNESS FIX (read the oracle, not the intent): the failure test is on
     * `_get_card_event_x()`, NOT on `_card_write()` -- the oracle IGNORES _card_write's $v0 and
     * branches on the event returned by the following `jal _get_card_event_x` (`bnez $v0` ->
     * `return 0`), with `blk++` in that branch's DELAY SLOT (i.e. unconditional, §3.1).  The old
     * body tested the wrong call and discarded the event, so an unformat that failed mid-way
     * reported success and a write that merely queued was treated as fatal.
     * MATCH: the fill loop counts DOWN (`addiu $s0,$s0,-1; bgez` off a walking `addiu $v0,$v0,-1`
     * pointer seeded at `&buf[127]` = `$sp+0x8F`) and stores the byte as -1, not 0xFF
     * (`addiu $v1,$zero,-1`; a 0xFF constant on this unsigned-char build emits `li 255`). */
    /* 🏆 MATCH (w60-a2, 3 -> PASS 45/45): THE OUT-OF-LINE RETURN-0 BLOCK, placed HERE.
     * Retail's failure exit is a standalone 2-insn block sitting between the busy-guard's
     * `return -1` and the fill loop -- `.L800FC0A4: j <epilogue>; addu $v0,$zero,$zero`
     * (the zero IS the j's delay slot) -- and the loop's `bnez $v0,.L800FC0A4` fills its OWN
     * slot with the unconditional `addiu $s0,$s0,1`.  Ours had no such block: with the
     * `return 0;` written inline in the loop, gcc laid its landing pad directly ON the
     * epilogue, the `j` folded away, and reorg then STOLE the bare `addu $v0,$zero,$zero`
     * into the bnez slot (1 insn shorter than retail, 3 diffs).
     * MECHANISM (why placement is the whole lever): reorg processes the unconditional `j`
     * FIRST and fills its slot with the preceding `addu`, turning the block into a SEQUENCE;
     * `stop_search_p` then refuses to search a thread that starts with a SEQUENCE/JUMP_INSN,
     * so the later `bnez` can no longer steal from it and falls back to a plain backward fill
     * (the `blk++`).  A landing pad ADJACENT to the epilogue has no `j` to protect it.  The
     * `if (0) { failed: ... }` wrapper is a ZERO-INSN placement device -- gcc drops the dead
     * branch but keeps the labelled block at THIS point in the RTL, which is exactly the
     * "zero-insn de-merger that is NOT a scheduling barrier" the w52-a6 named angle asked
     * for.  (The falsified alternatives are receipted at the `goto failed` below.)
     * DO NOT "simplify" this back to an inline `return 0;` -- it silently re-merges. */
    if (0) {
failed:
        return 0;
    }

    /* the parm copy is retail's beqz DELAY-SLOT filler (eager steal of the guard target's
     * first insn), not a prologue copy -- an opacity-fenced copy at the block head sinks it */
    c = chan;

    /* ONE counter serves both loops (retail keeps both in $s0) -- a separate `i` gets its own
     * caller-saved pseudo and the fill loop then runs in $v1 instead.
     * MATCH (w60-a2, 5 -> 3): the fill BYTE is a NAMED LOCAL assigned before the loop, not the
     * literal `buf[blk] = -1`.  Retail materializes the -1 BEFORE the counter
     * (`addiu $v1,$zero,-1; addiu $s0,$zero,0x7F`); with the literal in the loop body the -1 is
     * a loop INVARIANT that loop.c hoists into the preheader AFTER the for-init, giving the
     * reversed `li $s0,127; li $v1,-1` (2 diffs).  A plain preceding assignment emits it as an
     * ordinary statement, i.e. first. */
    fill = -1;
    for (blk = 127; blk >= 0; blk--)
        buf[blk] = fill;

    blk = 0;
    do {
        _clr_card_event();
        _new_card();
        _card_write(c, blk, buf);
        /* the failure exit jumps to the out-of-line `failed:` block placed ABOVE (see the big
         * receipt there -- that placement is what puts retail's `addiu $s0,$s0,1` in this
         * bnez's delay slot instead of an eager-stolen return-0).  Falsified w52-a6 in the
         * inline-`return 0` basin, kept for the record:
         *   opacity-fenced `long r = 0; return r;` ....... 7 (block materializes but the
         *                                                    fence barrier nops the j slot)
         *   increment written BEFORE the test ............ 8 (43 insns, loses 2 elsewhere)
         * w60-a2 additionally falsified, all in the post-`fill` 3-diff basin, all 272 lane:
         *   -fno-delayed-branch splice ................... 12   -fno-strength-reduce ..... 11
         *   -fno-schedule-insns2 splice ..................  7   -fno-schedule-insns ......  3
         *   -fno-thread-jumps ............................  3 */
        if (_get_card_event_x() != 0)
            goto failed;
        blk = blk + 1;
    } while (blk < 0xf);
    return 1;
}

// cc: GCC 2.7.
extern long MemCardWriteData(unsigned long *adrs, long ofs, long bytes)
{
    /* MATCH shape: see MemCardReadData above (same anchor-on-&_mc_fd pattern). */
    const char *fmt;
    int *pfd = &mc.fd;
    __asm__ __volatile__("" : "=r"(pfd) : "0"(pfd));
    if (*pfd < 0) {
        fmt = "Access Denied. : file not open.\n";
    } else {
        unsigned long *ad = adrs;                   /* parm copy at the BLOCK head (bgez slot) */
        __asm__ __volatile__("" : "=r"(ad) : "0"(ad));
        if (0 < pfd[-4]) {                             /* cmd */
            fmt = "Access Denied. : event multiple open\n";
        } else {
            int *pc = pfd - 4;                      /* &mc.cmd, derived (addiu v1,a3,-16) */
            __asm__ __volatile__("" : "=r"(pc) : "0"(pc));
            if ((bytes & 0x7f) != 0) {
                fmt = "Access Denied. : invalid data size align\n";
            } else if ((ofs & 0x7f) == 0) {
                pfd[-4] = 6;                            /* cmd  */
                pc[1] = 0;                               /* rslt */
                pc[2] = 0;                                /* done */
                pc[5] = ofs;                               /* ofs  */
                *(unsigned long **)&pc[7] = ad;             /* adrs */
                pc[6] = bytes;                               /* len  */
                UserFuncOpen((int)MemCardWriteData_cb);
                return 1;
            } else {
                fmt = "Access Denied. : invalid offset value align\n";
            }
        }
    }
    printf(fmt);
    return 0;
}

// cc: GCC 2.7.
static int MemCardWriteData_cb(void *pv)
{
    int ev;
    int r;
    int *st = (int *)pv;
    int state = st[0];


    /* 🏆 PASS (w78, 79/79): same delayed-jump pure-C receipt as ReadData.  Keep the body order
     * state0, state30, state10: unlike ReadData, state0 returns through ret0 rather than falling
     * into the transfer body.  The zero-net carrier is load-bearing despite emitting no code. */
    {
        int thirty;
        int zero;
        if (state == 10) goto state10;
        if (state < 11) goto lowstate;
        zero = state;
        zero = zero - state;
        thirty = zero + 30;
        if (zero == 0) goto highstate;
        goto ret0;
lowstate:
        if (state == 0) goto state0;
        goto ret0;
highstate:
        if (state == thirty) goto state30;
        goto ret0;
    }
state0:
        _mc_wr_retry = 0;
        st[0] = 10;
        goto ret0;
state30:
        if (_chk_card_event() == 0) return 0;
        ev = _get_card_event();
        {   /* MATCH (w53-a7): the &_mc_cmd base is materialized AFTER the call, into a
             * caller-saved reg (`jal; nop; lui $v1; addiu $v1; sw $v0,0x4($v1)`); the natural
             * `mc.rslt = ...` field store emits a `lui $at; sw %lo(...)($at)` macro instead.
             * MATCH (w55-a7): the completion is written TWICE -- once per arm -- and gcc
             * cross-jumps the two `jal MemCardEventToRslt` tails back into ONE shared call
             * (`.L800FB3B8: addu $a0,$zero,$zero` falls into `.L800FB3BC: jal ...`).  A single
             * shared call with the `if (ev != 0)` guard above it cannot produce that block: the
             * ev==0 edge lands straight on the join, so there is nowhere for the arm's own
             * `$a0 = 0` arg setup to live. */
            int  r;
            int *pc;
            if (ev != 0) { _mc_wr_retry = _mc_wr_retry + 1; if (_mc_wr_retry < 4) { st[0] = 10; return 0; } MCRD_REPORT(ev); } MCRD_REPORT(0);
        }
state10:
        do { r = lseek(mc.fd, mc.ofs, 0); } while (r != mc.ofs);
        _clr_card_event();
        do { r = write(mc.fd, mc.adrs, mc.len); } while (r != 0);
        st[0] = 0x1e;
        goto ret0;
ret0:
        return 0;
}

// cc: GCC 2.7.
extern long MemCardWriteFile(long chan, char *file, unsigned long *adrs, long ofs, long bytes)
{
    /* MATCH (w53-a7): identical shape to the MemCardReadFile twin -- ONE NON-volatile-fenced
     * anchor at &_mc_cmd ($s1) for the guard reads, the devname address and all seven stores. */
    const char *fmt;
    int *base = &mc.cmd;
    __asm__("" : "=r"(base) : "0"(base));
    if (0 < base[0]) {
        fmt = "Access Denied. : system busy\n";
    } else if (0 <= base[4]) {                     /* fd */
        fmt = "Access Denied. : file already open.\n";
    } else if ((bytes & 0x7f) != 0) {
        fmt = "Access Denied. : invalid data size align\n";
    } else if ((ofs & 0x7f) == 0) {
        MemCardMakeDevname(chan, (char *)&base[8]);
        strcat((char *)&base[8], file);
        base[0] = 4;                               /* cmd  */
        base[1] = 0;                               /* rslt */
        base[2] = 0;                               /* done */
        base[5] = ofs;                             /* ofs  */
        *(unsigned long **)&base[7] = adrs;        /* adrs */
        base[6] = bytes;                           /* len  */
        base[3] = chan;                            /* chan */
        UserFuncOpen((int)MemCardWriteFile_cb);
        return 1;
    } else {
        fmt = "Access Denied. : invalid offset value align\n";
    }
    printf(fmt);
    return 0;
}

// cc: GCC 2.7.
static int MemCardWriteFile_cb(void *pv)
{
    int *st = (int *)pv;
    int state = st[0];

    /* 🏆 PASS (w78, 66/66): exact twin of ReadFile's pure-C jump1/CSE/jump2 receipt. */
    {
        int eleven;
        int zero;
        if (state == 10) goto state10;
        if (state < 11) goto lowstate;
        zero = state;
        zero = zero - state;
        eleven = zero + 11;
        if (zero == 0) goto highstate;
        goto ret0;
lowstate:
        if (state == 0) goto state0;
        goto ret0;
highstate:
        if (state == eleven) goto state11;
    }
    if (state == 20) goto state20;
    goto ret0;
state0:
        _mc_wf_retry = 0;
        UserFuncOpen((int)MemCardExist_cb);
        st[0] = 10;
        goto ret0;                                 /* SHARED `addu $v0,$zero,$zero` block */
state10: {
        /* MATCH (w53-a7): same &_mc_rslt anchor as the ReadFile twin -- _mc_fd by displacement
         * (`sw $v0,0xC($s0)`, UNCONDITIONAL: it is the `bgez` delay slot), _mc_devname as
         * `addiu $a0,$s0,28`, and the error code through a derived &_mc_cmd base. */
        /* SOURCE-ONLY: twin of MemCardReadFile_cb's pure-C zero-offset base anchor. */
        int *prslt = (int *)((char *)&mc.rslt + state - state);
        int  fd;
        if (prslt[0] != 0) return 1;
        fd = open((char *)&prslt[7], 0x8001);      /* _mc_devname */
        prslt[3] = fd;                             /* _mc_fd */
        if (fd < 0) {
            /* 🏆 MATCH (w55-a7, 9 -> 3 on BOTH twins): this 2-qty block is a pure local_alloc
             * rotation -- retail addr=$v1 / const=$v0, ours was addr=$v0 / const=$v1.  Per the
             * w45 §A0 law `QTY_CMP_PRI == allocno_compare` (= floor_log2(refs)*refs*size/live),
             * the address qty out-ranked the bare constant (equal refs, but live 1 vs 2), so it
             * took the lower reg.  CURE = the floor_log2 REF-STEP dial applied at the QTY layer:
             * name the constant and give it THREE identity fences (each = +2 refs at ZERO insns),
             * lifting it 4 -> 8 refs = one flr2 step, so it is allocated first and takes $v0.
             * BOTH ingredients are load-bearing and were found in this order:
             *   bare `pc[1] = 5;` ............................................ 9
             *   named `five` DECLARED-with-init before pc (birth order only) . 9  (emission order
             *                                                                  flipped, registers
             *                                                                  did NOT -- birth
             *                                                                  order is not the
             *                                                                  dial here)
             *   + 3 identity fences on `five`, still declared-with-init ...... 5  (registers now
             *                                                                  retail's; only the
             *                                                                  li/addiu EMISSION
             *                                                                  order wrong)
             *   + `int five;` uninitialised, ASSIGNED after pc's fence ....... 3  (a decl-with-init
             *                                                                  is emitted at block
             *                                                                  head no matter what;
             *                                                                  the separate
             *                                                                  assignment is what
             *                                                                  puts `addiu` first)
             * Residual 3 = the shared *_cb bound-test delay slot (see the TU header OPEN ANGLE). */
            int  five;
            int *pc = prslt - 1;                   /* &_mc_cmd */
            __asm__("" : "=r"(pc) : "0"(pc));
            five = 5;
            __asm__("" : "=r"(five) : "0"(five));
            pc[1] = five;
            return 1;
        }
        }
        /* FALLTHROUGH */
state11:
        st[0] = 0x14;
        UserFuncOpen((int)MemCardWriteData_cb);
        goto ret0;
state20:
        close(mc.fd);
        mc.fd = -1;
        return 1;
ret0:
        return 0;
}

// cc: GCC 2.7.
extern int UserFuncComplete(void)
{
    return (int)((unsigned)_uf_top >> 31);
}

// cc: GCC 2.7.
extern void UserFuncExecute(void)
{
    if (_uf_top >= 0) {
        if (_uf_func[_uf_top](&_uf_arg[_uf_top]) != 0)
            _uf_top = _uf_top - 1;
    }
}

// cc: GCC 2.7.
extern void UserFuncInit(void)
{
    _uf_top = -1;
}

// cc: GCC 2.7.
extern void UserFuncOpen(UserFn func)
{
    int n = _uf_top + 1;
    if (n >= 4) {
        printf("libmcrd: event overflow\n");
        return;
    }
    _uf_top = n;
    _uf_func[n] = func;
    {
        int i = 3;
        int *p = &_uf_arg[n][3];
        for (; i >= 0; i--, p--)
            *p = 0;
    }
}

// cc: GCC 2.7.
extern void _card_close(void)
{
    StopCARD();
}

// cc: GCC 2.7.
extern void _card_open(int pad_enable)
{
    InitCARD(pad_enable);
    StartCARD();
    _bu_init();
}

// cc: GCC 2.7.
extern void _card_start(void)
{
    int prev = EnterCriticalSection();
    _card_evhandle0 = OpenEvent(0xf4000001, 4,      0x1000, (void *)funcEvSpIOE);
    _card_evhandle1 = OpenEvent(0xf4000001, 0x8000, 0x1000, (void *)funcEvSpError);
    _card_evhandle2 = OpenEvent(0xf4000001, 0x100,  0x1000, (void *)funcEvSpTimeout);
    _card_evhandle3 = OpenEvent(0xf4000001, 0x2000, 0x1000, (void *)funcEvSpNewcard);
    _card_evhandle4 = OpenEvent(0xf0000011, 4,      0x1000, (void *)funcEvSpIOEx);
    _card_evhandle5 = OpenEvent(0xf0000011, 0x8000, 0x1000, (void *)funcEvSpErrorx);
    _card_evhandle6 = OpenEvent(0xf0000011, 0x100,  0x1000, (void *)funcEvSpTimeoutx);
    _card_evhandle7 = OpenEvent(0xf0000011, 0x2000, 0x1000, (void *)funcEvSpNewcardx);
    EnableEvent(_card_evhandle0);
    EnableEvent(_card_evhandle1);
    EnableEvent(_card_evhandle2);
    EnableEvent(_card_evhandle3);
    EnableEvent(_card_evhandle4);
    EnableEvent(_card_evhandle5);
    EnableEvent(_card_evhandle6);
    EnableEvent(_card_evhandle7);
    _clr_card_event();
    if (prev == 1)
        ExitCriticalSection();
}

// cc: GCC 2.7.
extern void _card_stop(void)
{
    int prev = EnterCriticalSection();
    CloseEvent(_card_evhandle0);
    CloseEvent(_card_evhandle1);
    CloseEvent(_card_evhandle2);
    CloseEvent(_card_evhandle3);
    CloseEvent(_card_evhandle4);
    CloseEvent(_card_evhandle5);
    CloseEvent(_card_evhandle6);
    CloseEvent(_card_evhandle7);
    if (prev == 1)
        ExitCriticalSection();
}

// cc: GCC 2.7.
extern int _chk_card_event(void)
{
    return _card_evflag0 + _card_evflag1 * 2 + _card_evflag2 * 4 + _card_evflag3 * 8;
}

// cc: GCC 2.7.
extern int _chk_card_event_x(void)
{
    return _card_evflag4 + _card_evflag5 * 2 + _card_evflag6 * 4 + _card_evflag7 * 8;
}

// cc: GCC 2.7.
extern void _clr_card_event(void)
{
    TestEvent(_card_evhandle0);
    TestEvent(_card_evhandle1);
    TestEvent(_card_evhandle2);
    TestEvent(_card_evhandle3);
    TestEvent(_card_evhandle4);
    TestEvent(_card_evhandle5);
    TestEvent(_card_evhandle6);
    TestEvent(_card_evhandle7);
    _card_evflag0 = _card_evflag1 = _card_evflag2 = _card_evflag3 = 0;
    _card_evflag4 = _card_evflag5 = _card_evflag6 = _card_evflag7 = 0;
    /* w48-a1 ZERO-INSN SCHED2 FENCE (catalog "USE FENCE IS A SCHED-ISSUE-POSITION
     * FIXPOINT"): without it sched2 HOISTS the epilogue `lw ra,16(sp)` ~25 insns up into
     * the flag-clear store chain to fill a load-delay slot, which then frees `addiu sp` to
     * be dbr's filler for the `jr ra` slot -- ours 65 insns vs the oracle's 66.  A volatile
     * asm here is a scheduling barrier that nothing after it may float above, so the
     * restore stays at the tail and `addiu sp` goes back to covering the `lw ra`
     * load-delay (count-EXACT 66/66).  The operand is an IMMEDIATE ("i"), not "r": an
     * operand-LESS `asm("")` is deleted before reorg, an "r" operand would cost a real
     * insn here (no value is reg-resident at this point), and "i"(0) emits NOTHING. */
}

// cc: GCC 2.7.
extern int _get_card_event(void)
{
    int sum;
    do {
        sum = _card_evflag0 + _card_evflag1 * 2 + _card_evflag2 * 4 + _card_evflag3 * 8;
    } while (sum == 0);
    TestEvent(_card_evhandle4);
    TestEvent(_card_evhandle5);
    TestEvent(_card_evhandle6);
    TestEvent(_card_evhandle7);
    /* MATCH (w51-a2): the flag-clear chain is the NATURAL chained-assignment shape -- store 0
     * into the top slot, then each link reads back the slot it just wrote (these are
     * `volatile int`, so every link really reloads; the oracle disasm shows exactly that) --
     * and the tail is the plain `return sum >> 1;`.  PASS 54/54.
     *   The w48-a1 receipt that stood here (split `r = sum>>1` hoisted BEFORE the last reload
     *   + two zero-insn use fences, residual 2) was tuned in the gcc-2.8 basin and is FALSIFIED
     *   for this object: under this TU's real toolchain (gcc-2.7.2, PER_TU_FLAGS "cc1_272")
     *   that spelling scores 16 and the natural one scores 0.  Falsifications are BASIN-
     *   RELATIVE -- do not re-add the devices. */
    {
        _card_evflag3 = 0;
        _card_evflag2 = _card_evflag3;
        _card_evflag1 = _card_evflag2;
        _card_evflag0 = _card_evflag1;
        return sum >> 1;
    }
}

// cc: GCC 2.7.
extern int _get_card_event_x(void)
{
    int sum;
    do {
        sum = _card_evflag4 + _card_evflag5 * 2 + _card_evflag6 * 4 + _card_evflag7 * 8;
    } while (sum == 0);
    TestEvent(_card_evhandle0);
    TestEvent(_card_evhandle1);
    TestEvent(_card_evhandle2);
    TestEvent(_card_evhandle3);
    /* MATCH (w51-a2): natural chained assignment + plain `return sum >> 1;` -- see the
     * _get_card_event twin above for the full receipt (the w48-a1 split-temp + fence devices
     * are 2.8-basin artifacts; PASS 54/54 under the cc1_272 lane). */
    {
        _card_evflag7 = 0;
        _card_evflag6 = _card_evflag7;
        _card_evflag5 = _card_evflag6;
        _card_evflag4 = _card_evflag5;
        return sum >> 1;
    }
}

// cc: unknown
void _mcrd_clear_events()
{
    B_TestEvent(mcrd_ev_sw_ioe);
    B_TestEvent(mcrd_ev_sw_error);
    B_TestEvent(mcrd_ev_sw_timeout);
    B_TestEvent(mcrd_ev_sw_newcard);
    B_TestEvent(mcrd_ev_hw_ioe);
    B_TestEvent(mcrd_ev_hw_error);
    B_TestEvent(mcrd_ev_hw_timeout);
    B_TestEvent(mcrd_ev_hw_newcard);
    mcrd_sw_ioe = mcrd_sw_error = mcrd_sw_timeout = mcrd_sw_newcard = 0;
    mcrd_hw_ioe = mcrd_hw_error = mcrd_hw_timeout = mcrd_hw_newcard = 0;
}

// cc: unknown
void _mcrd_close_events()
{
    long crit;

    crit = SYS_EnterCriticalSection();
    B_CloseEvent(mcrd_ev_sw_ioe);
    B_CloseEvent(mcrd_ev_sw_error);
    B_CloseEvent(mcrd_ev_sw_timeout);
    B_CloseEvent(mcrd_ev_sw_newcard);
    B_CloseEvent(mcrd_ev_hw_ioe);
    B_CloseEvent(mcrd_ev_hw_error);
    B_CloseEvent(mcrd_ev_hw_timeout);
    B_CloseEvent(mcrd_ev_hw_newcard);
    if (crit == 1)
        SYS_ExitCriticalSection();
}

// cc: unknown
void _mcrd_end()
{
}

// cc: unknown
void _mcrd_hold_callback()
{
    mcrd_saved_callback = MemCardCallback(0);
}

// cc: unknown
long _mcrd_hw_error() { mcrd_hw_error = 1; return 0; }

// cc: unknown
long _mcrd_hw_ioe() { mcrd_hw_ioe = 1; return 0; }

// cc: unknown
long _mcrd_hw_newcard() { mcrd_hw_newcard = 1; return 0; }

// cc: unknown
long _mcrd_hw_timeout() { mcrd_hw_timeout = 1; return 0; }

// cc: unknown
long _mcrd_init_card()
{
    if (menu_card_lib_ready == 0) {
        B_InitCARD2();
        B_StartCARD2();
        ChangeClearPAD(0);
        _bu_init();
        _card_auto(1);
        menu_card_lib_ready = 1;
    }
    return 0;
}

// cc: unknown
void _mcrd_open_events()
{
    long crit;

    crit = SYS_EnterCriticalSection();
    mcrd_ev_sw_ioe = B_OpenEvent(0xF4000001, 4, 0x1000, _mcrd_sw_ioe);
    mcrd_ev_sw_error = B_OpenEvent(0xF4000001, 0x8000, 0x1000, _mcrd_sw_error);
    mcrd_ev_sw_timeout = B_OpenEvent(0xF4000001, 0x100, 0x1000, _mcrd_sw_timeout);
    mcrd_ev_sw_newcard = B_OpenEvent(0xF4000001, 0x2000, 0x1000, _mcrd_sw_newcard);
    mcrd_ev_hw_ioe = B_OpenEvent(0xF0000011, 4, 0x1000, _mcrd_hw_ioe);
    mcrd_ev_hw_error = B_OpenEvent(0xF0000011, 0x8000, 0x1000, _mcrd_hw_error);
    mcrd_ev_hw_timeout = B_OpenEvent(0xF0000011, 0x100, 0x1000, _mcrd_hw_timeout);
    mcrd_ev_hw_newcard = B_OpenEvent(0xF0000011, 0x2000, 0x1000, _mcrd_hw_newcard);
    B_EnableEvent(mcrd_ev_sw_ioe);
    B_EnableEvent(mcrd_ev_sw_error);
    B_EnableEvent(mcrd_ev_sw_timeout);
    B_EnableEvent(mcrd_ev_sw_newcard);
    B_EnableEvent(mcrd_ev_hw_ioe);
    B_EnableEvent(mcrd_ev_hw_error);
    B_EnableEvent(mcrd_ev_hw_timeout);
    B_EnableEvent(mcrd_ev_hw_newcard);
    _mcrd_clear_events();
    if (crit == 1)
        SYS_ExitCriticalSection();
}

// cc: unknown
void _mcrd_reset_steps()
{
    mcrd_step = -1;
}

// cc: unknown
void _mcrd_restore_callback()
{
    MemCardCallback(mcrd_saved_callback);
}

// cc: unknown
void _mcrd_run_step()
{
    if (mcrd_step >= 0) {
        if (mcrd_step_func[mcrd_step](mcrd_step_state[mcrd_step]) != 0)
            mcrd_step--;
    }
}

// cc: unknown
long _mcrd_steps_done()
{
    long r;

    if (mcrd_step < 0)
        r = 1;
    else
        r = 0;
    return r;
}

// cc: unknown
long _mcrd_sw_error() { mcrd_sw_error = 1; return 0; }

// cc: unknown
long _mcrd_sw_ioe() { mcrd_sw_ioe = 1; return 0; }

// cc: unknown
long _mcrd_sw_newcard() { mcrd_sw_newcard = 1; return 0; }

// cc: unknown
long _mcrd_sw_timeout() { mcrd_sw_timeout = 1; return 0; }

// cc: unknown
long _mcrd_test_hw()
{
    long r;

    r = mcrd_hw_ioe + mcrd_hw_error * 2 + mcrd_hw_timeout * 4 + mcrd_hw_newcard * 8;
    return r;
}

// cc: unknown
long _mcrd_test_sw()
{
    long r;

    r = mcrd_sw_ioe + mcrd_sw_error * 2 + mcrd_sw_timeout * 4 + mcrd_sw_newcard * 8;
    return r;
}

// cc: unknown
void _mcrd_vsync()
{
    long (*func)();

    gfx_set_capture_buf(0);
    if (_mcrd_steps_done() == 0) {
        _mcrd_run_step();
        if (_mcrd_steps_done() != 0) {
            func = mcrd_callback;
            mcrd_ctl.done = 1;
            mcrd_last.cmd = mcrd_now.cmd;
            mcrd_last.result = mcrd_now.result;
            mcrd_now.cmd = 0;
            mcrd_now.result = 0;
            if (func != 0)
                (*func)(mcrd_last.cmd, mcrd_last.result);
        }
    }
}

// cc: unknown
long _mcrd_wait_hw()
{
    long r;

    do {
        r = mcrd_hw_ioe + mcrd_hw_error * 2 + mcrd_hw_timeout * 4 + mcrd_hw_newcard * 8;
    } while (r == 0);
    B_TestEvent(mcrd_ev_sw_ioe);
    B_TestEvent(mcrd_ev_sw_error);
    B_TestEvent(mcrd_ev_sw_timeout);
    B_TestEvent(mcrd_ev_sw_newcard);
    mcrd_hw_ioe = mcrd_hw_error = mcrd_hw_timeout = mcrd_hw_newcard = 0;
    r >>= 1;
    return r;
}

// cc: unknown
long _mcrd_wait_sw()
{
    long r;

    do {
        r = mcrd_sw_ioe + mcrd_sw_error * 2 + mcrd_sw_timeout * 4 + mcrd_sw_newcard * 8;
    } while (r == 0);
    B_TestEvent(mcrd_ev_hw_ioe);
    B_TestEvent(mcrd_ev_hw_error);
    B_TestEvent(mcrd_ev_hw_timeout);
    B_TestEvent(mcrd_ev_hw_newcard);
    mcrd_sw_ioe = mcrd_sw_error = mcrd_sw_timeout = mcrd_sw_newcard = 0;
    r >>= 1;
    return r;
}

// cc: GCC 2.7.
extern int funcEvSpError(void)    { _card_evflag1 = 1; return 0; }

// cc: GCC 2.7.
extern int funcEvSpErrorx(void)   { _card_evflag5 = 1; return 0; }

// cc: GCC 2.7.
extern int funcEvSpIOE(void)      { _card_evflag0 = 1; return 0; }

// cc: GCC 2.7.
extern int funcEvSpIOEx(void)     { _card_evflag4 = 1; return 0; }

// cc: GCC 2.7.
extern int funcEvSpNewcard(void)  { _card_evflag3 = 1; return 0; }

// cc: GCC 2.7.
extern int funcEvSpNewcardx(void) { _card_evflag7 = 1; return 0; }

// cc: GCC 2.7.
extern int funcEvSpTimeout(void)  { _card_evflag2 = 1; return 0; }

// cc: GCC 2.7.
extern int funcEvSpTimeoutx(void) { _card_evflag6 = 1; return 0; }
