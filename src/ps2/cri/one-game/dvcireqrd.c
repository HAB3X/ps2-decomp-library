/* dvcireqrd: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int sceCdRead(u_int lbn, u_int sectors, void *buf , sceCdRMode *mode);         
int sceCdSync(int mode);              
void InvalidDCache(void *, void *);              
// CRI
void dvCiExecServer(void);                           
void dvci_call_errfn(DVCI dvci, const char *msg);                
sceCdRMode dvg_ci_cdrmode;

// 100% matching!
Sint32 dvCiReqRd(void *obj, Sint32 nsct, void *buf)
{
    DVCI dvci;
    Sint32 lsn;

    dvci = obj;

    if (dvci == NULL) 
    {
        dvci_call_errfn(NULL, "E0092912:handl is null.");
        
        return 0;
    }

    if (nsct < 0) 
    {
        dvci_call_errfn(dvci, "E0092913:nsct < 0.(dvCiReqRd)");
        
        return 0;
    }

    if (buf == NULL)
    {
        dvci_call_errfn(dvci, "E0092914:buf is null.(dvCiReqRd)");
        
        return 0;
    }

    if (dvci->stat == 2) 
    {
        return 0;
    }

    if (nsct == 0) 
    {
        dvci->stat = 1;
        
        return 0;
    }
    
    dvci->buf = buf;
    
    dvci->tr_nsct = MIN(nsct, dvci->skpos - dvci->req_nsct);
    
    dvci->mode.trycount = dvg_ci_cdrmode.trycount;
    
    dvci->mode.spindlctrl = dvg_ci_cdrmode.spindlctrl;
    
    dvci->mode.datapattern = dvg_ci_cdrmode.datapattern;
    
    if (sceCdSync(1) == 1)
    {
        return 0; 
    }
    
    dvCiExecServer();
    
    lsn = dvci->fp.lsn + dvci->req_nsct;
    
    InvalidDCache(dvci->buf, (dvci->buf + (dvci->tr_nsct * 2048)) - 1);
    
    if (sceCdRead(lsn, dvci->tr_nsct, dvci->buf, &dvci->mode) == 0) 
    {
        return 0;
    }
    else 
    { 
        dvci->stat = 2;
    }
    
    return dvci->tr_nsct;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SRD_ReqRdDvd(SRD, Sint32, Sint32, void*, sceCdRMode*);             /* extern */
extern Sint32 dvg_ci_rdmode;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

Sint32 dvCiReqRd(DVG_CI handl, Sint32 nsct, void* buf) {
    if (handl == NULL) {
        dvci_call_errfn(handl, "E0092912:handl is null.");
        return NULL;
    }

    if (nsct < 0) {
        dvci_call_errfn(handl, "E0092913:nsct < 0.(dvCiReqRd)");
        return NULL;
    }

    if (buf == NULL) {
        dvci_call_errfn(handl, "E0092914:buf is null.(dvCiReqRd)");
        return NULL;
    }

    if (handl->stat == 2) {
        return NULL;
    }

    if (nsct == 0) {
        handl->stat = 1;
        return NULL;
    }

    handl->srd = SRD_Create();

    if (handl->srd == NULL) {
        return NULL;
    }

    handl->unk44.trycount = dvg_ci_cdrmode.trycount;
    handl->unk44.spindlctrl = dvg_ci_cdrmode.spindlctrl;
    handl->unk44.datapattern = dvg_ci_cdrmode.datapattern;
    handl->unk18 = buf;
    handl->unk10 = MIN(nsct, handl->unk8 - handl->unkC);

    InvalidDCache(buf, buf + (handl->unk10 << 0xB) - 1);

    if (SRD_ReqRdDvd(handl->srd, handl->unk20.lsn + handl->unkC, handl->unk10, handl->unk18, &handl->unk44) == 0) {
        SRD_Destroy(handl->srd);
        return NULL;
    }

    if (dvg_ci_rdmode == 1) {
        sceCdSync(0);
        SRD_WaitForExecServer();
        SRD_ExecServer();
        SRD_WaitComplete(handl->srd);
        SRD_Destroy(handl->srd);
        handl->srd = NULL;
        handl->unk14 = nsct;
        handl->stat = 1;
        handl->unkC += handl->unk10;
    } else {
        handl->stat = 2;
    }

    return handl->unk10;
}
