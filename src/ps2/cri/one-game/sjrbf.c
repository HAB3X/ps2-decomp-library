/* sjrbf: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                                   
void SJCRS_Unlock(void);            
void SJRBF_Destroy(SJ sj);
const UUID* SJRBF_GetUuid(SJ sj);
void SJRBF_Reset(SJ sj);    
void SJRBF_GetChunk(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
void SJRBF_UngetChunk(SJ sj, Sint32 id, SJCK *ck);
void SJRBF_PutChunk(SJ sj, Sint32 id, SJCK *ck);
Sint32 SJRBF_GetNumData(SJ sj, Sint32 id);
Sint32 SJRBF_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
void SJRBF_EntryErrFunc(SJ sj, SJRBF_ERRFN func, void *obj); 
void SJRBF_Error(SJRBF rbf, Sint32 errcode);
SJRBF_OBJ sjrbf_obj[64];
SJ_IF sjrbf_vtbl = { NULL, NULL, NULL, (void*)SJRBF_Destroy, (void*)SJRBF_GetUuid, (void*)SJRBF_Reset, (void*)SJRBF_GetChunk,(void*)SJRBF_UngetChunk, (void*)SJRBF_PutChunk, (void*)SJRBF_GetNumData, (void*)SJRBF_IsGetChunk, (void*)SJRBF_EntryErrFunc };
static const UUID sjrbf_uuid = { 0x3B9A9E81, 0x0DBB, 0x11D2, { 0xA6, 0xBF, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }; 
 
// 100% matching!
SJ SJRBF_Create(Sint8 *buf, Sint32 bsize, Sint32 xsize)
{
    Sint32 no;
	SJRBF rbf;
    
    SJCRS_Lock();

    for (no = 0; no < 64; no++)
    {
        if (sjrbf_obj[no].used == FALSE) 
        {
            break;
        }
    }

    if (no == 64) 
    {
        rbf = NULL;
    }
    else 
    {
        rbf = &sjrbf_obj[no];
        
        rbf->used = TRUE;
        
        rbf->vtbl = &sjrbf_vtbl;
        
        rbf->buf = buf;
        
        rbf->bsize = bsize;
        rbf->xsize = xsize;
        
        rbf->uuid = &sjrbf_uuid;
        
        rbf->errfunc = (void*)SJRBF_Error;
        rbf->errobj = rbf;
        
        SJRBF_Reset((SJ)rbf);
    }

    SJCRS_Unlock();
    
    return (SJ)rbf;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    SJ_OBJ sj;
    Sint32 used;
    Sint32 unk8;
    char padC[0x10];
    Sint32 unk1C;
    Sint32 unk20;
    Sint32 unk24;
    char pad28[0x10];
    Sint32 unk38;
    Sint32 unk3C;
} SJRBF_OBJ;

typedef SJRBF_OBJ* SJRBF;

#define SJRBF_MAX_OBJ 256

void SJRBF_Reset(SJRBF);                     /* extern */
void SJRBF_Error();
extern SJRBF_OBJ sjrbf_obj[SJRBF_MAX_OBJ];
extern const UUID sjrbf_uuid;
extern SJ_IF sjrbf_vtbl;

SJ SJRBF_Create(Sint8* buf, Sint32 bsize, Sint32 xsize) {
    SJRBF sjrbf;
    Sint32 i;

    SJCRS_Lock();

    for (i = 0; i < SJRBF_MAX_OBJ; i++) {
        if (sjrbf_obj[i].used == 0) {
            break;
        }
    }
    
    sjrbf = NULL;

    if (i != SJRBF_MAX_OBJ) {
        sjrbf = &sjrbf_obj[i];
        sjrbf->used = 1;
        sjrbf->sj.vtbl = &sjrbf_vtbl;
        sjrbf->unk1C = buf;
        sjrbf->unk20 = bsize;
        sjrbf->unk24 = xsize;
        sjrbf->unk8 = &sjrbf_uuid;
        sjrbf->unk38 = &SJRBF_Error;
        sjrbf->unk3C = sjrbf;
        SJRBF_Reset(sjrbf);
    }

    SJCRS_Unlock();
    return sjrbf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);                           

