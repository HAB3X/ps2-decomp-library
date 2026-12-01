/* dvciopen: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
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
    sceCdlFILE  unk1C;
    sceCdRMode  cdrmode;
} DVCI_OBJ;

typedef DVCI_OBJ *DVCI;

// EE
extern int sceCdSearchFile(sceCdlFILE *fp,const char *name);               
extern int sceCdSync(int mode); 
// CRI
extern DVCI dvci_alloc(void);                              
extern void dvci_call_errfn(void* obj, const Char8* msg);                          
extern void dvci_conv_fname(const Char8* fname, Char8* path);                    
extern void dvci_free(DVCI dvci);                             
extern void dvci_get_fstate(const Char8* fname, sceCdlFILE* fp);                      
static Char8 dvg_ci_fname[297];

DVCI dvCiOpen(Char8* fname, void* unused, Sint32 rw)
{
    DVCI dvg_ci;
    Sint32 fstate;

    if (fname == NULL) {
        dvci_call_errfn(fname, "E0092908:fname is null.(dvCiOpen)");
        return NULL;
    }

    if (rw != 0) {
        dvci_call_errfn(NULL, "E0092909:rw is illigal.(dvCiOpen)");
        return NULL;
    }

    dvg_ci = dvci_alloc();

    if (dvg_ci == NULL) {
        dvci_call_errfn(NULL, "E0092910:not enough handle resource.(dvCiOpen)");
        return NULL;
    }

    dvci_get_fstate(fname, &dvg_ci->unk1C);

    if (dvg_ci->unk1C.lsn == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        sceCdSync(0);

        if (sceCdSearchFile(&dvg_ci->unk1C, dvg_ci_fname) == 0) {
            dvci_call_errfn(NULL, "E0092911:sceCdSearchFile fail.(dvCiOpen)");
            dvci_free(dvg_ci);
            return NULL;
        }

        dvg_ci->unk1 = 0;
    } else {
        dvg_ci->unk1 = 1;
    }

    dvg_ci->unk8 = dvg_ci->unk1C.size;
    dvg_ci->tell = 0;
    dvg_ci->used = 1;
    dvg_ci->buf = 0;
    dvg_ci->unkC = (dvg_ci->unk8 + (2048 - 1)) / 2048; // fast but generally unsafe way of doing ceil(x / 2048) for ints (ok if x >= 0 and x + 2048 - 1 does not overflow)
    dvg_ci->rdsct = 0;
    dvg_ci->stat = 0;

    return dvg_ci;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int sceCdSearchFile(sceCdlFILE *fp,const char *name);               
int sceCdSync(int mode); 
// CRI
static DVCI dvci_alloc(void);                              
void dvci_call_errfn(DVCI dvci, const char *msg);                      
void dvci_conv_fname(const Sint8 *spath, Sint8 *tpath);                  
static void dvci_free(DVCI dvci);                         
void dvci_get_fstate(const Sint8 *fname, sceCdlFILE *fp);       
Sint8 dvg_ci_fname[297];

// 100% matching!
void* dvCiOpen(Sint8 *fname, void *prm, CVE_FS_OP rw)
{
    DVCI dvci;

    if (fname == NULL) 
    {
        dvci_call_errfn((DVCI)fname, "E0092908:fname is null.(dvCiOpen)");
        
        return NULL;
    }

    if (rw != CVE_FS_OP_READ)
    {
        dvci_call_errfn(NULL, "E0092909:rw is illigal.(dvCis)");
        
        return NULL;
    }

    dvci = dvci_alloc();

    if (dvci == NULL) 
    {
        dvci_call_errfn(NULL, "E0092910:not enough handle resource.(dvCiOpen)");
        
        return NULL;
    }

    dvci_get_fstate(fname, &dvci->fp);

    if (dvci->fp.lsn == 0) 
    {
        dvci_conv_fname(fname, dvg_ci_fname);

        sceCdSync(0);

        if (sceCdSearchFile(&dvci->fp, (char*)dvg_ci_fname) == 0) 
        {
            dvci_call_errfn(NULL, "E0092911:sceCdSearchFile fail.(dvCiOpen)");
            
            dvci_free(dvci);
            
            return NULL;
        }

        dvci->cache = 0;
    } 
    else 
    {
        dvci->cache = 1;
    }

    dvci->fsize = dvci->fp.size;
    
    dvci->used = TRUE;
    
    dvci->req_nsct = 0;
    
    dvci->buf = NULL;
    
    dvci->skpos = ((Sint32)dvci->fp.size + 2047) / 2048;
    
    dvci->tr_nsct = 0;
    
    dvci->stat = 0;

    return dvci;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 dvci_get_fstate(s8*, sceCdlFILE*);              /* extern */
extern s8 D_0055D120;
extern s8 D_0055D148;
extern s8 D_0055D170;
extern s8 D_0055D1A0;
extern s8 D_0055D1C8;
extern Sint32 dvg_ci_dbg_out_lv;
extern s8 dvg_ci_fname[297];

DVG_CI dvCiOpen(Char8* fname, void* arg1, Sint32 rw) {
    DVG_CI dvg_ci;
    Sint32 fstate;

    if (fname == NULL) {
        dvci_call_errfn(fname, "E0092908:fname is null.(dvCiOpen)");
        return NULL;
    }

    if (rw != 0) {
        dvci_call_errfn(NULL, "E0092909:rw is illigal.(dvCiOpen)");
        return NULL;
    }

    dvg_ci = dvci_alloc();

    if (dvg_ci == NULL) {
        dvci_call_errfn(NULL, "E0092910:not enough handle resource.(dvCiOpen)");
        return NULL;
    }

    fstate = dvci_get_fstate(fname, &dvg_ci->unk20);

    if (dvg_ci->unk20.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        if (dvg_ci_dbg_out_lv != 2) {
            scePrintf("DVCI: File cache was not hit. \"%s\"\n", dvg_ci_fname);
        }

        SRD_SetHistory(0x8300);
        sceCdSync(0);
        SRD_SetHistory(0x8301);

        if (dvCiCdSearchFile(&dvg_ci->unk20, dvg_ci_fname) == 0) {
            dvci_call_errfn(NULL, "E0092911:sceCdSearchFile fail.(dvCiOpen)");
            dvci_free(dvg_ci);
            return NULL;
        }

        dvg_ci->unk1 = 0;
    } else {
        dvg_ci->unk1 = 1;
    }

    dvg_ci->unk8 = (dvg_ci->unk20.size + 2048 - 1) / 2048;
    dvg_ci->used = 1;
    dvg_ci->unk4 = dvg_ci->unk20.size;
    dvg_ci->unkC = 0;
    dvg_ci->unk18 = 0;
    dvg_ci->unk10 = 0;
    dvg_ci->unk14 = 0;
    dvg_ci->unk2 = 0;
    dvg_ci->srd = NULL;

    if (fstate == 1) {
        dvg_ci->unk8 = 0x7FFFFFFF;
    }

    return dvg_ci;
}
