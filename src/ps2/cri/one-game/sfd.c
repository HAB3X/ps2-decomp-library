/* sfd: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SFD_GetSofdecHeader(SF_PLY_OBJ* sfd, SFD_HEADER** hdr_data, Sint32* hdr_size) {
    if (SFLIB_CheckHn(sfd) != OK) {
        return SFLIB_SetErr(NULL, 0xFF00011C);
    }
    
    if (sfd->file_header.status != 0) {
        *hdr_data = &sfd->file_header.header_data;
        *hdr_size = sfd->file_header.header_data_size;
    } else {
        *hdr_data = NULL;
        *hdr_size = 0;
    }
    
    return OK;
}

// cc: ee-gcc2.96 -O2 -G0
Char8 SFLIB_version_str[] = "\nCRI SFD/PS2EE Ver.1.820 Build:Sep 26 2002 11:16:44\n";

Char8* SFD_GetVersionStr(void) {
    return &SFLIB_version_str;
}

// cc: ee-gcc2.96 -O2 -G0 -g3
Bool SFD_IsHnSvrWait(SF_PLY_OBJ* sfd) {
    if (sfd->status - 1 >= 4U) {
        return TRUE;
    }
    return sfd->cprm.field_0x3C == 0;
}

// cc: ee-gcc2.96 -O2 -G0
typedef struct {
    /* 0x0   */ undefined4 conds[100];
    /* 0x190 */ undefined4 field_0x190;
    /* 0x194 */ void* sfd_handles_heap;
    /* 0x198 */ undefined4 max_sfd_handles;
    /* 0x19C */ undefined4 video_frequency;
    /* 0x1A0 */ undefined4 field_0x1A0;
    /* 0x1A4 */ MWERR_OBJ error_info;
    /* 0x1B8 */ char _pad[0x4C];
    /* 0x204 */ undefined4 reset_flg;
    /* 0x208 */ void* saved_adxt_handle;
    /* 0x20C */ undefined4 num_handles;
    /* 0x210 */ SF_PLY_OBJ* sfd_handles;
} SFLIB_LIBWORK; // Size: 0x214

extern SFLIB_LIBWORK SFLIB_libwork;
Bool SFD_IsHnSvrWait(SFPLY sfd);

Bool SFD_IsSvrWait(void) {
    SF_PLY_OBJ* handles;
    Sint32 num_handles;
    Sint32 i;

    handles = SFLIB_libwork.sfd_handles;
    num_handles = SFLIB_libwork.num_handles;
    for (i = 0; i < num_handles; i++) {
        if (!SFD_IsHnSvrWait(&handles[i])) {
            return FALSE;
        }
    }
    return TRUE;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Bool SFD_IsVersionCompatible(SFPLY sfd, Sint32 sfd_size) {
    return sfd_size == sizeof(SF_PLY_OBJ);
}

// cc: ee-gcc2.96 -O2 -G0 -g3
extern Sint32 sfply_vbin_nest;
extern void SFTIM_VbIn(void);

void SFD_VbIn(void) {
    sfply_vbin_nest++;
    SFTIM_VbIn();
    sfply_vbin_nest--;
}
