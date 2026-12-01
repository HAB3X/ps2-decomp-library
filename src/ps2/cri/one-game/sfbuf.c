/* sfbuf: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void SFBUF_AddRtotSj(SF_PLY_OBJ* sfd, Sint32 buf_index, Sint32 rtot_delta) {
    SfdBufRing* ring_buf = &sfd->buffer_handles[buf_index].ring;
    if (ring_buf->rtot >= 0) {
        ring_buf->rtot += rtot_delta;
    }
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    char _pad0[0x8];
    Sint32 prep_flg;
    Sint32 term_flg;
    char _pad[0x410];
    undefined4 tr_handle_index;
    char _pad2[0x24];
} SF_BUF_OBJ; // Size: 0x448
typedef SF_BUF_OBJ *SFBUF;

typedef struct {
	/* 0x0    */ SfdCrePrm cprm;
	/* 0x40   */ char _pad0[0x30];
	/* 0x70   */ SFHDS_Fhd file_header;
	/* 0x904  */ char _pad1[0x94];
	/* 0x998  */ undefined4 conds[100];
	/* 0xB28  */ undefined4 usr_conds[100];
	/* 0xCB8  */ SF_TIM_OBJ sftim;
	/* 0xF58  */ char _pad2[0x1E0];
	/* 0x1138 */ SF_BUF_OBJ buffer_handles[8];
	/* 0x3378 */ SF_TRN_OBJ tr_in_mem;
	/* 0x3C48 */ SF_TRN_OBJ tr_mps;
	/* 0x4518 */ SF_TRN_OBJ tr_mpv;
	/* 0x4DE8 */ SF_TRN_OBJ tr_adxt;
	/* 0x56B8 */ SF_TRN_OBJ tr_4;
	/* 0x5F88 */ SF_TRN_OBJ tr_5;
	/* 0x6858 */ SF_TRN_OBJ tr_vo_manu; // Video Out Manual
	/* 0x7128 */ SF_TRN_OBJ tr_ao_auto; // Audio Out Auto
	/* 0x79F8 */ SF_TRN_OBJ tr_u0;
	// ...
} SF_PLY_OBJ;

