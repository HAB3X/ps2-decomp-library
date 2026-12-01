/* mwsfd: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
#define MAX_MWSFD_HANDLES 8

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ Float32 vsync_frequency;
    /* 0x8  */ Sint32 disp_update_cycle;
    /* 0xC  */ Sint32 disp_latency;
    /* 0x10 */ MwsfdDecSvr decode_server;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
    /* 0x1C */ undefined4 field_0x1C;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
    /* 0x28 */ void* usr_malloc_fn;
    /* 0x2C */ void* usr_free_fn;
    /* 0x30 */ undefined4 field_0x30;
    /* 0x34 */ Sint32 seek_flg;
    /* 0x38 */ Sint32 use_pic_usr;
    /* 0x3C */ Sint32 pause_bdr;
    char _pad1[0x14];
    /* 0x58 */ Sint32 mwsfd_svr_flg;
    char _pad2[0xC];
    /* 0x64 */ Sint32 error_code;
    /* 0x68 */ MW_PLY_OBJ server_handles[MAX_MWSFD_HANDLES];
} MWSFD_LIBWORK; // Size: 0xDE8

MWSFD_LIBWORK* MWSFLIB_GetLibWorkPtr();

Sint32 MWSFD_GetErrCode(void) {
    return MWSFLIB_GetLibWorkPtr()->error_code;
}

// cc: ee-gcc2.96 -O2
Sint32 MWSFD_GetPauseBdr(void) {
    return MWSFLIB_GetLibWorkPtr()->pause_bdr;
}

// cc: ee-gcc2.96 -O2
Sint32 MWSFD_GetUsePicUsr(void) {
    return MWSFLIB_GetLibWorkPtr()->use_pic_usr;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Bool MWSFD_IsEnableHndl(MWPLY mwply) {
    if (mwply) {
        return mwply->is_enabled;
    }
    return FALSE;
}

// cc: ee-gcc2.96 -O2
void MWSFD_SetColAdj(MWPLY mwply, void* col_adj) {
    MWSFSFX_SetColAdj(mwply, col_adj);
}

// cc: ee-gcc2.96 -O2 -g2
void MWSFD_SetCond(MWPLY mwply, Sint32 index, Sint32 value) {
    SFPLY sfd = NULL;
    if (mwply) {
        sfd = mwply->sfply;
    }
    SFD_SetCond(sfd, index, value);
}

// cc: ee-gcc2.96 -O2
void MWSFD_SetPauseBdr(Sint32 pause_bdr) {
    MWSFLIB_GetLibWorkPtr()->pause_bdr = pause_bdr;
}
