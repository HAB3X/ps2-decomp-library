/* sfdlib: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SfdLib_init(void)
{
    void **p = D_003EE270.hn;
    int i;
    int hnCode = 0;
    int code;

    for (i = 7; i >= 0; i--) {
        if (*p != 0) {
            hnCode = SFD_Destroy(*p);
        }
        p++;
    }
    func_0035A2A8(&D_003EE270);
    func_0034BA80((char *)&D_003EE270 + 0xC);
    code = sftrn_CallTrEntry1_35BC38((char *)&D_003EE270 + 0x10);
    NoOp_DF60();
    Thunk_func_0034D068();
    Thunk_func_00339520();
    if (code != 0) {
        return code;
    }
    return hnCode;
}
