/* mwspr: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int MWSPR_SaveSprMem(void *sprAddr, int size, void *dst)
{
    D *d;

    d = sceDmaGetChan(8);
    d->sadr = sprAddr;
    sceDmaRecvN(d, dst, size / 16);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int MWSPR_RestoreSprMem(void *src, int size, void *sprAddr)
{
    D *d;

    d = sceDmaGetChan(9);
    d->sadr = sprAddr;
    sceDmaSendN(d, src, size / 16);
    return 0;
}
