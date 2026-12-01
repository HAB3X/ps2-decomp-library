/* sjmem: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJMEM_Destroy(SJ sj)
{
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    if (sjmem != NULL) 
    {
        memset(sjmem, 0, sizeof(SJMEM_OBJ));
        
        sjmem->used = FALSE;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJMEM_Destroy(SJMEM sjmem) {
    if (sjmem != NULL) {
        memset(sjmem, 0, sizeof(SJMEM_OBJ));
        sjmem->used = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJMEM_EntryErrFunc(SJ sj, SJMEM_ERRFN func, void *obj)
{
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    sjmem->errfunc = func;
    sjmem->errobj = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 sjmem_init_cnt;
SJMEM_OBJ sjmem_obj[32];

// 100% matching!
void SJMEM_Finish(void)
{
    if (--sjmem_init_cnt == 0)
    {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 sjmem_init_cnt;
extern char sjmem_obj[0x480];

void SJMEM_Finish() {
    if (--sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint8* SJMEM_GetBufPtr(SJMEM sjmem)
{
    return sjmem->buf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 SJMEM_GetBufSize(SJMEM sjmem) 
{
    return sjmem->bsize;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);           

// 100% matching!
void SJMEM_GetChunk(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck)
{
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    SJCRS_Lock();
    
    if (id == 0)
    {
        ck->len = 0;
        
        ck->data = NULL;
    } 
    else if (id == 1)
    {
        ck->len = MIN(sjmem->ndata, nbyte);
        
        ck->data = (void*)&sjmem->buf[sjmem->rpos]; 
        
        sjmem->rpos += ck->len;
        
        sjmem->ndata -= ck->len;
    }
    else 
    {
        ck->len = 0;
        
        ck->data = NULL;
        
        if (sjmem->errfunc != NULL)
        {
            sjmem->errfunc(sjmem->errobj, -3);
        }
    }
    
    SJCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void SJMEM_GetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, SJCK* ck) {
    Sint32 len;

    SJCRS_Lock();
    
    if (id == 0) {
        ck->len = 0;
        ck->data = NULL;
    } else if (id == 1) {
        len = sjmem->unkC;
        len = MIN(len, nbyte);
        ck->len = len;
        ck->data = sjmem->data + sjmem->unk10;
        sjmem->unk10 += len;
        sjmem->unkC -= ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
const UUID* SJMEM_GetUuid(SJ sj)
{
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    return sjmem->uuid;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 sjmem_init_cnt;
SJMEM_OBJ sjmem_obj[32];

// 100% matching!
void SJMEM_Init(void) 
{
    if (sjmem_init_cnt == 0) 
    {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
    
    sjmem_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 sjmem_init_cnt;
extern char sjmem_obj[0x480];

void SJMEM_Init() {
    if (sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }

    sjmem_init_cnt += 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);         

// 100% matching!
Sint32 SJMEM_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
    Sint32 cklen;
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    SJCRS_Lock();
    
    if (id == 0)
    {
        cklen = 0;
    } 
    else if (id == 1)
    {
        cklen = MIN(sjmem->ndata, nbyte);
    }
    else 
    {
        cklen = 0;
        
        if (sjmem->errfunc != NULL)
        {
            sjmem->errfunc(sjmem->errobj, -3);
        }
    }

    *rbyte = cklen; 
    
    SJCRS_Unlock();

    return cklen == nbyte;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define MIN(a, b) ((a) < (b) ? (a) : (b))

Sint32 SJMEM_IsGetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, Sint32* rbyte) {
    Sint32 unk;

    SJCRS_Lock();

    if (id == 0) {
        unk = 0;
    } else if (id == 1) {
        unk = MIN(sjmem->unkC, nbyte);
    } else {
        unk = 0;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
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
void SJMEM_PutChunk(SJ sj, Sint32 id, SJCK *ck)
{
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    if ((ck->len > 0) && (ck->data != NULL))
    {
        SJCRS_Lock();

        if (id == 0)
        {
            goto label;
        }
    
        if (id == 1) 
        {
            goto label;
        }
    
        ck->len = 0;
        
        ck->data = NULL;
    
        if (sjmem->errfunc != NULL) 
        {
            sjmem->errfunc(sjmem->errobj, -3);
        }
    
    label:
        SJCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJMEM_PutChunk(SJMEM sjmem, Sint32 id, SJCK* ck) {
    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }

    SJCRS_Lock();

    if (id == 0 ) {
        // foo
    } else if (id == 1) {
        // bar
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, -3);
        }
    }

    SJCRS_Unlock();
    
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJMEM_Reset(SJ sj)
{
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    sjmem->rpos = 0;
    
    sjmem->ndata = sjmem->bsize;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);                   
void SJCRS_Unlock(void);              

// 100% matching!
void SJMEM_UngetChunk(SJ sj, Sint32 id, SJCK *ck)
{
    Sint32 pos;
    Sint32 pos2;
    SJMEM sjmem;

    sjmem = (SJMEM)sj;
    
    if ((ck->len > 0) && (ck->data != NULL))
    {
        SJCRS_Lock();
    
        if (id == 0) 
        {
            if (sjmem->errfunc != NULL) 
            {
                sjmem->errfunc(sjmem->errobj, -3);
            }
        } 
        else if (id == 1) 
        {
            pos = sjmem->rpos - ck->len;
            
            sjmem->rpos = MAX(pos, 0);
            
            sjmem->ndata = MIN(sjmem->bsize, sjmem->ndata + ck->len);

            pos2 = (Sint32)ck->data - (Sint32)sjmem->buf; // casts added for MWCC compatibility
            
            if ((sjmem->rpos != pos2) && (sjmem->errfunc != NULL))
            {
                sjmem->errfunc(sjmem->errobj, -3);
            }
        } 
        else 
        {
            ck->len = 0;
            
            ck->data = NULL;
    
            if (sjmem->errfunc != NULL) 
            {
                sjmem->errfunc(sjmem->errobj, -3);
            }
        }
    
        SJCRS_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

void SJMEM_UngetChunk(SJMEM sjmem, Sint32 id, SJCK* ck) {
    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }
    
    SJCRS_Lock();

    if (id == 0) {
        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    } else if (id == 1) {
        sjmem->unk10 = MAX(sjmem->unk10 - ck->len, 0);
        sjmem->unkC = MIN(sjmem->bsize, sjmem->unkC + ck->len);
        
        if (sjmem->unk10 != (ck->data - sjmem->data)) {
            if (sjmem->err_func != NULL) {
                sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
            }
        }
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}
