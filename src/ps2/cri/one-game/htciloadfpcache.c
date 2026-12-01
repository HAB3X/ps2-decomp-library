/* htciloadfpcache: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static Sint32 analysis_flist(void *inf, Sint8 *buf, Sint32 num);                
static Sint32 close_file_all();                     
void conv_to_tpath(Char8 *spath, Char8 *tpath);                      
void htci_call_errfn(void* obj, const Char8* msg);                      
void htci_init_flist(void);                              
void htci_wait_io(void);                                  
Sint32 load_flist(Sint8 *fname, Sint8 *rbuf);                       
static Sint32 open_file_all(void *inf, Sint32 num);                        
Sint32 htg_found;
static Sint8 htg_rbuf[4096];

// 100% matching!
Sint32 htCiLoadFpCache(Sint8 *fls_fname, Sint8 *fpc_ptr, Sint32 fpc_size)
{
    char fname[256] = { 0 };

    memset(htg_rbuf, 0, sizeof(htg_rbuf));
    
    if (htg_found == FALSE) 
    {
        htci_init_flist();
    }
    
    htci_wait_io();
    
    close_file_all();
    
    if ((fls_fname == NULL) || ((fpc_ptr == NULL) || (fpc_size == 0))) 
    {
        return 0;
    }
    
    conv_to_tpath((Char8*)fname, (Char8*)fls_fname);
    
    if (load_flist((Sint8*)fname, htg_rbuf) == 0) 
    {
        htci_call_errfn(NULL, "E0111501:can't read filelist.(htCiLoadDirInfo)");
        
        return 0;
    }
    else 
    {
        return open_file_all(fpc_ptr, analysis_flist(fpc_ptr, htg_rbuf, (Uint32)fpc_size / 268)) * 268;
    }
    
    return 0;
}
