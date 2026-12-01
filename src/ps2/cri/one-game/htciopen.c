/* htciopen: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int  sceOpen(char *filename, int flag);                             
// CRI
Sint32 htCiGetFileSize(Sint8 *fname);                         
HTCI htci_alloc(void);                               
void htci_call_errfn(HTCI htci, char *msg);                      
void htci_conv_fname(Char8 *spath, Char8 *tpath);                    
void htci_free(HTCI htci);                                 
void htci_get_finf(Uint8 *fname, HTS_CI_FCACHE *inf);             
Sint32 htci_wait_by_fd(int fd);                    
void htci_wait_io(void);                                  
Uint8 htg_ci_fname[297];
Sint32 htg_ci_open_mode;

// 100% matching!
void* htCiOpen(Sint8 *fname, void *prm, CVE_FS_OP rw)
{
    HTCI htci;
    HTS_CI_FCACHE finf = { 0 };

    if (fname == NULL) 
    {
        htci_call_errfn((HTCI)fname, "E0092708:fname is null.(htCiOpen)");
        
        return NULL; 
    }

    if (rw != CVE_FS_OP_READ)
    {
        htci_call_errfn(NULL, "E0092709:rw is illigal.(htCiOpen)");
        
        return NULL;
    }

    htci = htci_alloc();

    if (htci == NULL) 
    {
        htci_call_errfn(NULL, "E0092710:not enough handle resource.(htCiOpen)");
        
        return NULL;
    }

    htci_conv_fname((Char8*)fname, (Char8*)htg_ci_fname);
    
    htci_get_finf(&htg_ci_fname[5], &finf);
    
    if (finf.size == 0) 
    {
        htci->fnsct = htCiGetFileSize(fname);

        if (htci->fnsct == 0) 
        {
            htci_call_errfn(NULL, "E0111501:sceLseek fail.(htCiOpen)");
        }
    
        htci_wait_io();

        printf("opmode = %d\n", htg_ci_open_mode);
        
        htci->fd = sceOpen((char*)htg_ci_fname, htg_ci_open_mode);

        if (htci->fd < 0) 
        {
            htci_call_errfn(NULL, "E0092711:sceOpen fail.(htCiOpen)");
            
            htci_free(htci);
            
            return NULL;
        }

        htci_wait_by_fd(htci->fd);
        
        htci->cache = 0;
    } 
    else 
    {
        htci->cache = 1;
        
        htci->fd = finf.fd;
        
        htci->fnsct = finf.size;
    }
    
    htci->req_nsct = 0;

    htci->used = TRUE;
    
    htci->buf = NULL;

    htci->tr_nsct = 0; 

    htci->skpos = ((Sint32)htci->fnsct + 2047) / 2048;

    htci->rsv = 0;

    htci->end_fg = FALSE;
    
    htci->stat = 0;

    return htci;
}
