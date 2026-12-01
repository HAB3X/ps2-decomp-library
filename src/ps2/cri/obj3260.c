/* obj3260: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void Obj3260_TrampChain_D2D8(void *a0) {
    PS2RNA_SetPlaySw(a0, 0);
    PS2RNA_SetTransSw(a0, 0);
    PS2RNA_Destroy(a0);
}
