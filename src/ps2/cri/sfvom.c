/* sfvom: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFVOM_ExecServer(int a0) {
    int r;
    if (GetArrayElemA0C_35A1C8(a0, 5) == 0)
        return 0;
    func_0035D2E0(a0);
    r = Obj35D0_ReturnZero_D430(a0);
    func_0035D3A8(a0);
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int sfvom_IsTerm(int h)
{
    if (GetArrayElemA0C_35A1C8(h, 0xF) == 0) return 1;
    return SFTIM_IsVideoTerm(h) != 0;
}
