/* sfpl2: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFPL2_Pause(char *hn, unsigned int mode)
{
    int r = 0;

    switch (mode) {
    case 2:
        if (*(int *)(hn + 0x48) == 4)
            r = func_00357068(hn, mode);
        break;
    case 1:
        if (++*(int *)(hn + 0x54) == mode)
            r = func_00357068(hn, mode);
        break;
    case 0:
        if (--*(int *)(hn + 0x54) == 0)
            r = func_00357068(hn, 0);
        break;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
void sfpl2_TrPause(void *h, int n)
{
    SFTRN_CallTrtTrif(h, 7, 8, n, 0);
    do { } while (0);
}
