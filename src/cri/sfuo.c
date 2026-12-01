/* sfuo: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFUO_ExecServer(void *h)
{
    int r;

    func_0035CFC8(h);
    r = Obj35D0_ReturnZero_D0D8(h);
    func_0035D050(h);
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
void sfuo_InitInf(int a0, int a1, int a2) {
    int i;
    int p;
    *(int*)a1 = 0;
    p = a1 + 4;
    for (i = 0; i < 3; i++) {
        sfuo_InitUoch((char *)p);
        SFBUF_SetUoch(a0, a2, i, p);
        p += 0x10;
    }
}
