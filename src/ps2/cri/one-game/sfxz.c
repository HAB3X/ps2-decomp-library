/* sfxz: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -g2
extern SFXZ_LIBWORK sfxz_work;

SFXZ SFXZ_Create(void) {
    SFXZ handle = sfxzmv_SearchFreeHn();
    if (handle) {
        sfxzmv_InitHn(handle);
        sfxz_work.num_handles_allocated++;
        handle->used = TRUE;
        return handle;
    }
    return NULL;
}

// cc: ee-gcc2.96 -O2 -g2
void SFXZ_Destroy(SFXZ sfxz) {
    if (sfxz) {
        sfxz->used = FALSE;
        sfxz_work.num_handles_allocated--;
    }
}

// cc: ee-gcc2.96 -O2 -g2
void SFXZ_GetTagInf(SFXZ sfxz, Sint8** inf_data, Sint32* inf_len) {
    SFXZ_INFO* tag_inf = &sfxz->inf;
    if (sfxz->inf.status != 1) {
        *inf_data = NULL;
        *inf_len = 0;
        return;
    }

    *inf_data = tag_inf->chunk.data;
    *inf_len = tag_inf->chunk.len;
}

// cc: ee-gcc2.96 -O2
Sint32 SFXZ_GetZbufType(void) {
    return sfxz_work.zbuf_type;
}

// cc: ee-gcc2.96 -O2
void SFXZ_GetZclip(SFXZ sfxz, Float32* z_clip_far, Float32* z_clip_near) {
    *z_clip_far = sfxz->z_clip_near;
    *z_clip_near = sfxz->z_clip_far;
}

// cc: ee-gcc2.96 -O2 -g2
void sfxzmv_GetZfrmInf(SFXZ sfxz, Char8* keyword, Char8* end_keyword, Sint8** chunk_data, Sint32* chunk_len);


void SFXZ_GetZfrmRange(SFXZ sfxz, Sint32 num_frames, Sint32* from, Sint32* to) {
    Sint8* chunk_data;
    Sint32 chunk_len;
    Sint32 zmf_size;
    s32 unk;
    Sint32 from_value;
    Sint32 to_value;

    sfxzmv_GetZfrmInf(sfxz, "ZMFSIZE","SFXINFE", &chunk_data, &chunk_len);
    if (chunk_data == NULL) {
        *from = 0x10;
        *to = 0xE0;
        return;
    }
    
    sscanf(chunk_data, "x", &zmf_size);
    sfxzmv_GetZfrmInf(sfxz, "ZMFDATA","SFXINFE", &chunk_data, &chunk_len);
    if (chunk_data == NULL) {
        *from = 0xE0;
        return;
    }
    
    sscanf((zmf_size * num_frames) + chunk_data, "%x %x %x", &unk, &from_value, &to_value);
    *from = from_value;
    *to = to_value;
}

// cc: ee-gcc2.96 -O2
void SFXZ_Init(void) {
    sfxzmv_InitLibWork();
}

// cc: ee-gcc2.96 -O2
void SFXZ_SetZbufType(Sint32 zbuf_type) {
    sfxz_work.zbuf_type = zbuf_type;
}

// cc: ee-gcc2.96 -O2 -g2
void SFXZ_SetZclip(SFXZ sfxz, Float32 z_clip_near, Float32 z_clip_far) {
    if (sfxzmv_IsOkZclip() != TRUE) {
        SFXLIB_Error(NULL, 0, "E201314: SFXZ_SetZclip : zclip is invalid.");
    }
    sfxz->z_clip_near = z_clip_near;
    sfxz->z_clip_far = z_clip_far;
}
