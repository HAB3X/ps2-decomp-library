/* adxb: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_Ac3TermSupply(ADXB adxb) {
    if (adxb->unkBC != 0) {
        ac3termsupplyfunc(adxb->unkBC);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_AhxTermSupply(ADXB adxb) {
    if (adxb->unkB0 != 0) {
        ahxtermsupplyfunc(adxb->unkB0);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_CheckAiff(Sint8 *ibuf)
{
    if ((memcmp(ibuf, "FORM", 4) == 0) && (memcmp(&ibuf[8], "AIFF", 4) == 0))
    {
        return 1;
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_CheckSpsd(Sint8 *ibuf)
{
    return memcmp(ibuf, "SPSD", 4) == 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_CheckWav(Sint8 *ibuf)
{
    if ((memcmp(ibuf, "RIFF", 4) == 0) && (memcmp(&ibuf[8], "WAVE", 4) == 0)) 
    {
        return 1;
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void memcpy2(Sint16 *dst, const Sint16 *src, Sint32 nword);                         

// 100% matching!
void ADXB_CopyExtraBufMono(Sint16 *obuf, Sint32 obsize, Sint32 xsize, Sint32 nxsmpl)
{
    memcpy2(obuf, &obuf[obsize], nxsmpl);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
ADXPD ADXPD_Create(void);
void ADXB_Destroy(ADXB adxb);
void* adxb_DefGetWr(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *lp_nsmpl);
void adxb_DefAddWr(void *obj, Sint32 wlen, Sint32 wnsmpl);
static ADX_BASIC adxb_obj[8];

// 100% matching!
ADXB ADXB_Create(Sint32 maxnch, Sint16 *obuf, Sint32 bsize, Sint32 bdist)
{
    Sint32 no;
	ADXB adxb1;
    ADXB adxb2;

    for (no = 0; no < 8; no++)
    {
        adxb1 = &adxb_obj[no];
        
        if (adxb1->used == FALSE) 
        {  
            break;
        }
    }

    if (no == 8)
    {
        return NULL;
    }

    adxb2 = &adxb_obj[no];
    
    memset(adxb2, 0, sizeof(ADX_BASIC));
    
    adxb2->used = TRUE;
    
    adxb2->xpd = ADXPD_Create();

    if (adxb2->xpd == NULL) 
    {
        ADXB_Destroy(adxb2);
        
        return NULL;
    }

    adxb2->maxnch = maxnch;
    
    adxb2->pcmbuf = obuf;
    
    adxb2->pcmbsize = bsize;
    adxb2->pcmbdist = bdist;
    
    adxb2->getwrfunc = adxb_DefGetWr;
    adxb2->addwrfunc = adxb_DefAddWr;
    
    adxb2->getwrobj = adxb2;
    adxb2->addwrobj = adxb2;
    
    return adxb2;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x20];
    s32 unk3C;
    s32 unk40;
    char pad44[0x44];
    s32 unk88;
    s32 unk8C;
} ADXB_UNK_0;

typedef struct {
    char pad0[0x10];
} ADXB_UNK_1;

typedef struct {
    char pad[1];
} ADXPD_OBJ;
typedef ADXPD_OBJ *ADXPD;

typedef struct {
    s16 unk0;
    char pad2[6];
    ADXPD adxpd;
    char padC[0x2C];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    char pad48[0x30];
    s32 unk78;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    char pad88[0x40];
    s32 unkC8;
    ADXB_UNK_1 adxb_unk_1;
    s16 unkDC;
    s16 unkDE;
    s16 unkE0;
    char padE2[0xE];
} ADXB_OBJ;
typedef ADXB_OBJ *ADXB;

#define ADXB_MAX_OBJ 0x10

ADXB_OBJ adxb_obj[ADXB_MAX_OBJ];

ADXPD ADXPD_Create();
void ADXB_Destroy(ADXB);

s32 adxb_DefGetWr(ADXB_UNK_0* arg0, s32* arg1, s32* arg2, s32* arg3);
void adxb_DefAddWr(ADXB_UNK_0* arg0, s32 arg1, s32 arg2);

ADXB ADXB_Create(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ADXB adxb;
    ADXB chk_adxb;
    ADXPD adxpd;
    s32 i;

    for (i = 0; i < ADXB_MAX_OBJ; i++) {
        chk_adxb = &adxb_obj[i];
        
        if (chk_adxb->unk0 == 0) {
            break;
        }
    }

    if (i == ADXB_MAX_OBJ) {
        return NULL;
    }

    adxb = &adxb_obj[i];
    memset(adxb, 0, sizeof(ADXB_OBJ));
    adxb->unk0 = 1;
    adxpd = ADXPD_Create();
    adxb->adxpd = adxpd;

    if (adxpd == NULL) {
        ADXB_Destroy(adxb);
        return NULL;
    }

    adxb->unk38 = arg0;
    adxb->unk3C = arg1;
    adxb->unk40 = arg2;
    adxb->unk44 = arg3;
    adxb->unk78 = &adxb_DefGetWr;
    adxb->unk80 = &adxb_DefAddWr;
    adxb->unk7C = adxb;
    adxb->unk84 = adxb;
    adxb->unkC8 = 0;
    adxb->unkDC = 0;
    adxb->unkDE = -0x80;
    adxb->unkE0 = -0x80;
    memset(&adxb->adxb_unk_1, 0, sizeof(ADXB_UNK_1));
    return adxb;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXPD_SetCoef(ADXPD_OBJ*, Sint32, Sint16);              /* extern */
void ADXPD_SetDly(ADXPD_OBJ*, Sint16*, Sint16*);             /* extern */
void ADXPD_SetExtPrm(ADXPD_OBJ*, Sint16, Sint16, Sint16);       /* extern */

Sint32 adxb_get_key(ADXB adxb, Uint8 arg1, Uint8 arg2, Sint32 arg3, Sint16 *arg4, Sint16 *arg5, Sint16 *arg6);

