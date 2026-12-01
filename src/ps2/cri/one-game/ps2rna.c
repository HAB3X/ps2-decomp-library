/* ps2rna: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_ClearBuf(PS2RNA rna) 
{
    printf("PS2RNA_ClearBuf: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_ClearOverflow(PS2RNA rna)
{
    printf("PS2RNA_ClearOverflow: not implemented\n");
    
    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
DTR DTR_Create(SJ sjsrc, SJ sjdst);           
Sint32 DTX_CallUrpc(Sint32 fno, Sint32 *in, Sint32 nin, Sint32 *out, Sint32 nout);             
PS2PSJ ps2rna_get_psj(void);                          
PS2RNA_OBJ ps2rna_obj[8];

// 100% matching!
PS2RNA PS2RNA_Create(SJ *sj, Sint32 maxnch)
{
    Sint32 i;
	Sint32 arg_in[4];
	Sint32 arg_out[1];
	PS2RNA ps2rna;

    for (i = 0; i < 8; i++)
    {
        ps2rna = &ps2rna_obj[i];

        if (ps2rna->used == FALSE) 
        {
            break;
        }
    }

    if (i == 8) 
    {
        return NULL;
    }
    
    memset(ps2rna, 0, sizeof(PS2RNA_OBJ));
    
    ps2rna->maxnch = maxnch;
    
    for (i = 0; i < maxnch; i++) 
    {
        ps2rna->psj[i] = ps2rna_get_psj();
    }

    arg_in[0] = maxnch;
    arg_in[1] = 0;

    for (i = 0; i < maxnch; i++) 
    {
        arg_in[2 + i] = (Sint32)ps2rna->psj[i]->sjiop;
    }
     
    ps2rna->ioprna = (IOPRNA)DTX_CallUrpc(PS2RNA_DTXFNO_CREATE, arg_in, 4, arg_out, 1);

    if (ps2rna->ioprna == NULL)
    {
        printf("E0100401: can't create PS2RNA of IOP\n");
        
        return NULL;
    }
    
    for (i = 0; i < maxnch; i++)
    {
        ps2rna->dtr[i] = DTR_Create(sj[i], ps2rna->psj[i]->sjtmp);
    }

    for (i = 0; i < maxnch; i++)
    {
        ps2rna->sjo[i] = sj[i];
    } 
    
    ps2rna->ee_plysw = 0;
    ps2rna->iop_plysw = 0;
    
    ps2rna->ee_nch = maxnch;
    ps2rna->iop_nch = maxnch; 
    
    ps2rna->ee_vol = 0;
    ps2rna->iop_vol = 0;

    for (i = 0; i < maxnch; i++)
    {
        ps2rna->ee_pan[i] = 0;
        ps2rna->iop_pan[i] = 0;
    }

    ps2rna->trnsw = 0;
    
    ps2rna->dtrstop_flg = 1;
    
    ps2rna->flsh_size = 0;
    ps2rna->obuf_size = SJ_GetNumData(sj[0], 1) + SJ_GetNumData(sj[0], 0);
    
    ps2rna->used = TRUE;
    
    return ps2rna;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 DTR_Create(SJ, Sint32);                    /* extern */
void DTR_Destroy(Sint32);                                 /* extern */
PS2PSJ ps2rna_get_psj();                               /* extern */
void ps2rna_release_psj(PS2PSJ);                          /* extern */

#define ADXRNA_MAX_OBJ 16
extern ADXRNA_OBJ ps2rna_obj[ADXRNA_MAX_OBJ];

ADXRNA PS2RNA_Create(SJ* sjo, Sint32 maxnch) {
    Sint32 sp0[4];
    Sint32 sp10;
    Sint32 psj;
    Sint32 i;
    Sint32 j;
    Sint32 k;
    ADXRNA rna;

    for (i = 0; i < ADXRNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];

        if (rna->unk0 == 0) {
            break;
        }
    }

    if (i == ADXRNA_MAX_OBJ) {
        return NULL;
    }
    
    memset(rna, 0, sizeof(ADXRNA_OBJ));
    rna->unk4 = maxnch;
    
    for (i = 0; i < maxnch; i++) {
        psj = ps2rna_get_psj();
        rna->psj[i] = psj;

        if (psj == NULL) {
            scePrintf("E1072601: not enough PSJ handle\n");
            
            for (j = 0; j < maxnch; j++) {
                psj = rna->psj[j];

                if (psj != NULL) {
                    ps2rna_release_psj(psj);
                }
            }

            return NULL;
        }
    }

    sp0[0] = maxnch;
    sp0[1] = 0;

    for (i = 0; i < maxnch; i++) {
        sp0[2 + i] = rna->psj[i]->unk4;
    }
    
    rna->unk20 = DTX_CallUrpc(8, sp0, 4, (Sint32) &sp10, 1);

    if (rna->unk20 == 0) {
        scePrintf("E0100401: can't create PS2RNA of IOP\n");
        return NULL;
    }
    
    for (i = 0; i < maxnch; i++) {
        rna->dtr[i] = DTR_Create(sjo[i], rna->psj[i]->unk8);
        
        if (rna->dtr[i] == 0) {
            scePrintf("E1072602: can't create DTR handle\n");

            for (k = 0; k < maxnch; k++) {
                if (rna->dtr[k] != 0) {
                    DTR_Destroy(rna->dtr[k]);
                }

                if (rna->unk20 != 0) {
                    sp0[0] = rna->unk20;
                    DTX_CallUrpc(9, sp0, 1, 0, 0);
                }

                if (rna->psj[k] != 0) {
                    ps2rna_release_psj(rna->psj[k]);
                }
            }
            
            return NULL;
        }
    }

    for (i = 0; i < maxnch; i++) {
        rna->sjo[i] = sjo[i];
    }
    
    rna->unk30 = 0;
    rna->unk31 = 0;
    rna->unk32 = maxnch;
    rna->unk33 = maxnch;
    rna->unk3C = 0;
    rna->unk40 = 0;
    rna->unk54 = 0;
    rna->unk58 = 0;
    rna->unk5F = 0;
    rna->unk5E = 0;

    for (i = 0; i < maxnch; i++) {
        rna->unk44[i] = 0;
        rna->unk4C[i] = 0;
    }

    rna->unk5C = 0;
    rna->unk5D = 1;
    rna->unk24 = 0;
    rna->unk28 = SJ_GetNumData(sjo[0], 1) + SJ_GetNumData(sjo[0], 0);
    rna->unk2C = 0x4000;
    rna->unk0 = 1;
    return rna;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTR_Destroy(DTR dtr);                     
