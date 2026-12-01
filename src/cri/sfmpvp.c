/* sfmpvp: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFMPVP_Init(void)
{
    if (D_003EE2F4 != 0) {
        sceMpegInit();
        Obj0000_Memset_Backward_366B80(D_00766C28, 0, 0x48);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int sfmpvp_PutVibuf(ViBuf *b, unsigned int src, int len)
{
    unsigned int d0;
    unsigned int n0;
    unsigned int d1;
    unsigned int n1;
    int n;

    viBufBeginPut(b, &d0, &n0, &d1, &n1);
    n = copy2area((d0 & 0x0FFFFFFF) | 0x20000000, n0,
                  (d1 & 0x0FFFFFFF) | 0x20000000, n1, src, len, 0, 0);
    viBufEndPut(b, n);
    return n;
}
