/* m2verr: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void *M2VERR_SetCode(char *a0, void *a1) {
    if (a0 == 0) {
        func_0036D938(&D_003F2048);
    } else {
        func_0036D938(a0 + 0x4);
    }
    return a1;
}
