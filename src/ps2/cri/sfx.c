/* sfx: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFX_Init(void) {
    if (D_003EE330 <= 0) {
        D_00766CA0 = Obj0000_Get_D_00459FA8_35F8A8();
        sfx_InitLibWork();
        func_0035FE60();
        SFXZ_Init();
        SFXA_Init();
        D_003EE334 = 0;
        D_003EE330 = D_003EE330 + 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFX_Finish(void)
{
    if (D_003EE330 > 0) {
        func_0035FEE8();
        func_0036CAA8();
        func_0035FE78();
        func_00360CC8();
        D_003EE330 -= 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFX_ShiftYccPtrByPix(int a0, int a1, int a2) {
    int u = (a2 / 2) * 2;
    int v = (a1 / 2) * 2;
    func_0035FE20(a0 + 0x4, u, v);
    func_0035FE20(a0 + 0x14, u >> 1, v >> 1);
    func_0035FE20(a0 + 0x24, u >> 1, v >> 1);
}
