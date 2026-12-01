/* libpress: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void CdRead2Callback(void) {
    StCdInterrupt();
}

// cc: gcc-2.8.1-psx
void MDEC_in(u32* buf, int size) {
    MDEC_in_sync();
    MDEC_DMA_ENABLE();
    MDEC_DMA_WRITE(0, madr, MDEC_ADDRESS(buf) + 4);
    MDEC_DMA_WRITE(0, bcr, (((u32)size >> 5) << 16) | 0x20);
    MDEC_COMMAND(*(u32*)buf);
    MDEC_DMA_WRITE(0, chcr, 0x01000201);
}

// cc: GCC 2.7.
static int MDEC_in_sync(void)
{
    volatile int n = 0x100000;
    while ((MDEC1_POLL & 0x20000000) != 0) {
        if (--n == -1) {
            MDEC_status("MDEC_in_sync");
            return -1;
        }
    }
    return 0;
}

// cc: gcc-2.8.1-psx
void MDEC_out(u32* buf, int size) {
    MDEC_out_sync();
    MDEC_DMA_ENABLE();
    MDEC_DMA_WRITE(1, chcr, 0);
    MDEC_DMA_WRITE(1, madr, MDEC_ADDRESS(buf));
    MDEC_DMA_WRITE(1, bcr, (((u32)size >> 5) << 16) | 0x20);
    MDEC_DMA_WRITE(1, chcr, 0x01000200);
}

// cc: GCC 2.7.
static int MDEC_out_sync(void)
{
    volatile int n = 0x100000;
    while ((D1CHCR_POLL & 0x1000000) != 0) {
        if (--n == -1) {
            MDEC_status("MDEC_out_sync");
            return -1;
        }
    }
    return 0;
}

// cc: gcc-2.8.1-psx
void MDEC_reset(int mode) {
    switch (mode) {
    case 0:
        MDEC_CONTROL(0x80000000);
        MDEC_DMA_WRITE(0, chcr, 0);
        MDEC_DMA_WRITE(1, chcr, 0);
        MDEC_CONTROL(0x60000000);
        MDEC_in(mdec_iq, 32);
        MDEC_in(mdec_coef, 32);
        return;
    case 1:
        MDEC_CONTROL(0x80000000);
        MDEC_DMA_WRITE(0, chcr, 0);
        MDEC_DMA_WRITE(1, chcr, 0);
        MDEC_DMA_READ(1, chcr);
        MDEC_CONTROL(0x60000000);
        return;
    default:
        printf(sMdecResetError, mode);
        return;
    }
}

// cc: GCC 2.7.
static void MDEC_rest(u_long mode)
{
    /* MATCH (w51-a7): shape TRANSPLANTED from the byte-exact Rage Racer PsyQ decomp
     * (C:/Temp/rage-racer-decomp/src/main/PAL/lib/libpress/mdec_runtime.c :: MDEC_reset).
     * Three load-bearing corrections vs the old reconstruction:
     *   - the fn is VOID; the oracle's `$v0` at each exit is INCIDENTAL (case 1's 0x60000000
     *     is the value it just stored, case 0's is _MDEC_in_dma's return);
     *   - the bad-option printf is the switch's FALL-THROUGH tail, not a `default:` case --
     *     that is what puts the `j` to it before the case blocks in the oracle;
     *   - printf takes the FORMAT STRING ONLY (the oracle sets up `$a0` and nothing else).
     * The quant-table pointer is hoisted into a local ahead of the switch, as in the original.
     * W85-S11 (2026-09-02): this local used to be `volatile u_long *inBuffer =
     * (volatile u_long *)_mdec_iqtab;`.  `_mdec_iqtab` is a plain const RAM table,
     * NOT MMIO, so that volatile was a codegen crutch -- MEASURED INERT (dropping it
     * keeps MDEC_rest PASS 60/60 and the TU 12/12).  Do not reintroduce it. */
    const u_long *inBuffer = _mdec_iqtab;
    long option = (long)mode;
    /* MATCH (2026-08-14, 6 @60/60 -> 5 @59/60): keep Rage Racer's signed `long`
     * option type, but do not retain its hard-register pin or the former opacity fence.
     * The fence moved the copy to $v1 and was strictly worse; this natural local leaves
     * only retail's otherwise redundant `addu $a1,$a0,$zero` copy outstanding. */

    switch (option) {
    case 0:
        MDEC1 = 0x80000000;   /* @0x800F8B24-28: MDEC software-reset command (H49) */
        D0_CHCR = 0;
        D1_CHCR = 0;
        MDEC1 = 0x60000000;
        _MDEC_in_dma((u_long *)inBuffer, 0x20);
        _MDEC_in_dma((u_long *)_mdec_idcttab, 0x20);
        return;

    case 1:
        MDEC1 = 0x80000000;   /* @0x800F8B7C-88 ($v0 from the dispatch branch's delay slot) */
        D0_CHCR = 0;
        D1_CHCR = 0;
        (void)D1_CHCR;         /* @0x800F8BBC: dead re-read of D1_CHCR -- oracle bytes */
        MDEC1 = 0x60000000;
        return;
    }
    /* MATCH (w59-a13, 2026-08-14, 5 @59/60 -> PASS 60/60): the %d ARGUMENT was missing.
     * Passing `option` is what makes gcc coalesce its pseudo into the outgoing $a1 at
     * ENTRY -- that IS retail's otherwise inexplicable `addu $a1,$a0,$zero` copy, and it is
     * why the printf call site itself sets up $a0 only (the w51-a7 note read that as "format
     * string only"; the arg is simply already in place).  The literal also carried a RAW CRLF
     * inside the quotes instead of an 
 escape (the w48-a1 CRLF-fixer corruption class: cc1
     * accepts it, host g++ rejects it) -- fixed here too. */
    printf("MDEC_rest:bad option(%d)\n", option);
}