// 100% matching!
void SJRBF_Destroy(SJ sj)
{
    SJRBF rbf;

    rbf = (SJRBF)sj;
    
    SJCRS_Lock();
    
    if (rbf != NULL) 
    {
        memset(rbf, 0, sizeof(SJRBF_OBJ));
        
        rbf->used = FALSE;
    }
    
    SJCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJRBF_Destroy(SJRBF sjrbf) {
    SJCRS_Lock();

    if (sjrbf != NULL) {
        memset(sjrbf, 0, sizeof(SJRBF_OBJ));
        sjrbf->used = 0;
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJRBF_EntryErrFunc(SJ sj, SJRBF_ERRFN func, void *obj)
{
    SJRBF rbf;

    rbf = (SJRBF)sj;
    
    rbf->errfunc = func;
    rbf->errobj = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
SJRBF_OBJ sjrbf_obj[64];
Sint32 sjrbf_init_cnt;

// 100% matching!
void SJRBF_Finish(void) 
{
    if (--sjrbf_init_cnt == 0) 
    {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 sjrbf_init_cnt;
extern char sjrbf_obj[0x4000];

void SJRBF_Finish() {
    SJCRS_Lock();

    if (--sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint8* SJRBF_GetBufPtr(SJRBF sjrbf)
{
    return sjrbf->buf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 SJRBF_GetBufSize(SJRBF sjrbf)
{
    return sjrbf->bsize;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);           

// 100% matching!
void SJRBF_GetChunk(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck)
{
    Sint32 pos;
    Sint32 pos2;
    SJRBF rbf;

    rbf = (SJRBF)sj;
    
    SJCRS_Lock();

    if (id == 0)
    {
        pos = MIN(rbf->nroom, (rbf->bsize - rbf->wpos) + rbf->xsize);
            
        ck->len = MIN(pos, nbyte); 
        
        ck->data = (void*)&rbf->buf[rbf->wpos]; 
        
        rbf->wpos = (rbf->wpos + ck->len) % rbf->bsize;
        
        rbf->nroom -= ck->len;
    }
    else if (id == 1) 
    {
        pos2 = MIN(rbf->ndata, (rbf->bsize - rbf->rpos) + rbf->xsize);
        
        ck->len = MIN(pos2, nbyte); 
        
        ck->data = (void*)&rbf->buf[rbf->rpos]; 
        
        rbf->rpos = (rbf->rpos + ck->len) % rbf->bsize;
        
        rbf->ndata -= ck->len;
    }
    else
    {
        ck->len = 0;
        
        ck->data = NULL;

        if (rbf->errfunc != NULL)
        {
            rbf->errfunc(rbf->errobj, -3);
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

void SJRBF_GetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, SJCK* ck) {
    
    SJCRS_Lock();

    if (id == 0) {
        ck->len = MIN(MIN(sjrbf->unk10, sjrbf->bsize - sjrbf->unk14 + sjrbf->xsize), nbyte);;
        ck->data = sjrbf->buf + sjrbf->unk14;
        sjrbf->unk14 = (sjrbf->unk14 + ck->len) % sjrbf->bsize;
        sjrbf->unk10 -= ck->len;
        sjrbf->unk28 += ck->len;
    } else if (id == 1) {
        ck->len = MIN(MIN(sjrbf->unkC, sjrbf->bsize - sjrbf->unk18 + sjrbf->xsize), nbyte);;
        ck->data = sjrbf->buf + sjrbf->unk18;
        sjrbf->unk18 = (sjrbf->unk18 + ck->len) % sjrbf->bsize;
        sjrbf->unkC -= ck->len;
        sjrbf->unk30 += ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
const UUID* SJRBF_GetUuid(SJ sj)
{
    SJRBF rbf;

    rbf = (SJRBF)sj;
    
    return rbf->uuid;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 SJRBF_GetXtrSize(SJRBF sjrbf) 
{
    return sjrbf->xsize;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
SJRBF_OBJ sjrbf_obj[64];
Sint32 sjrbf_init_cnt;

// 100% matching!
void SJRBF_Init(void) 
{
    if (sjrbf_init_cnt == 0) 
    {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }
    
    sjrbf_init_cnt++;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);           

// 100% matching!
Sint32 SJRBF_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
    Sint32 cklen;
    SJRBF rbf;

    rbf = (SJRBF)sj;

    SJCRS_Lock();
    
    if (id == 0) 
    {
        cklen = MIN(rbf->nroom, (rbf->bsize - rbf->wpos) + rbf->xsize);
        cklen = MIN(cklen, nbyte);
    } 
    else if (id == 1) 
    {
        cklen = MIN(rbf->ndata, (rbf->bsize - rbf->rpos) + rbf->xsize);
        cklen = MIN(cklen, nbyte);
    } 
    else 
    {
        cklen = 0;

        if (rbf->errfunc != NULL)
        {
            rbf->errfunc(rbf->errobj, -3); 
        }
    }

    *rbyte = cklen;
    
    SJCRS_Unlock();
    
    return cklen == nbyte;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SJRBF_IsGetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, Sint32* rbyte) {
    Sint32 unk;

    SJCRS_Lock();
    
    if (id == 0) {
        unk = MIN(sjrbf->unk10, sjrbf->bsize - sjrbf->unk14 + sjrbf->xsize);
        unk = MIN(unk, nbyte);
    } else if (id == 1) {
        unk = MIN(sjrbf->unkC, sjrbf->bsize - sjrbf->unk18 + sjrbf->xsize);
        unk = MIN(unk, nbyte);
    } else {
        unk = 0;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    *rbyte = unk;
    SJCRS_Unlock();
    return unk == nbyte;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);           

// 100% matching!
void SJRBF_PutChunk(SJ sj, Sint32 id, SJCK *ck)
{
    Sint32 pos;
    Sint32 pos2;
    Sint32 len;
    SJRBF rbf;

    rbf = (SJRBF)sj;

    if ((ck->len > 0) && (ck->data != NULL)) 
    {
        SJCRS_Lock();
    
        if (id == 1) 
        {
            len = (Sint32)ck->data - (Sint32)rbf->buf; // casts added for MWCC compatibility
            
            rbf->ndata += ck->len;
    
            if (len < rbf->xsize) 
            {
                pos = MIN(ck->len, rbf->xsize - len);
                
                memcpy((void*)((Sint32)rbf->buf + (rbf->bsize + len)), ck->data, pos); // same as above
            }
     
            len = ((Sint32)ck->data - (Sint32)rbf->buf) + ck->len; 
     
            if (len > rbf->bsize) 
            {
                pos2 = MIN(ck->len, len - rbf->bsize);
                
                memcpy(rbf->buf, (void*)((Sint32)rbf->buf + (len - pos2)), pos2); 
            }
        } 
        else if (id == 0)
        {
            rbf->nroom += ck->len;
        }
        else
        {
            ck->len = 0;
            
            ck->data = NULL;
    
            if (rbf->errfunc != NULL) 
            {
                rbf->errfunc(rbf->errobj, -3);
            }
        }
    
        SJCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

void SJRBF_PutChunk(SJRBF sjrbf, Sint32 id, SJCK* ck) {
    Sint32 temp_a2_4;
    Sint32 temp_a3;

    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }

    SJCRS_Lock();
    
    if (id == 1) {
        temp_a3 = ck->data - sjrbf->buf;
        sjrbf->unkC += ck->len;

        if (temp_a3 < sjrbf->xsize) {
            memcpy(sjrbf->buf + (sjrbf->bsize + temp_a3), ck->data, MIN(ck->len, sjrbf->xsize - temp_a3));
        }

        temp_a3 = (ck->data - sjrbf->buf) + ck->len;

        if (sjrbf->bsize < temp_a3) {
            temp_a2_4 = MIN(ck->len, temp_a3 - sjrbf->bsize);
            memcpy(sjrbf->buf, sjrbf->buf + (temp_a3 - temp_a2_4), temp_a2_4);
        }

        sjrbf->unk34 += ck->len;
    } else if (id == 0) {
        sjrbf->unk10 += ck->len;
        sjrbf->unk2C += ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJRBF_Reset(SJ sj)
{
    SJRBF rbf;

    rbf = (SJRBF)sj;
    
    rbf->ndata = 0;
    
    rbf->wpos = 0;
    
    rbf->nroom = rbf->bsize;
    
    rbf->rpos = 0; 
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJRBF_Reset(SJRBF sjrbf) {
    SJCRS_Lock();
    sjrbf->unk34 = 0;
    sjrbf->unkC = 0;
    sjrbf->unk14 = 0;
    sjrbf->unk18 = 0;
    sjrbf->unk28 = 0;
    sjrbf->unk2C = 0;
    sjrbf->unk30 = 0;
    sjrbf->unk10 = sjrbf->bsize;
    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);           

// 100% matching!
void SJRBF_UngetChunk(SJ sj, Sint32 id, SJCK *ck)
{
    Sint32 pos;
    Sint32 pos2;
    SJRBF rbf;

    rbf = (SJRBF)sj;

    if ((ck->len > 0) && (ck->data != NULL)) 
    {
        SJCRS_Lock();

        if (id == 0) 
        {
            pos = ((rbf->wpos + rbf->bsize) - ck->len) % rbf->bsize;
            pos2 = ((Sint32)ck->data - (Sint32)rbf->buf) % rbf->bsize; // casts added for MWCC compatibility
    
            if (pos == pos2) 
            {
                rbf->wpos = pos;
                
                rbf->nroom += ck->len;
            }
            else if (rbf->errfunc != NULL) 
            {
                rbf->errfunc(rbf->errobj, -3);
            }
        }
        else if (id == 1)
        {
            pos = ((rbf->rpos + rbf->bsize) - ck->len) % rbf->bsize;
            pos2 = ((Sint32)ck->data - (Sint32)rbf->buf) % rbf->bsize; // same as above
    
            if (pos == pos2) 
            {
                rbf->rpos = pos;
                
                rbf->ndata += ck->len;
            } 
            else if (rbf->errfunc != NULL)  
            {
                rbf->errfunc(rbf->errobj, -3);
            }
        } 
        else 
        { 
            ck->len = 0;
            
            ck->data = NULL; 
    
            if (rbf->errfunc != NULL) 
            {
                rbf->errfunc(rbf->errobj, -3);
            }
        }
    
        SJCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJRBF_UngetChunk(SJRBF sjrbf, Sint32 id, SJCK* ck) {
    Sint32 a;
    Sint32 b;

    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }
    
    SJCRS_Lock();

    if (id == 0) {
        a = (sjrbf->unk14 + sjrbf->bsize - ck->len) % sjrbf->bsize;
        b = (Sint32) (ck->data - sjrbf->buf) % sjrbf->bsize;

        if (a == b) {
            sjrbf->unk14 = a;
            sjrbf->unk10 += ck->len;
        } else {
            if (sjrbf->err_func != NULL) {
                sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
            }
        }

        sjrbf->unk28 -= ck->len;
    } else if (id == 1) {
        a = (sjrbf->unk18 + sjrbf->bsize - ck->len) % sjrbf->bsize;
        b = (Sint32)(ck->data - sjrbf->buf) % sjrbf->bsize;

        if (a == b) {
            sjrbf->unk18 = a;
            sjrbf->unkC += ck->len;
        } else {
            if (sjrbf->err_func != NULL) {
                sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
            }
        }

        sjrbf->unk30 -= ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}
