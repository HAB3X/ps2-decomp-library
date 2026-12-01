/* sjrbf: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int SJRBF_GetNumData(struct S_339848 *a0, int a1) {
    int (*fp)();
    if (a1 == 1)
        return a0->fC;
    if (a1 == 0)
        return a0->f10;
    fp = a0->f38;
    if (fp == 0)
        return 0;
    fp(a0->f3C, -3);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void *SJRBF_CreateRmt(int buf, int bsize, int xsize)
{
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    sjrmt_sbuf[2] = xsize;
    DTX_CallUrpc(SJRMT_RPC_RBF_CREATE, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}
