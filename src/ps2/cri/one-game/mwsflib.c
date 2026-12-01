/* mwsflib: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -g2 -G0
typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ MwsfdInitPrm iprm;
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
    /* 0x68 */ MW_PLY_OBJ server_handles[8];
    char _pad4[0xD60]
} MWSFD_LIBWORK; // Size: 0xDE8

extern MWSFD_LIBWORK mwsfd_libwork;

MWSFD_LIBWORK* MWSFLIB_GetLibWorkPtr(void) {
    return &mwsfd_libwork;
}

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
    // ...
    /* 0x58 */ Sint32 mwsfd_svr_flg;
    // ...
    /* 0x64 */ Sint32 error_code;
    /* 0x68 */ MW_PLY_OBJ server_handles[MAX_MWSFD_HANDLES];
} MWSFD_LIBWORK; // Size: 0xDE8

MWSFD_LIBWORK* MWSFLIB_GetLibWorkPtr();

Sint32 MWSFLIB_GetSeekFlg(void) {
    return MWSFLIB_GetLibWorkPtr()->seek_flg;
}

// cc: ee-gcc2.96 -O2 -G0
Char8 mwsfd_ver_str[] = "\nMWSFD/PS2EE Ver.2.27 Build:Sep 26 2002 11:17:42\n";

Char8* mwsflib_GetVersionStr(void) {
    return mwsfd_ver_str;
}

// cc: ee-gcc2.96 -O2 -g2 -G0
#define MAX_MWSFD_HANDLES 8

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ MwsfdInitPrm iprm;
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
    char _pad4[0xD60]
} MWSFD_LIBWORK; // Size: 0xDE8

MWSFD_LIBWORK* MWSFLIB_GetLibWorkPtr(); 

void mwsflib_InitLibWork(MwsfdInitPrm* iprm) {
    MWSFD_LIBWORK* work;
    MwsfdInitPrm* work_iprm;

    work = MWSFLIB_GetLibWorkPtr();
    memset(work, 0, sizeof(MWSFD_LIBWORK));
    MWSFSVR_SetMwsfdSvrFlg(0);

    work_iprm = &work->iprm;
    if (iprm) {
        work_iprm->dec_svr = iprm->dec_svr;
        work_iprm->vhz = iprm->vhz;
        work_iprm->disp_cycle = iprm->disp_cycle;
        work_iprm->disp_latency = iprm->disp_latency;
    } else {
        work_iprm->dec_svr = MWSFD_DEC_SVR_IDLE;
        work_iprm->vhz = 59.94f;
        work_iprm->disp_cycle = 1;
        work_iprm->disp_latency = 1;
    }
    
    work->use_pic_usr = 0;
    work->pause_bdr = 1;
}

// cc: ee-gcc2.96 -O2
void MWSFLIB_Lock(void) {
    MWSFSVM_Lock();
}

// cc: ee-gcc2.96 -O2
void mwsflib_LscErrFunc(void* err_obj, Char8* err_msg) {
    MWSFSVM_Error(err_msg);
}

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

Sint32 MWSFLIB_SetErrCode(Sint32 error_code) {
    MWSFLIB_GetLibWorkPtr()->error_code = error_code;
    return error_code;
}

// cc: ee-gcc2.96 -O2 -g3 -G0
void MWSFSVM_EntryIdVfunc(Sint32 id, void* fn, void* obj);
void MWSFSVM_EntryIdleFunc(void* fn, void* obj);
void MWSFSVM_EntryMainFunc(void* fn, void* obj); 
void* MWSFSVR_ExecDecServer;
void* MWSFSVR_Vsync;

void mwsflib_SetSvrFunc(MwsfdInitPrm* iprm) {
    MWSFSVM_EntryIdVfunc(2, &MWSFSVR_Vsync, NULL);
    if (iprm->dec_svr == MWSFD_DEC_SVR_IDLE) {
        MWSFSVM_EntryIdleFunc(&MWSFSVR_ExecDecServer, NULL);
        return;
    }
    MWSFSVM_EntryMainFunc(&MWSFSVR_ExecDecServer, NULL);
}

// cc: ee-gcc2.96 -O2
void MWSFLIB_Unlock(void) {
    MWSFSVM_Unlock();
}
