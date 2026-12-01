/* dvcistoptr: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct _dvci_obj 
{
    Sint8       used;
    Sint8       unk1;
    Sint8       stat;
    Sint8       unk3;
    Sint32      unk4;
    Sint32      unk8;
    Sint32      unkC;
    Sint32      tell;
    Sint8*      buf;
    Sint32      rdsct;
    Sint32      unk1C;
    Sint32      unk20;
    Sint32      unk24;
    Sint32      unk28;
    Sint32      unk2C;
    Sint32      unk30;
    Sint32      unk34;
    Sint32      unk38;
    sceCdRMode  cdrmode;
} DVCI_OBJ;

typedef DVCI_OBJ *DVCI;

// EE
extern int sceCdBreak( void );                   
extern int sceCdSync(int mode);                                  
extern void InvalidDCache(void *, void *);                  
// CRI
extern void dvCiExecHndl(DVCI dvci);                             
extern void dvci_call_errfn(void* obj, const Char8* msg);                       
extern void dvci_wait(void);                                    

// 100% matching!
void dvCiStopTr(DVCI dvg_ci) 
{
    int i;

    if (dvg_ci == NULL) {
        dvci_call_errfn(0, "E0092912:handl is null.");
        return;
    }
    if (dvg_ci->stat != 0) {
        dvCiExecHndl(dvg_ci);
        if (dvg_ci->stat == 2) {
            for (i = 0; i < 0x14; i++) {
                if (sceCdBreak() == 1) {
                    break;
                }
                dvci_wait();
            } 
            if (i >= 0x14) {
                sceCdSync(0);
            }
        }
        InvalidDCache(dvg_ci->buf, (dvg_ci->buf + (dvg_ci->rdsct << 0xB)) - 1);
        dvg_ci->stat = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int sceCdBreak( void );                   
int sceCdSync(int mode);                                  
void InvalidDCache(void *, void *);                  
// CRI
void dvCiExecHndl(DVCI dvci);                             
void dvci_call_errfn(DVCI dvci, const char *msg);                      
void dvci_wait(void);                                    

// 100% matching!
void dvCiStopTr(void *obj)
{
    DVCI dvci;
	Sint32 cnt;

    dvci = obj;

    if (dvci == NULL) 
    {
        dvci_call_errfn(NULL, "E0092912:handl is null.");
        
        return;
    }
    
    if (dvci->stat != 0)
    {
        dvCiExecHndl(dvci);
        
        if (dvci->stat == 2) 
        {
            for (cnt = 0; cnt < 20; cnt++) 
            {
                if (sceCdBreak() == 1) 
                {
                    break;
                }
                
                dvci_wait();
            } 
            
            if (cnt >= 20) 
            {
                sceCdSync(0);
            }
        }
        
        InvalidDCache(dvci->buf, (dvci->buf + (dvci->tr_nsct * 2048)) - 1);
        
        dvci->stat = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void dvCiStopTr(DVG_CI dvg_ci) {
    Sint32 var_s2 = 0;

    if (dvg_ci == NULL) {
        dvci_call_errfn(dvg_ci, "E0092912:handl is null.");
        return;
    }

    if (dvg_ci->stat < 2U) {
        return;
    }

    if (dvg_ci->srd != NULL) {
        SRD_Break(dvg_ci->srd);
    }

    while (1) {
        SRD_ExecServer();
        dvCiExecServer();
        dvCiGetStat(dvg_ci);

        if (dvg_ci->stat != 2) {
            break;
        }

        var_s2 += 1;

        if (var_s2 > 0x9FFFF) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf("DVCI: dvCiStopTr timeout. (10sec)\r\n");
            }

            break;
        }
    }

    dvg_ci->stat = 0;
    dvg_ci->unk14 = 0;
}
