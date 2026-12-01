/* dvciloadfpcache: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static Sint32 analysis_flist_dup(void *inf, Sint8 *buf, Sint32 num);                 
void conv_to_tpath(Sint8 *spath, Sint8 *tpath);             
void dvci_call_errfn(DVCI dvci, const char *msg);                    
void dvci_init_flist(void);                              
static Sint32 load_flist(Sint8 *fname, Sint8 *rbuf);                       
static Sint32 search_fstate(void *inf, Sint32 num);                    
static DVCI_FLIST_TBL dvg_flist_tbl;
static Sint8 dvg_rbuf[4096];

// 100% matching!
Sint32 dvCiLoadFpCache(Sint8 *fls_fname, Sint8 *fpc_ptr, Sint32 fpc_size)
{
    Char8 fname[128] = { 0 };
    
    memset(dvg_rbuf, 0, sizeof(dvg_rbuf));
    
    if (dvg_flist_tbl.finf == NULL)
    {
        dvci_init_flist();
    }
    
    if ((fls_fname == NULL) || (fpc_ptr == NULL) || (fpc_size == 0))
    {
        dvci_init_flist();
        
        return 0;
    }
    
    conv_to_tpath((Sint8*)fname, fls_fname);
    
    if (load_flist((Sint8*)fname, dvg_rbuf) == 0)
    {
        dvci_call_errfn(NULL, "E0111501:can't read filelist.(dvCiLoadDirInfo)");
        
        return 0;
    }
    
    return search_fstate(fpc_ptr, analysis_flist(fpc_ptr, dvg_rbuf, (Uint32)fpc_size / 140)) * 140;
}