// cc: GCC 2.7.
static int MDEC_status(const char *who)
{
    int r;
    printf("%s timeout:\n", who);
    MDEC1 = 0x80000000;
    D0_CHCR = 0;
    D1_CHCR = 0;
    /* MATCH (w51-a7): the oracle materializes the 0 return value HERE -- into the $v0 that the
     * D1_CHCR store just freed.  Under the gcc-2.7.2 lane (PER_TU_FLAGS cc1_272, which this TU
     * REQUIRES) the PLAIN `r = 0;` lands exactly there and the fn byte-matches 31/31.
     * !! COUPLING: w48-a8 needed a zero-insn use fence here for the gcc-2.8 lane; under 2.7.2
     * that same fence hoists the constant into the D0_CHCR load-delay slot (15 diffs).  The
     * fence and the cc1_272 flag are mutually exclusive: fence => 2.8 PASS / 2.7.2 FAIL 15,
     * no fence => 2.7.2 PASS / 2.8 FAIL 2 (count-exact).  Measured, both directions.
     */
    r = 0;
    (void)D1_CHCR;         /* dead re-read of D1_CHCR (volatile, discarded) -- oracle bytes */
    MDEC1 = 0x60000000;
    return r;
}

// cc: unknown
long MDEC_timeout(u_char *name) {
    u_long status;
    register long ret;

    printf(g_FmtMdecTimeout, name);
    status = *g_MdecCtrlReg;
    printf(g_FmtMdecTimeoutDma, (*g_MdecInDmaChcr >> 24) & 1, (*g_MdecOutDmaChcr >> 24) & 1, *g_MdecInDmaMadr, *g_MdecOutDmaMadr);
    printf(g_FmtMdecTimeoutStatus,
                  (~status >> 31) & 1,
                  (status >> 30) & 1,
                  (status >> 29) & 1,
                  (status >> 28) & 1,
                  (status >> 27) & 1,
                  (status >> 25) & 1,
                  (status >> 23) & 1);

    *g_MdecCtrlReg = 0x80000000;
    *g_MdecInDmaChcr = 0;
    *g_MdecOutDmaChcr = 0;

    ret = 0;
    *g_MdecOutDmaChcr;
    *g_MdecCtrlReg = 0x60000000;

    return ret;
}

// cc: unknown
s32 StClearRingRange(long first, u_long count) {
    u_long i;

    for (i = 0; i < count; i++) {
        RAW(((StRingClearRecord *)g_StRingBase)[i + first].value) = 0;
    }
}

// cc: unknown
void StSetRingParams(long streamFlag, long startFrame, long endFrame) {
    g_StStreamFlag = streamFlag;
    g_StStartFrame = startFrame;
    g_StEndFrame = endFrame;
}

// cc: GCC 2.7.
extern int _MDEC_get_reg1(void)
{
    return (int)*MDEC1_ptr;
}

// cc: GCC 2.7.
static u_long *_MDEC_in_dma(u_long *buf, unsigned size)
{
    MDEC_in_sync();
    DPCR |= 0x88;
    D0_MADR = (u_long)(long)(buf + 1);
    D0_BCR  = ((size >> 5) << 16) | 0x20;
    MDEC0   = *buf;
    {
        volatile u_long *p = D0_CHCR_ptr;
        *p = 0x1000201;
        return (u_long *)p;
    }
}

// cc: GCC 2.7.
static u_long *_MDEC_out_dma(u_long buf, unsigned size)
{
    MDEC_out_sync();
    DPCR |= 0x88;
    D1_CHCR = 0;                              /* @0x800F8CB0-BC: stop ch1 before reprogramming MADR/BCR */
    D1_MADR = buf;
    D1_BCR  = ((size >> 5) << 16) | 0x20;
    {
        volatile u_long *p = D1_CHCR_ptr;
        *p = 0x1000200;
        return (u_long *)p;
    }
}

// cc: PsyQ 4.0
static inline void copy_words(u32 *dst, u32 *src, s32 n) {
    while (--n != -1) {
        *dst++ = *src++;
    }
}

// cc: gcc-2.8.1-psx
s32 mdecTimeout(const char *name) {
    printf(sMdecTimeoutFormat, name);
    MDEC_CONTROL(0x80000000);
    MDEC_DMA_WRITE(0, chcr, 0);
    MDEC_DMA_WRITE(1, chcr, 0);
    MDEC_DMA_READ(1, chcr);
    MDEC_CONTROL(0x60000000);
    return 0;
}

// cc: gcc-2.7.2-psx
static inline void print_status(void) {
    u_long stat;

    stat = *mdec1;
    printf("	 DMA=(%d,%d), ADDR=(0x%08x->0x%08x)
", (*d0_chcr >> 24) & 1,
           (*d1_chcr >> 24) & 1, *d0_madr, *d1_madr);
    printf("	 FIFO=(%d,%d),BUSY=%d,DREQ=(%d,%d),RGB24=%d,STP=%d
",
           ~stat >> 31, (stat >> 30) & 1, (stat >> 29) & 1, (stat >> 28) & 1,
           (stat >> 27) & 1, (stat >> 25) & 1, (stat >> 23) & 1);
}

// cc: gcc-2.7.2-psx
static int timeout(char* arg0) {
    printf("%s timeout:
", arg0);
    print_status();
    *mdec1 = 0x80000000;
    *d0_chcr = 0;
    *d1_chcr = 0;
    *d1_chcr;
    *mdec1 = 0x60000000;
    return 0;
}
