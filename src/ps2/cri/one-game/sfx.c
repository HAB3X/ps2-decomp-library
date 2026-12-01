/* sfx: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g3
void SFX_Destroy(SFX sfx) {
    SFXZ sfxz;
    SFXA sfxa;
    
    if (sfx) {
        sfxa = sfx->sfxa;
        sfxz = sfx->sfxz;
        sfx->used = FALSE;
        SFXZ_Destroy(sfxz);
        SFXA_Destroy(sfxa);
        sfx_libwork.num_handles_allocated--;
    }
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

void* SFX_GetCnvTable(SFX sfx, Sint32 index) {
    return sfx->cnv_tbls[index];
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Sint32 SFX_GetCompoMode(SFX sfx) {
    return sfx->composition_mode;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

void SFX_GetOutBufSize(SFX sfx, Sint32* out_buf_width, Sint32* out_buf_height) {
    *out_buf_width = sfx->out_buf_width;
    *out_buf_height = sfx->out_buf_height;
}

// cc: ee-gcc2.96 -O2
void SFX_GetTypeCcs(SFX sfx) {
    SystemUserData* sud = &sfx->sud;
    SUD_AnalyTypeCcs(sud->buf, sud->size);
}

// cc: ee-gcc2.96 -O2
void SFX_GetTypeDivField(SFX sfx) {
    SystemUserData* sud = &sfx->sud;
    SUD_AnalyTypeDivField(sud->buf, sud->size);
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Char8 sfx_ver_str[] = "\nCRI SFX/PS2EE Ver.1.09 Build:Sep 26 2002 11:15:54\n";

Char8* sfx_GetVersionStr(void) {
    return sfx_ver_str;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void sfx_InitHn(SFX sfx, void* sfx_work, Sint32 sfx_work_size) {
    void* work_aligned;
    memset(sfx, 0, sizeof(SFX_OBJ));
    work_aligned = ((Uint32)sfx_work + 0x1F) & ~0x1F;
    sfx->composition_mode = 0;
    sfx->out_buf_width = 0;
    sfx->out_buf_height = 0;
    sfx->out_z_scale = 1;
    sfx->out_z_offset = 0;
    sfx->tbl_ptn = 0;
    sfx->cnv_tbls[0] = work_aligned;
    sfx->cnv_tbls[1] = work_aligned + 0x400;
    sfx->cnv_tbls[2] = work_aligned + 0x800;
    sfx->cnv_tbls[3] = work_aligned + 0xC00;
    sfx->work = sfx_work;
    sfx->work_size = sfx_work_size;
    sfx->split_field = -1;
    sfx->used = TRUE;
}

// cc: ee-gcc2.96 -O2 -g3 -G0
#define MAX_SFX_HANDLES 8

typedef struct {
    /* 0x0  */ Bool used;
    /* 0x4  */ undefined4 composition_mode;
    /* 0x8  */ Sint32 out_buf_width;
    /* 0xC  */ Sint32 out_buf_height;
    /* 0x10 */ Bool has_tag_inf; // Tentative
    /* 0x14 */ Sint8* tag_inf_data;
    /* 0x18 */ Sint32 tag_inf_len;
    /* 0x1C */ undefined4 field_0x1C;
    /* 0x20 */ SFXZ sfxz;
    /* 0x24 */ undefined4 out_z_scale;
    /* 0x28 */ undefined4 out_z_offset;
    /* 0x2C */ SFXA sfxa;
    char _pad[0x60];
} SFX_OBJ; // Size: 0x90

typedef SFX_OBJ *SFX;

typedef struct {
    /* 0x0  */ Sint32 num_handles_allocated;
    /* 0x4  */ Sint32 num_handles;
    /* 0x8  */ void* error_callback_fn;
    /* 0xC  */ void* error_obj;
    /* 0x10 */ Sint32 num_errors; // Tentative
    /* 0x14 */ SFX_OBJ handles[MAX_SFX_HANDLES];
} SFX_LIBWORK; // Size: 0x494

SFX_LIBWORK sfx_libwork;

void sfx_InitLibWork(void) {
    memset(&sfx_libwork, 0, sizeof(SFX_LIBWORK));
    sfx_libwork.num_handles = MAX_SFX_HANDLES;
    CFT_InitYcc420plnToArgb8888();
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Bool SFX_IsEnablePicUsr(SFX sfx) {
    return sfx->sud.buf != NULL;
}

// cc: ee-gcc2.96 -O2
Bool sfx_IsEnoughHnWorkSize(Sint32 work_size) {
    return (work_size < 0x181F) ^ 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SFX_SetCnvTable(SFX sfx, Sint32 index, void* cnv_tbl) {
    SFXSET_SetTblPtn(sfx, 100);
    sfx->cnv_tbls[index] = cnv_tbl;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

void SFX_SetCompoMode(SFX sfx, Sint32 composition_mode) {
    sfx->composition_mode = composition_mode;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

void SFX_SetOutBufSize(SFX sfx, Sint32 out_buf_width, Sint32 out_buf_height) {
    sfx->out_buf_width = out_buf_width;
    sfx->out_buf_height = out_buf_height;
}

// cc: ee-gcc2.96 -O2
void SFX_SetPicUsrDat(SFX sfx, void* pic_usr_dat, Sint32 pic_usr_dat_size) {
    SystemUserData* sud = &sfx->sud;
    sud->buf = pic_usr_dat;
    sud->size = pic_usr_dat_size;
}

// cc: ee-gcc2.96 -O2 -G0
void SFXZ_SetZclip(float, float, SFX);

void SFX_SetZclip(float near, float far, SFX sfx) {
    SFXZ_SetZclip(near, far, sfx->sfxz);
}