Sint32 SFBUF_GetPrepFlg(SF_PLY_OBJ* sfd, Sint32 buf_index) {
    SFBUF buffers = &sfd->buffer_handles;
    return buffers[buf_index].prep_flg;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Sint32 SFBUF_GetRingBufSiz(SF_PLY_OBJ* sfd, Sint32 buf_index) {
    SFBUF buffers = &sfd->buffer_handles;
    return buffers[buf_index].ring_buf_size;
}

// cc: ee-gcc2.96 -O2 -g2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

void SFBUF_GetRingSj(SF_PLY_OBJ* sfd, Sint32 buf_index, SJ* ring_sj) {
    SFBUF buffers = &sfd->buffer_handles;
    *ring_sj = buffers[buf_index].ring_sj;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Sint32 SFBUF_GetRTot(SF_PLY_OBJ* sfd, Sint32 buf_index) {
    SFBUF buffers = &sfd->buffer_handles;
    return buffers[buf_index].rtot;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

Sint32 SFBUF_GetTermFlg(SF_PLY_OBJ* sfd, Sint32 buf_index) {
    SFBUF buffers = &sfd->buffer_handles;
    return buffers[buf_index].term_flg;
}

// cc: ee-gcc2.96 -O2 -g2
typedef enum {
    RING_WRITE = 0,
    RING_READ = 1,
} SfdBufRingType;

typedef struct {
    unsigned int pad;
} SfdCs;

void SFLIB_LockCs(SfdCs *cs);
void SFLIB_UnlockCs(SfdCs *cs);

Sint32 SFBUF_GetWTot(SF_PLY_OBJ* sfd, Sint32 buf_index) {
    SfdCs cs;
    SfdBufRing* ring_buf;
    Sint32 read_total;
    Sint32 write_total;
    SJ ring_sj;

    ring_buf = &sfd->buffer_handles[buf_index].ring;

    SFLIB_LockCs(&cs);
    write_total = ring_buf->wtot;
    read_total = ring_buf->rtot;
    if (write_total == 0 && read_total != 0) {
        ring_sj = ring_buf->ring_sj;
        write_total = read_total + ring_sj->vtbl->GetNumData(ring_sj, RING_READ);
    }

    if (write_total < 0) {
        write_total = 0x7FFFFFFF;
    }
    
    SFLIB_UnlockCs(&cs);
    return write_total;
}

// cc: ee-gcc2.96 -O2 -g2
typedef enum {
    SFD_BUF_SYSTEM = 0,
    SFD_BUF_VIDEO = 1,
    SFD_BUF_AUDIO = 2,
    SFD_BUF_VID_FRM_1 = 3,
    SFD_BUF_AUD_RING_1 = 4,
    SFD_BUF_VID_FRM_2 = 5,
    SFD_BUF_AUD_RING_2 = 6,
    SFD_BUF_UO = 7
} SfdBufferType;

Sint32 SFBUF_InitHn(SF_PLY_OBJ* sfd, SFBUF buf_handles, SfdCrePrm* cprm) {
    void* buffer_pointers[SFD_MAX_BUF_HANDLES];
    SfdBufferSizes* buf_sizes;
    Sint32 sib_status;
    Sint32 vib_status;
    Sint32 aib_status;
    
    buf_sizes = &cprm->buffer_sizes;
    sfbuf_MakeBufPtr(buffer_pointers, buf_sizes, cprm->input_buf_data);
    sib_status = sfbuf_InitRingSj(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_SYSTEM, buf_sizes->sys_in_buf % cprm->pack_size);
    vib_status = sfbuf_InitRingSj(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_VIDEO, 0x800);
    aib_status = sfbuf_InitRingSj(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_AUDIO, 0x0);
    if ((sib_status != OK) || (vib_status != OK) || (aib_status != OK)) {
        return SFLIB_SetErr(sfd, 0xFF00040A);
    }

    sfbuf_InitVfrmBuf(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_VID_FRM_1);
    sfbuf_InitAringBuf(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_AUD_RING_1);
    sfbuf_InitVfrmBuf(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_VID_FRM_2);
    sfbuf_InitAringBuf(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_AUD_RING_2);
    sfbuf_InitUoSjBuf(buf_handles, buffer_pointers, buf_sizes, SFD_BUF_UO);
    return OK;
}

// cc: ee-gcc2.96 -O2 -g2
typedef enum {
    RING_WRITE = 0,
    RING_READ = 1,
} SfdBufRingType;

Sint32 sfbuf_MoveChunk(SJ ring_sj, Sint32 type, Sint32 nbyte) {
    SJCK chunk;
    Sint32 id = type == RING_WRITE;
    
    ring_sj->vtbl->GetChunk(ring_sj, type, nbyte, &chunk);
    ring_sj->vtbl->PutChunk(ring_sj, id, &chunk);
    return chunk.len;
}

// cc: ee-gcc2.96 -O2
typedef enum {
    RING_WRITE = 0,
    RING_READ = 1,
} SfdBufRingType;

void SFBUF_RingAddRead(SFPLY sfd, Sint32 buf_index, Sint32 nbyte) {
    sfbuf_RingAddSub(sfd, buf_index, nbyte, RING_READ);
}

// cc: ee-gcc2.96 -O2
typedef enum {
    RING_WRITE = 0,
    RING_READ = 1,
} SfdBufRingType;

Sint32 SFBUF_RingAddWrite(SFPLY sfd, Sint32 buf_index, Sint32 nbyte) {
    return sfbuf_RingAddSub(sfd, buf_index, nbyte, RING_WRITE);
}

// cc: ee-gcc2.96 -O2
Sint32 SFBUF_RingGetDataSiz(SFPLY sfd, Sint32 buf_index) {
    SfdBufRingSub ring_sub;
    SFBUF_RingGetRead(sfd, buf_index, &ring_sub);
    return ring_sub.cur_chunk.len + ring_sub.next_chunk.len;
}

// cc: ee-gcc2.96 -O2
void SFBUF_RingGetDlm(SF_PLY_OBJ* sfd, Sint32 buf_index, s32* arg2, s32* arg3) {
    SfdCs cs;
    SfdBufDlm* dlm;

    dlm = &sfd->buffer_handles[buf_index].ring.dlm;
    SFLIB_LockCs(&cs);
    *arg2 = dlm->field_0x0;
    *arg3 = dlm->field_0x4;
    SFLIB_UnlockCs(&cs);
}

// cc: ee-gcc2.96 -O2
void SFBUF_RingGetWrite(SFPLY sfd, Sint32 buf_index, SfdBufRingSub* ring_sub);

Sint32 SFBUF_RingGetFreeSiz(SFPLY sfd, Sint32 buf_index) {
    SfdBufRingSub ring_sub;
    SFBUF_RingGetWrite(sfd, buf_index, &ring_sub);
    return ring_sub.cur_chunk.len + ring_sub.next_chunk.len;
}

// cc: ee-gcc2.96 -O2
typedef struct {
    /* 0x0  */ SJCK chunk1;
    /* 0x8  */ SJCK chunk2;
    /* 0x10 */ Sint32 field_0x10;
    /* 0x14 */ Sint32 field_0x14;
    /* 0x18 */ Sint32 field_0x18;
} SfdBufRingSub;

typedef enum {
    RING_WRITE = 0,
    RING_READ = 1,
} SfdBufRingType;

void SFBUF_RingGetRead(SF_PLY_OBJ* sfd, Sint32 buf_index, SfdBufRingSub* ring_sub) {
    sfbuf_RingGetSub(sfd, buf_index, ring_sub, RING_READ);
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFBUF_RingGetSj(SF_PLY_OBJ* sfd, Sint32 buf_index, SJ* sj) {
    SFBUF buffers;
    SFBUF sfbuf;

    *sj = NULL;
    buffers = &sfd->buffer_handles;
    sfbuf = &buffers[buf_index];
    if (!sfbuf->used) {
        return SFLIB_SetErr(sfd, 0xFF000401);
    }
    *sj = sfbuf->ring_sj;
    return OK;
}

// cc: ee-gcc2.96 -O2 -g3
Sint32 sfbuf_PeekChunk(SJ ring_sj, Sint32 id, SJCK* chunk1, SJCK* chunk2);

typedef struct {
    /* 0x0  */ SJCK chunk1;
    /* 0x8  */ SJCK chunk2;
    /* 0x10 */ Sint32 field_0x10;
    /* 0x14 */ Sint32 field_0x14;
    /* 0x18 */ Sint32 field_0x18;
} SfdBufRingSub;

void SFLIB_LockCs(SfdCs *cs);
void SFLIB_UnlockCs(SfdCs *cs);

Bool sfbuf_RingGetSub(SF_PLY_OBJ* sfd, s32 buf_index, SfdBufRingSub* ring_sub, Sint32 id) {
    SfdCs cs;
    SJCK chunk1;
    SJCK chunk2;
    s32 used;
    SJ ring_sj;
    SFBUF sfbuf;
    SFBUF buffers; 
    
    buffers = (SFBUF)&sfd->buffer_handles;
    sfbuf = &buffers[buf_index];
    ring_sj = sfbuf->ring.ring_sj;

    ring_sub->chunk1.data = NULL;
    ring_sub->chunk1.len = 0;
    ring_sub->chunk2.data = NULL;
    ring_sub->chunk2.len = 0;   
    ring_sub->field_0x14 = 0;
    ring_sub->field_0x18 = 0;
    used = sfbuf->used;
    ring_sub->field_0x10 = 0;

    if (used && ring_sj) {
        SFLIB_LockCs(&cs);
        sfbuf_PeekChunk(ring_sj, id, &chunk1, &chunk2);
        ring_sub->chunk1.data = chunk1.data;
        ring_sub->chunk1.len = chunk1.len;
        ring_sub->chunk2.data = chunk2.data;
        ring_sub->chunk2.len = chunk2.len;
        SFLIB_UnlockCs(&cs);
        return OK;
    }
    return OK;
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    /* 0x0  */ SJCK chunk1;
    /* 0x8  */ SJCK chunk2;
    /* 0x10 */ Sint32 field_0x10;
    /* 0x14 */ Sint32 field_0x14;
    /* 0x18 */ Sint32 field_0x18;
} SfdBufRingSub;

typedef enum {
    RING_WRITE = 0,
    RING_READ = 1,
} SfdBufRingType;

void SFBUF_RingGetWrite(SF_PLY_OBJ* sfd, Sint32 buf_index, SfdBufRingSub* ring_sub) {
    sfbuf_RingGetSub(sfd, buf_index, ring_sub, RING_WRITE);
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    char _pad0[0x8];
    Sint32 prep_flg;
    Sint32 term_flg;
    char _pad[0x410];
    undefined4 tr_handle_index;
    char _pad2[0x24];
} SF_BUF_OBJ; // Size: 0x448
typedef SF_BUF_OBJ *SFBUF;

typedef struct {
	/* 0x0    */ SfdCrePrm cprm;
	/* 0x40   */ char _pad0[0x30];
	/* 0x70   */ SFHDS_Fhd file_header;
	/* 0x904  */ char _pad1[0x94];
	/* 0x998  */ undefined4 conds[100];
	/* 0xB28  */ undefined4 usr_conds[100];
	/* 0xCB8  */ SF_TIM_OBJ sftim;
	/* 0xF58  */ char _pad2[0x1E0];
	/* 0x1138 */ SF_BUF_OBJ buffer_handles[8];
	/* 0x3378 */ SF_TRN_OBJ tr_in_mem;
	/* 0x3C48 */ SF_TRN_OBJ tr_mps;
	/* 0x4518 */ SF_TRN_OBJ tr_mpv;
	/* 0x4DE8 */ SF_TRN_OBJ tr_adxt;
	/* 0x56B8 */ SF_TRN_OBJ tr_4;
	/* 0x5F88 */ SF_TRN_OBJ tr_5;
	/* 0x6858 */ SF_TRN_OBJ tr_vo_manu; // Video Out Manual
	/* 0x7128 */ SF_TRN_OBJ tr_ao_auto; // Audio Out Auto
	/* 0x79F8 */ SF_TRN_OBJ tr_u0;
	// ...
} SF_PLY_OBJ;

void SFBUF_SetPrepFlg(SF_PLY_OBJ* sfd, Sint32 buf_index, Sint32 prep_flg) {
    SFBUF buffers = &sfd->buffer_handles;
    buffers[buf_index].prep_flg = prep_flg;
}

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

void SFBUF_SetTermFlg(SF_PLY_OBJ* sfd, Sint32 buf_index, Sint32 term_flg) {
    SFBUF buffers = &sfd->buffer_handles;
    buffers[buf_index].term_flg = term_flg;
}

// cc: ee-gcc2.96 -O2
Sint32 SFBUF_VfrmAddRead(SF_PLY_OBJ* sfd, Sint32 buf_index, void* data) {
    SFBUF buffers;
    SFBUF sfbuf;
    Sint32 result;

    buffers = &sfd->buffer_handles;
    sfbuf = &buffers[buf_index];

    result = 0;
    if (!sfbuf->used) {
        result = SFTRN_CallTrtTrif(sfd, sfbuf->tr_handle_index, SFD_TR_ADD_READ, data, NULL);
    }
    sfd->cprm.field_0x3C = 1;
    return result;
}

// cc: ee-gcc2.96 -O2
Sint32 SFBUF_VfrmAddWrite(SF_PLY_OBJ* sfd) {
    do {sfd->cprm.field_0x3C = 1; } while(0);
    return 0;
}

// cc: ee-gcc2.96 -O2
Sint32 SFBUF_VfrmGetRead(SF_PLY_OBJ* sfd, Sint32 buf_index, void* frm) {
    SFBUF buffers;
    SFBUF sfbuf;

    buffers = &sfd->buffer_handles;
    sfbuf = &buffers[buf_index];
    if (!sfbuf->used) {
        return SFTRN_CallTrtTrif(sfd, sfbuf->tr_handle_index, SFD_TR_GET_READ, frm, NULL);
    }
    return 0;
}
