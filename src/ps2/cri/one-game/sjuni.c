/* sjuni: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJUNI_Destroy(SJ sj)
{
    SJUNI uni;

    uni = (SJUNI)sj;
    
    if (uni != NULL) 
    {
        memset(uni, 0, sizeof(SJUNI_OBJ)); 
        
        uni->used = FALSE;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJUNI_Destroy(SJUNI sjuni) {
    if (sjuni != NULL) {
        memset(sjuni, 0, sizeof(SJUNI_OBJ));
        sjuni->used = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJUNI_EntryErrFunc(SJ sj, SJUNI_ERRFN func, void *obj)
{
    SJUNI uni;

    uni = (SJUNI)sj;
    
    uni->errfunc = func;
    uni->errobj = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
SJUNI_OBJ sjuni_obj[64];
Sint32 sjuni_init_cnt;

// 100% matching!
void SJUNI_Finish(void)
{
    if (--sjuni_init_cnt == 0) 
    { 
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 sjuni_init_cnt;
extern char sjuni_obj[0xC00];

void SJUNI_Finish() {
    if (--sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct SJUNI_CKLIST 
{
    struct SJUNI_CKLIST*  next; 
    struct SJUNI_CKLIST*  prev; 
    SJCK                  ck; 
} SJUNI_CKLIST_OBJ;

typedef SJUNI_CKLIST_OBJ *SJUNI_CKLIST;

typedef void (*SJUNI_ERRFN)(void *obj, Sint32 errcode);

typedef struct _sjuni 
{
    SJ_OBJ        sj;
    Sint8         used;
    Sint8         mode;
    Sint8         unk6;
    Sint8         unk7;
    UUID*         uuid;
    void*         work;
    Sint32        wksize;
    SJUNI_CKLIST  data;
    SJUNI_CKLIST  cklist[4];
    SJUNI_ERRFN   err_func;
    void*         err_obj;
} SJUNI_OBJ;

typedef SJUNI_OBJ *SJUNI;

extern void SJCRS_Lock(void);
extern void SJCRS_Unlock(void);                             
extern void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);           

void SJUNI_GetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, SJCK* ck) 
{
    SJCK sjck0;
    SJCK sjck1;
    SJUNI_CKLIST cur;

    if ((unsigned int) id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        ck->data = NULL;
        ck->len = 0;
        return;
    }

    SJCRS_Lock();
    cur = sjuni->cklist[id];

    if (cur != NULL) {
        sjck0 = cur->ck;
        
        if (nbyte >= sjck0.len) {
            *ck = sjck0;
            sjuni->cklist[id] = cur->next;
            cur->next = sjuni->data;
            asm("");
            sjuni->data = cur;
        } else if (sjuni->mode == 1) {
            
            SJ_SplitChunk(&sjck0, nbyte, &sjck0, &sjck1);
            *ck = sjck0;
            cur->ck = sjck1;
        } else {
            ck->data = NULL;
            ck->len = 0;
        }
    } else {
        ck->data = NULL;
        ck->len = 0;
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);
void SJCRS_Unlock(void);                             
void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);           

// 100% matching!
void SJUNI_GetChunk(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck)
{
    SJCKCN ckcn;
    SJCK ck0;
    SJCK ck1;
    SJUNI uni;

    uni = (SJUNI)sj;

    if ((Uint32)id >= 4) 
    {
        if (uni->errfunc != NULL)
        {
            uni->errfunc(uni->errobj, -3);
        }

        ck->data = NULL;
        
        ck->len = 0;
        return;
    }

    SJCRS_Lock();
    
    ckcn = uni->lin[id];

    if (ckcn != NULL) 
    {
        ck0 = ckcn->ck;
        
        if (nbyte >= ck0.len)
        {
            *ck = ck0;
            
            uni->lin[id] = ckcn->next;

            ckcn->next = uni->pool;
            
            uni->pool = ckcn;
        } 
        else if (uni->mode == 1)
        {
            SJ_SplitChunk(&ck0, nbyte, &ck0, &ck1);
            
            *ck = ck0;
            
            ckcn->ck = ck1;
        }
        else 
        {
            ck->data = NULL;
            
            ck->len = 0;
        }
    } 
    else 
    {
        ck->data = NULL;
        
        ck->len = 0;
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJUNI_GetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, SJCK* ck) {
    SJCK sjck0;
    SJCK sjck1;
    SJUNI_CK* cur;

    if ((u32) id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        ck->data = NULL;
        ck->len = 0;
        return;
    }

    SJCRS_Lock();
    cur = sjuni->unk18[id];

    if (cur != NULL) {
        sjck0 = cur->ck;
        
        if (nbyte >= sjck0.len) {
            *ck = sjck0;
            sjuni->unk18[id] = cur->next;
            cur->next = sjuni->unk14;
            sjuni->unk14 = cur;
        } else if (sjuni->mode == SJUNI_MODE_JOIN) {
            SJ_SplitChunk(&sjck0, nbyte, &sjck0, &sjck1);
            *ck = sjck0;
            cur->ck = sjck1;
        } else {
            ck->data = NULL;
            ck->len = 0;
        }
    } else {
        ck->data = NULL;
        ck->len = 0;
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 SJUNI_GetNumChainPool(SJ sj)
{
    SJCKCN ckcn;
	Sint32 i;
    SJUNI uni;

    uni = (SJUNI)sj;

    i = 0;

    for (ckcn = uni->pool; ckcn != NULL; ckcn = ckcn->next) 
    {
        i++;
    }

    return i;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SJUNI_GetNumChainPool(SJ sj) {
    SJUNI sjuni = (SJUNI)sj;
    SJUNI_CK* chunk = sjuni->unk14;
    Sint32 num_chain_pool = 0;

    while (chunk != NULL) {
        chunk = chunk->next;
        num_chain_pool += 1;
    }

    return num_chain_pool;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id)
{
    SJCKCN ckcn;
	Sint32 i;
    SJUNI uni;

    uni = (SJUNI)sj;

    i = 0;

    for (ckcn = uni->lin[id]; ckcn != NULL; ckcn = ckcn->next) 
    {
        i++;
    }

    return i;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id) {
    SJUNI sjuni = (SJUNI)sj;
    SJUNI_CK* chunk = sjuni->unk18[id];
    Sint32 num_chunk = 0;

    while (chunk != NULL) {
        chunk = chunk->next;
        num_chunk += 1;
    }

    return num_chunk;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 SJUNI_GetNumData(SJ sj, Sint32 id)
{
    Sint32 nbyte;
	SJCKCN ckcn;
    SJUNI uni;

    uni = (SJUNI)sj;

    if ((Uint32)id >= 4) 
    {
        if (uni->errfunc != NULL)
        {
            uni->errfunc(uni->errobj, -3);
        }
    
        return 0;
    }
    
    nbyte = 0;

    for (ckcn = uni->lin[id]; ckcn != NULL; ckcn = ckcn->next)
    {
        nbyte += ckcn->ck.len; 
    } 

    return nbyte;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SJUNI_GetNumData(SJUNI sjuni, Sint32 id) {
    SJUNI_WK* chunk;
    Sint32 num_data;

    if ((Uint32)id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }
    
        return 0;
    }

    chunk = sjuni->unk18[id];
    num_data = 0;

    while (chunk != NULL) {
        num_data += chunk->unkC;
        chunk = chunk->next;
    }

    return num_data;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
const UUID* SJUNI_GetUuid(SJ sj) 
{
    SJUNI uni;

    uni = (SJUNI)sj;
    
    return uni->uuid;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
SJUNI_OBJ sjuni_obj[64];
Sint32 sjuni_init_cnt;

// 100% matching!
void SJUNI_Init(void) 
{ 
    if (sjuni_init_cnt == 0)
    {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
    
    sjuni_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 sjuni_init_cnt;
extern char sjuni_obj[0xC00];

void SJUNI_Init() {
    if (sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }

    sjuni_init_cnt += 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct SJUNI_CKLIST 
{
    struct SJUNI_CKLIST*  next; 
    struct SJUNI_CKLIST*  prev; 
    SJCK                  ck; 
} SJUNI_CKLIST_OBJ;

typedef SJUNI_CKLIST_OBJ *SJUNI_CKLIST;

typedef void (*SJUNI_ERRFN)(void *obj, Sint32 errcode);

typedef struct _sjuni 
{
    SJ_OBJ        sj;
    Sint8         used;
    Sint8         mode;
    Sint8         unk6;
    Sint8         unk7;
    UUID*         uuid;
    void*         work;
    Sint32        wksize;
    void*         data;
    SJUNI_CKLIST  cklist[4];
    SJUNI_ERRFN   err_func;
    void*         err_obj;
} SJUNI_OBJ;

typedef SJUNI_OBJ *SJUNI;

Sint32 SJUNI_IsGetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
    SJCK ck;

    *rbyte = 0;

    if ((Uint32) id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return 0;
    }

    if (sjuni->cklist[id] == NULL) {
        return 0;
    }

    ck = sjuni->cklist[id]->ck;
    *rbyte = ck.len;

    if (sjuni->mode == 1) {
        if (ck.len >= nbyte) {
            return 1;
        } else {
            return 0;
        }
    } else {
        if (ck.len == nbyte) return 1;
        else return 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 SJUNI_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
    SJCKCN ckcn;
	SJCK ck0;
    SJUNI uni;

    uni = (SJUNI)sj;

    *rbyte = 0;

    if ((Uint32)id >= 4) 
    {
        if (uni->errfunc != NULL)
        {
            uni->errfunc(uni->errobj, -3);
        }

        return 0;
    }

    if (uni->lin[id] == NULL) 
    {
        return 0;
    }

    ckcn = uni->lin[id];

    ck0 = ckcn->ck;
    
    *rbyte = ck0.len;

    if (uni->mode == 1)
    {
        if (ck0.len >= nbyte) 
        {
            return 1;
        }
        else
        {
            return 0;
        }
    } 
    else if (ck0.len == nbyte)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SJUNI_IsGetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, Sint32* rbyte) {
    SJCK ck;

    *rbyte = 0;

    if ((Uint32) id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return 0;
    }

    if (sjuni->unk18[id] == NULL) {
        return 0;
    }

    ck = sjuni->unk18[id]->ck;
    *rbyte = ck.len;

    if (sjuni->mode == SJUNI_MODE_JOIN) {
        if (ck.len >= nbyte) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return (ck.len == nbyte);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct SJUNI_CKLIST 
{
    struct SJUNI_CKLIST*  next; 
    struct SJUNI_CKLIST*  prev; 
    SJCK                  ck; 
} SJUNI_CKLIST_OBJ;

typedef SJUNI_CKLIST_OBJ *SJUNI_CKLIST;

typedef void (*SJUNI_ERRFN)(void *obj, Sint32 errcode);

typedef struct _sjuni 
{
    SJ_OBJ        sj;
    Sint8         used;
    Sint8         mode;
    Sint8         unk6;
    Sint8         unk7;
    UUID*         uuid;
    void*         work;
    Sint32        wksize;
    void*         data;
    SJUNI_CKLIST  cklist[4];
    SJUNI_ERRFN   err_func;
    void*         err_obj;
} SJUNI_OBJ;

typedef SJUNI_OBJ *SJUNI;

extern void SJCRS_Lock(void);
extern void SJCRS_Unlock(void);              

void SJUNI_PutChunk(SJUNI sjuni, Sint32 id, SJCK *ck)
{
    SJUNI_CKLIST_OBJ* last;
    SJUNI_CKLIST_OBJ* cur;
    SJUNI_CKLIST_OBJ** next_of_last;
    SJUNI_CKLIST_OBJ* temp;

    if ((Uint32) id >= 4) 
    {
        if (sjuni->err_func != NULL)
        {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return;
    }

    if (ck->len <= 0 || ck->data == NULL) {
        return;
    }

    SJCRS_Lock();
    next_of_last = &sjuni->cklist[id];
    cur = *next_of_last;
    last = NULL;

    while (cur != NULL) {
        last = cur;
        cur = cur->next;
        next_of_last = &last->next;
    }

    if (sjuni->mode == 1 && last != NULL && (last->ck.data + last->ck.len == ck->data)) {
        last->ck.len += ck->len;
    } else {
        last = sjuni->data;
        if (last == NULL) {
            if (sjuni->err_func != NULL) {
                sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
            }
        } else {
            temp = sjuni->data;
            sjuni->data = temp->next;
            do {
            last->next = NULL;
            last->ck = *ck;
            } while (0);
            *next_of_last = last;
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);
void SJCRS_Unlock(void);           

// 100% matching!
void SJUNI_PutChunk(SJ sj, Sint32 id, SJCK *ck)
{
    SJCKCN ckcn;
    SJCKCN ckcn2;
	SJCKCN *ckcnp;
    SJUNI uni;

    uni = (SJUNI)sj;

    if ((Uint32)id >= 4) 
    {
        if (uni->errfunc != NULL)
        {
            uni->errfunc(uni->errobj, -3);
        }

        return;
    }

    if ((ck->len <= 0) || (ck->data == NULL)) 
    {
        return;
    }

    SJCRS_Lock();
    
    ckcnp = &uni->lin[id];
    
    ckcn = NULL;

    for (ckcn2 = *ckcnp; ckcn2 != NULL; ckcn2 = ckcn2->next) 
    {
        ckcn = ckcn2;
        
        ckcnp = &ckcn->next;
    }

    if ((uni->mode == 1) && (ckcn != NULL) && ((ckcn->ck.data + ckcn->ck.len) == ck->data)) 
    {
        ckcn->ck.len += ck->len;
    } 
    else 
    {
        ckcn = uni->pool;
        
        if (ckcn == NULL) 
        {
            if (uni->errfunc != NULL) 
            {
                uni->errfunc(uni->errobj, -3);
            }
        } 
        else 
        {
            uni->pool = ckcn->next;

            ckcn->next = NULL;
            
            ckcn->ck = *ck;
            
            *ckcnp = ckcn;
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJUNI_PutChunk(SJUNI sjuni, s32 id, SJCK* ck) {
    SJUNI_CK* last;
    SJUNI_CK* cur;
    SJUNI_CK** next_of_last;

    if ((Uint32) id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return;
    }

    if (ck->len <= 0 || ck->data == NULL) {
        return;
    }

    SJCRS_Lock();
    next_of_last = &sjuni->unk18[id];
    cur = *next_of_last;
    last = NULL;

    while (cur != NULL) {
        last = cur;
        cur = cur->next;
        next_of_last = &last->next;
    }

    if (sjuni->mode == SJUNI_MODE_JOIN && last != NULL && (last->ck.data + last->ck.len == ck->data)) {
        last->ck.len += ck->len;
    } else {
        last = sjuni->unk14;
        if (last == NULL) {
            if (sjuni->err_func != NULL) {
                sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
            }
        } else {
            sjuni->unk14 = sjuni->unk14->next;
            last->ck = *ck;
            last->next = NULL;
            *next_of_last = last;
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void SJUNI_Reset(SJ sj)
{
    SJUNI uni;
	Sint32 i;
	SJCK_CHAIN *ckchain;

    uni = (SJUNI)sj;

    ckchain = (SJCK_CHAIN*)uni->ckcnwk;

    uni->pool = ckchain;

    for (i = 0; i < (uni->nckcn - 1); i++)
    {
        ckchain[i].next = &ckchain[i + 1];
        
        ckchain[i].ck.data = NULL;
        
        ckchain[i].ck.len = 0;
    }

    ckchain[i].next = NULL;
    
    ckchain[i].ck.data = NULL;
    
    ckchain[i].ck.len = 0;

    for (i = 0; i < 4; i++) 
    {
        uni->lin[i] = NULL;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct SJUNI_WK {
    struct SJUNI_WK* next;
    Sint32 unk4;
    SJCK ck;
} SJUNI_WK;

void SJUNI_Reset(SJUNI sjuni) {
    Sint32 i;

    SJUNI_WK* work = (SJUNI_WK*)sjuni->work;

    sjuni->unk14 = work;

    for (i = 0; i < (sjuni->unk10 - 1); i++) {
        work[i].ck.data = 0;
        work[i].ck.len = 0;
        work[i].next = &work[i + 1];
    }

    work[i].next = NULL;
    work[i].ck.data = 0;
    work[i].ck.len = 0;

    for (i = 0; i < 4; i++) {
        sjuni->unk18[i] = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);
void SJCRS_Unlock(void);             

// 100% matching!
void SJUNI_UngetChunk(SJ sj, Sint32 id, SJCK *ck)
{
    SJCKCN ckcn;
    SJUNI uni;

    uni = (SJUNI)sj;

    if ((Uint32)id >= 4)
    {
        if (uni->errfunc != NULL) 
        {
            uni->errfunc(uni->errobj, -3);
        }

        return;
    }

    if ((ck->len <= 0) || (ck->data == NULL)) 
    {
        return;
    }

    SJCRS_Lock();
    
    ckcn = uni->lin[id];

    if ((uni->mode == 1) && (ckcn != NULL) && ((ck->data + ck->len) == ckcn->ck.data)) 
    {
        ckcn->ck.data = ck->data;
        
        ckcn->ck.len += ck->len;
    } 
    else 
    {
        ckcn = uni->pool;
        
        if (ckcn == NULL)
        {
            if (uni->errfunc != NULL) 
            {
                uni->errfunc(uni->errobj, -3);
            }
        }
        else 
        {
            uni->pool = ckcn->next;

            ckcn->next = NULL;
            
            ckcn->ck = *ck;
            
            ckcn->next = uni->lin[id];
            
            uni->lin[id] = ckcn;
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJUNI_UngetChunk(SJUNI sjuni, Sint32 id, SJCK* ck) {
    SJUNI_CK* temp_a2;
    SJUNI_CK* temp;

    if ((Uint32) id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return;
    }

    if (ck->len <= 0 || ck->data == NULL) {
        return;
    }

    SJCRS_Lock();
    temp_a2 = sjuni->unk18[id];

    if ((sjuni->mode == SJUNI_MODE_JOIN) && (temp_a2 != NULL) && (ck->data + ck->len == temp_a2->ck.data)) {
        temp_a2->ck.data = ck->data;
        temp_a2->ck.len += ck->len;
    } else {
        temp_a2 = sjuni->unk14;
        
        if (temp_a2 == NULL) {
            if (sjuni->err_func != NULL) {
                sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
            }
        } else {
            sjuni->unk14 = sjuni->unk14->next;
            temp_a2->ck = *ck;
            temp_a2->next = NULL;
            temp_a2->next = sjuni->unk18[id];
            sjuni->unk18[id] = temp_a2;
        }
    }

    SJCRS_Unlock();
}
