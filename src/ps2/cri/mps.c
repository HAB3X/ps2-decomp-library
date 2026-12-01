/* mps: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int MPS_SetErrFn(char *h, void *fn, void *arg)
{
    if (h == 0) {
        func_00368FB0(D_003F1A98, fn, arg);
    } else {
        if (MPSLIB_CheckHn(h) != 0) {
            return MPSLIB_SetErr(0, 0xFF020101);
        }
        func_00368FB0(h + 4, fn, arg);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int MPS_Destroy(int *h)
{
    if (MPSLIB_CheckHn(h) != 0) {
        return MPSLIB_SetErr(0, 0xFF020103);
    }
    *h = 1;
}
