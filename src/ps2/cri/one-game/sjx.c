/* sjx: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTX_ExecServer(void);                               

// 100% matching!
void SJX_ExecServer(void) 
{
    DTX_ExecServer();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void DTX_ExecServer();                                 /* extern */

void SJX_ExecServer() {
    DTX_ExecServer();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// EE
void *sceSifAllocIopHeap(int);   
// CRI
DTX DTX_Create(Sint32 id, Sint8 *eewk, Sint8 *iopwk, Sint32 wklen);         
void DTX_Init(void);                                    
void DTX_SetRcvCbf(DTX dtx, void (*fn)(), void *obj);                     
void DTX_SetSndCbf(DTX dtx, void (*fn)(), void *obj);      
void sjx_rcvcbf(void *obj, void *dt, Sint32 dtlen);
void sjx_sndcbf(void *obj, void *dt, Sint32 dtlen);
Sint32 sjx_init_cnt;
Sint32 sjx_wklen;
void *sjx_eewk;
void *sjx_iopwk;
Sint8 sjx_ee_work[2256];
DTX sjx_dtx;

// 100% matching!
void SJX_Init(void)
{
    if (sjx_init_cnt == 0)
    {
        DTX_Init();
        
        sjx_wklen = 2176;
        
        sjx_eewk = (void*)(((Uint32)sjx_ee_work + 64) & ~0x3F);

        if (sjx_iopwk == NULL) 
        {
            sjx_iopwk = sceSifAllocIopHeap(2256);

            if (sjx_iopwk == NULL) 
            {
                printf("E0100301: SJX_Init can't allocate IOP Heap\n");
                
                while (TRUE);
            }
        }

        sjx_iopwk = (void*)(((Uint32)sjx_iopwk + 64) & ~0x3F); // casts added for MWCC compatibility
        
        sjx_dtx = DTX_Create(0, sjx_eewk, sjx_iopwk, sjx_wklen);

        if (sjx_dtx == NULL) 
        {
            printf("E0100302: SJX_Init can't create DTX\n");
            
            while (TRUE);
        }

        DTX_SetRcvCbf(sjx_dtx, sjx_rcvcbf, 0);
        DTX_SetSndCbf(sjx_dtx, sjx_sndcbf, 0);
    }

    sjx_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void sjx_rcvcbf();                                  /* extern */
void sjx_sndcbf();                                  /* extern */
extern DTX sjx_dtx;
extern Sint8 sjx_ee_work[0x8D0];
extern void* sjx_eewk;
extern Sint32 sjx_init_cnt;
extern void* sjx_iopwk;
extern void* sjx_iopwk0;
extern Sint32 sjx_wklen;

void SJX_Init() {
    if (sjx_init_cnt == 0) {
        memset(sjx_ee_work, 0, sizeof(sjx_ee_work));
        DTX_Init();
        sjx_wklen = 0x880;
        sjx_eewk = (void*)(((Uint32)sjx_ee_work + 0x40) & ~0x3F);

        if (sjx_iopwk0 == NULL) {
            sjx_iopwk0 = sceSifAllocIopHeap(0x8D0);

            if (sjx_iopwk0 == NULL) {
                scePrintf("E0100301: SJX_Init can't allocate IOP Heap\n");
                while (1) {}
            }
        }

        sjx_iopwk = (void*)(((Uint32) sjx_iopwk0 + 0x40) & ~0x3F);
        sjx_dtx = DTX_Create(0, sjx_eewk, sjx_iopwk, sjx_wklen);

        if (sjx_dtx == NULL) {
            scePrintf("E0100302: SJX_Init can't create DTX\n");
            while (1) {}
        }

        DTX_SetRcvCbf(sjx_dtx, sjx_rcvcbf, NULL);
        DTX_SetSndCbf(sjx_dtx, sjx_sndcbf, NULL);
        DTX_CallUrpc(3, NULL, 0, NULL, 0);
    }

    sjx_init_cnt += 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 DTX_CallUrpc(Sint32 fno, Sint32 *in, Sint32 nin, Sint32 *out, Sint32 nout);             

// 100% matching!
void SJX_Reset(SJX sjx)
{
    Sint32 arg[2];

    arg[0] = (Sint32)sjx->iopsjx;
    arg[1] = ++sjx->xid;
    
    DTX_CallUrpc(SJX_DTXFNO_RESET, arg, 2, NULL, 0);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
SJX_OBJ sjx_obj[16];

// 100% matching!
void sjx_sndcbf(void *obj, void *dt, Sint32 dtlen)
{
    SJX_DTXFMT *fmt;
	SJX_DTXCMD *cmd;
	Sint32 i;
	Sint32 ncmd;
	SJCK ck;
    SJX sjx;

    fmt = dt;
    
    cmd = fmt->cmd;
    
    ncmd = 0;

    SJCRS_Lock();

    for (i = 0; i < 16; i++)
    {
        sjx = &sjx_obj[i];
        
        if (sjx->used == TRUE) 
        {
            for ( ; ; ncmd++) 
            {
                if (ncmd == 128) 
                {
                    goto label;
                }
    
                SJ_GetChunk(sjx->sjsrc, sjx->lin, SJCK_LEN_MAX, &ck);
    
                if (ck.len == 0)
                {
                    break;
                }
    
                cmd[ncmd].no = 0;
                
                cmd[ncmd].sj = sjx->iopsjx;
                
                cmd[ncmd].lin = sjx->lin;   
                
                cmd[ncmd].ck = ck;
                
                cmd[ncmd].xid = sjx->xid; 
            }
        }
    }

label:
    SJCRS_Unlock();  
    
    fmt->ncmd = ncmd;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    Sint32 unk0;
    SJ sj;
} SJX_UNK_0;

typedef struct {
    Sint8 unk0;
    Sint8 id;
    Sint16 unk2;
    SJX_UNK_0 *unk4;
    SJCK chunk;
} SJX_UNK_1;

typedef struct {
    Sint32 count;
    Sint32 reserved4;
    Sint32 reserved8;
    Sint32 reservedC;
    SJX_UNK_1 items[0];
} SJX_UNK_2;

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint16 unk2;
    SJ sj;
    Sint32 unk8;
    Sint32 unkC;
    SJX_UNK_0 * unk10;
} SJX_OBJ;

typedef SJX_OBJ* SJX;

#define SJX_MAX_OBJ 32

extern SJX_OBJ sjx_obj[SJX_MAX_OBJ];

void sjx_sndcbf(void* object, void* arg1, Sint32 arg2) {
    SJCK chunk;
    SJX sjx;
    Sint32 j;
    Sint32 i;
    SJX_UNK_2* head = arg1;
    SJX_UNK_1* items = head->items;
    SJX_UNK_1* item;

    j = 0;

    SJCRS_Lock();

    for (i = 0; i < SJX_MAX_OBJ; i++) {
        sjx = &sjx_obj[i];
        
        if (sjx->unk0 != 1) {
            continue;
        }
        
        while (1) {
            if (j == 0x80) {
                goto end;
            }

            SJ_GetChunk(sjx->sj, sjx->unkC, SJCK_LEN_MAX, &chunk);

            if (chunk.len == 0) {
                break;
            }

            items[j].unk0 = 0;
            items[j].unk4 = sjx->unk10;
            items[j].id = sjx->unkC;
            items[j].chunk = chunk;
            items[j].unk2 = sjx->unk2;
            j++;
        }
    }

end:
    SJCRS_Unlock();
    head->count = j;
}
