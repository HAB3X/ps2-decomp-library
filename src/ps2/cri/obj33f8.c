/* obj33f8: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void Obj33F8_InitIfNonNull_FA30(void *a0) {
    if (a0) {
        *(int *)a0 = 0;
        func_003A52F0(a0, 0, 0x3C);
    }
}
