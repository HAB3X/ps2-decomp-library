/* adxpd: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
extern void *memset(void *s, int c, int n);

void ADXPD_Destroy(ADXPD_OBJ* adxpd) {
    if (adxpd != NULL) {
        adxpd->unk0 = 0;
        memset(adxpd, 0, sizeof(ADXPD_OBJ));
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXPD_Destroy(ADXPD xpd)
{
    if (xpd != NULL) 
    {
        xpd->used = FALSE;
        
        memset(xpd, 0, sizeof(ADX_XPDOBJ));
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void *memset(void *s, int c, size_t n);
void ADXPD_Destroy(ADXPD_OBJ* adxpd) {
    if (adxpd != NULL) {
        adxpd->used = 0;
        memset(adxpd, 0, sizeof(ADXPD_OBJ));
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
Sint32 ADXPD_EntryMono(ADXPD_OBJ* adxpd, Sint32 arg1, Sint32 arg2, Sint32 arg3) {
    if (adxpd->Stat == 0) {
        adxpd->unk18 = arg1;
        adxpd->unk14 = 1;
        adxpd->unk1C = arg2;
        adxpd->unk20 = arg3;
        adxpd->unk24 = 0;
        return 1;
    }
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXPD_EntryMono(ADXPD xpd, Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l)
{
    if (xpd->stat == 0)
    {
        xpd->xprm.ibuf = ibuf;
        
        xpd->xprm.nch = 1;
        
        xpd->xprm.nblk = nblk;
        
        xpd->xprm.obuf_l = obuf_l;
        xpd->xprm.obuf_r = NULL;
        
        return 1;
    }
    
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s32 ADXPD_EntryMono(ADXPD_OBJ* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0->unkC == 0) {
        arg0->unk18 = arg1;
        arg0->unk1C = arg2;
        arg0->unk14 = 1;
        arg0->unk20 = arg3;
        arg0->unk24 = arg4;
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s32 ADXPD_EntryPl2(ADXPD_OBJ* adxpd, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (adxpd->unkC == 0) {
        adxpd->unk18 = arg1;
        adxpd->unk1C = arg2;
        adxpd->unk14 = 1;
        adxpd->unk20 = arg3;
        adxpd->unk24 = arg4;
        return 1;
    }
    
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern ADXPD_OBJ adxpd_obj[16];
extern void *memset(void *s, int c, size_t n);

void ADXPD_Finish() {
    memset(&adxpd_obj, 0, sizeof(adxpd_obj));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_GetDly(ADXPD_OBJ* adxpd, s16* arg1, s16* arg2) {
    arg1[0] =  adxpd->unk28[0];
    arg2[0] =  adxpd->unk28[1];
    arg1[1] =  adxpd->unk28[2];
    arg2[1] =  adxpd->unk28[3];
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_GetExtPrm(ADXPD_OBJ* adxpd, u16* arg1, u16* arg2, u16* arg3) {
    *arg1 = adxpd->unk30[2];
    *arg2 = adxpd->unk30[3];
    *arg3 = adxpd->unk30[4];
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
Sint32 ADXPD_GetNumBlk(ADXPD_OBJ* adxpd) {
    return adxpd->NumBlk;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXPD_GetNumBlk(ADXPD xpd)
{
    return xpd->ndecblk;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXPD_GetNumBlk(ADXPD_OBJ* adxpd) {
    return adxpd->NumBlk;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int Stat;
    int unk10;
} adxpd_obj;

Sint32 ADXPD_GetStat(adxpd_obj* adxpd) {
    return adxpd->Stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADXPD_GetStat(ADXPD xpd)
{
    return xpd->stat;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXPD_GetStat(ADXPD_OBJ* adxpd) {
    return adxpd->Stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
static ADX_XPDOBJ adxpd_obj[8];

// 100% matching!
void ADXPD_Init(void) 
{
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern ADXPD_OBJ adxpd_obj[16];
extern void *memset(void *s, int c, size_t n);


void ADXPD_Init(void) {
    memset(&adxpd_obj, 0, sizeof(adxpd_obj));
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXPD_Reset(ADXPD_OBJ* adxpd) {
    if (adxpd->Stat == 3) {
        adxpd->Stat = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXPD_Reset(ADXPD xpd)
{
    if (xpd->stat == 3) 
    {
        xpd->stat = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_Reset(ADXPD_OBJ* adxpd) {
    if (adxpd->unkC == 3) {
        adxpd->unkC = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void ADX_GetCoefficient(Sint32 cof, Sint32 sfreq, Sint16 *k0, Sint16 *k1);                 

// 100% matching!
void ADXPD_SetCoef(ADXPD xpd, Sint32 sfreq, Sint32 cof) 
{
    ADX_GetCoefficient(cof, sfreq, &xpd->k[0], &xpd->k[1]);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADX_GetCoefficient(s16*, s32, s16*, s16*);              /* extern */

void ADXPD_SetCoef(ADXPD_OBJ* adxpd, s32 arg1, s16* arg2) {
    ADX_GetCoefficient(arg2, arg1, &adxpd->unk30[0], &adxpd->unk30[1]);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_SetDly(ADXPD_OBJ* arg0, s16* arg1, s16* arg2) {
    arg0->unk28[0] =  arg1[0];
    arg0->unk28[1] =  arg2[0];
    arg0->unk28[2] =  arg1[1];
    arg0->unk28[3] =  arg2[1];
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_SetExtPrm(ADXPD_OBJ* adxpd, s16 arg1, s16 arg2, s16 arg3) {
    adxpd->unk30[2] = arg1;
    adxpd->unk30[3] = arg2;
    adxpd->unk30[4] = arg3;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXPD_SetMode(ADXPD_OBJ* adxpd, int mode) {
    adxpd->mode = mode;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXPD_SetMode(ADXPD xpd, Sint32 mode)
{
    xpd->mode = mode;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_SetMode(ADXPD_OBJ* adxpd, s32 mode) {
    adxpd->mode = mode;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXPD_Start(ADXPD_OBJ* adxpd) {
    if (adxpd->Stat == 0) {
        adxpd->NumBlk = 0;
        adxpd->Stat = 1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXPD_Start(ADXPD xpd)
{
    if (xpd->stat == 0)
    {
        xpd->ndecblk = 0;
        
        xpd->stat = 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXPD_Start(ADXPD_OBJ* arg0) {
    if (arg0->unkC == 0) {
        arg0->unk10 = 0;
        arg0->unkC = 1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
extern void *memset(void *s, int c, int n);

void ADXPD_Stop(ADXPD_OBJ* adxpd) {
    adxpd->Stat = 0;
    memset(adxpd->unk28, 0, 8);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXPD_Stop(ADXPD xpd)
{
    xpd->stat = 0;
    
    memset(xpd->dly, 0, sizeof(xpd->dly));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void *memset(void *s, int c, size_t n);

void ADXPD_Stop(ADXPD_OBJ* adxpd) {
    adxpd->unkC = 0;
    memset(&adxpd->unk28, 0, 8);
}
