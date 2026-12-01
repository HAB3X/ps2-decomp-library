/* sud: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SUD_Init(void) {
    if (D_003EEA6C <= 0) {
        D_00766CA4 = Obj0000_Get_D_0045A1B0_360790();
        D_003EEA6C = D_003EEA6C + 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int SUD_AnalyTypeDivField(char *p, int n)
{
    if ((p == 0) || (n < 0)) return 0;
    return func_003A5BD8(p + 0x12, D_0045A218, 1) == 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SUD_AnalyTypeCcs(char *p, int n)
{
    if ((p == 0) || (n < 0)) return 0;
    return func_003A5BD8(p + 0x13, D_0045A230, 1) == 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SUD_SearchSudDat(char *data, int size, int *out, int *outLen)
{
    int i;

    *outLen = 0;
    *out = 0;
    if (data == 0 || size <= 0)
        return;
    for (i = 0; i < size; i++, data++) {
        if (func_003A50B4(data, D_0045A258, 1) == 0 && func_003A50B4(data, D_0045A1E8, 8) == 0) {
            *out = (int)data;
            *outLen = func_00360940(data);
        }
    }
}
