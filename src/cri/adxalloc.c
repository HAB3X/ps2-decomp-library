/* adxalloc: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
long AdxAlloc_Forward(int x, int n)
{
    if (n < 0x100)
        ADXSTMF_CreateCvfsRt(0, 0, 0, x);
    else
        ADXSTMF_CreateCvfs(0, 0, 0, x);
}
