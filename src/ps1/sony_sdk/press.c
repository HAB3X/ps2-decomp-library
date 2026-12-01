/* press: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: aspsx
static int MDEC_report(void) {
    u32 st;

    st = *mdec1;
    printf("\t DMA=(%d,%d), ADDR=(0x%08x->0x%08x)\n", (*d0_chcr >> 0x18) & 1,
           (*d1_chcr >> 0x18) & 1, *d0_madr, *d1_madr);
    printf("\t FIFO=(%d,%d),BUSY=%d,DREQ=(%d,%d),RGB24=%d,STP=%d\n",
           ~st >> 0x1F, (st >> 0x1E) & 1, (st >> 0x1D) & 1, (st >> 0x1C) & 1,
           (st >> 0x1B) & 1, (st >> 0x19) & 1, (st >> 0x17) & 1);
    return 0;
}
