/* libpad: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01 -O2 -G0
void scePadReqIntToStr(unsigned int state, char *str)
{
    if (state < 4) {
        strcpy(str, padReqStr[state]);
    } else {
        strcpy(str, "");
    }
}
