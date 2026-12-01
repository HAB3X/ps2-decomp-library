/* mwdma: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void MWDMA_WaitEnd(int ch)
{
    void *p;

    p = sceDmaGetChan(ch);
    while (sceDmaSync(p, 1, 0x1E) != 0)
        ;
}

// cc: ee-gcc2.96 -O2 -G0
void MWDMA_GetStat(int id, int *stat) {
    *stat = sceDmaSync(sceDmaGetChan(id), 1, 30);
}
