/* adxstm: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_BindFileNw(ADXSTM, Char8*, void*, Sint32, Sint32);                              /* extern */
void ADXT_ExecFsSvr();                                 /* extern */

void ADXSTM_BindFile(ADXSTM stm, Char8* fname, void* dir, s32 arg3, s32 arg4) {
    ADXSTM_BindFileNw(stm, fname, dir, arg3, arg4);

    do {
        ADXT_ExecFsSvr();
    } while (stm->unk45 != 0);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_BindFileNw(ADXSTM stm, Char8* fname, void* dir, s32 arg3, s32 arg4) {
    SVM_Lock();
    stm->unkC = arg3;
    stm->unk10 = arg4 << 0xB;
    stm->unk14 = arg4;
    stm->fname = fname;
    stm->dir = dir;
    stm->unk45 = 1;
    SVM_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXSTMF_Destroy(ADXSTMF stmf);                      
void ADXSTM_Stop(ADXSTM stm);                          
void cvFsClose(CVFS cvfs);                          

// 100% matching!
void ADXSTM_Close(ADXSTM stm) 
{
    ADXSTMF stmf;

    if (stm != NULL) 
    {
        ADXSTM_Stop(stm);
        
        stmf = stm;
        
        if (stmf->fp != NULL) 
        {
            cvFsClose(stmf->fp);
        }
        
        ADXSTMF_Destroy(stmf);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
ADXSTM ADXSTMF_CreateCvfs(Sint32, Sint32, Sint32, SJ);             /* extern */
ADXSTM ADXSTMF_CreateCvfsRt(Sint32, Sint32, Sint32, SJ);           /* extern */

ADXSTM ADXSTM_Create(SJ sj, Sint32 arg1) {
    ADXSTM stm;
    
    if (arg1 < 0x100) {
        stm = ADXSTMF_CreateCvfsRt(0, 0, 0, sj);
    } else {
        stm = ADXSTMF_CreateCvfs(0, 0, 0, sj);
    }

    return stm;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_Destroy(ADXSTM stm) {
    if (stm != NULL) {
        ADXSTM_Stop(stm);
        ADXSTM_ReleaseFile(stm);
        stm->unk0 = 0;
        memset(stm, 0, sizeof(ADXSTM_OBJ));
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTM_EntryEosFunc(ADXSTM stm, void (*fn)(), void *obj)
{
    ADXSTMF stmf;

    stmf = stm;

    stmf->eosfunc = fn;
    stmf->eosobj = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTM_EntryErrFunc(void (*errfn)(), void *obj)
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXSTMF_ExecHndl(ADXSTMF stmf);                       
static ADXSTM_FILE adxstmf_obj[40];

// 100% matching!
void ADXSTM_ExecServer(void)
{
    ADXSTMF stmf;
    Sint32 no;

    for (no = 0; no < 40; no++)
    {
        stmf = &adxstmf_obj[no];
        
        if (stmf->used == TRUE) 
        {
            ADXSTMF_ExecHndl(stmf);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define ADXSTMF_MAX_OBJ 40

void ADXSTMF_ExecHndl(ADXSTM_OBJ*);                    /* extern */
Sint32 SVM_TestAndSet(Sint32*);                           /* extern */
extern Sint32 volatile adxstmf_execsvr_flg;

void ADXSTM_ExecServer() {
    ADXSTM stm;
    Sint32 i;

    if (SVM_TestAndSet(&adxstmf_execsvr_flg) == 0) {
        return;
    }

    for (i = 0; i < ADXSTMF_MAX_OBJ; i++) {
        stm = &adxstmf_obj[i];

        if (stm->unk0 == 1) {
            ADXSTMF_ExecHndl(stm);
        }
    }
    
    adxstmf_execsvr_flg = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void cvFsFinish(void);                            

// 100% matching!
void ADXSTM_Finish(void) 
{
    cvFsFinish();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSTM_GetBufSize(ADXSTM stm, Sint32 *min, Sint32 *max) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    *min = stmf->minsize;
    *max = stmf->maxsize;
    
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSTM_Tell(ADXSTM stm);                             

// 100% matching!
Sint32 ADXSTM_GetCurOfst(ADXSTM stm, Sint32 *ofst)
{
    ADXSTMF stmf;

    stmf = stm;
    
    *ofst = ADXSTM_Tell(stm) - stmf->stpos;
    
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSTM_GetFad(const Sint8 *fname, Sint32 *fad)
{
    *fad = 0;
    
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSTM_GetFileLen(ADXSTM stm)
{
    ADXSTMF stmf;

    stmf = stm;
    
    return stmf->fsize;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 cvFsGetFileSize(const Sint8 *fname);                             

// 100% matching!
Sint32 ADXSTM_GetFsizeByte(const Sint8 *fname, Sint32 *fsize) 
{
    *fsize = cvFsGetFileSize(fname);
    
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s8 ADXSTM_GetReadFlg(ADX_TALK* arg0) {
    return arg0->pmode;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
SJ ADXSTM_GetSj(ADXSTM stm) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    return stmf->sj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSTM_GetStat(ADXSTM stm) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    return stmf->stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
static ADXSTM_FILE adxstmf_obj[40];

// 100% matching!
Sint32 ADXSTM_Init(void)
{
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern char adxstmf_obj[0xF00];

Sint32 ADXSTM_Init() {
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTMF_ExecHndl(ADXSTM_OBJ*);                    /* extern */
s32 SVM_TestAndSet(s32*);                           /* extern */
extern s32 volatile adxstmf_execsvr_flg;

void ADXSTM_OpenCvfs(ADXSTM stm) {
    if (stm->fname == NULL) {
        return;
    }

    if (stm->cvfs != NULL) {
        return;
    }

    stm->unk45 = 1;

    do {
        if (SVM_TestAndSet(&adxstmf_execsvr_flg) == 1) {
            ADXSTMF_ExecHndl(stm);
            adxstmf_execsvr_flg = 0;
        }
    } while (stm->unk45 != 0);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
ADXSTM ADXSTM_OpenFileRangeExRt(const Sint8 *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj);       

// 100% matching!
ADXSTM ADXSTM_OpenFileRange(const Sint8 *fname, Sint32 ofst, Sint32 nsct, SJ sj)
{
    return ADXSTM_OpenFileRangeExRt(fname, NULL, ofst, nsct, sj);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXERR_CallErrFunc2(const Sint8 *msg1, const Sint8 *msg2);               
ADXSTMF ADXSTMF_CreateCvfs(CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj);          
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 ofst);                            
CVFS cvFsOpen(const Sint8 *fname, void *prm, CVE_FS_OP op_mode);                                

// 100% matching!
ADXSTM ADXSTM_OpenFileRangeEx(const Sint8 *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj)
{
    ADXSTMF stmf;
	CVFS fp;

    fp = cvFsOpen(fname, dir, CVE_FS_OP_READ);
    
    if (fp == NULL) 
    {
        ADXERR_CallErrFunc2((const Sint8*)"E0041206 ADXSTM_OpenFnameRang: can't open ", fname);
        
        return NULL;
    }
    
    stmf = ADXSTMF_CreateCvfs(fp, ofst, nsct * 2048, sj);
    
    if (stmf != NULL)
    {
        ADXSTM_Seek(stmf, 0);
    }
    
    return stmf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXERR_CallErrFunc2(const Sint8 *msg1, const Sint8 *msg2);               
ADXSTMF ADXSTMF_CreateCvfsRt(CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj);          
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 ofst);                            
CVFS cvFsOpen(const Sint8 *fname, void *prm, CVE_FS_OP op_mode);                                

// 100% matching!
ADXSTM ADXSTM_OpenFileRangeExRt(const Sint8 *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj)
{
    ADXSTMF stmf;
	CVFS fp;

    fp = cvFsOpen(fname, dir, CVE_FS_OP_READ);
    
    if (fp == NULL) 
    {
        ADXERR_CallErrFunc2((const Sint8*)"E00041205 ADXSTM_OpenFnameRangeExRt: can't open ", fname);
        
        return NULL;
    }
    
    stmf = ADXSTMF_CreateCvfsRt(fp, ofst, nsct * 2048, sj);
    
    if (stmf != NULL)
    {
        ADXSTM_Seek(stmf, 0);
    }
    
    return stmf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXERR_CallErrFunc2(const Sint8 *msg1, const Sint8 *msg2);               
ADXSTMF ADXSTMF_CreateCvfsRt(CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj);          
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 ofst);                   
Sint32 cvFsGetFileSize(const Sint8 *fname);   
CVFS cvFsOpen(const Sint8 *fname, void *prm, CVE_FS_OP op_mode);                                

// 100% matching!
ADXSTM ADXSTM_OpenFname(const Sint8 *fname, SJ sj)
{
    Sint32 fsize;
    ADXSTMF stmf;
	CVFS fp;

    fsize = cvFsGetFileSize(fname);

    fp = cvFsOpen(fname, NULL, CVE_FS_OP_READ);
    
    if (fp == NULL) 
    {
        ADXERR_CallErrFunc2((const Sint8*)"E00041205 ADXSTM_OpenFnameEx: can't open ", fname);
        
        return NULL;
    }
    
    stmf = ADXSTMF_CreateCvfsRt(fp, 0, fsize, sj);
    
    if (stmf != NULL)
    {
        ADXSTM_Seek(stmf, 0);
    }
    
    return stmf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXERR_CallErrFunc1(const Sint8 *msg); 
void ADXERR_CallErrFunc2(const Sint8 *msg1, const Sint8 *msg2);               
ADXSTMF ADXSTMF_CreateCvfs(CVFS fp, Sint32 fofst, Sint32 fsize, SJ sj);          
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 ofst);                   
Sint32 cvFsGetFileSize(const Sint8 *fname);   
CVFS cvFsOpen(const Sint8 *fname, void *prm, CVE_FS_OP op_mode);                                

// 100% matching!
ADXSTM ADXSTM_OpenFnameEx(const Sint8 *fname, void *dir, SJ sj)
{
    Sint32 fsize;
    ADXSTMF stmf;
	CVFS fp;

    if (dir != NULL) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E0062201 ADXSTM_OpenFname: can't specify dir");
        
        return NULL;
    }

    fsize = cvFsGetFileSize(fname);

    fp = cvFsOpen(fname, NULL, CVE_FS_OP_READ);
    
    if (fp == NULL) 
    {
        ADXERR_CallErrFunc2((const Sint8*)"E00041205 ADXSTM_OpenFnameEx: can't open ", fname);
        
        return NULL;
    }
    
    stmf = ADXSTMF_CreateCvfs(fp, 0, fsize, sj);
    
    if (stmf != NULL)
    {
        ADXSTM_Seek(stmf, 0);
    }
    
    return stmf;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_ReleaseFileNw(ADXSTM_OBJ*);                /* extern */
void ADXT_ExecFsSvr();                                 /* extern */

void ADXSTM_ReleaseFile(ADXSTM stm) {
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFileNw(stm);

    while (stm->unk49 != 0) {
        ADXT_ExecFsSvr();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_StopNw();                                  /* extern */

void ADXSTM_ReleaseFileNw(ADXSTM stm) {
    ADXSTM_StopNw();
    SVM_Lock();
    
    if (stm->unk49 == 1) {
        stm->unk46 = 1;
    }

    stm->unk45 = 0;
    SVM_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTM_Reset(void) 
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 cvFsSeek(CVFS cvfs, Sint32 nsct, CVE_FS_SK sk_mode);                    
Sint32 cvFsTell(CVFS cvfs);                        

// 100% matching!
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 ofst) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    cvFsSeek(stmf->fp, stmf->fofst + ofst, CVE_FS_SK_SET);
    
    return cvFsTell(stmf->fp) - stmf->fofst;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 arg1) {
    stm->unk58 = arg1;

    if (stm->unk14 < arg1) {
        stm->unk58 = stm->unk14;
    }
    
    return stm->unk58;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSTM_SetBufSize(ADXSTM stm, Sint32 min, Sint32 max)
{
    ADXSTMF stmf;

    stmf = stm;
    
    stmf->minsize = min;
    stmf->maxsize = max;
    
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXSTM_SetBufSize(ADXSTM stm, Sint32 arg1, Sint32 arg2) {
    stm->unk1C = arg1;
    stm->unk18 = arg2;
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTM_SetEos(ADXSTM stm, Sint32 esct)
{
    ADXSTMF stmf;

    stmf = stm;

    if (esct >= 0)
    {
        stmf->esct = esct;
    }
    else 
    {
        stmf->esct = (stmf->fsize + 2047) / 2048;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_SetEos(ADXSTM stm, s32 eos) {
    if (eos >= 0) {
        stm->unk30 = eos;
    } else {
        stm->unk30 = stm->unk14;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 ofst);

// 100% matching!
void ADXSTM_SetOfst(ADXSTM stm, Sint32 ofst) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    stmf->fofst = ofst;
    
    ADXSTM_Seek(stm, 0);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTM_SetRdSct(ADXSTM stm, Sint32 nsct) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    stmf->fsize = nsct * 2048;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSTM_SetReqRdSize(ADXSTM stm, Sint32 sct) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    stmf->rdsct = sct;
    
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSTM_SetSj(ADXSTM stm, SJ sj)
{
    ADXSTMF stmf;

    stmf = stm;
    
    stmf->sj = sj;
    
    stmf->minsize = stmf->maxsize = SJ_GetNumData(sj, 0);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_SetSj(ADXSTM stm, SJ sj) {
    stm->unk4 = sj;
    ADXCRS_Lock();
    stm->unk40 = SJ_GetNumData(sj, 0) + SJ_GetNumData(sj, 1);
    ADXCRS_Unlock();
    stm->unk18 = stm->unk40;
    stm->unk1C = stm->unk40;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSTM_Tell(ADXSTM stm);                            

// 100% matching!
Sint32 ADXSTM_Start(ADXSTM stm) 
{
    ADXSTMF stmf;

    stmf = stm;
    
    if (stmf->fsize == 0) 
    {
        stmf->stat = 3;
        
        stmf->stpos = 0;
        
        stmf->tbyte = 0;
    } 
    else
    {
        stmf->tbyte = 0;
        
        stmf->stat = 2;
        
        stmf->stpos = ADXSTM_Tell(stm);
        
        stmf->errcnt = 0;
    }
    
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void adxstm_start_sub(ADXSTM_OBJ*);                    /* extern */

Sint32 ADXSTM_Start(ADXSTM stm) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->unk5C = 0xFFFFF;
    ADXCRS_Unlock();
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void adxstm_start_sub(ADXSTM_OBJ*);                    /* extern */

Sint32 ADXSTM_Start2(ADXSTM stm, Sint32 arg1) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->unk5C = arg1;
    ADXCRS_Unlock();
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXCRS_Lock(void);                          
void ADXCRS_Unlock(void);         
void cvFsStopTr(CVFS cvfs);                             

// 100% matching!
void ADXSTM_Stop(ADXSTM stm) 
{
    ADXSTMF stmf;

    stmf = stm;

    ADXCRS_Lock();
    
    if ((stmf->rdflg == 1) && (stmf->fp != NULL)) 
    {
        cvFsStopTr(stmf->fp);
        
        stmf->rdflg = 0;
    }
    
    ADXCRS_Unlock();
    
    stmf->stat = 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_StopNw();                                  /* extern */
void ADXT_ExecFsSvr();                                 /* extern */

void ADXSTM_Stop(ADXSTM stm) {
    ADXSTM_StopNw();

    do {
        ADXT_ExecFsSvr();
    } while (stm->stat != 1 || stm->unk24 != 0);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_StopNw(ADXSTM stm) {
    SVM_Lock();
    
    if (stm->stat == 2 && stm->unk2 == 1) {
        stm->unk48 = 1;

        if (stm->unk47 == 1) {
            stm->unk47 = 0;
        }
    } else {
        stm->stat = 1;
    }

    SVM_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 cvFsTell(CVFS cvfs);                               

// 100% matching!
Sint32 ADXSTM_Tell(ADXSTM stm)
{
    ADXSTMF stmf;

    stmf = stm;

    if (stmf->fp != NULL) 
    {
        return cvFsTell(stmf->fp) - stmf->fofst;
    }
    
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXSTM_Tell(ADXSTM stm) {
    if (stm->unk8 == 0) {
        return 0;
    }

    return stm->unk58;
}
