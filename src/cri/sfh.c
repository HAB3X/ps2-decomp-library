/* sfh: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFH_Init(int a0, int a1) {
    int t = D_00766C9C;
    if (t <= 0) {
        D_00766C9C = t + 1;
        D_00766C88 = Obj35D0_GetStringPtr_D00459BF0();
        initLibWork(a0, a1);
        Obj35D0_SetFields_a1_Clear4_a2_D718(&D_00766C90, a0, a1);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFH_Finish(void)
{
    D_00766C9C--;
    if (D_00766C9C > 0) return;
    Obj35D0_ClearFields_0_4_8_D708((char *)&D_00766C90);
}

// cc: ee-gcc2.96 -O2 -G0
Obj *SFH_Create(void *a, void *b)
{
    Obj *obj = 0;
    Obj *tbl;
    int num;
    int cnt;
    int i;

    num = D_00766C90.num;
    cnt = D_00766C90.cnt;
    tbl = D_00766C90.tbl;
    if (cnt >= num) return 0;
    for (i = 0; i < num; i++) {
        obj = &tbl[i];
        if (Obj35D0_IsField0Zero_D7A8(obj) != 0) break;
    }
    Obj35D0_SetFields_1_a1_a2_D740(obj, a, b);
    D_00766C90.cnt++;
    return obj;
}

// cc: ee-gcc2.96 -O2 -G0
void SFH_Destroy(char *o)
{
    Obj35D0_ClearFields_0_4_8_C_D728(o);
    D_00766C90.nobj--;
}

// cc: ee-gcc2.96 -O2 -G0
int SFH_IsSfdHeader(Hdr *h, int *out)
{
    int n;
    int m;
    char *p;

    *out = 0;
    p = (char *)h->f4 + 0x20;
    if (Obj35D0_IsField0Zero_D7A8(h) == 1) return 0;
    if (h->f8 < 0x800) {
        h->f0 = -1;
        return 0;
    }
    if (func_003A50B4(p, D_00459C28, 0x18) != 0) {
        h->f0 = -1;
        return 0;
    }
    h->f0 = 2;
    if (SFH_AnlyHdrToolVer(h, &n, &m) == 0) return 0;
    h->fC = n * 100 + m;
    *out = 1;
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int SFH_IsExistStmId(Obj *o, unsigned char id, int *out)
{
    void *tbl;

    tbl = o->tbl;
    *out = 0;
    if (isEffectiveVer(o) == 0) return 0;
    if (searchStmId(tbl, id) != 0) *out = 1;
    else *out = 0;
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int SFH_IsEffFtrInf(Hdr *h, int id, int *out)
{
    int b;
    void *p;
    int kind;

    b = id & 0xFF;
    if (h->fC < 0x6E) return 0;
    kind = chkStmId(b);
    switch (kind) {
    case 0xC0:
        p = getElemInfPtr(h, b);
        if (p == 0) return 0;
        *out = isEnableAudFtr(b, p);
        break;
    case 0xE0:
        p = getElemInfPtr(h, b);
        if (p == 0) return 0;
        *out = isEnableVidFtr(b, p);
        break;
    default:
        return 0;
    }
    return 1;
}
