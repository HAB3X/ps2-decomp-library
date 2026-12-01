/* dvciloadfcache: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 analysis_flist_003DC6A0(Sint8*, Sint8*, Sint32, Sint32, Sint32);      /* extern */
Sint32 load_flist(s8*, s8*);                           /* extern */
Sint32 search_fstate(Sint8*, Sint32);                        /* extern */
extern s8 D_006BE100[0x1000];
extern Sint32 dvg_ci_dbg_out_lv;
extern DVG_FLIST_TBL dvg_flist_tbl;

 Sint32 dvCiLoadFcache(Char8* flist, Sint8* fcbuf, Sint32 fcsize, Sint32 maxflen) {
    Sint32 temp_lo;
    Sint32 temp;

    memset(D_006BE100, 0, sizeof(D_006BE100));
    
    if (dvg_flist_tbl.unk0 != 0) {
        dvci_init_flist();
    }
    
    if ((flist == NULL) || (fcbuf == NULL) || (fcsize == 0)) {
        dvci_init_flist();
    }

    if (flist == NULL) { 
        return 0;
    }
    
    if (fcbuf == NULL) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf("DVCI: Invalidate filelist buffer pointer.\r\n", fcbuf);
        }

        return 0;
    }

    if (fcsize == 0) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf("DVCI: Invalidate filelist buffer size.\r\n", fcsize);
        }

        return 0;
    }

    memset(fcbuf, 0, fcsize);

    if (load_flist(flist, D_006BE100) == 0) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf("DVCI: Can't read filelist file.(%s)\n", flist);
        }

        dvci_call_errfn(NULL, "E0111501:can't read filelist.(dvCiLoadDirInfo)");
        return 0;
    }

    temp_lo = (Uint32) fcsize / (maxflen + 9);
    temp = analysis_flist_003DC6A0(fcbuf, D_006BE100, 0x1000, temp_lo, maxflen);
    return (((Uint32) fcsize / (maxflen + 9)) * 8) + search_fstate(fcbuf, temp) * (maxflen + 1);
}
