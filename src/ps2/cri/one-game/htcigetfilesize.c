/* htcigetfilesize: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct _htci_obj 
{
    Sint8   used;
    Sint8   unk1;
    Sint8   stat;
    Sint8   unk3;
    Sint32  unk4;
    Sint32  isend;
    Sint32  fd;
    Sint32  unk10;
    Sint32  unk14;
    Sint32  tell;
    void*   buf;
    Sint32  nbyte;
} HTCI_OBJ;

typedef HTCI_OBJ *HTCI;

typedef struct _htg_ci_file
{
    Sint32 fd;
    Sint32 fsize;
    Char8 fname[256]; 
    Uint8 pad[4];
} HTG_CI_DIR;
typedef HTG_CI_DIR  *HTCI_DIR;

// EE
extern int  sceClose(int fd);                                
extern int  sceLseek(int fd, int offset, int whence); 
extern int  sceOpen(char *filename, int flag);      
// CRI
extern void htci_call_errfn(void* obj, const Char8* msg);                          
extern void htci_conv_fname(const Char8* fname, Char8* path);                          
extern void htci_get_finf(Sint32 arg0, HTCI_DIR arg1);                    
extern Sint32 htci_wait_by_fd(Sint32 fd);                      
extern void htci_wait_io(void);                                 
extern const Char8 htg_ci_fname[297];

Sint32 htCiGetFileSize(const Char8* fname)
{
    sceCdlFILE fp;
    Sint32 fd;
    Sint32 fsize;
    char pad[240];

    if (fname == 0) 
    {
        htci_call_errfn(0, "E0092704:fname is null.(htCiGetFileSize)");
        return 0;
    }
    
    htci_conv_fname(fname, &htg_ci_fname);
    htci_get_finf(&htg_ci_fname[5], &fp);
    
    if (fp.size == 0) 
    {
        htci_wait_io();
        fd = sceOpen(&htg_ci_fname, 1);
        if (fd < 0) 
        {
            htci_call_errfn(0, "E0092705:sceOpen fail.(htCiGetFileSize)");
            return 0;
        }
        htci_wait_by_fd(fd);
        fsize = sceLseek(fd, 0, 2);
        if (fsize < 0)
        {
            htci_call_errfn(0, "E0092706:sceLseek fail.(htCiGetFileSize)");
            sceClose(fd);
            return 0;
        }
        htci_wait_by_fd(fd);
        if (sceClose(fd) < 0)
        {
            htci_call_errfn(0, "E0092707:sceClose fail.(htCiGetFileSize)");
            return 0;
        }
        // else {
            // return fp.size;
        // }
    } else fsize = fp.size;
    
    return fsize;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int  sceClose(int fd);                                
int  sceLseek(int fd, int offset, int whence); 
int  sceOpen(char *filename, int flag);      
// CRI
void htci_call_errfn(HTCI htci, char *msg);                          
void htci_conv_fname(Char8 *spath, Char8 *tpath);                          
void htci_get_finf(Uint8 *fname, HTS_CI_FCACHE *inf);                    
Sint32 htci_wait_by_fd(int fd);                  
void htci_wait_io(void);                      
Uint8 htg_ci_fname[297];

// 100% matching!
Sint32 htCiGetFileSize(const Sint8 *fname)
{
    Sint32 fsize;
	Sint32 fd;
	HTS_CI_FCACHE finf;

    if (fname == NULL) 
    {
        htci_call_errfn(NULL, "E0092704:fname is null.(htCiGetFileSize)");
        
        return 0;
    }
    
    htci_conv_fname((Char8*)fname, (Char8*)htg_ci_fname);
    
    htci_get_finf(&htg_ci_fname[5], &finf);
    
    if (finf.size == 0) 
    {
        htci_wait_io();
        
        fd = sceOpen((char*)htg_ci_fname, SCE_RDONLY);
        
        if (fd < 0) 
        {
            htci_call_errfn(NULL, "E0092705:sceOpen fail.(htCiGetFileSize)");
            
            return 0;
        }
        
        htci_wait_by_fd(fd);
        
        fsize = sceLseek(fd, 0, SCE_SEEK_END);
        
        if (fsize < 0)
        {
            htci_call_errfn(NULL, "E0092706:sceLseek fail.(htCiGetFileSize)");
            
            sceClose(fd);
            
            return 0;
        }
        
        htci_wait_by_fd(fd);
        
        if (sceClose(fd) < 0)
        {
            htci_call_errfn(NULL, "E0092707:sceClose fail.(htCiGetFileSize)");
            
            return 0;
        }
    } 
    else
    {
        fsize = finf.size;
    }
    
    return fsize;
}
