/* m2vlib: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void *m2vlib_InitWork(int n, int work, unsigned int size)
{
    void *r;

    while (size < (unsigned int)(n * 0x700 + 0x40))
        n--;
    work = (work + 0x3F) & ~0x3F;
    r = func_003A52F0((void *)work, 0, n * 0x700);
    D_0076A590.count = n;
    D_0076A590.work = (char *)work;
    return r;
}
