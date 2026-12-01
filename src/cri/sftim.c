/* sftim: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sftim_HnVbIn(void *p)
{
    sftim_CntupHnVbIn(p);
    if (GetArrayElemA0C_35A1C8(p, 0x47) != 1) return;
    sftim_UpdateTime(p);
}

// cc: ee-gcc2.96 -O2 -G0
int SFTIM_IsStagnant(void *h)
{
    int ret = sftim_IsAudioStagnant(h);

    if (ret != 0) {
        func_0034DD70(h, SFTIM_ERR_STAGNANT);
        return 1;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int sftim_GetTimeNone(void *p, int *tim, int *tunit)
{
    if (SFTIM_ChkRegularTime(p) == 0) return 0;
    *tim = -2;
    *tunit = 1;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SFTIM_Tc2Time(Tc *tc, int *sec, int *flag)
{
    TcFn fn;

    int arg;

    arg = D_00459920[tc->idx];
    fn = D_00459948[tc->idx][tc->fps];
    if (fn == 0) {
        func_0034DD70(0, 0xFF000221U);
        *sec = 0;
        *flag = 1;
        return;
    }
    fn(arg, tc, sec, flag);
}

// cc: ee-gcc2.96 -O2 -G0
void sftim_Tc2Time23N(int tc, int a1, int a2, int *out)
{
    sftim_Tc2TimeN(24000, a1, a2, out);
    *out = tc;
}

// cc: ee-gcc2.96 -O2 -G0
void sftim_Tc2Time29N(int tc, int a1, int a2, int *out)
{
    sftim_Tc2TimeN(30000, a1, a2, out);
    *out = tc;
}

// cc: ee-gcc2.96 -O2 -G0
void sftim_Tc2Time59N(int tc, int a1, int a2, int *out)
{
    sftim_Tc2TimeN(60000, a1, a2, out);
    *out = tc;
}

// cc: ee-gcc2.96 -O2 -G0
void SFTIM_Pause(void *a0, int a1) {
    void *s0;
    int tmp0;
    int tmp1;
    s0 = a0;
    if ((unsigned int)a1 < 2) return;
    if (a1 != 2) return;
    SFTIM_GetTimeOneFrmVideo(s0, &tmp0, &tmp1);
    sftim_AddHnVbIn(s0, tmp0, tmp1);
    sftim_AddExtClock(s0, tmp0, tmp1);
}

// cc: ee-gcc2.96 -O2 -G0
void SFTIM_GetTimeOneFrmVideo(char *p, int *o1, int *o2) {
    int i = *(int *)(p + 0x920);
    int v;

    if (i == 0) {
        *o1 = 0;
        *o2 = 0x7512;
        return;
    }
    v = D_00459920[i];
    *o1 = 0x3E8;
    *o2 = v;
}

// cc: ee-gcc2.96 -O2 -G0
int SFTIM_IsGetFrmTime(int a0, int a1) {
    if (a1 == 0) return 0;
    return SFTIM_IsGetFrmTimeTunit(a0, *(int *)((char *)a1 + 0x14), *(int *)((char *)a1 + 0x18));
}
