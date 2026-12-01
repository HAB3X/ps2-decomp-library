/* dvcigetfilesize: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int sceCdSearchFile(sceCdlFILE *fp,const char *name);                   
int sceCdSync(int mode); 
// CRI
void dvci_call_errfn(DVCI dvci, const char *msg);                      
void dvci_conv_fname(const Sint8 *spath, Sint8 *tpath);                      
void dvci_get_fstate(const Sint8 *fname, sceCdlFILE *fp);                     
Sint8 dvg_ci_fname[297];

// 100% matching!
Sint32 dvCiGetFileSize(const Sint8 *fname) 
{
    sceCdlFILE fp;

    if (fname == NULL) 
    {
        dvci_call_errfn(NULL, "E0092901:fname is null.(dvCiGetFileSize)");
        
        return 0;
    }

    dvci_get_fstate(fname, &fp);

    if (fp.lsn == 0) 
    {
        sceCdSync(0);
        
        dvci_conv_fname(fname, dvg_ci_fname);

        if (sceCdSearchFile(&fp, (char*)dvg_ci_fname) == 0) 
        {
            dvci_call_errfn(NULL, "E0092902:can't find file.(dvCiGetFileSize)");
            
            return 0;
        }
    }

    return fp.size;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 dvCiGetFileSize(const Char8* fname) {
    sceCdlFILE fp;

    if (fname == NULL) {
        dvci_call_errfn(NULL, "E0092901:fname is null.(dvCiGetFileSize)");
        return 0;
    }

    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);
        
        SRD_SetHistory(0x8200);
        sceCdSync(0);
        SRD_SetHistory(0x8201);

        if (dvCiCdSearchFile(&fp, dvg_ci_fname) == 0) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf("DVCI: sceCdSearchFile failed. \"%s\"\n", dvg_ci_fname);
            }

            dvci_call_errfn(NULL, "E0092902:can't find file.(dvCiGetFileSize)");
            return 0;
        }
    }

    return fp.size;
}
