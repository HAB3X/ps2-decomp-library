/* sfcon: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFCON_IsSystemEndcodeSkip(void *h)
{
    if (GetArrayElemA0C_35A1C8(h, 0x31) == 0) {
        if (GetArrayElemA0C_35A1C8(h, 0x38) == 0) return 0;
    }
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int SFCON_IsVideoEndcodeSkip(void *h)
{
    if (GetArrayElemA0C_35A1C8(h, 0x31) == 0) {
        if (GetArrayElemA0C_35A1C8(h, 0x39) == 0) return 0;
    }
    return 1;
}