Sint32 ADXB_DecodeHeaderAdx(ADXB adxb, void* header, Sint32 len) {
    Sint16 audio_offset; // 0x40

    adxb->unk2 = 1;

    if (ADX_DecodeInfo(header, len, &audio_offset, &adxb->unkC, &adxb->unkD, &adxb->unkF, &adxb->unkE, &adxb->unk14, &adxb->unk18, &adxb->unk10) < 0) {
        return 0;
    }
    
    if (ADX_DecodeInfoExADPCM2(header, len, &adxb->unk1C) < 0) {
        return 0;
    }
    
    ADXPD_SetCoef(adxb->adxpd, adxb->unk14, adxb->unk1C);
    ADX_DecodeInfoExLoop(header, len, &adxb->unk20, &adxb->unk24, &adxb->unk26, &adxb->unk28, &adxb->unk2C, &adxb->unk30, &adxb->unk34);

    adxb->unk58 = adxb->unkE;
    adxb->unk5C = adxb->unkF;
    adxb->unk60 = adxb->unk10;
    adxb->unk64 = adxb->unk3C;
    adxb->unk68 = adxb->unk40;
    adxb->unk6C = adxb->unk44;
    adxb->unk7C = adxb->unk48;
    adxb->unk7E = adxb->unk4A;
    adxb->unk80 = &adxb->unk4C;
    adxb->unk9C = 0;
    adxb->unkA8 = 0;

    memset(&adxb->unk4C, 0, 4);

    return audio_offset;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADX_DecodeInfo(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk);
Sint32 ADX_DecodeInfoExADPCM2(Sint8 *ibuf, Sint32 ibuflen, Sint16 *cof);
void ADXPD_SetCoef(ADXPD xpd, Sint32 sfreq, Sint32 cof);          
Sint32 ADX_DecodeInfoExLoop(Sint8 *ibuf, Sint32 ibuflen, Sint32 *lp_ins_nsmpl, Sint16 *nloop, Sint16 *lp_type, Sint32 *lp_spos, Sint32 *lp_sofst, Sint32 *lp_epos, Sint32 *lp_eofst);

// 100% matching!
Sint32 ADXB_DecodeHeaderAdx(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen)
{
    Sint16 dlen;

    adxb->hdcdflag = 1;

    if (ADX_DecodeInfo(ibuf, ibuflen, &dlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl) < 0)
    {
        return 0;
    }
    
    if (ADX_DecodeInfoExADPCM2(ibuf, ibuflen, &adxb->cof) < 0) 
    {
        return 0;
    }
    
    ADXPD_SetCoef(adxb->xpd, adxb->sfreq, adxb->cof);
    
    ADX_DecodeInfoExLoop(ibuf, ibuflen, &adxb->lp_ins_nsmpl, &adxb->nloop, &adxb->lp_type, &adxb->lp_spos, &adxb->lp_sofst, &adxb->lp_epos, &adxb->lp_eofst);

    adxb->fmttype = 0;
    
    adxb->curwpos = 0;
    
    adxb->dp.nch = adxb->nch;
    
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    
    adxb->dp.pcmbuf = (Sint8*)adxb->pcmbuf;
    
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    
    adxb->unk7C = adxb->unk48; // no idea what these fields are
    adxb->unk7E = adxb->unk4A;
 
    adxb->ndeclen = (Sint32)&adxb->unk4C; // looks wrong...

    memset((void*)adxb->ndeclen, 0, sizeof(Sint32));

    return dlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADX_DecodeInfoAiff(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk);       

Sint32 ADXB_DecodeHeaderAiff(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen)
{
	Sint16 dlen;

    // not from the debug info
    Sint32 v0, t0;
    Sint32 t3;

    adxb->hdcdflag = 1;
    v0 = ADX_DecodeInfoAiff (
        ibuf, ibuflen, 
        &dlen, &adxb->code, 
        &adxb->bps, &adxb->blklen, 
        &adxb->nch, &adxb->sfreq, 
        &adxb->total_nsmpl, 
        &adxb->blknsmpl
    );

    if (v0 < 0) 
        return 0;

    t3 = (Sint32)&adxb->unk4C;
    t0 = 3;
    adxb->cof = 0;
    adxb->unk4A = 0;
    adxb->unk48 = 0;
    adxb->nloop = adxb->lp_type = 0;
    adxb->lp_ins_nsmpl = 
    adxb->lp_spos = 
    adxb->lp_sofst = 
    adxb->lp_epos = 
    adxb->lp_eofst = 0; 
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->dp.pcmbuf = (Sint8*)adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->unk7C = 0;
    adxb->unk7E = 0;
    adxb->unk80 = t3; 
    adxb->curwpos = 0;
    adxb->total_ndecsmpl = 0;
    adxb->fmttype = 3;
    if (adxb->bps == 8) {
        adxb->cdctype = 1;
    }
    else {
        adxb->cdctype = 0;
    }


    memset((void*)t3, 0, 4);
    
    return dlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADX_DecodeInfoAu(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk, Sint32 *cdc);   

// 100% matching!
Sint32 ADXB_DecodeHeaderAu(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen) 
{
	Sint16 dlen;
	Sint32 cdc;
    Sint32 temp;

    adxb->hdcdflag = 1;

    if (ADX_DecodeInfoAu(ibuf, ibuflen, &dlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &cdc) < 0) 
    {
        return 0;
    }

    temp = (Sint32)&adxb->unk4C;
    
    adxb->cof = 0;
    
    adxb->unk4A = 0;
    adxb->unk48 = 0;
    
    adxb->nloop = adxb->lp_type = 0;
    
    adxb->lp_ins_nsmpl = adxb->lp_spos = adxb->lp_sofst = adxb->lp_epos = adxb->lp_eofst = 0; 
    
    adxb->dp.nch = adxb->nch;
    
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    
    adxb->dp.pcmbuf = (Sint8*)adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    
    adxb->unk7C = 0;
    adxb->unk7E = 0;
    
    adxb->unk80 = temp; 
    
    adxb->curwpos = 0;
    
    adxb->total_ndecsmpl = 0;
    
    adxb->fmttype = 4;
    adxb->cdctype = cdc;

    memset((void*)temp, 0, sizeof(Sint32));
    
    return dlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADX_DecodeInfoSpsd(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk, Sint16 *cdc);  

// 100% matching!
Sint32 ADXB_DecodeHeaderSpsd(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen)
{
	Sint16 dlen;
    Sint32 temp;

    adxb->hdcdflag = 1;

    if (ADX_DecodeInfoSpsd(ibuf, ibuflen, &dlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype) < 0) 
    {
        return 0;
    }

    temp = (Sint32)&adxb->unk4C;
    
    adxb->cof = 0;
    
    adxb->unk4A = 0;
    adxb->unk48 = 0;
    
    adxb->nloop = adxb->lp_type = 0;
    
    adxb->lp_ins_nsmpl = adxb->lp_spos = adxb->lp_sofst = adxb->lp_epos = adxb->lp_eofst = 0; 
    
    adxb->dp.nch = adxb->nch;
    
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    
    adxb->dp.pcmbuf = (Sint8*)adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    
    adxb->unk7C = 0;
    adxb->unk7E = 0;
    
    adxb->unk80 = temp; 
    
    adxb->curwpos = 0;
    
    adxb->total_ndecsmpl = 0;
    
    adxb->fmttype = 2;

    memset((void*)temp, 0, sizeof(Sint32));
    
    return dlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADX_DecodeInfoWav(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk, Sint16 *cdc);  

// 100% matching!
Sint32 ADXB_DecodeHeaderWav(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen)
{
	Sint16 dlen;
    Sint32 temp;

    adxb->hdcdflag = 1;

    if (ADX_DecodeInfoWav(ibuf, ibuflen, &dlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype) < 0) 
    {
        return 0;
    }

    temp = (Sint32)&adxb->unk4C;
    
    adxb->cof = 0;
    
    adxb->unk4A = 0;
    adxb->unk48 = 0;
    
    adxb->nloop = adxb->lp_type = 0;
    
    adxb->lp_ins_nsmpl = adxb->lp_spos = adxb->lp_sofst = adxb->lp_epos = adxb->lp_eofst = 0; 
    
    adxb->dp.nch = adxb->nch;
    
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    
    adxb->dp.pcmbuf = (Sint8*)adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    
    adxb->unk7C = 0;
    adxb->unk7E = 0;
    
    adxb->unk80 = temp; 
    
    adxb->curwpos = 0;
    
    adxb->total_ndecsmpl = 0;
    
    adxb->fmttype = 1;

    memset((void*)temp, 0, sizeof(Sint32));
    
    return dlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXPD_Destroy(ADXPD xpd);                     

// 100% matching!
void ADXB_Destroy(ADXB adxb)
{
    if (adxb != NULL) 
    {
        ADXPD_Destroy(adxb->xpd);
        
        memset(adxb, 0, sizeof(ADX_BASIC));
        
        adxb->used = FALSE;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    char pad[1];
} ADXPD_OBJ;
typedef ADXPD_OBJ *ADXPD;

typedef struct {
    s16 unk0;
    char pad2[6];
    ADXPD adxpd;
    char padC[0xE4];
} ADXB_OBJ;
typedef ADXB_OBJ *ADXB;

void ADXPD_Destroy(ADXPD);

void ADXB_Destroy(ADXB adxb) {
    ADXPD adxpd;

    if (adxb != NULL) {
        adxpd = adxb->adxpd;
        adxb->adxpd = 0;
        ADXPD_Destroy(adxpd);
        memset(adxb, 0, sizeof(ADXB_OBJ));
        adxb->unk0 = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_CopyExtraBufMono(Sint16 *obuf, Sint32 obsize, Sint32 xsize, Sint32 nxsmpl);    
void ADXB_CopyExtraBufSte(Sint16 *obuf, Sint32 obsize, Sint32 obdist, Sint32 nxsmpl);       
Sint32 ADXPD_GetNumBlk(ADXPD xpd);                 

void ADXB_EndDecode(/* s4 20 */ ADXB adxb) {
	/* s6 22 */ AdxDecPara *dp = &adxb->dp;
	/* s1 17 */ Sint32 blknsmpl = dp->blknsmpl;
	/* s3 19 */ Sint32 blksize = dp->blksize;
	/* s2 18 */ Sint32 lppos = dp->lp_nsmpl;
	/* s5 21 */ Sint32 wpos;
	/* fp 30 */ Sint16 *pcmbuf = (Sint16*)dp->pcmbuf;
	/* s7 23 */ Sint32 pcmbsize;
	/* 0x0(sp) */ Sint32 pcmbdist; /* v0 2 */ Sint32 ndecblk; /* s0 16 */ Sint32 ndecsmpl; /* s0 16 */ Sint32 ndelsmpl;
    

    pcmbsize = adxb->pcmbsize;
    pcmbdist = adxb->pcmbdist;
    wpos = dp->wpos;

    
    
    
    ndecsmpl = (dp->lp_nsmpl + blknsmpl - 1) % blknsmpl;
    lppos = (dp->lp_nsmpl + blknsmpl - 1) / blknsmpl;
    ndelsmpl = blknsmpl - 1 - ndecsmpl;

    ndecblk = ADXPD_GetNumBlk(adxb->xpd);

    
    
    
    blknsmpl = (ndecblk * blknsmpl) / dp->nch;
    
    
    
    
    
    
    
    ndecsmpl = (ndecblk < lppos) ? blknsmpl : blknsmpl - ndelsmpl;

    
    adxb->total_decsmpl = ndecsmpl;
    adxb->total_decdtlen = ndecblk * blksize;
    
    wpos += adxb->total_decsmpl;
    if (wpos >= pcmbsize) {
        wpos -= pcmbsize;
        if (dp->nch == 2) {
            ADXB_CopyExtraBufSte(pcmbuf, pcmbsize, pcmbdist, wpos);
        } else {
            ADXB_CopyExtraBufMono(pcmbuf, pcmbsize, pcmbdist, wpos);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s32 ADXPD_GetNumBlk(ADXPD_OBJ *);

void ADXB_EndDecode(ADXB_OBJ *adxb) {
    s32 s1, s2, sp0, s3, s0, _s0, _s1, v0, v1, temp_div;
    s32 s7, s8;
    ADXB_UNK *s5;
    s32 s4;
    s32 tmp1, tmp3;

    s5 = &adxb->unk48;
    s3 = s5->unkC;
    s1 = s5->unk10;
    s8 = s5->unk14;
    s4 = s5->unk20;
    sp0 = adxb->unk44;
    s7 = adxb->unk40;

    temp_div = s5->unk28 + s1 - 1;

    // Force mfhi before mflo and multiplication operand order
    s0 = temp_div % s1;
    _s0 = s1 - s0 - 1;
    s2 = temp_div / s1;

    v0 = ADXPD_GetNumBlk(adxb->adxpd);

    tmp1 = v0 * s1;
    s1 = tmp1;

    s2 = s2 * s5->unk8;

    tmp3 = v0 * s3;
    s3 = tmp3;

    s1 = s1 / s5->unk8;

    adxb->dec_num_sample = (v0 < s2) ? s1 : s1 - _s0;
    s4 += adxb->dec_num_sample;
    adxb->dec_data_len = s3;

    if (s4 >= s7) {
        s4 -= s7;
        if ((s5->unk8 == 2) || (adxb->unkE4 != 0)) {
            ADXB_CopyExtraBufSte(s8, s7, sp0, s4);
        } else {
            ADXB_CopyExtraBufMono(s8, s7, sp0, s4);
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXB_EntryAddWrFunc(ADXB adxb, void (*func)(), void *obj)
{
    adxb->addwrfunc = func;
    adxb->addwrobj = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXB_EntryData(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen)
{
    if (adxb->fmttype == 0) 
    {
        adxb->dp.ibuf = ibuf;
        
        adxb->dp.niblk = ibuflen / adxb->blklen;
        
        adxb->ndecsmpl = 0;

        adxb->total_decsmpl = 0;
        adxb->total_decdtlen = 0;
    } 
    else 
    {
        adxb->dp.ibuf = ibuf;
        
        adxb->dp.niblk = ibuflen / ((adxb->bps / 8) * adxb->nch);
        
        adxb->ndecsmpl = 0;
        
        adxb->total_decsmpl = 0;
        adxb->total_decdtlen = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_EntryData(ADXB adxb, Sint32 arg1, Sint32 arg2) {
    if (adxb->unk98 == 0) {
        adxb->unk48 = arg1;
        adxb->unk4C = arg2 / adxb->block_size;
        adxb->unk74 = 0;
        adxb->unk90 = 0;
        adxb->unk94 = 0;
    } else {
        adxb->unk48 = arg1;
        adxb->unk4C = arg2 / ((adxb->sample_bitdepth / 8) * adxb->channel_count);
        adxb->unk74 = 0;
        adxb->unk90 = 0;
        adxb->unk94 = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXB_EntryGetWrFunc(ADXB adxb, void* (*func)(), void *obj)
{
    adxb->getwrfunc = func;
    adxb->getwrobj = obj;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_EntryGetWrFunc(ADXB arg0, s32 arg1, s32 arg2) {
    arg0->unk78 = arg1;
    arg0->unk7C = arg2;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_EvokeExpandMono(ADXB adxb, Sint32 nblk);
void ADXB_EvokeExpandSte(ADXB adxb, Sint32 nblk); 

void ADXB_EvokeDecode(/* a0 4 */ ADXB adxb) {
	/* a1 5 */ AdxDecPara *dp = &adxb->dp;
	/* t7 15 */ Sint32 pcmbsize;
	/* a3 7 */ Sint32 lppos; /* a1 5 */ Sint32 ndelsmpl; /* t4 12 */ Sint32 nroom;
    /* t3 11 */ Sint32 nendblk; /* v1 3 */ Sint32 nendsmpl; /* t0 8 */ Sint32 wpos;
	/* t2 10 */ Sint32 niblk; /* t1 9 */ Sint32 blknsmpl; Sint32 t; Sint32 tt;
    

    niblk = dp->niblk / dp->nch;
    
    pcmbsize = dp->pcmbsize;
    wpos = dp->wpos;
    nroom = dp->nroom;
    blknsmpl = dp->blknsmpl;
    
    
    lppos = dp->lp_nsmpl;

    
    
    
    ndelsmpl = (lppos + blknsmpl - 1) / blknsmpl;
    nendsmpl = (lppos + blknsmpl - 1) % blknsmpl;
    nendsmpl = blknsmpl - 1 - nendsmpl;
    
    nendblk = (pcmbsize - wpos + blknsmpl - 1) / blknsmpl;
    tt = nendblk * blknsmpl;
    if (ndelsmpl < nendblk) {
        if ((wpos + tt - nendsmpl) < pcmbsize) {
            nendblk += 1;
        }
    }

    if (lppos < nroom) { nroom += nendsmpl; }

    t = nroom / blknsmpl;
    niblk = MIN(t, niblk);
    
    
    
    
    
    
    
    niblk = MIN(ndelsmpl, niblk);


    
    niblk = MIN(nendblk, niblk);

    
    if (dp->nch == 2) {
        ADXB_EvokeExpandSte(adxb, niblk);
    } else {
        ADXB_EvokeExpandMono(adxb, niblk);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2 -Wunused
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void ADXB_EvokeDecode(ADXB adxb) {
    ADXB_UNK* unk = &adxb->unk48;
    Sint32 temp_a1_2;
    Sint32 temp_lo;
    Sint32 temp_lo_2;
    Sint32 temp_lo_3;
    Sint32 temp_t0;
    Sint32 temp_t2;
    Sint32 temp_t7;
    Sint32 var_t3;
    Sint32 var_t1;
    Sint32 var_t4;
    Sint32 var_a3;

    temp_lo = unk->unk4 / unk->unk8;
    temp_t7 = unk->unk18;
    var_t1 = unk->unk10;
    temp_t0 = unk->unk20;
    var_a3 = unk->unk28;

    temp_lo_2 = (var_a3 + var_t1 - 1) / var_t1;
    var_t3 = (temp_t7 - temp_t0 + var_t1 - 1) / var_t1;
    temp_a1_2 = var_t1 - (var_a3 + var_t1 - 1) % var_t1 - 1;

    var_t4 = unk->unk24;
    temp_lo_3 = var_t3 * var_t1;

    if (temp_lo_2 < var_t3) {
        if ((temp_t0 + temp_lo_3 - temp_a1_2) < temp_t7) {
            var_t3 += 1;
        }
    }

    if (var_a3 < var_t4) {
        var_t4 += temp_a1_2;
    }

    temp_t2 = MIN(var_t4 / var_t1, temp_lo);
    temp_t2 = MIN(temp_lo_2, temp_t2);
    temp_t2 = MIN(var_t3, temp_t2);

    if (unk->unk8 == 2) {
        ADXB_EvokeExpandSte(adxb, temp_t2);
    } else if (adxb->unkE4 != 0) {
        ADXB_EvokeExpandPl2(adxb, temp_t2);
    } else {
        ADXB_EvokeExpandMono(adxb, temp_t2);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXPD_EntryMono(ADXPD xpd, Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l);
void ADXPD_Start(ADXPD xpd);                 

// 100% matching!
void ADXB_EvokeExpandMono(ADXB adxb, Sint32 nblk) 
{
	AdxDecPara *dp;
	ADXPD xpd;
	Sint16 *obuf_l;

    dp = &adxb->dp;

    xpd = adxb->xpd;

    obuf_l = (Sint16*)dp->pcmbuf;
    
    obuf_l += dp->wpos;
    
    ADXPD_EntryMono(xpd, dp->ibuf, nblk, obuf_l);
    
    ADXPD_Start(xpd);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_ExecOneAdx(ADXB adxb);            
void ADXB_ExecOneAiff(ADXB adxb);                            
void ADXB_ExecOneAu(ADXB adxb);                           
void ADXB_ExecOneSpsd(ADXB adxb);                             
void ADXB_ExecOneWav(ADXB adxb);  

// 100% matching!
void ADXB_ExecHndl(ADXB adxb) 
{
    if (adxb->fmttype == 0) 
    {
        ADXB_ExecOneAdx(adxb);
    } 
    else if (adxb->fmttype == 2) 
    {
        ADXB_ExecOneSpsd(adxb);
    } 
    else if (adxb->fmttype == 3)
    {
        ADXB_ExecOneAiff(adxb);
    } 
    else if (adxb->fmttype == 4) 
    {
        ADXB_ExecOneAu(adxb);
    } 
    else if (adxb->fmttype == 1) 
    {
        ADXB_ExecOneWav(adxb);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_ExecHndl(ADXB adxb) {
    if (adxb->format == 0) {
        ADXB_ExecOneAdx(adxb);
    } else if (adxb->format == 10) {
        ADXB_ExecOneAhx(adxb);
    } else if (adxb->format == 2) {
        ADXB_ExecOneSpsd(adxb);
    } else if (adxb->format == 3) {
        ADXB_ExecOneAiff(adxb);
    } else if (adxb->format == 4) {
        ADXB_ExecOneAu(adxb);
    } else if (adxb->format == 1) {
        ADXB_ExecOneWav(adxb);
    } else if (adxb->format == 15) {
        ADXB_ExecOneAc3(adxb);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_EndDecode(ADXB adxb);                 
void ADXB_EvokeDecode(ADXB adxb);                    
void ADXPD_ExecHndl(ADXPD xpd);                
Sint32 ADXPD_GetStat(ADXPD xpd);                 
void ADXPD_Reset(ADXPD xpd);                           

// 100% matching!
void ADXB_ExecOneAdx(ADXB adxb) 
{
    if (adxb->stat == 1)
    {
        if (ADXPD_GetStat(adxb->xpd) == 0) 
        {
            adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);
            
            ADXB_EvokeDecode(adxb);
            
            adxb->stat = 2;
        }
    }
    
    if (adxb->stat == 2) 
    {
        ADXPD_ExecHndl(adxb->xpd);
        
        if (ADXPD_GetStat(adxb->xpd) == 3) 
        {
            ADXB_EndDecode(adxb);
            
            ADXPD_Reset(adxb->xpd);
            
            adxb->addwrfunc(adxb->addwrobj, adxb->total_decdtlen, adxb->total_decsmpl);
            
            adxb->stat = 3;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_EndDecode(ADXB_OBJ*);                        /* extern */
void ADXB_EvokeDecode(ADXB_OBJ*);                      /* extern */
void ADXPD_ExecHndl(ADXPD_OBJ*);                       /* extern */
Sint32 ADXPD_GetStat(ADXPD_OBJ*);                      /* extern */

void ADXB_ExecOneAdx(ADXB adxb) {
    ADXPD adxpd;
    Sint16 temp_a1;
    Sint16* temp_a2;
    Sint32 temp_a3;
    Sint32 temp_a3_2;
    Sint32 i;

    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->adxpd) == 0) {
            adxb->get_wr(adxb->object, &adxb->unk48.unk20, &adxb->unk48.unk24, &adxb->unk48.unk28);
            ADXB_EvokeDecode(adxb);
            adxb->stat = 2;
        }
    }

    if (adxb->stat == 2) {
        ADXPD_ExecHndl(adxb->adxpd);

        if (ADXPD_GetStat(adxb->adxpd) == 3) {
            if (adxb->unkE4 != 0) {
                adxpd = adxb->adxpd;
                
                for (i = 0; i < (adxpd->unk10 << 5); i++) {
                    temp_a3 = i * 2;
                    temp_a2 = temp_a3 + adxpd->unk20;
                    temp_a1 = *temp_a2;
                    temp_a3_2 = adxpd->unk24 + temp_a3;
                    ((void (*)(ADXB_OBJ*, Sint16, Sint16*, Sint32)) pl2encodefunc)(adxb, temp_a1, temp_a2, temp_a3_2);
                }
            }

            ADXB_EndDecode(adxb);
            ADXPD_Reset(adxb->adxpd);
            ((void (*)(Sint32, Sint32, Sint32)) adxb->unk80)(adxb->unk84, adxb->dec_data_len, adxb->dec_num_sample);
            adxb->stat = 3;
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_ExecOneAiff16(ADXB adxb);                          
void ADXB_ExecOneAiff8(ADXB adxb);   

// 100% matching!
void ADXB_ExecOneAiff(ADXB adxb)
{
    if (adxb->cdctype == 1)
    {
        ADXB_ExecOneAiff8(adxb);
    }
    else 
    {
        ADXB_ExecOneAiff16(adxb);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXPD_GetStat(ADXPD xpd);                        

// 100% matching!
void ADXB_ExecOneAiff16(ADXB adxb)
{
	AdxDecPara *dp;
	Uint16 *pcmbuf;
	Uint16 *pcmbuf_l;
	Uint16 *pcmbuf_r;
    Uint16 tmp;
	Uint16 *ibuf;
	Sint32 i;
	Sint32 ndata;

    dp = &adxb->dp;

    ibuf = (Uint16*)dp->ibuf;
    
    if ((adxb->stat == 1) && (ADXPD_GetStat(adxb->xpd) == 0)) 
    {
        adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);

        ndata = dp->pcmbsize - dp->wpos;
        
        ndata = (dp->nroom < ndata) ? dp->nroom : ndata;
        ndata = (dp->niblk < ndata) ? dp->niblk : ndata;

        pcmbuf = (Uint16*)dp->pcmbuf;
        
        pcmbuf_l = &pcmbuf[dp->wpos];
        
        if (adxb->nch == 2) 
        {
            pcmbuf_r = &pcmbuf[dp->pcmbdist + dp->wpos];
            
            for (i = 0; i < ndata; i++) 
            {
                tmp = ibuf[i * 2];
                
                pcmbuf_l[i] = (tmp / 256) | (tmp * 256);
                
                tmp = ibuf[(i * 2) + 1];
                
                pcmbuf_r[i] = (tmp / 256) | (tmp * 256);
            }
        } 
        else 
        {
            for (i = 0; i < ndata; i++)
            {
                tmp = ibuf[i];
                
                pcmbuf_l[i] = (tmp / 256) | (tmp * 256);
            }
        }
        
        adxb->total_decsmpl = ndata;
        adxb->total_decdtlen = ndata * (adxb->nch << 1);
        
        adxb->stat = 2;
    }
    
    if (adxb->stat == 2)
    {
        adxb->addwrfunc(adxb->addwrobj, adxb->total_decdtlen, adxb->total_decsmpl);
        
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXPD_GetStat(ADXPD xpd);                        

// 100% matching!
void ADXB_ExecOneAiff8(ADXB adxb) 
{
	AdxDecPara *dp;
	Uint16 *pcmbuf;
	Uint16 *pcmbuf_l;
	Uint16 *pcmbuf_r;
	Uint8 *ibuf;
	Sint32 i;
	Sint32 ndata;

    dp = &adxb->dp;

    ibuf = (Uint8*)dp->ibuf;
    
    if ((adxb->stat == 1) && (ADXPD_GetStat(adxb->xpd) == 0)) 
    {
        adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);

        ndata = dp->pcmbsize - dp->wpos;
        
        ndata = (dp->nroom < ndata) ? dp->nroom : ndata;
        ndata = (dp->niblk < ndata) ? dp->niblk : ndata;

        pcmbuf = (Uint16*)dp->pcmbuf;
        
        pcmbuf_l = &pcmbuf[dp->wpos];
        
        if (adxb->nch == 2) 
        {
            pcmbuf_r = &pcmbuf[dp->pcmbdist + dp->wpos];
            
            for (i = 0; i < ndata; i++) 
            {
                pcmbuf_l[i] = ibuf[i * 2] * 256;
                pcmbuf_r[i] = ibuf[(i * 2) + 1] * 256;
            }
        } 
        else 
        {
            for (i = 0; i < ndata; i++)
            {
                pcmbuf_l[i] = ibuf[i] * 256;
            }
        }
        
        adxb->total_decsmpl = ndata;
        adxb->total_decdtlen = ndata * adxb->nch;
        
        adxb->stat = 2;
    }
    
    if (adxb->stat == 2)
    {
        adxb->addwrfunc(adxb->addwrobj, adxb->total_decdtlen, adxb->total_decsmpl);
        
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_ExecOneAu16(ADXB adxb);                          
void ADXB_ExecOneAu8(ADXB adxb);                            
void ADXB_ExecOneAuUlaw(ADXB adxb);                       

// 100% matching!
void ADXB_ExecOneAu(ADXB adxb)
{
    if (adxb->cdctype == 2) 
    {
        ADXB_ExecOneAuUlaw(adxb);
    } 
    else if (adxb->cdctype == 1)
    {
        ADXB_ExecOneAu8(adxb);
    } 
    else
    {
        ADXB_ExecOneAu16(adxb);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXPD_GetStat(ADXPD xpd);                        

// 100% matching!
void ADXB_ExecOneAu16(ADXB adxb)
{
	AdxDecPara *dp;
	Uint16 *pcmbuf;
	Uint16 *pcmbuf_l;
	Uint16 *pcmbuf_r;
    Uint16 tmp;
	Uint16 *ibuf;
	Sint32 i;
	Sint32 ndata;

    dp = &adxb->dp;

    ibuf = (Uint16*)dp->ibuf;
    
    if ((adxb->stat == 1) && (ADXPD_GetStat(adxb->xpd) == 0)) 
    {
        adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);

        ndata = dp->pcmbsize - dp->wpos;
        
        ndata = (dp->nroom < ndata) ? dp->nroom : ndata;
        ndata = (dp->niblk < ndata) ? dp->niblk : ndata;

        pcmbuf = (Uint16*)dp->pcmbuf;
        
        pcmbuf_l = &pcmbuf[dp->wpos];
        
        if (adxb->nch == 2) 
        {
            pcmbuf_r = &pcmbuf[dp->pcmbdist + dp->wpos];
            
            for (i = 0; i < ndata; i++) 
            {
                tmp = ibuf[i * 2];
                
                pcmbuf_l[i] = (tmp / 256) | (tmp * 256);
                
                tmp = ibuf[(i * 2) + 1];
                
                pcmbuf_r[i] = (tmp / 256) | (tmp * 256);
            }
        } 
        else 
        {
            for (i = 0; i < ndata; i++)
            {
                tmp = ibuf[i];
                
                pcmbuf_l[i] = (tmp / 256) | (tmp * 256);
            }
        }
        
        adxb->total_decsmpl = ndata;
        adxb->total_decdtlen = ndata * (adxb->nch << 1);
        
        adxb->stat = 2;
    }
    
    if (adxb->stat == 2)
    {
        adxb->addwrfunc(adxb->addwrobj, adxb->total_decdtlen, adxb->total_decsmpl);
        
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXPD_GetStat(ADXPD xpd);                        

// 100% matching!
void ADXB_ExecOneAu8(ADXB adxb) 
{
	AdxDecPara *dp;
	Uint16 *pcmbuf;
	Uint16 *pcmbuf_l;
	Uint16 *pcmbuf_r;
	Uint8 *ibuf;
	Sint32 i;
	Sint32 ndata;

    dp = &adxb->dp;

    ibuf = (Uint8*)dp->ibuf;
    
    if ((adxb->stat == 1) && (ADXPD_GetStat(adxb->xpd) == 0)) 
    {
        adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);

        ndata = dp->pcmbsize - dp->wpos;
        
        ndata = (dp->nroom < ndata) ? dp->nroom : ndata;
        ndata = (dp->niblk < ndata) ? dp->niblk : ndata;

        pcmbuf = (Uint16*)dp->pcmbuf;
        
        pcmbuf_l = &pcmbuf[dp->wpos];
        
        if (adxb->nch == 2) 
        {
            pcmbuf_r = &pcmbuf[dp->pcmbdist + dp->wpos];
            
            for (i = 0; i < ndata; i++) 
            {
                pcmbuf_l[i] = ibuf[i * 2] * 256;
                pcmbuf_r[i] = ibuf[(i * 2) + 1] * 256;
            }
        } 
        else 
        {
            for (i = 0; i < ndata; i++)
            {
                pcmbuf_l[i] = ibuf[i] * 256;
            }
        }
        
        adxb->total_decsmpl = ndata;
        adxb->total_decdtlen = ndata * adxb->nch;
        
        adxb->stat = 2;
    }
    
    if (adxb->stat == 2)
    {
        adxb->addwrfunc(adxb->addwrobj, adxb->total_decdtlen, adxb->total_decsmpl);
        
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXPD_GetStat(ADXPD xpd);                        

// 100% matching!
void ADXB_ExecOneSpsd(ADXB adxb) 
{
	AdxDecPara *dp;
	Uint16 *pcmbuf;
	Uint16 *pcmbuf_l;
	Uint16 *pcmbuf_r;
	Uint16 *ibuf;
	Sint32 i;
	Sint32 ndata;

    dp = &adxb->dp;

    ibuf = (Uint16*)dp->ibuf;
    
    if ((adxb->stat == 1) && (ADXPD_GetStat(adxb->xpd) == 0)) 
    {
        adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);

        ndata = dp->pcmbsize - dp->wpos;
        
        ndata = (dp->nroom < ndata) ? dp->nroom : ndata;
        ndata = (dp->niblk < ndata) ? dp->niblk : ndata;

        pcmbuf = (Uint16*)dp->pcmbuf;
        
        pcmbuf_l = &pcmbuf[dp->wpos];
        
        if (adxb->nch == 2) 
        {
            pcmbuf_r = &pcmbuf[dp->pcmbdist + dp->wpos];
            
            for (i = 0; i < ndata; i++) 
            {
                pcmbuf_l[i] = ibuf[i * 2];
                pcmbuf_r[i] = ibuf[(i * 2) + 1];
            }
        } 
        else 
        {
            for (i = 0; i < ndata; i++)
            {
                pcmbuf_l[i] = ibuf[i];
            }
        }
        
        adxb->total_decsmpl = ndata;
        adxb->total_decdtlen = ndata * (adxb->nch << 1);
        
        adxb->stat = 2;
    }
    
    if (adxb->stat == 2)
    {
        adxb->addwrfunc(adxb->addwrobj, adxb->total_decdtlen, adxb->total_decsmpl);
        
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_ExecOneWav4(ADXB adxb);                      
void ADXB_ExecOneWav8(ADXB adxb);                       
void ADXB_ExecOneWav16(ADXB adxb);                           

// 100% matching!
void ADXB_ExecOneWav(ADXB adxb)
{
    if (adxb->cdctype == 2) 
    {                    
        ADXB_ExecOneWav4(adxb);
    }
    else if (adxb->cdctype == 1) 
    {
        ADXB_ExecOneWav8(adxb);
    }
    else if (adxb->cdctype == 0)
    { 
        ADXB_ExecOneWav16(adxb);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADXPD_GetStat(ADXPD xpd);                        

// 100% matching!
void ADXB_ExecOneWav16(ADXB adxb)
{
	AdxDecPara *dp;
	Uint16 *pcmbuf;
	Uint16 *pcmbuf_l;
	Uint16 *pcmbuf_r;
	Uint16 *ibuf;
	Sint32 i;
	Sint32 ndata;

    dp = &adxb->dp;

    ibuf = (Uint16*)dp->ibuf;
    
    if ((adxb->stat == 1) && (ADXPD_GetStat(adxb->xpd) == 0)) 
    {
        adxb->getwrfunc(adxb->getwrobj, &adxb->dp.wpos, &adxb->dp.nroom, &adxb->dp.lp_nsmpl);

        ndata = dp->pcmbsize - dp->wpos;
        
        ndata = (dp->nroom < ndata) ? dp->nroom : ndata;
        ndata = (dp->niblk < ndata) ? dp->niblk : ndata;

        pcmbuf = (Uint16*)dp->pcmbuf;
        
        pcmbuf_l = &pcmbuf[dp->wpos];
        
        if (adxb->nch == 2) 
        {
            pcmbuf_r = &pcmbuf[dp->pcmbdist + dp->wpos];
            
            for (i = 0; i < ndata; i++) 
            {
                pcmbuf_l[i] = ibuf[i * 2];
                pcmbuf_r[i] = ibuf[(i * 2) + 1];
            }
        } 
        else 
        {
            for (i = 0; i < ndata; i++)
            {
                pcmbuf_l[i] = ibuf[i];
            }
        }
        
        adxb->total_decsmpl = ndata;
        adxb->total_decdtlen = ndata * (adxb->nch << 1);
        
        adxb->stat = 2;
    }
    
    if (adxb->stat == 2)
    {
        adxb->addwrfunc(adxb->addwrobj, adxb->total_decdtlen, adxb->total_decsmpl);
        
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXB_ExecHndl(ADXB adxb);                           
static ADX_BASIC adxb_obj[8];

// 100% matching!
void ADXB_ExecServer(void) 
{
    ADXB adxb;
	Sint32 no;
    
    for (no = 0; no < 8; no++) 
    {
        adxb = &adxb_obj[no];
        
        if (adxb->used == TRUE)
        {
            ADXB_ExecHndl(adxb);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_Finish();                                   /* extern */
void SKG_Finish();                                     /* extern */
char adxb_obj[3840] = { 0 };

void ADXB_Finish() {
    ADXPD_Finish();
    SKG_Finish();
    memset(&adxb_obj, 0, sizeof(adxb_obj));
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
ADXPD ADXB_GetAdxpd(ADXB adxb) 
{
    return adxb->xpd;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetBlkLen(ADXB adxb)
{
    return adxb->blklen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetBlkSmpl(ADXB adxb)
{
    return adxb->blknsmpl;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetCof(ADXB adxb)
{
    return adxb->cof;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetDecDtLen(ADXB adxb) 
{
    return adxb->total_decdtlen;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetDecNumSmpl(ADXB adxb)
{
    return adxb->total_decsmpl;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint16 ADXB_GetDefPan(ADXB adxb, Sint32 arg1) {
    return adxb->unkDE[arg1];
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetFmtBps(ADXB adxb)
{
    return adxb->bps;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetFormat(ADXB adxb)
{
    return adxb->fmttype;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetLpEndOfst(ADXB adxb)
{
    return adxb->lp_eofst;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetLpEndPos(ADXB adxb)
{
    return adxb->lp_epos;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetLpInsNsmpl(ADXB adxb)
{
    return adxb->lp_ins_nsmpl;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetLpStartOfst(ADXB adxb)
{
    return adxb->lp_sofst;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetLpStartPos(ADXB adxb) 
{
    return adxb->lp_spos;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetNumChan(ADXB adxb)
{
    return adxb->nch;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXB_GetNumChan(ADXB adxb) {
    if (adxb->unkE == 1 && adxb->unkE4 != 0) {
        return 2;
    }

    return adxb->unkE;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetNumLoop(ADXB adxb)
{
    return adxb->nloop;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetOutBps(ADXB adxb)
{
    if (adxb->fmttype == 0) {
        return 16;
    }

    if (adxb->fmttype == 2) {
        if (adxb->cdctype == 2)  return 4;
        else if (adxb->cdctype == 1) return 8;
        else return 16;
    }
    else if (adxb->fmttype == 1) {
        return (adxb->cdctype != 2) ? 16 : 4;
    }
    else {
        return 16;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s32 ADXB_GetOutBps(ADXB adxb) {
    
    if (adxb->unk98 == 0) {
        return 16;
    }

    if (adxb->unk98 == 2) {
        if (adxb->unk9A == adxb->unk98) {
            return 4;
        }

        return (adxb->unk9A == 1) ? 8 : 16;
    }

    if (adxb->unk98 == 1) {
        return (adxb->unk9A == 2) ? 4 : 16;
    }

    return 16;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint16* ADXB_GetPcmBuf(ADXB adxb) 
{
    return adxb->pcmbuf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetSfreq(ADXB adxb)
{
    return adxb->sfreq;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetStat(ADXB adxb)
{
    return adxb->stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXB_GetTotalNumSmpl(ADXB adxb)
{
    return adxb->total_nsmpl;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXPD_Init(void);                               
static ADX_BASIC adxb_obj[8];

// 100% matching!
void ADXB_Init(void) 
{
    ADXPD_Init();
    
    memset(adxb_obj, 0, sizeof(adxb_obj));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_Init();                                     /* extern */
s32 SKG_Init();                                       /* extern */
char adxb_obj[3840] = { 0 };

void ADXB_Init() {
    ADXPD_Init();
    SKG_Init();
    memset(&adxb_obj, 0, sizeof(adxb_obj));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_SetAc3DecSmpl(ADXB adxb, Sint32 arg1) {
    adxb->unkC0 = arg1;
    adxb->unkC4 = arg1 / 1536;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void (*ac3setsjifunc)(s32);

typedef struct {
    char pad0[0xBC];
    s32 unkBC;
} ADXB;

void ADXB_SetAc3InSj(ADXB* adxb) {
    s32 unkBC = adxb->unkBC;

    if (unkBC != 0) {
        ac3setsjifunc(unkBC);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 arg1) {
    if (adxb->unkB0 != 0) {
        ahxsetdecsmplfunc(adxb->unkB0, arg1);
    }

    adxb->unkB4 = arg1;
    adxb->unkB8 = arg1 / 96;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void (*ahxsetsjifunc)(s32);

void ADXB_SetAhxInSj(ADXB adxb) {
    if (adxb->unkB0 != 0) {
        ahxsetsjifunc(adxb->unkB0);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXB_Start(ADXB adxb)
{
    if (adxb->stat == 0) 
    {
        adxb->stat = 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXB_Start(ADXB adxb) {
    if (adxb->stat == 0) {
        adxb->stat = 1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADXPD_Stop(ADXPD xpd);                                

// 100% matching!
void ADXB_Stop(ADXB adxb)
{
    ADXPD_Stop(adxb->xpd);
    
    adxb->stat = 0;
}
