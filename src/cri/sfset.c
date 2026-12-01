/* sfset: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sfset_SetCondAll(int index, int value)
{
    SfdPly **slots = sfd_lib.hn;
    int i;
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            SFSET_SetCond(slots[i], index, value);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
int sfset_IsCondValid(char *a0, int a1, int a2)
{
    if (a1 == 6 && a2 == 1) {
        if (Obj35C0_IsIndexedSet_1F3C_C380(a0, 3) == 0)
            return 0;
    }
    if (a1 == 5 && a2 == 1) {
        if (Obj35C0_IsIndexedSet_1F3C_C380(a0, 2) == 0)
            return 0;
    }
    return 1;
}
