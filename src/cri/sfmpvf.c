/* sfmpvf: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFMPVF_EndRefFrm(int *p)
{
    if (p != 0) {
        if (*p == 4) {
            *p = 2;
        } else {
            *p = 0;
        }
    }
}
