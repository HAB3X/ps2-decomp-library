/* libpress: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.8.1-psx
void MDEC_in(u32* buf, int size) {
    MDEC_in_sync();
    MDEC_DMA_ENABLE();
    MDEC_DMA_WRITE(0, madr, MDEC_ADDRESS(buf) + 4);
    MDEC_DMA_WRITE(0, bcr, (((u32)size >> 5) << 16) | 0x20);
    MDEC_COMMAND(*(u32*)buf);
    MDEC_DMA_WRITE(0, chcr, 0x01000201);
}

// cc: gcc-2.8.1-psx
int MDEC_in_sync(void) {
    volatile int retries = 0x100000;
    while (MDEC_READ_STATUS() & 0x20000000) {
        if (--retries == -1) {
            mdecTimeout(sMdecInSyncName);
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

// cc: gcc-2.8.1-psx
int MDEC_out_sync(void) {
    volatile int retries = 0x100000;
    while (MDEC_DMA_READ(1, chcr) & 0x01000000) {
        if (--retries == -1) {
            mdecTimeout(sMdecOutSyncName);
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

// cc: gcc-2.8.1-psx
u32 MDEC_status(void) { return MDEC_READ_STATUS(); }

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

// cc: PsyQ 4.0
s32 timeout(char *name) {
    char *dma = "\t DMA=(%d,%d), ADDR=(0x%08x->0x%08x)\n";
    char *fifo = "\t FIFO=(%d,%d),BUSY=%d,DREQ=(%d,%d),RGB24=%d,STP=%d\n";
    u32 status;

    printf("%s timeout:\n", name);
    status = *mdec1;
    printf(dma, (*d0_chcr >> 24) & 1, (*d1_chcr >> 24) & 1, *d0_madr, *d1_madr);
    printf(fifo, ~status >> 31, (status >> 30) & 1, (status >> 29) & 1,
           (status >> 28) & 1, (status >> 27) & 1, (status >> 25) & 1,
           (status >> 23) & 1);
    *mdec1 = 0x80000000;
    *d0_chcr = 0;
    *d1_chcr = 0;
    *d1_chcr;
    *mdec1 = 0x60000000;
    return 0;
}
