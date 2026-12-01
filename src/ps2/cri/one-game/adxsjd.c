/* adxsjd: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
ADXB ADXB_Create(Sint32 maxnch, Sint16 *obuf, Sint32 bsize, Sint32 bdist);     
void ADXB_EntryGetWrFunc(ADXB adxb, void* (*func)(), void *obj);
Sint8* SJRBF_GetBufPtr(SJRBF sjrbf);      
Sint32 SJRBF_GetBufSize(SJRBF sjrbf);             
Sint32 SJRBF_GetXtrSize(SJRBF sjrbf);                
void adxsjd_clear(ADXSJD sjd);                    
void* adxsjd_get_wr(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *lp_nsmpl);
static ADX_SJDEC adxsjd_obj[8];

// 100% matching!
ADXSJD ADXSJD_Create(SJ sji, Sint32 maxnch, SJ *sjo)
{
    ADXSJD sjd;
	Sint32 no;
	Sint32 i;
	Sint16 *obuf;
	Sint32 bsize;
	SJRBF sjrbf;

    sjrbf = (SJRBF)sjo[0];

    for (i = 0; i < 8; i++) 
    {
        if (adxsjd_obj[i].used == FALSE) 
        {
            break;
        }
    }
    
    if (i == 8)
    { 
        return NULL;
    }

    sjd = &adxsjd_obj[i];
    
    obuf = (Sint16*)SJRBF_GetBufPtr(sjrbf);
    
    bsize = (Uint32)SJRBF_GetBufSize(sjrbf) / 2;
    
    sjd->adxb = ADXB_Create(maxnch, obuf, bsize, bsize + (Uint32)SJRBF_GetXtrSize(sjrbf) / 2);

    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    
    if (sjd->adxb == NULL) 
    {
        return NULL;
    }
    
    sjd->sji = sji;
    
    sjd->maxnch = maxnch;

    for (no = 0; no < maxnch; no++) 
    {
        sjd->sjo[no] = sjo[no];
    }

    sjd->stat = 0;
    
    adxsjd_clear(sjd);
    
    sjd->dtrpfunc = NULL;
    sjd->dtrpobj = NULL;
    
    sjd->dfltfunc = NULL;
    sjd->dfltobj = NULL;
    
    sjd->used = TRUE;
    
    return sjd;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
ADXB ADXB_Create(Sint32, Sint32, Sint32, Sint32);        /* extern */
void ADXB_EntryGetWrFunc(ADXB, Sint32 (*)(ADXSJD, Sint32*, Sint32*, Sint32*), ADXSJD); /* extern */
Sint32 SJRBF_GetBufPtr(SJ);          /* extern */
Sint32 SJRBF_GetBufSize(SJ_OBJ*);                      /* extern */
Sint32 SJRBF_GetXtrSize(SJ_OBJ*);                      /* extern */
void adxsjd_clear(ADXSJD_OBJ*);                        /* extern */
Sint32 adxsjd_get_wr(ADXSJD sjd, Sint32 *, Sint32 *, Sint32 *arg3);

ADXSJD ADXSJD_Create(SJ sj, Sint32 maxnch, SJ* sjo) {
    ADXSJD sjd;
    SJ out;
    Sint32 buf_ptr;
    Sint32 i;
    Sint32 y;
    Sint32 buf_size;
    Sint32 xtr_size;

    out = sjo[0];

    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        if (!adxsjd_obj[i].used) {
            break;
        }
    }
    
    if (i == ADXSJD_MAX_OBJ) { 
        return NULL;
    }

    sjd = &adxsjd_obj[i];
    buf_ptr = SJRBF_GetBufPtr(out);
    buf_size = SJRBF_GetBufSize(out) / 2;
    xtr_size = SJRBF_GetXtrSize(out) / 2;
    sjd->adxb = ADXB_Create(maxnch, buf_ptr, buf_size, buf_size + xtr_size);
    
    if (sjd->adxb == NULL) {
        return NULL;
    }

    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    sjd->unk8 = sj;
    sjd->maxnch = maxnch;

    for (y = 0; y < maxnch; y++) {
        sjd->sj[y] = sjo[y];
    }

    sjd->unk1 = 0;
    adxsjd_clear(sjd);
    sjd->unk48 = 0;
    sjd->unk4C = 0;
    sjd->unk50 = 0;
    sjd->unk54 = 0;
    sjd->used = 1;
    return sjd;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_Destroy(ADXB adxb);                    
