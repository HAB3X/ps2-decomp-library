/* dtx: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void DTX_Close(DTX dtx) 
{
    dtx->rcvcbf = NULL;
    dtx->rcvcbo = NULL;
    
    dtx->sndcbf = NULL;
    dtx->sndcbo = NULL;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// EE
void InvalidDCache(void *, void *);                
void SyncDCache(void *, void *);        
// CRI
DTX dtx_create_rmt(Sint32 id, Sint8 *eewk, Sint8 *iopwk, Sint32 wklen);     
void dtx_def_rcvcbf(void *obj, void *dt, Sint32 dtlen);
void dtx_def_sndcbf(void *obj, void *dt, Sint32 dtlen);
DTX_OBJ dtx_clnt[8];

// 100% matching!
DTX DTX_Create(Sint32 id, Sint8 *eewk, Sint8 *iopwk, Sint32 wklen)
{
    DTX dtx;

    if (((Sint32)eewk & 0x3F)) 
    {
        printf("eewk is not alignment 64 byte\n");
        
        return NULL;
    }

    if (((Sint32)iopwk & 0x1F))
    {
        printf("iopwk is not alignment 32 byte\n");
        
        return NULL;
    }

    if ((wklen & 0x3F))
    {
        printf("wklen=%d is not 64*N\n", wklen);
        
        return NULL;
    }

    if ((Uint32)id >= 8) 
    {
        printf("illeagal ID (%d) \n", id);
        
        return NULL;
    }

    dtx = &dtx_clnt[id];

    if (dtx->used != FALSE)
    {
        return NULL;
    }

    dtx->dtxsvr = dtx_create_rmt(id, eewk, iopwk, wklen);

    if (dtx->dtxsvr == NULL) 
    {
        printf("DTX_Create: can't create DTX of server\n");
        
        return NULL;
    }

    dtx->ticket_no = 0;
    
    dtx->dtlen = wklen - 64;
    dtx->trlen = wklen;
    
    dtx->trdt = iopwk;
    
    dtx->ftr = (void*)(((Sint32)eewk + dtx->dtlen) | UNCBASE); // casts added for MWCC compatibility
    
    dtx->dt = eewk;
    
    dtx->wait_flag = 0;
    
    memset(eewk, 0, dtx->dtlen);
    
    SyncDCache(dtx->dt, (void*)(((Sint8*)dtx->dt + dtx->dtlen) + 63)); // same as above 
    InvalidDCache(dtx->dt, (void*)(((Sint8*)dtx->dt + dtx->dtlen) + 63)); 
    
    dtx->rcvcbf = (void*)dtx_def_rcvcbf;
    dtx->sndcbf = (void*)dtx_def_sndcbf;
    
    dtx->rcvcbo = NULL;
    dtx->sndcbo = NULL;
    
    dtx->used = TRUE;

    return dtx;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
// Sint32 dtx_create_rmt();

#define DTX_MAX_OBJ 8

extern ADXDTX_OBJ dtx_clnt[DTX_MAX_OBJ];
void dtx_def_rcvcbf();
void dtx_def_sndcbf();

ADXDTX DTX_Create(Sint32 id, void* eewk, Sint32 iopwk, Sint32 wklen) {
    ADXDTX dtx;

    if ((Uint32)eewk & 0x3F) {
        scePrintf("eewk is not alignment 64 byte\n");
        return NULL;
    }

    if (iopwk & 0x1F) {
        scePrintf("iopwk is not alignment 32 byte\n");
        return NULL;
    }

    if (wklen & 0x3F) {
        scePrintf("wklen=%d is not 64*N\n", wklen);
        return NULL;
    }

    if ((Uint32)id >= DTX_MAX_OBJ) {
        scePrintf("illeagal ID (%d) \n", id);
        return NULL;
    }

    dtx = &dtx_clnt[id];

    if (dtx->unk0 != 0) {
        return NULL;
    }

    dtx->unk4 = dtx_create_rmt(id, eewk, iopwk, wklen);

    if (dtx->unk4 == 0) {
        scePrintf("DTX_Create: can't create DTX of server\n");
        return NULL;
    }

    dtx->unk10 = wklen - 0x40;
    dtx->unk1C = wklen;
    dtx->unk18 = iopwk;
    dtx->unk14 = ((Uint32)eewk + dtx->unk10) | 0x20000000;
    dtx->unk8 = 0;
    dtx->unkC = eewk;
    dtx->unk1 = 0;
    memset(eewk, 0, dtx->unk10);
    SyncDCache(dtx->unkC, dtx->unkC + dtx->unk10 + 0x3F);
    InvalidDCache(dtx->unkC, dtx->unkC + dtx->unk10 + 0x3F);
    dtx->unk20 = dtx_def_rcvcbf;
    dtx->unk28 = dtx_def_sndcbf;
    dtx->unk24 = 0;
    dtx->unk2C = 0;
    dtx->unk2 = 1;
    dtx->unk0 = 1;

    return dtx;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void dtx_def_rcvcbf(void *obj, void *dt, Sint32 dtlen)
{
    static Sint32 cnt = 0;
    
    cnt++;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
// extern s32 cnt.0;

void dtx_def_rcvcbf(void *arg0, void *arg1, Sint32 arg2) {
    static Sint32 cnt = 0;
    cnt += 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTX_ExecHndl(DTX dtx);                  
void SJCRS_Lock(void);                       
void SJCRS_Unlock(void);                      
DTX_OBJ dtx_clnt[8];

// 100% matching!
void DTX_ExecServer(void)
{
    Sint32 i;
    DTX dtx;

    SJCRS_Lock();

    for (i = 0; i < 8; i++) 
    {
        dtx = &dtx_clnt[i];

        if (dtx->used == TRUE) 
        {
            DTX_ExecHndl(dtx);
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void DTX_ExecHndl(DTX);                           /* extern */