Sint32 DTX_CallUrpc(Sint32 fno, Sint32 *in, Sint32 nin, Sint32 *out, Sint32 nout);                
void ps2rna_release_psj(PS2PSJ psj);                        

// 100% matching!
void PS2RNA_Destroy(PS2RNA ps2rna)
{
    Sint32 i;
	Sint32 arg[1];

    for (i = 0; i < ps2rna->maxnch; i++)
    {
        if (ps2rna->dtr[i] != NULL) 
        {
            DTR_Destroy(ps2rna->dtr[i]);
        }
    }
    
    arg[0] = (Sint32)ps2rna->ioprna; 
    
    DTX_CallUrpc(PS2RNA_DTXFNO_DESTROY, arg, 1, NULL, 0);
 
    for (i = 0; i < ps2rna->maxnch; i++) 
    {
        if (ps2rna->psj[i] != NULL) 
        {
            ps2rna_release_psj(ps2rna->psj[i]);
        }
    }
    
    ps2rna->used = FALSE;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_Destroy(ADXRNA rna) {
    Sint32 sp0[1];
    Sint32 i;

    for (i = 0; i < rna->unk4; i++) {
        if (rna->dtr[i] != 0) {
            DTR_Destroy(rna->dtr[i]);
        }
    }
    
    sp0[0] = rna->unk20;
    DTX_CallUrpc(9, sp0, 1, 0, 0);

    for (i = 0; i < rna->unk4; i++) {
        if (rna->psj[i] != 0) {
            ps2rna_release_psj(rna->psj[i]);
        }
    }
    
    rna->unk0 = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_DiscardData(PS2RNA rna, Sint32 nsmpl)
{
    printf("PS2RNA_DiscardData: not implemented\n");

    while (TRUE); 
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct _ps2_psj 
{
    Sint8  used;
    Sint8  unk1;
    Sint8  unk2;
    Sint8  unk3;
    void*  sjrtm;
    SJ     sji;
    void*  sjx;
    SJCK   ck;
} PS2PSJ_OBJ;

typedef PS2PSJ_OBJ *PS2PSJ; 

typedef struct _ps2_rna 
{
    Sint8  used;
    Sint8  unk1;
    Sint8  unk2;
    Sint8  unk3;
    Sint32 maxnch;
    PS2PSJ ps2psj[2];
    void*  dtr[2];
    SJ     sjo[2];
    void*  urpc;
    Sint8  playsw;
    Sint8  unk25;
    Sint8  nch;
    Sint8  nch2;
    Sint32 sfreq;
    Sint32 unk2C;
    Sint32 vol;
    Sint32 unk34;
    Sint32 pan[2];
    Sint32 pan2[2];
    Sint8  unk48;
    Sint8  plysw;
    Sint8  unk4A;
    Sint8  unk4B; 
    Sint32 unk4C;
    Sint32 datano;
} PS2RNA_OBJ;

typedef PS2RNA_OBJ *PS2RNA;

extern void DTR_Stop(void* dtr);                                  

void PS2RNA_ExecHndl(PS2RNA ps2rna) 
{
    int i;
    int sp0[2];

    if (ps2rna->playsw != 1) return;
    if (ps2rna->unk48 != 0) return;
    
    if ((unsigned int) (SJ_GetNumData(ps2rna->sjo[0], 1) - 1) < 0x3FU) {
        
        for (i = 0; i < ps2rna->maxnch; i++) {
            SJ_GetChunk(ps2rna->sjo[i], 0, 0x400, &sp0);
            if (sp0[1] < 0x400) {
                SJ_UngetChunk(ps2rna->sjo[i], 0, &sp0);
                return;
            } else {
                memset(sp0[0], 0, sp0[1]);
                SJ_PutChunk(ps2rna->sjo[i], 1, &sp0);
            }
        }
    }
    
    if (ps2rna->unk4C < ps2rna->datano) {
        for (i = 0; i < ps2rna->maxnch; i++) {
            SJ_GetChunk(ps2rna->sjo[i], 0, ps2rna->datano, sp0);
            memset(sp0[0], 0, sp0[1]);
            SJ_PutChunk(ps2rna->sjo[i], 1, sp0);
        }
        
        ps2rna->unk4C += sp0[1];
    }

    if (ps2rna->unk4C >= ps2rna->datano) {
        if (SJ_GetNumData(ps2rna->sjo[0], 1) < 0x40) {
            for (i = 0; i < ps2rna->maxnch; i++) {
                DTR_Stop(ps2rna->dtr[i]);
            }
            ps2rna->plysw = 1;
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTR_Stop(DTR dtr);                               
 
// 100% matching!
void PS2RNA_ExecHndl(PS2RNA rna)
{
    Sint32 i;
	SJCK ck;
    Sint32 temp;

    if ((rna->ee_plysw == 1) && (rna->trnsw == 0)) 
    {
        temp = SJ_GetNumData(rna->sjo[0], 1);
        
        if ((temp > 0) && (temp < 64))
        {
            for (i = 0; i < rna->maxnch; i++) 
            {
                SJ_GetChunk(rna->sjo[i], 0, 1024, &ck);
                
                if (ck.len < 1024)
                {
                    SJ_UngetChunk(rna->sjo[i], 0, &ck);
                    return;
                }
                else 
                {
                    memset(ck.data, 0, ck.len);
                    
                    SJ_PutChunk(rna->sjo[i], 1, &ck);
                }
            }
        }
        
        if (rna->flsh_size < rna->obuf_size)
        {
            for (i = 0; i < rna->maxnch; i++) 
            {
                SJ_GetChunk(rna->sjo[i], 0, rna->obuf_size, &ck);
                
                memset(ck.data, 0, ck.len);
                
                SJ_PutChunk(rna->sjo[i], 1, &ck);
            }
            
            rna->flsh_size += ck.len;
        }
    
        if ((rna->flsh_size >= rna->obuf_size) && (SJ_GetNumData(rna->sjo[0], 1) < 64))
        {
            for (i = 0; i < rna->maxnch; i++) 
            {
                DTR_Stop(rna->dtr[i]);
            }
            
            rna->dtrstop_flg = 1;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_ExecHndl(ADXRNA rna) {
    SJCK chunk;
    Sint32 var_s2;
    Sint32 i;

    if (rna->unk5C != 1) {
        return;
    }

    var_s2 = 0;

    for (i = 0; i < rna->unk32; i++) {
        if (DTR_GetStat(rna->dtr[i]) == 1) {
            continue;
        }

        if (SJ_GetNumData(rna->psj[i]->unk8, 0) != rna->unk2C) {
            continue;
        }

        var_s2 += 1;
    }

    if (var_s2 != rna->unk32) {
        return;
    }

    i = 0;
    
    if (var_s2 <= 0) {
        return;
    }

    for (i = 0; i < rna->unk32; i++) {
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);
        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);

        if (chunk.len != rna->unk2C) {
            while (1) {}
        }

        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        rna->unk5F = 0;
        DTR_Start(rna->dtr[i]);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTR_ExecServer(void);                         
void PS2RNA_ExecHndl(PS2RNA rna);                        
void RNACRS_Lock(void);                                   
void RNACRS_Unlock(void);                         
void SJX_ExecServer(void);                            
PS2RNA_OBJ ps2rna_obj[8];

// 100% matching!
void PS2RNA_ExecServer(void)
{
    Sint32 i;
    PS2RNA rna;

    SJX_ExecServer();
    DTR_ExecServer();

    RNACRS_Lock();

    for (i = 0; i < 8; i++) 
    {
        rna = &ps2rna_obj[i];

        if (rna->used == TRUE)
        {
            PS2RNA_ExecHndl(rna);
        }
    }

    RNACRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void DTR_ExecServer();                                 /* extern */
void PS2RNA_ExecHndl(ADXRNA);                     /* extern */
void RNACRS_Lock();                                    /* extern */
void RNACRS_Unlock();                                  /* extern */
void SJX_ExecServer();                                 /* extern */

void PS2RNA_ExecServer() {
    ADXRNA rna;
    Sint32 i;

    RNACRS_Lock();

    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];

        if (rna->unk0 == 1) {
            PS2RNA_ExecHndl(rna);
        }
    }

    RNACRS_Unlock();
    DTR_ExecServer();
    SJX_ExecServer();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTX_Finish(void);                             
void SJRMT_Finish(void);                            
void SJX_Finish(void);                                
Sint32 ps2rna_init_cnt;

// 100% matching!
void PS2RNA_Finish(void)
{
    if (--ps2rna_init_cnt == 0)
    {
        DTX_Finish();
        SJX_Finish();
        SJRMT_Finish();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void DTX_Destroy(void*);                               /* extern */
void DTX_Finish();                                     /* extern */
void PS2RNA_FinishIopSnd();                            /* extern */
void SJRMT_Finish();                                   /* extern */
void SJX_Finish();                                     /* extern */
void ps2rna_finish_psj();                              /* extern */

void PS2RNA_Finish() {
    if (--ps2rna_init_cnt == 0) {
        sceSifFreeIopHeap(ps2rna_psm_wk0);
        ps2rna_psm_wk0 = NULL;
        DTX_Destroy(ps2rna_dtx);
        ps2rna_dtx = NULL;
        sceSifFreeIopHeap(ps2rna_iopwk0);
        ps2rna_iopwk0 = NULL;
        ps2rna_finish_psj();
        PS2RNA_FinishIopSnd();
        DTX_Finish();
        SJX_Finish();
        SJRMT_Finish();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_FinishIopSnd() {
    DTX_CallUrpc(13, NULL, 0, 0, 0);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_Flush(PS2RNA rna)
{
    printf("PS2RNA_Flush: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJRMT_Reset(SJ sj);                            
Sint32 ps2rna_max_voice;
PS2PSJ_OBJ ps2psj_obj[8];

// 100% matching
PS2PSJ ps2rna_get_psj(void)
{
    Sint32 i;
    PS2PSJ psj;

    psj = NULL;

    for (i = 0; i < ps2rna_max_voice; i++) 
    {
        psj = &ps2psj_obj[i];

        if (psj->used == FALSE) 
        {
            break;
        }
    }

    if (i == 8) 
    {
        return NULL;
    }

    SJ_Reset(psj->sjtmp);
    
    SJ_PutChunk(psj->sjtmp, 0, &psj->ck); 
    
    SJRMT_Reset(psj->sjiop);
    
    psj->used = TRUE;
    
    return psj;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
PS2PSJ ps2rna_get_psj() {
    PS2PSJ psj = NULL;
    Sint32 i;

    for (i = 0; i < ps2rna_max_voice; i++) {
        psj = &ps2psj_obj[i];

        if (psj->unk0 == 0) {
            break;
        }
    }

    if (i == ps2rna_max_voice) {
        return NULL;
    }
    
    psj->unk0 = 1;
    return psj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_GetBitPerSmpl(PS2RNA rna) 
{
    return 16;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 PS2RNA_GetNumData(PS2RNA rna)
{
    return (Uint32)(16384 - SJ_GetNumData(rna->psj[0]->sjtmp, 0)) / 2;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 PS2RNA_GetNumData(ADXRNA rna) {
    return (0x4000 - SJ_GetNumData(rna->psj[0]->unk8, 0)) / 2;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 PS2RNA_GetNumRoom(PS2RNA rna)
{
    return (Uint32)SJ_GetNumData(rna->psj[0]->sjtmp, 0) / 2;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 PS2RNA_GetNumRoom(ADXRNA rna) {
    return SJ_GetNumData(rna->psj[0]->unk8, 0) / 2;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_GetOutPan(PS2RNA rna, Sint32 chno)
{
    return rna->ee_pan[chno];
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_GetOutVol(PS2RNA rna)
{
    return rna->ee_vol;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_GetSfreq(PS2RNA rna) 
{
    return rna->ee_sfreq;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
SJ PS2RNA_GetSjiop(PS2RNA rna, Sint32 chno)
{
    return rna->psj[chno]->sjiop; 
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
SJ PS2RNA_GetSjtmp(PS2RNA rna, Sint32 chno)
{
    return rna->psj[chno]->sjtmp; 
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_GetStartSmpl(PS2RNA rna)
{
    printf("PS2RNA_GetStartSmpl: not implemented\n");
    
    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
void PS2RNA_GetTime(PS2RNA rna, Sint32 *ncount, Sint32 *tscale)
{
    *ncount = 0;
    
    *tscale = 48000;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// EE
void *sceSifAllocIopHeap(int);    
// RE: CVX
DTX DTX_Create(Sint32 id, Sint8 *eewk, Sint8 *iopwk, Sint32 wklen);           
void DTX_SetRcvCbf(DTX dtx, DTX_RCVCBF fn, void *obj);
void DTX_SetSndCbf(DTX dtx, DTX_SNDCBF fn, void *obj);   
void DTX_Init(void);    
void SJRMT_Init(void);                      
void SJX_Init(void);                            
void ps2rna_init_psj(void);       
void ps2rna_rcvcbf(void *obj, void *dt, Sint32 dtlen);
void ps2rna_sndcbf(void *obj, void *dt, Sint32 dtlen);  
DTX ps2rna_dtx;
void *ps2rna_eewk;
Sint32 ps2rna_init_cnt;
void *ps2rna_iopwk;
Sint32 ps2rna_wklen;
Char8* volatile ps2rna_build;
Sint8 ps2rna_ee_work[2256];

// 100% matching!
void PS2RNA_Init(void)
{
    ps2rna_build;
    
    if (ps2rna_init_cnt == 0) 
    {
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        ps2rna_init_psj();
        
        ps2rna_wklen = 2176;
        
        ps2rna_eewk = (void*)(((Sint32)ps2rna_ee_work + 64) & 0xFFFFFFC0);
        
        if (ps2rna_iopwk == NULL) 
        {
            ps2rna_iopwk = sceSifAllocIopHeap(2256);
            
            if (ps2rna_iopwk == NULL) 
            {
                printf("E0100301: PS2RNA_Init can't allocate IOP Heap\n");
                
                while (TRUE);
            }
        }
        
        ps2rna_iopwk = (void*)(((Sint32)ps2rna_iopwk + 64) & 0xFFFFFFC0); 
        
        ps2rna_dtx = DTX_Create(1, ps2rna_eewk, ps2rna_iopwk, ps2rna_wklen);
        
        if (ps2rna_dtx == NULL) 
        {
            printf("E0100302: PS2RNA_Init can't create DTX\n");
            
            while (TRUE); 
        } 
        
        DTX_SetRcvCbf(ps2rna_dtx, (void*)ps2rna_rcvcbf, NULL);
        DTX_SetSndCbf(ps2rna_dtx, (void*)ps2rna_sndcbf, NULL);
    }
    
    ps2rna_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_Init() {
    ADXDTX_UNK unk;

    *ps2rna_build;

    if (ps2rna_init_cnt == 0) {
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        PS2RNA_InitIopSnd();
        ps2rna_init_psj();
        memset(ps2rna_ee_work, 0, sizeof(ps2rna_ee_work));
        ps2rna_wklen = 0x880;
        ps2rna_eewk = (Sint32) (ps2rna_ee_work + 0x40) & ~0x3F;

        if (ps2rna_iopwk0 == NULL) {
            ps2rna_iopwk0 = sceSifAllocIopHeap(PS2RNA_WORK_SIZE);

            if (ps2rna_iopwk0 == NULL) {
                scePrintf("PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init.", PS2RNA_WORK_SIZE);
                while (1) {}
            }
        }

        scePrintf("PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n", PS2RNA_WORK_SIZE, ps2rna_iopwk0);
        ps2rna_iopwk = (Sint32) (ps2rna_iopwk0 + 0x40) & ~0x3F;
        ps2rna_dtx = DTX_Create(1, ps2rna_eewk, ps2rna_iopwk, ps2rna_wklen);

        if (ps2rna_dtx == NULL) {
            scePrintf("E0100302: PS2RNA_Init can't create DTX\n");
            while (1) {}
        }

        DTX_SetRcvCbf(ps2rna_dtx, ps2rna_rcvcbf, NULL);
        DTX_SetSndCbf(ps2rna_dtx, ps2rna_sndcbf, NULL);

        if (ps2rna_psm_wk0 == NULL) {
            ps2rna_psm_max_voice = ps2rna_max_voice;
            ps2rna_psm_wksize = (ps2rna_max_voice * 1024) + 0x40;
            ps2rna_psm_wk0 = sceSifAllocIopHeap(ps2rna_psm_wksize);

            if (ps2rna_psm_wk0 == NULL) {
                scePrintf("E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init.", ps2rna_psm_wksize);
                while (1) {}
            }

            scePrintf("PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n", ps2rna_psm_wksize, ps2rna_psm_wk0);
        }

        unk.unk0 = ps2rna_psm_max_voice;
        ps2rna_psm_wk = unk.unk4 = (Sint32) (ps2rna_psm_wk0 + 0x3F) & ~0x3F;
        unk.unk8 = ps2rna_psm_wksize;
        DTX_CallUrpc(10, &unk, 3, 0, 0);
    }

    ps2rna_init_cnt += 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// EE
void *sceSifAllocIopHeap(int);       
// CRI
SJ SJUNI_Create(Sint32 mode, Sint8 *work, Sint32 wksize);              
SJ SJUNI_CreateRmt(Sint32 mode, Sint8 *wk, Sint32 wksize);            
SJX SJX_Create(SJ sjsrc, SJ sjdst, Sint32 lin);                
Sint8 ps2psj_alloc_flag;
Sint8 *ps2psj_iop_work0;
PS2PSJ_OBJ ps2psj_obj[8];
Sint32 ps2rna_max_voice;
Sint32 ps2psj_iop_wksize;
Sint8 *ps2psj_iop_work;
Sint8 ps2psj_sjuni_eewk[32][256]; 

// 100% matching!
void ps2rna_init_psj(void) 
{
    Sint32 i;
	PS2PSJ psj;
	Sint8 *wk;

    if (ps2psj_iop_work0 == NULL) 
    {
        ps2psj_iop_work0 = sceSifAllocIopHeap(ps2psj_iop_wksize + 64);
        
        ps2psj_iop_work = (void*)(((Sint32)ps2psj_iop_work0 + 64) & 0xFFFFFFC0);
        
        ps2psj_alloc_flag = 1;
    }

    memset(ps2psj_obj, 0, sizeof(ps2psj_obj));
    
    wk = ps2psj_iop_work;

    for (i = 0; i < ps2rna_max_voice; i++) 
    {
        psj = &ps2psj_obj[i];
        
        psj->used = FALSE;

        if (((Sint32)wk & 0x3F))
        {
            printf("E0110101: ps2rna_init_psj wk size error\n");
            
            while (TRUE);
        }

        psj->sjiop = SJUNI_CreateRmt(1, wk, 256);

        if (psj->sjiop == NULL) 
        {
            printf("E0110102: ps2rna_init_psj: can't creat SJUNI_CreaetRmt\n");
            
            while (TRUE);
        }

        wk += 256;
        
        if (((Sint32)wk & 0x3F)) 
        {
            printf("E0110103: ps2rna_init_psj: wk size error\n");
            
            while (TRUE);
        }

        psj->sjtmp = SJUNI_Create(1, ps2psj_sjuni_eewk[i], 256);

        if (psj->sjtmp == NULL) 
        {
            printf("E0110104: ps2rna_init_psj: can't creat SJUNI_Creaet\n");
            
            while (TRUE);
        }

        psj->ck.len = 16384;
        
        psj->ck.data = wk;
        
        wk += 16384;
        
        SJ_PutChunk(psj->sjtmp, 0, &psj->ck);
        
        psj->sjx = SJX_Create(psj->sjtmp, psj->sjiop, 1);
        
        if (psj->sjx == NULL) 
        {
            printf("E0110105: ps2rna_init_psj: can't creat SJX_Create\n");
            
            while (TRUE);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    Sint8 unk0;
    char pad1[3];
    Sint32 unk4;
    SJ unk8;
    Sint32 unkC;
    SJCK chunk;
} PS2PSJ_OBJ;

typedef PS2PSJ_OBJ* PS2PSJ;

Sint32 SJUNI_CreateRmt(Sint32, Sint8*, Sint32);                     /* extern */
Sint32 SJX_Create(SJ, Sint32, Sint32);                    /* extern */
extern Sint8 ps2psj_alloc_flag;
extern Sint32 ps2psj_iop_wksize;
extern void* ps2psj_iop_work;
extern void* ps2psj_iop_work0;
extern PS2PSJ_OBJ ps2psj_obj[32];
extern Sint8 ps2psj_sjuni_eewk[32][256];
extern Sint32 ps2rna_max_voice;
extern Sint32 ps2rna_setupvoice_flag;

void ps2rna_init_psj() {
    Sint8* wk;
    Sint32 i;
    Sint32 j;
    PS2PSJ psj;

    if (ps2rna_setupvoice_flag == 0) {
        ps2rna_max_voice = 16;
        ps2psj_iop_wksize = 0x41000;
    }

    if (ps2psj_iop_work0 == NULL) {
        ps2psj_iop_work0 = sceSifAllocIopHeap(ps2psj_iop_wksize + 0x40);

        if (ps2psj_iop_work0 == NULL) {
            scePrintf("PS2RNA: E01112903: Failed, sceSifAllocIopHeap(%d) in ps2rna_init_psj\n", ps2psj_iop_wksize + 0x40);
            while (1) {}
        }

        scePrintf("PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n", ps2psj_iop_wksize + 0x40, ps2psj_iop_work0);
        ps2psj_iop_work = (Sint32) (ps2psj_iop_work0 + 0x40) & ~(0x40 - 1);
        ps2psj_alloc_flag = 1;
    }

    memset(ps2psj_obj, 0, sizeof(ps2psj_obj));
    wk = ps2psj_iop_work;

    for (i = 0, j = 0; i < ps2rna_max_voice; i++, j++) {
        psj = &ps2psj_obj[j];
        psj->unk0 = 0;

        if ((Uint32)wk & 0x3F) {
            scePrintf("E0110101: ps2rna_init_psj wk size error\n");
            while (1) {}
        }

        psj->unk4 = SJUNI_CreateRmt(1, wk, 0x100);
        wk += 0x100;

        if (psj->unk4 == NULL) {
            scePrintf("E0110102: ps2rna_init_psj: can't creat SJUNI_CreaetRmt\n");
            while (1) {}
        }

        if ((Uint32)wk & 0x3F) {
            scePrintf("E0110103: ps2rna_init_psj: wk size error\n");
            while (1) {}
        }

        psj->unk8 = SJUNI_Create(1, ps2psj_sjuni_eewk[i], 0x100);

        if (psj->unk8 == NULL) {
            scePrintf("E0110104: ps2rna_init_psj: can't creat SJUNI_Creaet\n");
            while(1) {}
        }

        psj->chunk.len = 0x4000;
        psj->chunk.data = wk;
        wk += 0x4000;
        SJ_PutChunk(psj->unk8, 0, &psj->chunk);
        psj->unkC = SJX_Create(psj->unk8, psj->unk4, 1);
        
        if (psj->unkC == NULL) {
            scePrintf("E0110105: ps2rna_init_psj: can't creat SJX_Create\n");
            while (1) {}
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 ps2rna_ee_allpause;
extern s32 ps2rna_iop_allpause;

void PS2RNA_InitIopSnd() {
    DTX_CallUrpc(12, NULL, 0, 0, 0);
    ps2rna_ee_allpause = 0;
    ps2rna_iop_allpause = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_IsOverflow(PS2RNA rna)
{
    printf("PS2RNA_IsOverflow: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_GetNumData(PS2RNA rna);                 

// 100% matching!
Sint32 PS2RNA_IsPlySwOff(PS2RNA rna) 
{
    Sint32 ret;

    ret = 0;
    
    if (PS2RNA_GetNumData(rna) <= 0) 
    {
        ret = rna->dtrstop_flg == 1;
    }
    
    return ret;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ps2rna_release_psj(PS2PSJ psj)
{
    psj->used = FALSE;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetBitPerSmpl(PS2RNA rna, Sint32 bps)
{
    if (bps != 16) 
    {
        printf("PS2RNA_SetBitPerSmpl: not support %d bps\n");
        
        while (TRUE);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps) {
    if (bps != 16) {
        scePrintf("PS2RNA_SetBitPerSmpl: not support %d bps\n");
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetNumChan(PS2RNA rna, Sint32 nch)
{
    rna->ee_nch = nch; 
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetOutPan(PS2RNA rna, Sint32 chno, Sint32 pan)
{
    Sint32 val;

    val = pan;

    if (val < -15)
    {
        val = -15;
    }

    if (val > 15) 
    {
        val = 15;
    }
    
    rna->ee_pan[chno] = val;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_SetOutPan(ADXRNA rna, Sint32 channel, Sint32 pan) {
    s32 _pan = pan;

    if (_pan < -0xF) {
        _pan = -0xF;
    }

    if (_pan > 0xF) {
        _pan = 0xF;
    }
    
    rna->unk44[channel] = _pan;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetOutVol(PS2RNA rna, Sint32 vol)
{
    Sint32 val;

    val = vol;
    
    if (val > 0) 
    {
        val = 0;
    }

    if (val < -999) 
    {
        val = -999;
    }

    rna->ee_vol = val; 
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_SetOutVol(ADXRNA rna, Sint32 vol) {
    if (vol > 0) {
        vol = 0;
    }

    if (vol < -999) {
        vol = -999;
    }

    rna->unk3C = vol;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetPcmType(PS2RNA rna, Sint32 type)
{
    printf("PS2RNA_SetPcmType: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJRMT_Reset(SJ sj);                 

// 100% matching!
void PS2RNA_SetPlaySw(PS2RNA rna, Sint32 sw)
{
    Sint32 i;

    rna->ee_plysw = sw;
    
    if (sw == 0) 
    {
        for (i = 0; i < rna->maxnch; i++) 
        {
            SJ_Reset(rna->psj[i]->sjtmp);
            
            SJ_PutChunk(rna->psj[i]->sjtmp, 0, &rna->psj[i]->ck);
            
            SJRMT_Reset(rna->psj[i]->sjiop); 
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetSfreq(PS2RNA rna, Sint32 sfreq)
{
    rna->ee_sfreq = sfreq;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void PS2RNA_SetSfreq(ADXRNA rna, Sint32 sfreq) {
    if ((48000 % sfreq) != 0) {
        scePrintf("sampling frequency=%d[Hz]\n", sfreq);
        while (1) {}
    }
    
    if ((sfreq != 48000) && ((48000 / sfreq) % 2) != 0) {
        scePrintf("sampling frequency=%d[Hz]\n", sfreq);
        while (1) {}
    }

    rna->unk34 = sfreq;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetStartSmpl(PS2RNA rna, Sint32 nsmpl)
{
    printf("PS2RNA_SetStartSmpl: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 PS2RNA_SetStmHdInfo(PS2RNA rna, void *snddat)
{
    printf("PS2RNA_SetStmHdInfo: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_SetTotalNumSmpl(PS2RNA rna, Sint32 nsmpl)
{
    printf("PS2RNA_SetTotalNumSmpl: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct _ps2_psj 
{
    Sint8  used;
    Sint8  unk1;
    Sint8  unk2;
    Sint8  unk3;
    void*  sjrtm;
    SJ     sji;
    void*  sjx;
    SJCK   ck;
} PS2PSJ_OBJ;

typedef PS2PSJ_OBJ *PS2PSJ; 

typedef struct _ps2_rna 
{
    Sint8  used;
    Sint8  unk1;
    Sint8  unk2;
    Sint8  unk3;
    Sint32 maxnch;
    PS2PSJ ps2psj[2];
    void*  dtr[2];
    SJ     sjo[2];
    void*  urpc;
    Sint8  playsw;
    Sint8  unk25;
    Sint8  nch;
    Sint8  nch2;
    Sint32 sfreq;
    Sint32 unk2C;
    Sint32 vol;
    Sint32 unk34;
    Sint32 pan[2];
    Sint32 pan2[2];
    Sint8  unk48;
    Sint8  plysw;
    Sint8  unk4A;
    Sint8  unk4B; 
    Sint32 unk4C;
    Sint32 datano;
} PS2RNA_OBJ;

typedef PS2RNA_OBJ *PS2RNA;

extern void DTR_Start(void* dtr);          

void PS2RNA_SetTransSw(PS2RNA ps2rna, Sint32 sw)
{
    int i;

    if (ps2rna->unk48 == sw) return;
    
    ps2rna->unk48 = sw;
    
    if (sw != 1) return;
    
    if (ps2rna->plysw == sw)
    {
        for (i = 0; i < ps2rna->maxnch; i++) 
        {
            DTR_Start(ps2rna->dtr[i]);
        }

        ps2rna->plysw = 0;
    }

    ps2rna->unk4C = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTR_Start(DTR dtr);     

// 100% matching!
void PS2RNA_SetTransSw(PS2RNA rna, Sint32 sw)
{
    Sint32 i;

    if (rna->trnsw == sw)
    {
        return;
    }
    
    rna->trnsw = sw;
    
    if (sw != 1)
    {
        return;
    }
    
    if (rna->dtrstop_flg == sw)
    {
        for (i = 0; i < rna->maxnch; i++) 
        {
            DTR_Start(rna->dtr[i]);
        }

        rna->dtrstop_flg = 0;
    }

    rna->flsh_size = 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void DTR_Stop(s32);                                    /* extern */

void PS2RNA_SetTransSw(ADXRNA rna, s32 sw) {
    int i;
    int v1;

    rna->unk5C = sw;
    v1 = rna->unk32;

    if (sw == 1) {
        return;
    }

    for (i = 0; i < v1; i++) {
        DTR_Stop(rna->dtr[i]);
        rna->unk5D = 1;
        rna->unk5C = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct _ps2_psj 
{
    Sint8  used;
    Sint8  unk1;
    Sint8  unk2;
    Sint8  unk3;
    void*  sjrtm;
    SJ     sji;
    void*  sjx;
    SJCK   ck;
} PS2PSJ_OBJ;

typedef PS2PSJ_OBJ *PS2PSJ; 

typedef struct _ps2_rna 
{
    Sint8  used;
    Sint8  unk1;
    Sint8  unk2;
    Sint8  unk3;
    Sint32 maxnch;
    PS2PSJ ps2psj[2];
    void*  dtr[2];
    SJ     sjo[2];
    void*  urpc;
    Sint8  playsw;
    Sint8  unk25;
    Sint8  nch;
    Sint8  nch2;
    Sint32 sfreq;
    Sint32 unk2C;
    Sint32 vol;
    Sint32 unk34;
    Sint32 pan[2];
    Sint32 pan2[2];
    Sint8  unk48;
    Sint8  plysw;
    Sint8  unk4A;
    Sint8  unk4B; 
    Sint32 unk4C;
    Sint32 datano;
} PS2RNA_OBJ;

typedef PS2RNA_OBJ *PS2RNA;

extern int ps2rna_dbtbl[];
extern PS2RNA_OBJ ps2rna_obj[8];

typedef struct var_a2_t {
    short unk0;
    short unk2;
    void* unk4;
    int unk8;
    int unkC;
} var_a2_t;

typedef struct var_a1_t {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    var_a2_t unk10[1];
} var_a1_t;

static inline void set_unk(var_a2_t* var_a2, void* b, int c, int d) {
    var_a2->unk0 = 5;
    var_a2->unk4 = b;
    var_a2->unk8 = c;
    var_a2->unkC = d;
}

void ps2rna_sndcbf(void* unused, var_a1_t* arg1)
{
    PS2RNA_OBJ* var_a3;
    char var_v0;
    var_a2_t* var_a2;
    int i, j;

    j = 0;
    var_a2 = (int)arg1 + 16;
    for (i = 0; i < 8; i++) {
        var_a3 = &ps2rna_obj[i];
        
        if (var_a3->used != 1) continue;
        
        if (j == 0x80) goto end;
        
        if (var_a3->playsw != var_a3->unk25) {
            var_a2[j].unk0 = 2;
            var_a2[j].unk4 = var_a3->urpc;
            var_a2[j].unk8 = var_a3->playsw;
            var_a3->unk25 = var_a3->playsw;
            j++;
        }
        
        if (j == 0x80) goto end;
        
        if (var_a3->nch != var_a3->nch2) {
            var_a2[j].unk0 = 3;
            var_a2[j].unk4 = var_a3->urpc;
            var_a2[j].unk8 = var_a3->nch;
            var_a3->nch2 = var_a3->nch;
            j++;
            
        }
        
        if (j == 0x80) goto end;
        
        if (var_a3->sfreq != var_a3->unk2C) {
            var_a2[j].unk0 = 4;
            var_a2[j].unk4 = var_a3->urpc;
            var_a2[j].unk8 = var_a3->sfreq;
            var_a3->unk2C = var_a3->sfreq;
            j++;
            
        }
        
        if (j == 0x80) goto end;
        
        if (var_a3->vol != var_a3->unk34) {
            // void* x = var_a3->urpc;
            // int y = ps2rna_dbtbl[-var_a3->vol];
            set_unk(&var_a2[j], var_a3->urpc, 0, ps2rna_dbtbl[-var_a3->vol]);
            // var_a2[j].unk0 = 5;
            // var_a2[j].unk4 = x;
            // var_a2[j].unk8 = 0;
            // var_a2[j].unkC = y;
            var_a3->unk34 = var_a3->vol;
            j++;
            
        }
            
        if (j == 0x80) goto end;
    }
    
    end:
    arg1->unk0 = j;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Uint32 ps2rna_dbtbl[1000] = // TODO: double-check all values are correct
{ 
    256, 253, 250, 247, 244, 241, 238, 236, 233, 230, 228, 225, 222, 220, 217, 215, 212, 210, 208, 205, 203, 201, 198,
    196, 194, 191, 189, 187, 185, 183, 181, 179, 177, 175, 173, 171, 169, 167, 165, 163, 161, 159, 157, 156, 154, 152,
    150, 149, 147, 145, 143, 142, 140, 139, 137, 135, 134, 132, 131, 129, 128, 126, 125, 123, 122, 121, 119, 118, 117,
    115, 114, 113, 111, 110, 109, 107, 106, 105, 104, 103, 101, 100, 99,  98,  97,  96,  95,  94,  92,  91,  90,  89,
    88,  87,  86,  85,  84,  83,  82,  81,  80,  80,  79,  78,  77,  76,  75,  74,  73,  72,  72,  71,  70,  69,  68,
    68,  67,  66,  65,  65,  64,  63,  62,  62,  61,  60,  60,  59,  58,  57,  57,  56,  56,  55,  54,  54,  53,  52,
    52,  51,  51,  50,  49,  49,  48,  48,  47,  47,  46,  46,  45,  45,  44,  43,  43,  42,  42,  41,  41,  41,  40,
    40,  39,  39,  38,  38,  37,  37,  37,  36,  36,  35,  35,  34,  34,  34,  33,  33,  32,  32,  32,  31,  31,  31,
    30,  30,  30,  29,  29,  29,  28,  28,  28,  27,  27,  27,  26,  26,  26,  25,  25,  25,  25,  24,  24,  24,  23,
    23,  23,  23,  22,  22,  22,  22,  21,  21,  21,  21,  20,  20,  20,  20,  19,  19,  19,  19,  18,  18,  18,  18,
    18,  17,  17,  17,  17,  17,  16,  16,  16,  16,  16,  15,  15,  15,  15,  15,  15,  14,  14,  14,  14,  14,  14,
    13,  13,  13,  13,  13,  13,  12,  12,  12,  12,  12,  12,  12,  11,  11,  11,  11,  11,  11,  11,  11,  10,  10,
    10,  10,  10,  10,  10,  10,  9,   9,   9,   9,   9,   9,   9,   9,   9,   8,   8,   8,   8,   8,   8,   8,   8,
    8,   8,   8,   7,   7,   7,   7,   7,   7,   7,   7,   7,   7,   7,   6,   6,   6,   6,   6,   6,   6,   6,   6,
    6,   6,   6,   6,   6,   5,   5,   5,   5,   5,   5,   5,   5,   5,   5,   5,   5,   5,   5,   5,   4,   4,   4,
    4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   3,   3,   3,   3,   3,   3,
    3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   2,   2,   2,   2,
    2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,   2,
    2,   2,   2,   2,   2,   2,   2,   2,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
    1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
    1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0
}; 
PS2RNA_OBJ ps2rna_obj[8];

// 100% matching!
void ps2rna_sndcbf(void *obj, void *dt, Sint32 dtlen)
{
    PS2RNA_DTXFMT *fmt;
	PS2RNA_DTXCMD *cmd;
	Sint32 i;
	Sint32 ncmd;
    PS2RNA rna;
    Sint32 psmvol;

    fmt = dt;
    
    cmd = fmt->cmd;  

    ncmd = 0;
    
    for (i = 0; i < 8; i++) 
    {
        rna = &ps2rna_obj[i];
        
        if (rna->used == TRUE) 
        {
            if (ncmd == 128) 
            {
                goto label;
            }
            
            if (rna->ee_plysw != rna->iop_plysw) 
            {
                cmd[ncmd].no = IOPRNA_CMD_SETPSW;
                
                cmd[ncmd].rna = rna->ioprna;
                
                cmd[ncmd].arg1 = rna->ee_plysw;
                
                rna->iop_plysw = rna->ee_plysw;
                
                ncmd++;
            }
            
            if (ncmd == 128) 
            {
                goto label;
            }
            
            if (rna->ee_nch != rna->iop_nch) 
            {
                cmd[ncmd].no = IOPRNA_CMD_SETNCH;
                
                cmd[ncmd].rna = rna->ioprna;
                
                cmd[ncmd].arg1 = rna->ee_nch;
                
                rna->iop_nch = rna->ee_nch;
                
                ncmd++;
            }
            
            if (ncmd == 128) 
            {
                goto label;
            }
            
            if (rna->ee_sfreq != rna->iop_sfreq) 
            {
                cmd[ncmd].no = IOPRNA_CMD_SETSFREQ;
                
                cmd[ncmd].rna = rna->ioprna;
                
                cmd[ncmd].arg1 = rna->ee_sfreq;
                
                rna->iop_sfreq = rna->ee_sfreq;
                
                ncmd++;
            }
            
            if (ncmd == 128) 
            {
                goto label;
            }
            
            if (rna->ee_vol != rna->iop_vol) 
            {
                psmvol = ps2rna_dbtbl[-rna->ee_vol];
                
                cmd[ncmd].no = 5;
                cmd[ncmd].rna = rna->ioprna;
                cmd[ncmd].arg1 = 0;
                cmd[ncmd].arg2 = psmvol;
                ncmd += 1;
                rna->iop_vol = rna->ee_vol;
            }
                
            if (ncmd == 128) 
            {
                goto label;
            }
        }
    } 
    
label:
    fmt->ncmd = ncmd;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    Sint16 unk0;
    void* unk4;
    Sint32 unk8;
    Sint32 unkC;
} PS2RNA_UNK_Item;

typedef struct {
    Sint32 count;
    char pad4[0xC];
    PS2RNA_UNK_Item items[0];
} PS2RNA_UNK_Header;

void ps2rna_sndcbf(Sint32 arg0, Sint32* arg1) {
    ADXRNA rna;

    Sint32 i;
    Sint32 j;
    Sint32 k;

    PS2RNA_UNK_Header* head = (PS2RNA_UNK_Header*)arg1;
    PS2RNA_UNK_Item* items = head->items;
    PS2RNA_UNK_Item* item;

    j = 0;

    for (i = 0; i < 16; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used != 1) {
            continue;
        }

        if (j == 0x80) {
            goto end;
        }

        if (ps2rna_ee_allpause != ps2rna_iop_allpause) {
            items[j].unk0 = 0xB;
            items[j].unk4 = 0;
            items[j].unk8 = ps2rna_ee_allpause;
            ps2rna_iop_allpause = ps2rna_ee_allpause;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk5F != rna->unk5E) {
            items[j].unk0 = 8;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->unk5F;
            rna->unk5E = rna->unk5F;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk30 == 0 && rna->unk31 == 1) {
            items[j].unk0 = 2;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->unk30;
            rna->unk31 = rna->unk30;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk54 != rna->unk58) {
            items[j].unk0 = 0xA;
            items[j].unk8 = rna->unk54;
            items[j].unk4 = rna->unk20;
            rna->unk58 = rna->unk54;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->num_chan != rna->unk33) {
            items[j].unk0 = 3;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->num_chan;
            rna->unk33 = rna->num_chan;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->sfreq != rna->unk38) {
            items[j].unk0 = 4;
            items[j].unk8 = rna->sfreq;
            rna->unk38 = rna->sfreq;
            items[j].unk4 = rna->unk20;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->out_vol != rna->unk40) {
            int y = ps2rna_dbtbl[-rna->out_vol];
            items[j].unk0 = 5;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = 0;
            items[j].unkC = y;
            rna->unk40 = rna->out_vol;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (j == 0x7F) {
            goto end;
        }

        for (k = 0; k < rna->num_chan; k++) {
            if (rna->pan[k] != rna->unk4C[k]) {
                items[j].unk8 = k;
                items[j].unk0 = 9;
                items[j].unk4 = rna->unk20;
                items[j].unkC = rna->pan[k];
                rna->unk4C[k] = rna->pan[k];
                j += 1;
            }
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk30 == 1 && rna->unk31 == 0) {
            items[j].unk0 = 2;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->unk30;
            rna->unk31 = rna->unk30;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }
    }

end:
    head->count = j;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void PS2RNA_Start(PS2RNA rna)
{
    printf("PS2RNA_Start: not implemented\n");

    while (TRUE);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetPlaySw(PS2RNA rna, Sint32 sw);                       
void PS2RNA_SetTransSw(PS2RNA rna, Sint32 sw);                         

// 100% matching!
void PS2RNA_Stop(PS2RNA rna)
{
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_SetPlaySw(rna, 0);
}
