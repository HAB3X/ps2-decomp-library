/* adxt: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXT_DestroyAll(void);                            

// 100% matching! 
void ADXT_CloseAllHandles(void)
{
    ADXT_DestroyAll();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
static Sint32 adxt_vsync_svr_flag;

// 100% matching!
void ADXT_ConfigVsyncSvr(Sint32 vsync_svr_flag)
{
    adxt_vsync_svr_flag = vsync_svr_flag;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 adxt_vsync_svr_flag;

void ADXT_ConfigVsyncSvr(s32 flag) {
    adxt_vsync_svr_flag = flag;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern ADXRNA ADXRNA_Create(SJ*, int);         
extern ADXSJD ADXSJD_Create(SJ, int, SJ*);       
extern void* LSC_Create(SJ);                       
extern void LSC_SetStmHndl(void*, ADXSTM);
extern ADX_TALK adxt_obj[ADXT_MAX_OBJ];

ADXT ADXT_Create(int maxnch, void* work, int worksize) 
{
    ADXT adxt;
    int i;
    int ix;
    int aligned_work;
    int size;
    int ibuf_len;

    aligned_work = ((unsigned int)work + 0x40 - 1) & ~(0x40 - 1);
    size = worksize - (aligned_work - (unsigned int)work);

    for (ix = 0; ix < ADXT_MAX_OBJ; ix++) {
        if (!adxt_obj[ix].used) {
            break;
        }
    }
    
    if (ix == ADXT_MAX_OBJ) {
        return NULL;
    }
    
    adxt = &adxt_obj[ix];
    memset(adxt, 0, sizeof(ADX_TALK));

    adxt->maxnch = maxnch;
    adxt->ibuf = (Sint8*)(aligned_work + ADXT_CALC_OBUFSIZE(maxnch));
    adxt->obuf = (short* ) aligned_work;
    
    adxt->ibufxlen = ADXT_IBUF_XLEN;
    adxt->obufsize = ADXT_OBUF_SIZE;
    adxt->obufdist = ADXT_OBUF_DIST;
   
    ibuf_len = size - ADXT_CALC_OBUFSIZE(maxnch) - 0x24;
    adxt->ibuflen = ((unsigned int)ibuf_len >> 0xB) * 2048;

    adxt->sji = NULL;
    // adxt->unkB0 = adxt->ibuf + (adxt->ibuflen + adxt->ibufxlen);
    adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibuflen, adxt->ibufxlen);

    if (adxt->sjf == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] = SJRBF_Create((char* )(adxt->obuf + adxt->obufdist * i), adxt->obufsize * 2, (adxt->obufdist - adxt->obufsize) * 2);

        if (adxt->sjo[i] == NULL) {
            ADXT_Destroy(adxt);
            return NULL;
        }
    }

    adxt->sjd = ADXSJD_Create(adxt->sjf, maxnch, adxt->sjo);

    if (adxt->sjd == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    adxt->rna = ADXRNA_Create(adxt->sjo, maxnch);

    if (adxt->rna == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    adxt->lsc = LSC_Create(adxt->sjf);

    if (adxt->lsc == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    adxt->maxsct = adxt->ibuflen / 0x800;
    adxt->svrfreq = 0x3c;
    adxt->minsct = adxt->maxsct * 1.23456789; // put real number here
    adxt->outvol = 0;
    
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = ADXT_PAN_AUTO;
    }

    adxt->lpflg = 1;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = 1;
    adxt->pause_flag = 0;
    adxt->time_ofst = 0;
    adxt->lnkflg = 1;
    adxt->used = 1;
    
    
    return adxt;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
ADXRNA ADXRNA_Create(SJ*, s32);                 /* extern */
ADXSJD ADXSJD_Create(SJ, s32, SJ*);        /* extern */
void* LSC_Create(SJ);                          /* extern */
void LSC_SetStmHndl(void*, ADXSTM);                     /* extern */
extern s32 adxt_def_svrfreq;
extern ADX_TALK adxt_obj[ADXT_MAX_OBJ];

