/* libvu0: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111 -O2
void sceDevVu1PutDBit(int bit)
{
    u_int fbrst;

    CFC2(fbrst, VU_FBRST);
    if (bit == 1) {
        fbrst |= 0x400;
    } else {
        fbrst &= ~0x400;
    }
    CTC2(fbrst, VU_FBRST);
}

// cc: ee-gcc2.9-991111 -O2
void sceDevVu1PutTBit(int bit)
{
    u_int fbrst;

    CFC2(fbrst, VU_FBRST);
    if (bit == 1) {
        fbrst |= 0x800;
    } else {
        fbrst &= ~0x800;
    }
    CTC2(fbrst, VU_FBRST);
}
