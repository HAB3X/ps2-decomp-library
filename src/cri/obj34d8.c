/* obj34d8: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int Obj34D8_GetTri78_Times100(char *a0) {
    int v1;
    int base;
    a0 += 0x78;
    if (*(int *)a0 == 0) return 0;
    v1 = *(int *)(a0 + 4);
    base = *(int *)(a0 + 8);
    return v1 * 100 + base;
}
