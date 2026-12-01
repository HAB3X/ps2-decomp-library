/* mwstm: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void MWSTM_GetFsizeByte(AdxStmObj *stm, int *len)
{
    *len = ADXSTM_GetFileLen(stm);
}

// cc: ee-gcc2.96 -O2 -G0
void MWSTM_SetFname(AdxStmObj *stm, char *fname)
{
    ADXSTM_ReleaseFileNw(stm);
    ADXSTM_BindFileNw(stm, fname, 0, 0, ADXSTM_NO_MAXSCT);
    ADXSTM_SetEos(stm, ADXSTM_NO_MAXSCT);
}

// cc: ee-gcc2.96 -O2 -G0
void MWSTM_SetFileRange(void *a0, int a1, int a2, int a3, void *a4) {
    ADXSTM_ReleaseFileNw(a0);
    ADXSTM_BindFileNw(a0, a1, a2, a3, (int)a4);
    ADXSTM_SetEos(a0, a4);
}