void DTX_ExecServer() {
    DTX dtx;
    Sint32 i;

    SJCRS_Lock();

    for (i = 0; i < DTX_MAX_OBJ; i++) {
        dtx = &dtx_clnt[i];

        if (dtx->unk0 == 1) {
            DTX_ExecHndl(dtx);
        }
    }

    SJCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct _dtx 
{
    Sint8  used;
    Sint8  unk1;
    Sint8  unk2;
    Sint8  unk3;
    Sint32 rmt;
    Sint32 unk8;
    void*  eewk;
    Sint32 eewkln;
    Sint32 unk14;
    void*  iopwk;
    Sint32 wklen;
    void*  rcvcbf;
    Sint32 unk24;
    void*  sndcbf;
    Sint32 unk2C;
    Sint32 unk30;
    Sint32 unk34;
    Sint32 unk38;
    Sint32 unk3C;
    Sint32 unk40;
} DTX_OBJ;

typedef DTX_OBJ *DTX;

extern void DTX_Destroy(DTX dtx);                          
extern DTX_OBJ dtx_clnt[8];
extern Sint32 dtx_init_cnt;

void DTX_Finish(void)
{
    DTX dtx;
    int i;

    if (--dtx_init_cnt != 0) 
    {
        return;
    }
    
    dtx++;
    
    for (i = 0; i < 8; i++) 
    {
        dtx = &dtx_clnt[i];

        if (dtx->used == 1)
        {
            DTX_Destroy(dtx);
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTX_Destroy(DTX dtx);                          
DTX_OBJ dtx_clnt[8];
Sint32 dtx_init_cnt;

// 100% matching!
void DTX_Finish(void)
{
    Sint32 i;
    DTX dtx;

    dtx = NULL;

    if (--dtx_init_cnt == 0) 
    {
        dtx++; // FAKE: this operation is invalid, it's only allowed for match purposes
        
        for (i = 0; i < 8; i++) 
        {
            dtx = &dtx_clnt[i];
    
            if (dtx->used == TRUE)
            {
                DTX_Destroy(dtx);
            }
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 dtx_init_cnt;

void DTX_Finish() {
    DTX dtx;
    s32 i;

    dtx_init_cnt -= 1;
    
    if (dtx_init_cnt != 0) {
        return;
    }

    for (i = 0; i < DTX_MAX_OBJ; i++) {
        dtx = &dtx_clnt[i];

        if (dtx->unk0 == 1) {
            DTX_Destroy(dtx);
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
DTX_OBJ dtx_clnt[8];

// 100% matching!
DTX DTX_Open(Sint32 id)
{
    if ((Uint32)id >= 8) 
    {
        return NULL;
    }
    
    return &dtx_clnt[id];
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
struct unknown {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};

extern DTX DTX_Create(Uint32 id, void* eewk, void* iopwk, Sint32 wklen);           
extern void DTX_Destroy(DTX dtx);                               
extern void SJCRS_Lock(void);                               
extern void SJCRS_Unlock(void);                                 
extern void* dtx_urpc_fn[];
extern void* dtx_urpc_obj[];

void* dtx_rpc_func(unsigned int arg0, struct unknown* arg1, unsigned int arg2)
{
    void (*temp_v1)(int, void*, unsigned int);
    unsigned int temp_a0;

    SJCRS_Lock();

    switch (arg0) {
        case 0:
        case 1:
        break;
        default:
            if (arg0 >= 0x400 && arg0 < 0x440) {
                temp_v1 = dtx_urpc_fn[arg0 - 0x400];
                if (temp_v1 != NULL) {
                    temp_v1(dtx_urpc_obj[arg0 - 0x400], arg1, arg2 >> 2);
                }
            }            
        break;
        case 2:
            arg1->unk0 = DTX_Create(arg1->unk0, arg1->unk4, arg1->unk8, arg1->unkC);
        break;
        case 3:
            DTX_Destroy(arg1->unk0);
        break;
    }
    
    SJCRS_Unlock();
    return arg1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
DTX DTX_Create(Sint32 id, Sint8 *eewk, Sint8 *iopwk, Sint32 wklen);           
void DTX_Destroy(DTX dtx);                               
void SJCRS_Lock(void);                               
void SJCRS_Unlock(void);                                 
sceSifRpcFunc dtx_urpc_fn[64];
void *dtx_urpc_obj[64];

// 100% matching!
void* dtx_rpc_func(unsigned int fno, void *data, int size)
{
    Sint32 *arg;
    sceSifRpcFunc fn;

    arg = data;

    SJCRS_Lock();

    switch (fno) 
    {
    case 0:
    case 1:
        break;
    default:
        if ((fno >= 1024) && (fno < 1088)) 
        {
            fn = dtx_urpc_fn[fno - 1024];
            
            if (fn != NULL) 
            {
                fn((Uint32)dtx_urpc_obj[fno - 1024], arg, (Uint32)size / 4);
            }
        }         
        
        break;
    case 2:
        arg[0] = (Sint32)DTX_Create(arg[0], (Sint8*)arg[1], (Sint8*)arg[2], arg[3]); 
        break;
    case 3:
        DTX_Destroy((DTX)arg[0]);
        break;
    }
    
    SJCRS_Unlock();
    
    return arg; 
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void DTX_SetRcvCbf(DTX dtx, DTX_RCVCBF fn, void *obj)
{
    dtx->rcvcbf = fn;
    dtx->rcvcbo = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void DTX_SetSndCbf(DTX dtx, DTX_SNDCBF fn, void *obj)
{
    dtx->sndcbf = fn;
    dtx->sndcbo = obj;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
// EE
extern int GetThreadId(void);                             
extern void sceSifRegisterRpc(sceSifServeData *, unsigned int,sceSifRpcFunc,void *,sceSifRpcFunc,void *,sceSifQueueData *);        
extern void sceSifRpcLoop(sceSifQueueData *);                               
extern void sceSifSetRpcQueue( sceSifQueueData *, int);                       
// CRI
extern volatile int dtx_proc_init_flag;
extern void* dtx_rpc_func[];
extern int dtx_rpc_id;
extern sceSifServeData dtx_sd;
static unsigned int dtx_svrbuf[64];

int dtx_svr_proc(void)
{
    sceSifQueueData qd;
    sceSifQueueData qd1;

    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifSetRpcQueue(&qd1, GetThreadId());
    sceSifRegisterRpc(&dtx_sd, dtx_rpc_id, dtx_rpc_func, dtx_svrbuf, 0, 0, &qd);
    dtx_proc_init_flag = 1;
    sceSifRpcLoop(&qd);
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// EE
int GetThreadId(void);                             
void sceSifRegisterRpc(sceSifServeData *, unsigned int,sceSifRpcFunc,void *,sceSifRpcFunc,void *,sceSifQueueData *);        
void sceSifRpcLoop(sceSifQueueData *);                               
void sceSifSetRpcQueue( sceSifQueueData *, int);                       
// CRI
void* dtx_rpc_func(unsigned int fno, void *data, int size);
Sint32 volatile dtx_proc_init_flag;
Sint32 dtx_rpc_id;
sceSifServeData dtx_sd;
Uint32 dtx_svrbuf[64];

// 100% matching!
int dtx_svr_proc()
{
    sceSifQueueData qd;
    sceSifQueueData qd0;

    sceSifSetRpcQueue(&qd, GetThreadId());
    sceSifSetRpcQueue(&qd0, GetThreadId());
    
    sceSifRegisterRpc(&dtx_sd, dtx_rpc_id, (sceSifRpcFunc)dtx_rpc_func, dtx_svrbuf, NULL, NULL, &qd);
    
    dtx_proc_init_flag = 1;
    
    sceSifRpcLoop(&qd);
    
    return 0;
}
