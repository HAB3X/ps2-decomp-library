/* sjuni: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
struct SJUNI *SJUNI_Create(int a, int b, int c)
{
    int i;
    struct SJUNI *e;
    for (i = 0; i < 0x40; i++) if (D_003E7FF0[i].f4 == 0) break;
    if (i == 0x40) return 0;
    e = &D_003E7FF0[i];
    e->f4 = 1;
    e->f0 = D_003E7FB8;
    e->f5 = a;
    e->f8 = D_00455BA8;
    e->fC = b;
    e->f10 = c / 16;
    e->f28 = (void *)Forward340AE8_33A028;
    e->f2C = e;
    func_0033A4F8(e);
    return e;
}

// cc: ee-gcc2.96 -O2 -G0
int SJUNI_CreateRmt(int a, int b, int c)
{
    D_00758400[0] = a;
    D_00758400[1] = b;
    D_00758400[2] = c;
    DTX_CallUrpc(0x22, D_00758400, 3, D_00758500, 1);
    return D_00758500[0];
}
