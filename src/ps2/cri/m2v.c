/* m2v: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void M2V_SetErrFunc(H *h, void *fn, void *arg)
{
    E *e;
    int ok;

    ok = Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(h);
    e = &h->e;
    if (ok != 0) {
        M2VERR_SetCode(0, 0xFF030203);
        return;
    }
    e->fn = fn;
    e->arg = arg;
}

// cc: ee-gcc2.96 -O2 -G0
void M2V_GetErrInf(H *h, ErrInf *out)
{
    if (Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(h) != 0) {
        M2VERR_SetCode(0, 0xFF030204);
        return;
    }
    *out = h->err;
}

// cc: ee-gcc2.96 -O2 -G0
void M2V_Destroy(void *a0)
{
    if (Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(a0)) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    *(int *)((char *)a0 + 0x0) = 1;
}

// cc: ee-gcc2.96 -O2 -G0
void M2V_SetCond(char *h, int n, void *fn)
{
    void **p;

    if (n == 8) {
        if (fn == 0) fn = func_0036CD70;
    }
    if (h == 0) {
        m2vlib_SetCondAll(n, fn);
        p = D_0076A590;
    } else {
        if (Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(h) != 0) {
            M2VERR_SetCode(0, 0xFF030202);
            return;
        }
        p = (void **)(h + 0x18);
    }
    p[n] = fn;
}
