/* mpvm2v: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void MPVM2V_Init(void) {
    M2V_Setup();
    func_0036CCC8(8, D_00766D48, 0x3840);
}
