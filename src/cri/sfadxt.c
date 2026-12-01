/* sfadxt: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFADXT_Init(void)
{
    StmMgr_start();
    Obj0000_PostInc_D_003FC50C_3B9D68();
    UTY_MemsetDword(D_00760D90, 0, 7);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void sfadxt_GetFreeChunk(void *a0, int a1, int a2) {
    void (*fn)(void *, int, int, int) =
        *(void (**)(void *, int, int, int))((char *)*(void **)a0 + 0x18);
    fn(a0, 0, a1, a2);
}

// cc: ee-gcc2.96 -O2 -G0
void sfadxt_PutDataChunk(int *thisp, int flag, void *arg) {
    int buf[4];
    if (flag == 0) {
        (*(VFN)(*(int *)(*(char **)thisp + 0x1C)))(thisp);
    } else {
        SJ_SplitChunk(arg, flag, arg, buf);
        (*(VFN)(*(int *)(*(char **)thisp + 0x20)))(thisp, 1, arg);
        (*(VFN)(*(int *)(*(char **)thisp + 0x1C)))(thisp, 0, buf);
    }
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 sfadxt_AdjDiscard(Sint8 *buf, Sint32 size, Sint32 *pFound) {
    Sint32 endsiz;
    Sint32 i;
    *pFound = 0;
    for (i = 0; i < size; i += 18) {
        if (!ADXT_IsEndcode(buf, 18, &endsiz)) {
            buf += 18;
            continue;
        }
        *pFound = 1;
        break;
    }
    return i;
}

// cc: ee-gcc2.96 -O2 -G0
char *sfadxt_SearchAlign(void *hn, char *buf, int n)
{
    char *p;
    char *q;
    char *best;
    char *bestbase;
    int found;
    int loc;
    char *end;

    found = 0;
    best = 0;
    bestbase = 0;
    end = buf + n;
    p = buf;
    while (p < buf + 0x24) {
        found = 0;
        q = p;
        while (q < end) {
            if (*q < 0) {
                found = 1;
                if (ADXT_IsEndcode(q, 0x12, &loc) != 0 && best < q) {
                    best = q;
                    bestbase = p;
                }
                break;
            }
            q += 0x12;
        }
        if (found == 0) return p;
        p += 2;
    }
    if (found == 0) goto ret_p;
    if (bestbase == 0) {
        func_0034DD70(hn, 0xFF000C0AU);
        return buf;
    }
    p = bestbase;
ret_p:
    return p;
}

// cc: ee-gcc2.96 -O2 -G0
int sfadxt_GetNchSfreq(int a0, int *a1, int *a2) {
    int *r = sfadxt_GetHd(a0);
    if (r == 0) return -1;
    *a1 = r[3];
    *a2 = r[4];
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void *sfadxt_CreateEx(SfdAdxtCfg *cfg)
{
    void *hn;

    if (ReturnK_003EE2BC_00358A38_358A38() != 1) {
        hn = func_00329438(cfg->fc, cfg->f18, cfg->f14);
    } else {
        hn = Obj0000_ReturnD_003EE2C0_34AFE0();
    }
    if (hn == 0) return 0;
    ADXT_SetAutoRcvr(hn, 0);
    return hn;
}

// cc: ee-gcc2.96 -O2 -G0
void sfadxt_SetTimeFn(void *obj) {
    SFTIM_SetTimeFn(obj, (int)sfadxt_GetTime, 2);
    SFSET_SetCond(obj, 0xF, 2);
}

// cc: ee-gcc2.96 -O2 -G0
void sfadxt_GetTimeTst(void *tst, void *hn, int *ptmr, int *ptunit)
{
    long long a[2];
    long long b[2];
    long long c[2];
    int ntime;
    int tunit;

    D_003EE0A4 = GuardedCall_00329FD0_329F98(hn);
    func_0032A160(hn, &ntime, &tunit);
    a[0] = ntime;
    a[1] = tunit;
    b[0] = func_00360B18();
    b[1] = Obj0000_Get_D_003EEA70_360C58();
    SFTST_Calc(tst, a, b, c);
    *ptmr = (int)c[0];
    *ptunit = (int)c[1];
}

// cc: ee-gcc2.96 -O2 -G0
void sfadxt_WtPause(void *hn, int a1, int sw)
{
    func_0032B300(hn, sw);
    Obj35C0_SetField_4_C538(a1, sw);
}

// cc: ee-gcc2.96 -O2 -G0
void sfadxt_GetTimeOneFrmAudio(void *h, int *out, void *p)
{
    int a;
    int b;

    SFTIM_GetTimeOneFrmVideo(h, &a, &b);
    *out = UTY_MulDiv(p, a, b);
}
