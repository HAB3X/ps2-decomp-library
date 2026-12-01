/* adxstmf: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXSTMF_SetupHandleMember(ADXSTMF stmf, CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj);
static ADXSTM_FILE adxstmf_obj[40];
static Sint32 adxstmf_nrml_num;
static Sint32 adxstmf_nrml_ofst;

// 100% matching!
ADXSTMF ADXSTMF_CreateCvfs(CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj)
{
    ADXSTMF stmf;
	Sint32 no;

    stmf = NULL;

    for (no = 0; no < adxstmf_nrml_num; no++) 
    {
        stmf = &adxstmf_obj[adxstmf_nrml_ofst + no];

        if (stmf->used == FALSE) 
        {
            break;
        }
    }

    if (no == adxstmf_nrml_num) 
    {
        return NULL;
    }

    ADXSTMF_SetupHandleMember(stmf, fp, fofst, fsize, sj);
    
    return stmf;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern Sint32 adxstmf_nrml_num;
extern Sint32 adxstmf_nrml_ofst;

ADXSTM ADXSTMF_CreateCvfs(Sint32 arg0, Sint32 arg1, Sint32 arg2, SJ arg3) {
    ADXSTM stm = NULL;
    Sint32 i;

    for (i = 0; i < adxstmf_nrml_num; i++) {
        stm = &adxstmf_obj[adxstmf_nrml_ofst + i];

        if (stm->unk0 == 0) {
            break;
        }
    }

    if (i == adxstmf_nrml_num) {
        return NULL;
    }

    ADXSTMF_SetupHandleMember(stm, arg0, arg1, arg2, arg3);
    return stm;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXSTMF_SetupHandleMember(ADXSTMF stmf, CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj);
ADXSTM_FILE adxstmf_obj[40];
Sint32 adxstmf_rtim_num;
Sint32 adxstmf_rtim_ofst;

// 100% matching!
ADXSTMF ADXSTMF_CreateCvfsRt(CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj)
{
    ADXSTMF stmf;
	Sint32 no;

    stmf = NULL;

    for (no = 0; no < adxstmf_rtim_num; no++) 
    {
        stmf = &adxstmf_obj[adxstmf_rtim_ofst + no];

        if (stmf->used == FALSE) 
        {
            break;
        }
    }

    if (no == adxstmf_rtim_num) 
    {
        return NULL;
    }

    ADXSTMF_SetupHandleMember(stmf, fp, fofst, fsize, sj);
    
    return stmf;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern ADXSTM_OBJ adxstmf_obj[];
extern Sint32 adxstmf_rtim_num;
extern Sint32 adxstmf_rtim_ofst;

ADXSTM ADXSTMF_CreateCvfsRt(Sint32 arg0, Sint32 arg1, Sint32 arg2, SJ arg3) {
    ADXSTM stm = NULL;
    Sint32 i;

    for (i = 0; i < adxstmf_rtim_num; i++) {
        stm = &adxstmf_obj[adxstmf_rtim_ofst + i];

        if (stm->unk0 == 0) {
            break;
        }
    }

    if (i == adxstmf_rtim_num) {
        return NULL;
    }

    ADXSTMF_SetupHandleMember(stm, arg0, arg1, arg2, arg3);
    return stm;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTMF_Destroy(ADXSTMF stmf) 
{
    memset(stmf, 0, sizeof(ADXSTM_FILE));
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void adxstmf_stat_exec(ADXSTMF stmf);                  

// 100% matching!
void ADXSTMF_ExecHndl(ADXSTMF stmf)
{
    if (stmf->stat == 2) 
    {
        adxstmf_stat_exec(stmf);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTMF_SetupHandleMember(ADXSTMF stmf, CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj)
{
    stmf->stat = 1;
    stmf->sj = sj;
    stmf->fp = fp;
    stmf->rdflg = 0;
    stmf->stpos = 0;
    stmf->fofst = fofst;
    stmf->fsize = fsize;
    stmf->rdsct = 512;
    stmf->esct = (stmf->fsize + 2047) / 2048;
    
    stmf->used = TRUE;
}