ADXT ADXT_Create(s32 maxnch, void* work, s32 worksize) {
    ADXT adxt;
    s32 _maxnch;
    s32 i;
    s32 ix;
    s32 aligned_work;
    s32 size;
    s32 ibuf_len;

    aligned_work = ((u32)work + 0x40 - 1) & ~(0x40 - 1);
    size = worksize - (aligned_work - (u32)work);

    if ((maxnch < 0) || (work == NULL) || (worksize < 0)) {
        ADXERR_CallErrFunc1("E02080804 ADXT_Create: parameter error");
        return NULL;
    }
    
    _maxnch = (maxnch != 4) ? maxnch : 1;

    for (ix = 0; ix < ADXT_MAX_OBJ; ix++) {
        if (!adxt_obj[ix].used) {
            break;
        }
    }
    
    if (ix == ADXT_MAX_OBJ) {
        return NULL;
    }
    
    adxt = &adxt_obj[ix];
    memset(adxt, 0, sizeof(ADX_TALK));

    adxt->maxnch = _maxnch;
    adxt->ibuf = (Sint8*)(aligned_work + ADXT_CALC_OBUFSIZE(_maxnch));
    adxt->obuf = (s16* ) aligned_work;
    adxt->obufsize = ADXT_OBUF_SIZE;
    adxt->obufdist = ADXT_OBUF_DIST;
    adxt->ibufxlen = ADXT_IBUF_XLEN;
    ibuf_len = size - ADXT_CALC_OBUFSIZE(_maxnch) - 0x124;
    adxt->ibuflen = ibuf_len / 0x800 * 0x800;

    adxt->sji = NULL;
    adxt->unkB0 = adxt->ibuf + (adxt->ibuflen + adxt->ibufxlen);
    adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibuflen, adxt->ibufxlen);

    if (adxt->sjf == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    
    adxt->stm = ADXSTM_Create((s32) adxt->sjf, 0);

    if (adxt->stm == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    for (i = 0; i < _maxnch; i++) {
        adxt->sjo[i] = SJRBF_Create((s8* )(adxt->obuf + adxt->obufdist * i), adxt->obufsize * 2, (adxt->obufdist - adxt->obufsize) * 2);

        if (adxt->sjo[i] == NULL) {
            ADXT_Destroy(adxt);
            return NULL;
        }
    }

    adxt->sjd = ADXSJD_Create(adxt->sjf, _maxnch, adxt->sjo);

    if (adxt->sjd == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    adxt->rna = ADXRNA_Create(adxt->sjo, _maxnch);

    if (adxt->rna == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    adxt->lsc = LSC_Create(adxt->sjf);

    if (adxt->lsc == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }

    LSC_SetStmHndl(adxt->lsc, adxt->stm);
    ADXCRS_Lock();
    
    adxt->outvol = 0;
    adxt->maxsct = adxt->ibuflen / 0x800;
    adxt->svrfreq = adxt_def_svrfreq;
    adxt->minsct = (adxt->maxsct << 16 >> 16) * 0.85f;
    
    for (i = 0; i < _maxnch; i++) {
        adxt->outpan[i] = ADXT_PAN_AUTO;
    }
    
    adxt->unk46 = 0;
    adxt->lpflg = 1;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = 1;
    adxt->pause_flag = 0;
    adxt->time_ofst = 0;
    ADXT_SetLnkSw(adxt, 0);
    adxt->used = 1;
    ADXCRS_Unlock();
    return adxt;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXT_Stop(ADXT adxt);    
void ADXCRS_Lock(void);                                 
void ADXCRS_Unlock(void);        
void ADXSTM_Close(ADXSTM stm);
void ADXAMP_Destroy(ADXAMP amp);
void ADXRNA_Destroy(ADXRNA rna);                          
void ADXSJD_Destroy(ADXSJD sjd);                      
void LSC_Destroy(LSC lsc);                                 

// 100% matching!
void ADXT_Destroy(ADXT adxt)
{
    Sint32 i;

    if (adxt != NULL)
    {
        if (adxt->used == TRUE) 
        {
            ADXT_Stop(adxt);
        }
    
        if (adxt->rna != NULL) 
        {
            ADXRNA_Destroy(adxt->rna);
        }
    
        if (adxt->sjd != NULL) 
        {
            ADXSJD_Destroy(adxt->sjd);
        }
    
        if (adxt->stm != NULL) 
        {
            ADXSTM_Close(adxt->stm);
        }
    
        ADXCRS_Lock();
    
        if (adxt->lsc != NULL)
        {
            LSC_Destroy(adxt->lsc);
        }
    
        if (adxt->sjf != NULL) 
        {
            adxt->sjf->vtbl->Destroy(adxt->sjf);
        }
    
        for (i = 0; i < adxt->maxnch; i++) 
        {
            if (adxt->sjo[i] != NULL) 
            {
                adxt->sjo[i]->vtbl->Destroy(adxt->sjo[i]);
            }
    
            if (adxt->ampsji[i] != NULL) 
            {
                adxt->ampsji[i]->vtbl->Destroy(adxt->ampsji[i]);
            }
    
            if (adxt->ampsjo[i] != NULL) 
            {
                adxt->ampsjo[i]->vtbl->Destroy(adxt->ampsjo[i]);
            }
        }
        
        if (adxt->amp != NULL) 
        {
            ADXAMP_Destroy(adxt->amp);
        }
    
        *adxt = (ADX_TALK){ 0 };
        
        adxt->used = FALSE;
    
        ADXCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXAMP_Destroy(void*);                            /* extern */
void ADXRNA_Destroy(void*);                            /* extern */
void ADXSJD_Destroy(void*);                            /* extern */
void ADXSTM_EntryEosFunc(void*, s32, s32);                 /* extern */
void LSC_Destroy(void*);                               /* extern */
void adxt_detach_ac3(ADX_TALK*);                       /* extern */
void adxt_detach_ahx(ADXT);                                /* extern */
void adxt_detach_pl2(ADX_TALK*);                       /* extern */

void ADXT_Destroy(ADXT adxt) {
    Sint32 i;
    ADXRNA rna;
    ADXSJD sjd;
    ADXSTM stm;
    ADXLSC lsc;
    SJ sjf;
    void *amp;
    SJ sj;
    SJ ampsj;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080805 ADXT_Destroy: parameter error");
        return;
    }

    adxt_detach_ahx(adxt);
    adxt_detach_ac3(adxt);
    adxt_detach_pl2(adxt);

    if (adxt->used == 1) {
        ADXT_Stop(adxt);
    }

    rna = adxt->rna;
    
    if (rna != NULL) {
        adxt->rna = NULL;
        ADXRNA_Destroy(rna);
    }

    sjd = adxt->sjd;

    if (sjd != NULL) {
        adxt->sjd = NULL;
        ADXSJD_Destroy(sjd);
    }

    stm = adxt->stm;

    if (stm != NULL) {
        adxt->stm = NULL;
        ADXSTM_EntryEosFunc(stm, 0, 0);
        ADXSTM_Destroy(stm);
    }

    lsc = adxt->lsc;

    if (lsc != NULL) {
        adxt->lsc = NULL;
        LSC_Destroy(lsc);
    }

    ADXCRS_Lock();

    sjf = adxt->sjf;

    if (sjf != NULL) {
        adxt->sjf = NULL;
        SJ_Destroy(sjf);
    }

    for (i = 0; i < adxt->maxnch; i++) {
        sj = adxt->sjo[i];

        if (sj != NULL) {
            adxt->sjo[i] = NULL;
            SJ_Destroy(sj);
        }

        ampsj = adxt->ampsji[i];

        if (ampsj != NULL) {
            adxt->ampsji[i] = NULL;
            SJ_Destroy(ampsj);
        }

        ampsj = adxt->ampsjo[i];

        if (ampsj != NULL) {
            adxt->ampsjo[i] = NULL;
            SJ_Destroy(ampsj);
        }
    }
    
    amp = adxt->amp;

    if (amp != NULL) {
        adxt->amp = NULL;
        ADXAMP_Destroy(amp);
    }

    memset(adxt, 0, sizeof(ADX_TALK));
    adxt->used = 0;

    ADXCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXRNA_DiscardData(ADXRNA rna, Sint32 nsmpl);             
void ADXRNA_GetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale);            
void ADXT_ExecServer(void);                  
static Sint32 adxt_time_unit;
static Uint32 adxt_vsync_cnt;

// 100% matching! 
Sint32 ADXT_DiscardSmpl(ADXT adxt, Sint32 nsmpl)
{
    Sint32 nd;
	Sint32 ncount;
	Sint32 tscale;

    if (adxt->pause_flag == 0)
    {
        return 0;
    }
    
    nd = ADXRNA_DiscardData(adxt->rna, nsmpl);
    
    ADXT_ExecServer();
    
    ADXRNA_GetTime(adxt->rna, &ncount, &tscale);
    
    adxt->svcnt = adxt_vsync_cnt;
    
    adxt->tvofst = (Sint32)(((float)ncount / tscale) * adxt_time_unit);
    
    return nd;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXERR_EntryErrFunc(void (*func)(), void *obj);           

// 100% matching! 
void ADXT_EntryErrFunc(void (*func)(), void *obj)
{
    ADXERR_EntryErrFunc(func, obj);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXSJD_EntryFltFunc(ADXSJD sjd, void (*f)(), void *obj);              

// 100% matching! 
void ADXT_EntryFltFunc(ADXT adxt, void (*f)(), void *obj)
{
    ADXSJD_EntryFltFunc(adxt->sjd, f, obj);
}

// cc: ee-gcc2.96 -g2 -O2
void ADXERR_CallErrFunc2(s8*, s8*);                     /* extern */
s32 LSC_EntryFname(void *);                          /* extern */

void ADXT_EntryFname(ADX_TALK* adxt, s8* fname) {
    void* lsc = adxt->lsc;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080848 ADXT_EntryFname: parameter error");
        return;
    }

    if (LSC_EntryFname(lsc) < 0) {
        ADXERR_CallErrFunc2("E0010601:Can't entry file\n", fname);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSTM_GetStat(ADXSTM stm);     

// 100% matching!
void ADXT_ExecErrChkPS2(ADXT adxt)  
{
    if ((adxt->stm != NULL) && (ADXSTM_GetStat(adxt->stm) == 4)) 
    {
        adxt->ercode = ADXT_ERR_SHRTBUF;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern void ADXF_ExecServer(void);                          
extern void ADXSTM_ExecServer(void);                          
extern void cvFsExecServer(void);                               

// 100% matching!
void ADXT_ExecFsSvr(void)
{
    cvFsExecServer();
    ADXF_ExecServer();
    ADXSTM_ExecServer();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXCRS_Lock();                                    /* extern */
void ADXCRS_Unlock();                                  /* extern */
void ADXF_ExecServer();                                /* extern */
void ADXSTM_ExecServer();                              /* extern */
void SRD_ExecServer();                                 /* extern */
void cvFsExecServer();                                 /* extern */
extern s32 adxt_fssvr_enter_cnt;

void ADXT_ExecFsSvr() {
    ADXCRS_Lock();

    if (adxt_fssvr_enter_cnt != 0) {
        ADXCRS_Unlock();
        return;
    }

    adxt_fssvr_enter_cnt = 1;
    ADXCRS_Unlock();
    ADXSTM_ExecServer();
    adxt_fssvr_enter_cnt = 2;
    cvFsExecServer();
    adxt_fssvr_enter_cnt = 3;
    SRD_ExecServer();
    adxt_fssvr_enter_cnt = 4;
    cvFsExecServer();
    adxt_fssvr_enter_cnt = 5;
    ADXSTM_ExecServer();
    adxt_fssvr_enter_cnt = 6;
    ADXF_ExecServer();
    adxt_fssvr_enter_cnt = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXT_ExecErrChkPS2(ADXT adxt);               
void adxt_stat_decend(ADXT adxt);                      
void adxt_stat_decinfo(ADXT adxt);                  
void adxt_stat_playend(ADXT adxt);               
void adxt_stat_playing(ADXT adxt);             
void adxt_stat_prep(ADXT adxt);                      

// 100% matching!
void ADXT_ExecHndl(ADXT adxt)
{
    if (adxt->stat == ADXT_STAT_PLAYING) 
    {
        adxt_stat_playing(adxt);
    }
    else if (adxt->stat == ADXT_STAT_DECINFO) 
    {
        adxt_stat_decinfo(adxt);
    }
    else if (adxt->stat == ADXT_STAT_PREP) 
    {
        adxt_stat_prep(adxt);
    } 
    else if (adxt->stat == ADXT_STAT_DECEND) 
    {
        adxt_stat_decend(adxt);
    } 
    else if (adxt->stat == ADXT_STAT_PLAYEND)
    {
        adxt_stat_playend(adxt);
    }
    
    ADXT_ExecErrChkPS2(adxt);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXERR_CallErrFunc1(char *);                          
void ADXT_ExecRdCompChk(ADX_TALK*);                    
void ADXT_ExecRdErrChk(ADX_TALK*);                     
void adxt_stat_decend() {}                            
void adxt_stat_decinfo() {}
void adxt_stat_playing() {}                             
void adxt_stat_prep() {}

void ADXT_ExecHndl(ADXT adxt) {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080842 ADXT_ExecHndl: parameter error");
        return;
    }

    if (adxt->stat == 3) {
        adxt_stat_playing();
    } else if (adxt->stat == 1) {
        adxt_stat_decinfo();
    } else if (adxt->stat == 2) {
        adxt_stat_prep();
    } else if (adxt->stat == 4) {
        adxt_stat_decend();
    } else if (adxt->stat == 5) {
        adxt_stat_playend();
    }
    
    ADXT_ExecRdCompChk(adxt);
    ADXT_ExecRdErrChk(adxt);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXRNA_ExecServer(void);                  
void ADXSJD_ExecServer(void);                     
void LSC_ExecServer(void);     
void ADXT_ExecHndl(ADXT adxt);      
static ADX_TALK adxt_obj[ADXT_MAX_OBJ] = { 0 };
static Uint32 adxt_svrcnt;
static Uint32 adxt_svrcnt_sjd;
static Uint32 adxt_svrcnt_rna;
static Uint32 adxt_svrcnt_hndl;

// 100% matching!
void ADXT_ExecServer(void) 
{
    ADXT adxt;
    Sint32 no;

    ADXSJD_ExecServer();
    
    adxt_svrcnt_sjd = 0;
    
    ADXRNA_ExecServer();
    
    adxt_svrcnt_rna = 0;
    
    for (no = 0; no < ADXT_MAX_OBJ; no++)
    {
        adxt = &adxt_obj[no];
        
        if (adxt->used == TRUE) 
        {
            ADXT_ExecHndl(adxt);
        }
    }
    
    LSC_ExecServer();
    
    adxt_svrcnt_hndl = 0;
    
    adxt_svrcnt = 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXRNA_ExecServer();                              /* extern */
void ADXSJD_ExecServer();                              /* extern */

void ADXT_ExecServer() {
    Sint32 i;

    ADXCRS_Lock();
    
    if (adxt_tsvr_enter_cnt != 0) {
        ADXCRS_Unlock();
        return;
    }

    adxt_tsvr_enter_cnt = 1;
    ADXCRS_Unlock();

    ADXCRS_Lock();
    ADXSJD_ExecServer();
    adxt_tsvr_enter_cnt = 2;


    for (i = 0; i < ADXT_MAX_OBJ; i++) {
        if (adxt_obj[i].used == 1) {
            ADXT_ExecHndl(&adxt_obj[i]);
        }
    }
    
    adxt_tsvr_enter_cnt = 3;
    ADXRNA_ExecServer();
    adxt_tsvr_enter_cnt = 0;
    ADXCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXCRS_Lock(void);                                    
void ADXCRS_Unlock(void);         
void ADXF_Finish(void);    
void SJUNI_Finish(void);    
void SJRBF_Finish(void);
void SJMEM_Finish(void);         
void ADXERR_Finish(void);                                  
void ADXRNA_Finish(void);                                  
void ADXSJD_Finish(void);                                  
void ADXSTM_Finish(void);                                  
void LSC_Finish(void);                                     
static Sint32 adxt_init_cnt;

// 100% matching! 
void ADXT_Finish(void) 
{
    adxt_init_cnt--;
    
    if (adxt_init_cnt == 0) 
    {
        ADXCRS_Lock();
        
        LSC_Finish();
        
        ADXCRS_Unlock();
        
        ADXRNA_Finish();
        
        ADXCRS_Lock();
        
        ADXF_Finish();
        ADXSJD_Finish();
        ADXSTM_Finish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
        
        ADXCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_DelCbSvr(s32, s32);                             /* extern */
extern s32 dtx_send_sw;

void ADXT_Finish() {
    if (--adxt_init_cnt == 0) {
        dtx_send_sw = 0;
        ADXRNA_Finish();
        ADXF_Finish();
        ADXSTM_Finish();
        LSC_Finish();
        ADXCRS_Lock();
        SVM_DelCbSvr(2, 1);
        SVM_DelCbSvr(4, adxt_svr_fs_id);
        SVM_DelCbSvr(5, adxt_svr_main_id);
        SVM_Finish();
        ADXSJD_Finish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
        ADXCRS_Unlock();
        dtx_send_sw = 1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// extern void ADXSJD_GetDecNumSmpl(int);                      

Sint32 ADXT_GetDecNumSmpl(ADXT adxt)
{
    return ADXSJD_GetDecNumSmpl(adxt->sjd);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSJD_GetDecNumSmpl(ADXSJD sjd);                      

// 100% matching! 
Sint32 ADXT_GetDecNumSmpl(ADXT adxt)
{
    return ADXSJD_GetDecNumSmpl(adxt->sjd);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 ADXT_GetErrCode(ADXT adxt)
{
    return adxt->ercode;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSJD_GetFmtBps(ADXSJD sjd);    

// 100% matching! 
Sint32 ADXT_GetFmtBps(ADXT adxt)
{
    if (adxt->stat >= ADXT_STAT_PREP) 
    {
        return ADXSJD_GetFmtBps(adxt->sjd);
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSJD_GetHdrLen(ADXSJD sjd);             

// 100% matching! 
Sint32 ADXT_GetHdrLen(ADXT adxt)
{
    if (adxt->stat >= ADXT_STAT_PREP)
    {
        return ADXSJD_GetHdrLen(adxt->sjd);
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXT_GetNumChan(ADXT adxt);                 
Sint32 ADXT_GetSfreq(ADXT adxt);                     
Sint32 ADXT_GetStat(ADXT adxt);                      

float ADXT_GetIbufRemainTime(ADXT adxt) 
{
    /* s0 16 */ Sint32 nbyte;
	/* s1 17 */ Sint32 nch;
	/* f1 39 */ float sfreq;
	/* f20 58 */ float time;
    
    time = 0.0f;
    if (ADXT_GetStat(adxt) >= 2) 
    {
        if (adxt->sji != NULL) 
        {
            nbyte = SJ_GetNumData(adxt->sji, 1);
            nch = ADXT_GetNumChan(adxt);
            sfreq = ADXT_GetSfreq(adxt);
            time = ((int)(nbyte / (18 * nch)) * 32) / sfreq;
        }
    }
    
    return time;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 ADXT_GetLnkSw(ADXT adxt)
{
    return adxt->lnkflg;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSJD_GetNumChan(ADXSJD sjd);            

// 100% matching! 
Sint32 ADXT_GetNumChan(ADXT adxt)
{
    if (adxt->stat >= ADXT_STAT_PREP) 
    {
        return ADXSJD_GetNumChan(adxt->sjd);
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);           

// 100% matching! 
Sint32 ADXT_GetNumSmpl(ADXT adxt)
{
    if (adxt->stat >= ADXT_STAT_PREP) 
    {
        return ADXSJD_GetTotalNumSmpl(adxt->sjd);
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 ADXT_GetOutVol(ADXT adxt) 
{
    return adxt->outvol;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXSJD_GetSfreq(ADXSJD sjd);                  

// 100% matching! 
Sint32 ADXT_GetSfreq(ADXT adxt) 
{
    if (adxt->stat >= ADXT_STAT_PREP) 
    {
        return ADXSJD_GetSfreq(adxt->sjd);
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
// 100% matching!
Sint32 ADXT_GetStat(ADXT adxt)
{
    return adxt->stat;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXT_GetStat(ADXT adxt) {
    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080814 ADXT_GetStat: parameter error");
        return -1;
    }

    return adxt->stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXRNA_GetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale);               
Sint32 ADXSJD_GetOutBps(ADXSJD sjd);                        
Sint32 ADXSJD_GetSfreq(ADXSJD sjd);                  
Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);              
void ADXT_GetTimeSfreq2(ADXT adxt, Sint32 *ncount, Sint32 *tscale);           
static float adxt_diff_av;
static Sint32 adxt_time_mode;
static Sint32 adxt_time_unit;
static Uint32 adxt_vsync_cnt;

// 100% matching! 
void ADXT_GetTime(ADXT adxt, Sint32 *ncount, Sint32 *tscale)
{
    Sint32 ncount0;
	Sint32 tscale0;
	Sint32 tmode;
    
    tmode = adxt_time_mode;
    
    if (tmode == 0) 
    {
        ADXT_GetTimeSfreq2(adxt, ncount, tscale);
        return;
    }

    adxt_diff_av = 0;

    if ((adxt->stat == ADXT_STAT_PLAYING) || (adxt->stat == ADXT_STAT_DECEND)) 
    {
        if (adxt->pause_flag == 0) 
        {
            *ncount = ((adxt_vsync_cnt - adxt->svcnt) * 100) + adxt->tvofst;
        }
        else 
        {
            *ncount = adxt->tvofst;
        }

        ADXT_GetTimeSfreq2(adxt, &ncount0, &tscale0);
        
        adxt_diff_av = (((float)ncount0 / tscale0) - ((float)*ncount / adxt_time_unit)) * 1000.0f;

        if ((adxt_diff_av > 60.0f) || (adxt_diff_av < -60.0f)) 
        {
            ADXRNA_GetTime(adxt->rna, &ncount0, &tscale0);

            adxt->tvofst = (Sint32)(((float)ncount0 / tscale0) * adxt_time_unit);
            
            adxt->svcnt = adxt_vsync_cnt;
        }
    }
    else if (adxt->stat == ADXT_STAT_PLAYEND) 
    {
        ncount0 = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        
        tscale0 = ADXSJD_GetSfreq(adxt->sjd);
        
        ncount0 *= 16 / ADXSJD_GetOutBps(adxt->sjd);
        
        *ncount = ((float)ncount0 / tscale0) * adxt_time_unit;
        
        *ncount += adxt->tvofst + 1;
    }
    else 
    {
        *ncount = 0;
    }

    *ncount += adxt->time_ofst;

    *tscale = adxt_time_unit;
}

// cc: ee-gcc2.96 -O2 -g2 -G0
s32 ADXSJD_GetOutBps(void*);                        /* extern */
s32 ADXSJD_GetSfreq(void*);                         /* extern */
s32 ADXSJD_GetTotalNumSmpl(void*);                  /* extern */
void adxt_time_adjust_trap();                          /* extern */
extern f32 adxt_diff_av;
extern s32 adxt_time_adjust_sw;
extern s32 adxt_time_mode;
extern s32 adxt_time_unit;
extern s32 adxt_vsync_cnt;

void ADXT_GetTime(ADX_TALK* adxt, s32* ncount, s32* tscale) {
    s32 sp0;
    s32 sp4;
    s32 var_v0;
    s32 temp_s1;
    u8 stat;
    s32 temp;

    if ((adxt == NULL) || (ncount == NULL) || (tscale == NULL)) {
        ADXERR_CallErrFunc1("E02080815 ADXT_GetTime: parameter error");
        return;
    }
    
    if (adxt_time_mode == 0) {
        ADXT_GetTimeSfreq2(adxt, ncount, tscale);
        return;
    }

    adxt_diff_av = 0.0f;
    stat = adxt->stat;

    if ((u32) (stat - 3) < 2) {
        if (adxt->pause_flag == 0) {
            *ncount = ((adxt_vsync_cnt - adxt->svcnt) * 0x64) + adxt->tvofst;
        } else {
            *ncount = adxt->tvofst;
        }

        ADXT_GetTimeSfreq2(adxt, &sp0, &sp4);
        adxt_diff_av = (((f32) sp0 / (f32) sp4) - ((f32) *ncount / (f32) adxt_time_unit)) * 1000.0f;

        if ((adxt_diff_av > 60.0f) || (adxt_diff_av < -60.0f)) {
            if (adxt_time_adjust_sw == 1) {
                temp_s1 = adxt_time_mode;
                adxt_time_mode = 0;
                ADXT_GetTime(adxt, &sp0, &sp4);
                adxt_time_mode = temp_s1;
                adxt_time_adjust_trap();
            }

            adxt->tvofst = (f32) sp0 / sp4 * adxt_time_unit;
            adxt->svcnt = adxt_vsync_cnt;
        }
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        sp0 = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        sp4 = ADXSJD_GetSfreq(adxt->sjd);
        sp0 *= (0x10 / ADXSJD_GetOutBps(adxt->sjd));
        *ncount = (f32)sp0 / sp4 * adxt_time_unit;
        temp = adxt->tvofst + 1;
        *ncount += temp;
    } else {
        *ncount = 0;
    }

    *ncount += adxt->time_ofst;
    *tscale = adxt_time_unit;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXRNA_GetNumData(ADXRNA rna);             
Sint32 ADXSJD_GetDecNumSmpl(ADXSJD sjd);              
Sint32 ADXSJD_GetOutBps(ADXSJD sjd);                   
Sint32 ADXSJD_GetSfreq(ADXSJD sjd);            
Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);

// 100% matching! 
void ADXT_GetTimeSfreq2(ADXT adxt, Sint32 *ncount, Sint32 *tscale)
{
    Sint32 nsmpl;
    
    if ((adxt->stat == ADXT_STAT_PLAYING) || (adxt->stat == ADXT_STAT_DECEND))
    {
        *tscale = ADXSJD_GetSfreq(adxt->sjd);

        nsmpl = ADXSJD_GetDecNumSmpl(adxt->sjd) - ADXRNA_GetNumData(adxt->rna);
        
        *ncount = nsmpl;
    } 
    else if (adxt->stat == ADXT_STAT_PLAYEND) 
    {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        
        *ncount *= 16 / ADXSJD_GetOutBps(adxt->sjd);
    } 
    else
    {
        *ncount = 0;
        
        *tscale = 1;
    }

    *ncount += adxt->time_ofst;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s32 ADXRNA_GetNumData(void*);                       /* extern */
s32 ADXSJD_GetDecNumSmpl(void*);                    /* extern */
s32 ADXSJD_GetOutBps(void*);                        /* extern */
s32 ADXSJD_GetSfreq(void*);                         /* extern */
s32 ADXSJD_GetTotalNumSmpl(void*);                  /* extern */

void ADXT_GetTimeSfreq2(ADXT adxt, s32* ncount, s32* tscale) {
    u8 stat = adxt->stat;

    if ((u32) (stat - 3) < 2) {
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount = (ADXSJD_GetDecNumSmpl(adxt->sjd) - (ADXRNA_GetNumData(adxt->rna) + ADXT_GetNumSmplObuf(adxt, 0))) + adxt->decofst;
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount *= (16 / ADXSJD_GetOutBps(adxt->sjd));
        *ncount += adxt->decofst;
    } else {
        *ncount = 0;
        *tscale = 1;
    }

    *ncount += adxt->time_ofst;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern void ADXCRS_Init(void);             
extern void ADXCRS_Lock(void);                     
extern void ADXCRS_Unlock(void);                           
extern void ADXERR_Init(void);                    
extern void ADXF_Init(void);                                    
extern void ADXRNA_Init(void);                               
extern void ADXSJD_Init(void);                        
extern void ADXSTM_Init(void);                                    
extern void LSC_Init(void);                                   
extern void SJMEM_Init(void);                      
extern void SJRBF_Init(void);                              
extern void SJUNI_Init(void);                                    
extern Sint32 adxt_init_cnt;
extern ADXT adxt_obj[];
extern Sint32 adxt_vsync_cnt;

void ADXT_Init(void) 
{
    if (adxt_init_cnt == 0) {
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();
        ADXRNA_Init();
        memset(&adxt_obj, 0, 0x520);
        LSC_Init();
        adxt_vsync_cnt = 0;
        ADXCRS_Unlock();
    }
    adxt_init_cnt = adxt_init_cnt + 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 dvCiLoadFpCache(const Sint8 *fls_fname, Sint8 *fpc_ptr, Sint32 fpc_size);         

// 100% matching!
Sint32 ADXT_LoadFpCacheDvd(ADXT_SPRM *sprm)
{
    Sint32 size;

    size = 0;
    
    if (sprm != NULL) 
    {
        size = dvCiLoadFpCache((Sint8*)sprm->fname, (Sint8*)sprm->fpc, sprm->size);
    }
    
    return size;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 htCiLoadFpCache(const Sint8 *fls_fname, Sint8 *fpc_ptr, Sint32 fpc_size);           

// 100% matching!
Sint32 ADXT_LoadFpCacheHost(ADXT_SPRM *sprm)
{
    Sint32 size;

    size = 0;
    
    if (sprm != NULL) 
    {
        size = htCiLoadFpCache((Sint8*)sprm->fname, (Sint8*)sprm->fpc, sprm->size);
    }
    
    return size;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXRNA_SetPlaySw(ADXRNA, Sint32);
extern s32 adxt_time_mode;
extern s32 adxt_time_unit;
extern s32 adxt_vsync_cnt;

void ADXT_Pause(ADXT adxt, Sint32 sw) {
    Sint32 ncount;
    Sint32 tscale;
    Sint32 time_mode_temp;
    Sint8 stat;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080846 ADXT_Pause: parameter error");
        return;
    }
    
    stat = adxt->stat;

    if (sw == adxt->pause_flag) {
        return;
    }

    ADXCRS_Lock();
    adxt->pause_flag = sw;
    
    if ((Uint8)(stat - 3) < 2) {
        if (sw == 1) {
            ADXRNA_SetPlaySw(adxt->rna, 0);
        } else {
            ADXRNA_SetPlaySw(adxt->rna, 1);
            adxt->svcnt = adxt_vsync_cnt;
        }

        time_mode_temp = adxt_time_mode;
        adxt_time_mode = 0;
        ADXT_GetTime(adxt, &ncount, &tscale);
        adxt_time_mode = time_mode_temp;
        adxt->tvofst = (Float32) ncount / tscale * adxt_time_unit;
    }

    ADXCRS_Unlock();
}

// cc: mwcps2-2.3.3-000906 -sdatathreshold 0 -O3,p -sym on
// 100% matching!
void ADXT_Pause(ADXT adxt, Sint32 sw)
{

}

// cc: ee-gcc2.96 -O2
void ADXT_ReleaseSeamless(ADXT adxt) {
    // Do nothing
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXT_Init(void);                      
static Sint32 adxt_init_cnt;

// 100% matching!
void ADXT_ResetLibrary(void)
{
    adxt_init_cnt = 0;
    
    ADXT_Init();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 adxt_init_cnt;

void ADXT_ResetLibrary() {
    adxt_init_cnt = 0;
    ADXT_Init();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXT_SetAutoRcvr(ADXT adxt, Sint32 rmode)
{
    adxt->autorcvr = rmode;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXT_SetLnkSw(ADXT adxt, Sint32 sw)
{
    adxt->lnkflg = sw;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXT_SetLnkSw(ADXT adxt, Sint32 sw) {
    ADXSJD sjd;

    adxt->lnkflg = sw;
    sjd = adxt->sjd;
    
    if (sjd != NULL) {
        ADXSJD_SetLnkSw(sjd, sw);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
extern Sint32 adxstmf_num_rtry;

// 100% matching!
void ADXT_SetNumRetry(Sint32 num) 
{
    adxstmf_num_rtry = num;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void htCiSetOpenMode(Sint32 mode);                            

// 100% matching!
void ADXT_SetOpMode(ADXT_SPRM *sprm) 
{
    htCiSetOpenMode(sprm->opmode);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
extern void ADXERR_CallErrFunc1(Char8* err_msg);                          
extern void ADXRNA_SetOutPan(ADXRNA adxrna, int, int);                             

// 100% matching!
void ADXT_SetOutPan(ADXT adxt, Sint32 ch, Sint32 pan)
{
    adxt->outpan[ch] = pan;
    
    if (ch < adxt->maxnch) {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    }
    else {
        ADXERR_CallErrFunc1("E8101208 ADXT_SetOutPan: parameter error");
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXERR_CallErrFunc1(const Sint8 *msg);                         
void ADXRNA_SetOutPan(ADXRNA rna, Sint32 chno, Sint32 pan);                            

// 100% matching!
void ADXT_SetOutPan(ADXT adxt, Sint32 ch, Sint32 pan)
{
    adxt->outpan[ch] = pan;
    
    if (ch < adxt->maxnch) 
    {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    }
    else 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E8101208 ADXT_SetOutPan: parameter error");
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADX_SetDecodeSteAsMonoSw(Sint32 flag);               

// 100% matching!
void ADXT_SetOutputMono(Sint32 flag)
{
    ADX_SetDecodeSteAsMonoSw(flag);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXT_SetOutputMono(Sint32 flag) {
    ADX_SetDecodeSteAsMonoSw(flag);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXT_SetPauseBuf(void) 
{
    return 16384;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void dvCiSetRdMode(Sint32 nrtry, Sint32 speed, Sint32 dtype);                 

// 100% matching!
void ADXT_SetRdMode(ADXT_SPRM *sprm)
{
    dvCiSetRdMode(sprm->nrtry, sprm->speed, sprm->dtype);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
void ADXT_SetReloadSct(ADXT adxt, Sint32 minsct)
{
    adxt->minsct = minsct;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXT_SetReloadTime(ADXT adxt, float time, Sint32 nch, Sint32 sfreq)
{
    int temp_v0;
    int temp_v1;
    int ch;

    ch = nch * 0x12;
    temp_v0 = ((int)(time * sfreq) / 32) * ch;
    temp_v1 = temp_v0 / 2048;
    adxt->minsct = ((temp_v1 < adxt->maxsct) ? temp_v1 : adxt->maxsct);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
void ADXT_SetReloadTime(ADXT adxt, float time, Sint32 nch, Sint32 sfreq)
{
    Sint32 nblk;
    Sint32 nsct;

    nblk = nch * 18;
    
    nsct = (((Sint32)(time * sfreq) / 32) * nblk) / 2048;
    
    adxt->minsct = (nsct < adxt->maxsct) ? nsct : adxt->maxsct;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
void ADXT_SetSvrFreq(ADXT adxt, Sint32 freq)
{
    adxt->svrfreq = freq;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
void ADXT_SetTimeOfst(ADXT adxt, Sint32 ofst)
{
    adxt->time_ofst = ofst;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void cvFsAddDev(const Sint8 *devname, CVF_FS_VTBLFN vtblfn, void *init_prm);                         
void cvFsEntryErrFunc(CVF_FS_ERRFN errfn, void *obj);                    
void cvFsSetDefDev(const Sint8 *devname);                             
Sint32 dvCiLoadFpCache(const Sint8 *fls_fname, Sint8 *fpc_ptr, Sint32 fpc_size);                
void dvCiSetRdMode(Sint32 nrtry, Sint32 speed, Sint32 dtype);                    
void adxt_err_dvd(void *obj, const char *msg, void *hndl);
void dvCiGetInterface(void);

// 100% matching!
void ADXT_SetupDvdFs(ADXT_SPRM *sprm) 
{
    cvFsEntryErrFunc((void*)adxt_err_dvd, NULL);
    
    cvFsAddDev((Sint8*)"CDV", (void*)dvCiGetInterface, NULL);
    
    cvFsSetDefDev((Sint8*)"CDV");
    
    if (sprm != NULL) 
    {
        dvCiLoadFpCache((Sint8*)sprm->fname, (Sint8*)sprm->fpc, sprm->size);
        
        dvCiSetRdMode(sprm->nrtry, sprm->speed, sprm->dtype);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void cvFsAddDev(const Sint8 *devname, CVF_FS_VTBLFN vtblfn, void *init_prm);                         
void cvFsEntryErrFunc(CVF_FS_ERRFN errfn, void *obj);                    
void cvFsSetDefDev(const Sint8 *devname);                                      
Sint32 htCiLoadFpCache(const Sint8 *fls_fname, Sint8 *fpc_ptr, Sint32 fpc_size);                
void htCiSetOpenMode(Sint32 mode);       
CVFS_IF htCiGetInterface();
void adxt_err_host(void *obj, const char *msg, void *hndl);

// 100% matching!
void ADXT_SetupHostFs(ADXT_SPRM *sprm)
{
    cvFsEntryErrFunc((void*)adxt_err_host, NULL);
    
    cvFsAddDev((Sint8*)"HST", (void*)htCiGetInterface, NULL);
    
    cvFsSetDefDev((Sint8*)"HST");
    
    if (sprm != NULL) 
    {
        htCiSetOpenMode(sprm->opmode);
        
        htCiLoadFpCache((Sint8*)sprm->fname, (Sint8*)sprm->fpc, sprm->size);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
static Sint32 adxstmf_nrml_num;
static Sint32 adxstmf_nrml_ofst;

// 100% matching!
void ADXT_SetupNrmlNumStm(Sint32 num)
{
    adxstmf_nrml_num = num;
    adxstmf_nrml_ofst = 40 - num;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 adxstmf_rtim_num;

// 100% matching!
void ADXT_SetupRtimeNumStm(Sint32 num)
{
    adxstmf_rtim_num = num;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXCRS_Lock(void);                      
void ADXCRS_Unlock(void);                          
void ADXERR_CallErrFunc2(const Sint8 *msg1, const Sint8 *msg2);           
void ADXERR_ItoA2(Sint32 val, Sint32 val2, Sint8 *str, Sint32 len);  
Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8 *fname, void **dir, Sint32 *ofst, Sint32 *fnsct);      
void ADXT_Stop(ADXT adxt);                                    
void adxt_start_stm(ADXT adxt);      
ADXSTM ADXSTM_OpenFileRangeExRt(const Sint8 *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj);  
       
// 100% matching! 
void ADXT_StartAfs(ADXT adxt, Sint32 patid, Sint32 fid)
{
    Sint32 ofst;
	Sint32 nsct;
	static Sint8 fname[256];
	void *dir;
	Sint8 msg[16];

    ADXT_Stop(adxt);
    
    ADXCRS_Lock();
    
    if (ADXF_GetFnameRangeEx(patid, fid, (Char8*)fname, &dir, &ofst, &nsct) == 0) 
    {
        adxt->stm = ADXSTM_OpenFileRangeExRt(fname, dir, ofst, nsct, adxt->sjf);
        
        if (adxt->stm == NULL) 
        {
            ADXCRS_Unlock();
            
            ADXERR_ItoA2(patid, fid, msg, sizeof(msg));
            ADXERR_CallErrFunc2((const Sint8*)"E8101202 ADXT_StartAfs: can't open ", msg);
        } 
        else 
        {
            adxt_start_stm(adxt);
            
            adxt->lnkflg = 0;
        }
    }
    
    ADXCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXT_StartAfs(ADXT adxt, Sint32 patid, Sint32 fid) {
    Char8 error[16];
    void* dir;
    Sint32 ofst;
    Sint32 fnsct;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080811 ADXT_StartAfs: parameter error");
        return;
    }
    
    ADXT_Stop(adxt);

    if (ADXF_GetFnameRangeEx(patid, fid, adxt->unkB0, &dir, &ofst, &fnsct) != 0) {
        return;
    }

    if (adxt->stm == NULL) {
        ADXERR_ItoA2(patid, fid, &error, 16);
        ADXERR_CallErrFunc2("E8101202 ADXT_StartAfs: can't open ", error);
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
        return;
    }

    adxt->stat = ADXT_STAT_DECINFO;
    adxt->padB4 = adxt->unkB0;
    adxt->padB8 = dir;
    adxt->padBC = ofst;
    adxt->padC0 = fnsct;
    adxt->unkAC = 1;
    adxt->pmode = 1;
    ADXT_SetLnkSw(adxt, 0);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXCRS_Lock(void);                            
void ADXCRS_Unlock(void);                           
void ADXT_Stop(ADXT adxt);                                 
void adxt_start_stm(ADXT adxt);         
void ADXERR_CallErrFunc2(const Sint8 *msg1, const Sint8 *msg2);      
ADXSTM ADXSTM_OpenFname(const Sint8 *fname, SJ sj);   

// 100% matching!
void ADXT_StartFname(ADXT adxt, Char8 *fname)
{
    ADXT_Stop(adxt);
    
    ADXCRS_Lock();
    
    adxt->stm = ADXSTM_OpenFname((Sint8*)fname, adxt->sjf);
    
    if (adxt->stm == NULL) 
    {
        ADXCRS_Unlock();
        
        ADXERR_CallErrFunc2((const Sint8*)"E8101205 ADXT_StartFname: can't open ", (Sint8*)fname);
    } 
    else 
    {
        adxt_start_stm(adxt);
        
        adxt->lnkflg = 0;
    }
    
    ADXCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXT_StartFname(ADXT adxt, Char8* fname) {
    if ((adxt == NULL) || (fname == NULL)) {
        ADXERR_CallErrFunc1("E02080807 ADXT_StartFname: parameter error");
        return;
    }
    
    ADXT_Stop(adxt);
    strcpy(adxt->unkB0, fname);
    adxt->padB4 = adxt->unkB0;
    adxt->padC0 = 0xFFFFF;
    adxt->padB8 = 0;
    adxt->padBC = 0;
    adxt->stat = 1;
    adxt->unkAC = 1;
    adxt->pmode = 0;
    ADXT_SetLnkSw(adxt, 0);
}

// cc: ee-gcc2.96 -O2 -g2
void LSC_SetLpFlg(void*, s32);                           /* extern */
void LSC_Stop(void*);                                  /* extern */

void ADXT_StartFnameLp(ADX_TALK* adxt, s8* fname) {
    void* lsc;

    if (adxt == NULL || fname == NULL) {
        ADXERR_CallErrFunc1("E02080852 ADXT_StartFnameLp: parameter error");
        return;
    }

    lsc = adxt->lsc;
    LSC_Stop(lsc);
    ADXT_EntryFname(adxt, fname);
    LSC_SetLpFlg(lsc, 1);
    ADXT_StartSeamless(adxt);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXT_StartMem2(ADXT adxt, void *adxdat, Sint32 datlen);                            

// 100% matching!
void ADXT_StartMem(ADXT adxt, void *adxdat)
{
    ADXT_StartMem2(adxt, adxdat, ADXT_MAX_DATASIZE);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXT_StartMem(ADXT adxt, void* adxdat) {
    ADXT_StartMem2(adxt, adxdat, 0x40000000);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXCRS_Lock(void);                              
void ADXCRS_Unlock(void);                              
void ADXT_Stop(ADXT adxt);      
void ADXERR_CallErrFunc1(const Sint8 *msg);    
SJ SJMEM_Create(Sint8 *data, Sint32 bsize);                            
void adxt_start_sj(ADXT adxt, SJ sj);                       

// 100% matching!
void ADXT_StartMem2(ADXT adxt, void *adxdat, Sint32 datlen)
{
    SJ sj;

    ADXT_Stop(adxt);
    
    ADXCRS_Lock();
    
    sj = SJMEM_Create(adxdat, datlen);
    
    if (sj == NULL) 
    {
        ADXCRS_Unlock();
        
        ADXERR_CallErrFunc1((const Sint8*)"E8101207: can't create sj (ADXT_StartMem)\n");
    } 
    else 
    {
        adxt_start_sj(adxt, sj);
        
        adxt->lnkflg = 0;
        
        adxt->pmode = ADXT_PMODE_MEM;
    }
    
    ADXCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXT_StartMem2(ADXT adxt, void* adxdat, s32 datlen) {
    SJ sj;

    if ((adxt == NULL) || (adxdat == NULL) || (datlen < 0)) {
        ADXERR_CallErrFunc1("E02080809 ADXT_StartMem2: parameter error");
        return;
    }

    ADXT_Stop(adxt);
    ADXCRS_Lock();

    sj = SJMEM_Create((Sint8*)adxdat, datlen);

    if (sj == NULL) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1("E8101207: can't create sj (ADXT_StartMem)\n");
        return;
    }

    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    ADXT_SetLnkSw(adxt, 0);
    ADXCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
extern void ADXCRS_Lock(void);                     
extern void ADXCRS_Unlock(void);                         
extern void ADXERR_CallErrFunc1(Char8* err_msg);             
extern void ADXT_Stop(ADXT adxt);                             
extern SJ SJMEM_Create(Sint8 *data, Sint32 bsize); 
extern void adxt_start_sj(ADXT adxt, SJ sj);

#define BSWAP_S32(_val) (Sint32)(((unsigned)_val >> 24) | (_val << 24) | (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00)))

void ADXT_StartMemIdx(ADXT adxt, void *acx, Sint32 no)
{
    SJ sj;

    ADXT_Stop(adxt);
    if ((no < BSWAP_S32(((Sint32*)acx)[1])) && (no >= 0))
    {
        ADXCRS_Lock();
        sj = SJMEM_Create(acx + BSWAP_S32((((Sint32*)acx + no * 2)[2])), 0x40000000);
        if (sj == 0) 
        {
            ADXCRS_Unlock();
            ADXERR_CallErrFunc1("E8101207: can't create sj (ADXT_StartMemIdx)");
        }
        else 
        {
            adxt_start_sj(adxt, sj);
            adxt->lnkflg = 0;
            adxt->pmode = 2;
        }
        
        ADXCRS_Unlock();
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
#define BSWAP_S32(_val) (Sint32)(((Uint32)_val >> 24) | (_val << 24) | (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00)))

void ADXCRS_Lock(void);                     
void ADXCRS_Unlock(void);                         
void ADXERR_CallErrFunc1(const Sint8 *msg);         
void ADXT_Stop(ADXT adxt);                             
SJ SJMEM_Create(Sint8 *data, Sint32 bsize); 
void adxt_start_sj(ADXT adxt, SJ sj);               

// 100% matching!
void ADXT_StartMemIdx(ADXT adxt, void *acx, Sint32 no)
{
    SJ sj;

    ADXT_Stop(adxt);
    
    if ((no < BSWAP_S32(((Sint32*)acx)[1])) && (no >= 0)) // TODO: simplify this line when GCC is added
    {
        ADXCRS_Lock();
        
        sj = SJMEM_Create((Sint8*)acx + BSWAP_S32(((Sint32*)acx + (no * 2))[2]), ADXT_MAX_DATASIZE); // this one too
        
        if (sj == NULL) 
        {
            ADXCRS_Unlock();
            
            ADXERR_CallErrFunc1((const Sint8*)"E8101207: can't create sj (ADXT_StartMemIdx)");
        }
        else 
        {
            adxt_start_sj(adxt, sj);
            
            adxt->lnkflg = 0;
            
            adxt->pmode = ADXT_PMODE_MEM;
        }
        
        ADXCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -g2
void ADXCRS_Lock();                                    /* extern */
void ADXCRS_Unlock();                                  /* extern */
void ADXT_StopWithoutLsc();                            /* extern */
void LSC_SetFlowLimit(void*, s32);                     /* extern */
void LSC_Start(void*);                                 /* extern */
void adxt_start_sj(ADX_TALK*, SJ_OBJ*);                /* extern */

void ADXT_StartSeamless(ADX_TALK* adxt) {
    SJ_OBJ* sj;
    void* lsc = adxt->lsc;

    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080850 ADXT_StartSeamless: parameter error");
        return;
    }

    ADXT_StopWithoutLsc();
    ADXCRS_Lock();
    adxt_start_sj(adxt, adxt->sjf);
    sj = adxt->sji;
    sj->vtbl->Reset(sj);
    adxt->pmode = 4;
    LSC_SetFlowLimit(lsc, adxt->minsct << 11);
    ADXCRS_Unlock();
    LSC_Start(lsc);
    ADXT_SetLnkSw(adxt, 1);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXCRS_Lock(void);                    
void ADXCRS_Unlock(void);           
void ADXT_Stop(ADXT adxt);     
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj);                    
void ADXSJD_Start(ADXSJD sjd);                      
static Uint32 adxt_vsync_cnt;

// 100% matching! 
void ADXT_StartSj(ADXT adxt, SJ sj)
{
    Sint32 i;

    ADXT_Stop(adxt);
    
    ADXCRS_Lock();

    for (i = 0; i < adxt->maxnch; i++) 
    {
        SJ_Reset(adxt->sjo[i]);
    }

    ADXSJD_SetInSj(adxt->sjd, sj);
    
    adxt->sji = sj;
    
    ADXSJD_Start(adxt->sjd);
    
    adxt->pmode = ADXT_PMODE_SJ;
    
    adxt->lpcnt = 0;
    
    adxt->tvofst = 0;
    
    adxt->stat = ADXT_STAT_DECINFO;
    
    adxt->lnkflg = 1;
    
    adxt->svcnt = adxt_vsync_cnt;
    
    ADXCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void LSC_Stop(LSC lsc);
void ADXT_StopWithoutLsc(ADXT adxt);               

// 100% matching! 
void ADXT_Stop(ADXT adxt)
{
    if (adxt->pmode == ADXT_PMODE_SLFILE) 
    {
        LSC_Stop(adxt->lsc);
        
        if (adxt->sji != NULL) 
        {
            SJ_Reset(adxt->sji);
        }
    }
    
    ADXT_StopWithoutLsc(adxt);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSJD_Stop(void*);                               /* extern */
// ? ADXSTM_ReleaseFileNw(void*);                      /* extern */
// ? ADXT_StopWithoutLsc(ADX_TALK*);                   /* extern */
// ? LSC_Stop(void*);                                  /* extern */
extern s8 D_0055B530;
extern void (*ac3stopfunc)(ADX_TALK*);

void ADXT_Stop(ADXT adxt) {
    ADXSTM stm;
    SJ sj;
    
    if (adxt == NULL) {
        ADXERR_CallErrFunc1("E02080813 ADXT_Stop: parameter error");
        return;
    }

    if (ac3stopfunc != NULL) {
        ADXSJD_Stop(adxt->sjd);
        ac3stopfunc(adxt);
    }

    stm = adxt->stm;

    if (stm != NULL) {
        ADXSTM_ReleaseFileNw(stm);
    }

    if (adxt->pmode == 4) {
        LSC_Stop(adxt->lsc);
        sj = adxt->sji;

        if (sj != NULL) {
            SJ_Reset(sj);
        }
    }

    ADXT_StopWithoutLsc(adxt);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// EE
int sceSifDmaStat(unsigned int id);
// CRI
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);                        
void ADXRNA_SetPlaySw(ADXRNA rna, Sint32 sw);       
void ADXRNA_SetTransSw(ADXRNA rna, Sint32 sw);              
void ADXSJD_Stop(ADXSJD sjd);                          
void ADXSTM_Close(ADXSTM stm);                         
void ADXSTM_Stop(ADXSTM stm);                     
Sint32 ADXT_GetNumChan(ADXT adxt);                   
void DTR_Stop(DTR dtr);                               
SJ PS2RNA_GetSjiop(PS2RNA rna, Sint32 chno);         
SJ PS2RNA_GetSjtmp(PS2RNA rna, Sint32 chno);             
void SJRMT_Reset(SJ sj);                            
void SJX_Reset(SJX sjx);                         

// 100% matching!
void ADXT_StopWithoutLsc(ADXT adxt)
{
    PS2RNA rna;
    SJ sjtmp;
    Sint32 nch;
    Sint32 i;

    ADXCRS_Lock();
    
    ADXRNA_SetTransSw(adxt->rna, 0);
    
    ADXSJD_Stop(adxt->sjd);
    
    if (adxt->stm != NULL) 
    {
        ADXSTM_Stop(adxt->stm);
        
        ADXSTM_Close(adxt->stm);
        
        if (adxt->sji != NULL) 
        {
            SJ_Reset(adxt->sji);
        }
        
        adxt->stm = NULL;
    }
    
    if ((adxt->pmode == ADXT_PMODE_MEM) && (adxt->sji != NULL)) 
    {
        SJ_Destroy(adxt->sji);
    }

    ADXCRS_Unlock();
    
    rna = adxt->rna;
    
    nch = ADXT_GetNumChan(adxt);
    
    for (i = 0; i < nch; i++) 
    {
        if (rna->dtr[i]->trnflg == 1)
        {
            while (sceSifDmaStat(rna->dtr[i]->dma_id) >= 0);
        }
        
        rna->dtr[i]->trnflg = 0;
        
        DTR_Stop(rna->dtr[i]);
        
        rna->trnsw = 0;
        
        rna->dtrstop_flg = 1;
    } 
    
    for (i = 0; i < nch; i++) 
    {
        SJRMT_Reset(PS2RNA_GetSjiop(rna, i));
    } 
    
    for (i = 0; i < nch; i++) 
    {
        SJX_Reset(rna->psj[i]->sjx);
    } 
    
    for (i = 0; i < nch; i++) 
    {
        sjtmp = PS2RNA_GetSjtmp(rna, i);
        
        SJ_Reset(sjtmp);
    } 
    
    ADXCRS_Lock();
    
    ADXRNA_SetPlaySw(adxt->rna, 0);
    
    adxt->sji = NULL;
    
    adxt->stat = ADXT_STAT_STOP;
    
    ADXCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXT_StopWithoutLsc(ADXT adxt) {
    SJ sj;
    ADXAMP amp;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    PS2RNA_SetDiscardSw(adxt->rna, 1);
    ADXSJD_Stop(adxt->sjd);
    
    if (adxt->pmode == 2) {
        sj = adxt->sji;

        if (sj != NULL) {
            adxt->sji = NULL;
            SJ_Destroy(sj);
        }
    }

    amp = adxt->amp;

    if (amp != NULL) {
        ADXAMP_Stop(amp);
    }

    adxt->sji = NULL;
    adxt->stat = 0;
    adxt->padCE[0] = 0;
    ADXCRS_Unlock();
}
