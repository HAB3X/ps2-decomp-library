/* sfdsys: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
long SfdSys_init(SfdSysInit *init)
{
    SfdSys *sys = &D_003EE0C0;
    int i;

    UTY_MemsetDword(sys, 0, 0x89);
    MEM_Copy(sys, D_00459760, SFDSYS_DEF_LEN);
    sys->pair = *(SfdSysPair *)init;
    sys->unk198 = 0;
    Obj34D8_Thunk_DD58(sys->sub19C);
    SFTIM_Init(sys->sub1B0, init->arg);
    func_0034BA68(sys->sub1BC);
    Obj34D8_ClearTwoWords_1FC((char *)sys);
    for (i = SFDSYS_CLR_WORDS - 1; i >= 0; i--)
        sys->words[i] = 0;
    return SFTRN_Init(D_003EE280, init->tbl);
}
