/* sfxcnv: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFXCNV_MakeCcirFromY(unsigned char *t)
{
    int i;
    for (i = 0; i < 16; i++) t[i] = 0;
    for (i = 16; i < 0xEC; i++) t[i] = (i - 16) * 0.582f;
    for (i = 0xEC; i < 0x100; i++) t[i] = 0x80;
}
