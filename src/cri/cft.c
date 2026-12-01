/* cft: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void CFT_MakeArgb8888ColAdjTbl(void *dst) {
    *(Blk1800 *)dst = *(Blk1800 *)D_003F0298;
}
