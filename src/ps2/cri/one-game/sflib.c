/* sflib: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    /* 0x0 */ SfdTrEntry* tr_entry;
    /* 0x4 */ void* sfd_handles_heap;
    /* 0x8 */ Sint32 max_handles;
    /* 0xC */ Sint32 video_frequency;
} SfdInitPrm; // Size: 0x10

typedef struct {
    /* 0x0   */ undefined4 conds[100];
    /* 0x190 */ SfdInitPrm iprm;
    /* 0x1A0 */ undefined4 field_0x1A0;
    /* 0x1A4 */ MWERR_OBJ error_info;
    /* 0x1B8 */ SfdTime time;
    /* 0x1C4 */ undefined4 buf;
    /* 0x1C8 */ SfdTrEntry trn;
    /* 0x204 */ undefined4 reset_flg;
    /* 0x208 */ void* saved_adxt_handle;
    /* 0x20C */ undefined4 num_handles;
    /* 0x210 */ SF_PLY_OBJ* sfd_handles;
} SFLIB_LIBWORK; // Size: 0x214

extern SFLIB_LIBWORK SFLIB_libwork;
extern Sint32 SFPLY_cond_dfl[0x190];

Sint32 SFTRN_Init(SfdTrEntry *, SfdTrEntry *);

Sint32 sflib_InitLibWork(SfdInitPrm* iprm) {
    SF_PLY_OBJ* handles;
    Sint32 num_handles;
    Sint32 i;
    Sint32 ret;
    UTY_MemsetDword(&SFLIB_libwork, 0, (sizeof(SFLIB_libwork) / sizeof(Uint32)));
    MEM_Copy(&SFLIB_libwork, &SFPLY_cond_dfl, (sizeof(SFPLY_cond_dfl) / sizeof(Uint32)));
    SFLIB_libwork.iprm = *iprm;
    SFLIB_libwork.field_0x1A0 = 0;
    sflib_InitErr(&SFLIB_libwork.error_info);
    SFTIM_Init(&SFLIB_libwork.time, iprm->video_frequency);
    SFBUF_Init(&SFLIB_libwork.buf);
    num_handles = iprm->max_handles;
    handles = iprm->sfd_handles_heap;
    SFLIB_libwork.num_handles = num_handles;
    SFLIB_libwork.sfd_handles = handles;
    sflib_InitResetPara(&SFLIB_libwork);
    UTY_MemsetDword(handles, 0, num_handles * (sizeof(SF_PLY_OBJ) / sizeof(Uint32)));

    for (i = 0; i < num_handles; i++) {
        handles[i].status = 0;
    }

    ret = SFTRN_Init(&SFLIB_libwork.trn, iprm->tr_entry);

    asm(""); // anything that can prevent a tail call
    return ret;
}

// cc: ee-gcc2.96 -O2
void SFLIB_LockCs() {
    if (!SFPLY_IsPeriodVbin()) {
        ADXM_Lock();
    }
}

// cc: ee-gcc2.96 -O2
void SFLIB_UnlockCs(void) {
    if (!SFPLY_IsPeriodVbin()) {
        ADXM_Unlock();
    }
}