void ADXCRS_Lock(void);                                  
void ADXCRS_Unlock(void);                              
static ADX_SJDEC adxsjd_obj[8];

// 100% matching!
void ADXSJD_Destroy(ADXSJD sjd) 
{
    ADXB adxb;

    if (sjd != NULL) 
    {
        adxb = sjd->adxb;

        if (adxb != NULL) 
        {
            ADXB_Destroy(adxb);
        }
    
        ADXCRS_Lock();
        
        memset(sjd, 0, sizeof(ADX_SJDEC));
        
        ADXCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_Destroy(ADXB);                                /* extern */
void ADXCRS_Lock();                                    /* extern */
void ADXCRS_Unlock();                                  /* extern */

void ADXSJD_Destroy(ADXSJD sjd) {
    ADXB adxb;

    if (sjd == NULL) {
        return;
    }

    adxb = sjd->adxb;

    if (adxb != NULL) {
        sjd->adxb = NULL;
        ADXB_Destroy(adxb);
    }

    ADXCRS_Lock();
    memset(sjd, 0, sizeof(ADXSJD_OBJ));
    ADXCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_EntryFltFunc(ADXSJD sjd, void (*f)(), void *obj)
{
    sjd->dfltfunc = f;
    sjd->dfltobj = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_EntryTrapFunc(ADXSJD sjd, void (*f)(), void *obj)
{
    sjd->dtrpfunc = f;
    sjd->dtrpobj = obj;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSJD_EntryTrapFunc(ADXSJD sjd, s32 arg1, s32 arg2) {
    sjd->unk48 = arg1;
    sjd->unk4C = arg2;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void adxsjd_decode_exec(ADXSJD sjd);                         
void adxsjd_decode_prep(ADXSJD sjd);                           

// 100% matching!
void ADXSJD_ExecHndl(ADXSJD sjd)
{
    if (sjd->stat == 2)
    {
        adxsjd_decode_exec(sjd);
    } 
    else if (sjd->stat == 1)
    {
        adxsjd_decode_prep(sjd);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXSJD_ExecHndl(ADXSJD sjd);                     
static ADX_SJDEC adxsjd_obj[8];

// 100% matching!
void ADXSJD_ExecServer(void) 
{
    ADXSJD sjd;
    Sint32 no;

    for (no = 0; no < 8; no++) 
    {
        sjd = &adxsjd_obj[no];
        
        if (sjd->used == TRUE) 
        {
            ADXSJD_ExecHndl(sjd);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSJD_ExecHndl(ADXSJD_OBJ*);                     /* extern */

void ADXSJD_ExecServer() {
    ADXSJD sjd;
    Sint32 i;

    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        sjd = &adxsjd_obj[i];
        
        if (sjd->used == 1) {
            ADXSJD_ExecHndl(sjd);
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
static ADX_SJDEC adxsjd_obj[8];

// 100% matching!
void ADXSJD_Finish(void)
{
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern Char8 adxsjd_obj[0xA00];

void ADXSJD_Finish() {
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetBlkLen(ADXB adxb);                         

// 100% matching!
Sint32 ADXSJD_GetBlkLen(ADXSJD sjd)
{
    return ADXB_GetBlkLen(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetBlkSmpl(ADXB adxb);                          

// 100% matching!
Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd)
{
    return ADXB_GetBlkSmpl(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetCof(ADXB adxb);                     

// 100% matching!
Sint32 ADXSJD_GetCof(ADXSJD sjd)
{
    return ADXB_GetCof(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSJD_GetDecDtLen(ADXSJD sjd) 
{
    return sjd->total_decdtlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSJD_GetDecNumSmpl(ADXSJD sjd) 
{
    return sjd->total_decsmpl;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSJD_GetDecPos(ADXSJD sjd) 
{
    return sjd->decpos;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXSJD_GetDecPos(ADXSJD arg0) {
    return arg0->DecPos;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetFmtBps(ADXB adxb);                  

// 100% matching!
Sint32 ADXSJD_GetFmtBps(ADXSJD sjd)
{
    return ADXB_GetFmtBps(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetFormat(ADXB adxb);             

// 100% matching!
Sint32 ADXSJD_GetFormat(ADXSJD sjd)
{
    return ADXB_GetFormat(sjd->adxb);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXSJD_GetFormat(ADXSJD sjd) {
    return ADXB_GetFormat(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
// 100% matching!
Sint32 ADXSJD_GetHdrLen(ADXSJD sjd)
{
    return sjd->hdrlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetLpEndOfst(ADXB adxb);                     

// 100% matching!
Sint32 ADXSJD_GetLpEndOfst(ADXSJD sjd)
{
    return ADXB_GetLpEndOfst(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetLpEndPos(ADXB adxb);                 

// 100% matching!
Sint32 ADXSJD_GetLpEndPos(ADXSJD sjd)
{
    return ADXB_GetLpEndPos(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetLpInsNsmpl(ADXB adxb);                     

// 100% matching!
Sint32 ADXSJD_GetLpInsNsmpl(ADXSJD sjd)
{
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetLpStartPos(ADXB adxb);                       

// 100% matching!
Sint32 ADXSJD_GetLpStartPos(ADXSJD sjd)
{
    return ADXB_GetLpStartPos(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetNumChan(ADXB adxb);                        

// 100% matching!
Sint32 ADXSJD_GetNumChan(ADXSJD sjd)
{
    return ADXB_GetNumChan(sjd->adxb);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXSJD_GetNumChan(ADXSJD sjd) {
    return ADXB_GetNumChan(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetNumLoop(ADXB adxb);                        

// 100% matching!
Sint32 ADXSJD_GetNumLoop(ADXSJD sjd)
{
    return ADXB_GetNumLoop(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetOutBps(ADXB adxb);                              

// 100% matching!
Sint32 ADXSJD_GetOutBps(ADXSJD sjd)
{
    return ADXB_GetOutBps(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetSfreq(ADXB adxb);                           

// 100% matching!
Sint32 ADXSJD_GetSfreq(ADXSJD sjd)
{
    return ADXB_GetSfreq(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void* ADXSJD_GetSpsdInfo(ADXSJD sjd)
{
    return sjd->spsdinfo;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSJD_GetStat(ADXSJD sjd)
{
    return sjd->stat;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint8 ADXSJD_GetStat(ADXSJD sjd) {
    return sjd->state;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);                    

// 100% matching!
Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd)
{
    return ADXB_GetTotalNumSmpl(sjd->adxb);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSJD_GetTrapCnt(ADXSJD sjd)
{
    return sjd->dtrpcnt;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSJD_GetTrapDtLen(ADXSJD sjd)
{
    return sjd->dtrpdtlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXSJD_GetTrapNumSmpl(ADXSJD sjd)
{
    return sjd->dtrpsmpl;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_Init(void);                                  
static ADX_SJDEC adxsjd_obj[8];

// 100% matching!
void ADXSJD_Init(void) 
{
    ADXB_Init();
    
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern char adxsjd_obj[0xA00];

void ADXSJD_Init() {
    ADXB_Init();
    memset(adxsjd_obj, 0, sizeof(adxsjd_obj));
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_SetDecPos(ADXSJD sjd, Sint32 decpos) 
{
    sjd->decpos = decpos;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj)
{
    sjd->sji = sj;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSJD_SetInSj(ADXSJD_OBJ* sjd, SJ_OBJ* sj) {
    sjd->unk8 = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_SetMaxDecSmpl(ADXSJD sjd, Sint32 nsmpl)
{
    sjd->maxdecsmpl = nsmpl;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSJD_SetMaxDecSmpl(ADXSJD sjd, Sint32 max_samples) {
    sjd->unk38 = max_samples;
    ADXB_SetAhxDecSmpl(sjd->adxb, max_samples);
    ADXB_SetAc3DecSmpl(sjd->adxb, max_samples);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_SetOutSj(ADXSJD sjd, Sint32 chno, SJ sj)
{
    sjd->sjo[chno] = sj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_SetTrapCnt(ADXSJD sjd, Sint32 nsmpl)
{
    sjd->dtrpcnt = nsmpl;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_SetTrapDtLen(ADXSJD sjd, Sint32 nbyte)
{
    sjd->dtrpdtlen = nbyte;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXSJD_SetTrapNumSmpl(ADXSJD sjd, Sint32 nsmpl)
{
    sjd->dtrpsmpl = nsmpl;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_TakeSnapshot(ADXB);                           

void ADXSJD_TakeSnapshot(ADXSJD sjd) {
    ADXB_TakeSnapshot(sjd->adxb);
}
