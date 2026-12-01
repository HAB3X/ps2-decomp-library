/* mpslib: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void *MPSLIB_SetErr(char *a0, void *a1) {
    if (a0 == 0) {
        func_00368EE0(D_003F1A98);
    } else {
        func_00368EE0(a0 + 0x4);
    }
    return a1;
}
