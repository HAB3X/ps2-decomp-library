/* sjmem: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
struct SJMEM *SJMEM_Create(int a, int b)
{
    int i;
    struct SJMEM *e;
    for (i = 0; i < 0x20; i++) if (D_003E3AD0[i].f4 == 0) break;
    if (i == 0x20) return 0;
    e = &D_003E3AD0[i];
    e->f4 = 1;
    e->f0 = D_003E3A98;
    e->f14 = a;
    e->f18 = b;
    e->f8 = D_004558F0;
    e->f1C = (void *)Forward340AE8_338A28;
    e->f20 = e;
    func_00338EC8(e);
    return e;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int SJMEM_GetNumData(struct S_338F30 *a0, int a1) {
    int (*fp)();
    if (a1 == 1)
        return a0->fC;
    if (a1 == 0)
        return 0;
    fp = a0->f1C;
    if (fp == 0)
        return 0;
    fp(a0->f20, -3);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void *SJMEM_CreateRmt(int buf, int bsize)
{
    sjrmt_sbuf[0] = buf;
    sjrmt_sbuf[1] = bsize;
    DTX_CallUrpc(SJRMT_RPC_MEM_CREATE, sjrmt_sbuf, 2, sjrmt_rbuf, 1);
    return (void *)sjrmt_rbuf[0];
}
