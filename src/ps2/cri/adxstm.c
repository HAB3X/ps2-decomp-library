/* adxstm: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct)
{
    *nsct = ADXSTM_Tell(stm);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat)
{
    *stat = cvFsGetStat(stm->fd);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXSTM_GetFsizeSct(const char *fname, int *nsct)
{
    int nbyte = cvFsGetFileSize(fname);
    int n = nbyte / ADXSTM_SCT_LEN;

    *nsct = n;
    if (nbyte - n * ADXSTM_SCT_LEN > 0) {
        *nsct = n + 1;
    }
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct)
{
    *nsct = ADXSTM_Tell(stm);
    return 1;
}
