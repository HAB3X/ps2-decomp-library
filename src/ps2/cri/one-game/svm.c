/* svm: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
extern Char8 svmerr_msg[128];

void SVM_CallErr(Char8* format, ...) {
    va_list args;
    
    memset(svmerr_msg, 0, sizeof(svmerr_msg));
    va_start(args, format);
    vsprintf(&svmerr_msg, format, args);
    
    if (D_006C0530.func != NULL) {
        D_006C0530.func(D_006C0530.object, svmerr_msg);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_ExecSvrFs() {
    SVM_ExecSvrFunc(4);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 SVM_ExecSvrMain() {
    return SVM_ExecSvrFunc(5);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_ExecSvrVint() {
    SVM_ExecSvrFunc(0);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_ExecSvrVsync() {
    SVM_ExecSvrFunc(2);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void _svm_lock(s32);                                     /* extern */

void SVM_Lock() {
    _svm_lock(1);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_LockVar() {
    svm_lock(2);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    void (*unk0)();
    Sint32 unk4;
} UNK;

extern UNK D_006C0520;
extern UNK D_006C0528;
extern s32 (*D_006C0538)();
extern s32 svm_exec_cnt[8];
extern s32 svm_svr_exec_flag[8];

void svm_reset_variable() {
    s32 i;
    s32* exec_cnt_ptr;

    memset(svm_svr_exec_flag, 0, sizeof(svm_svr_exec_flag));
    memset(&D_006C0520, 0, sizeof(UNK));
    memset(&D_006C0528, 0, sizeof(UNK));

    exec_cnt_ptr = &svm_exec_cnt;

    for (i = 0; i < 6; i++) {
        *exec_cnt_ptr++ = 0;
    }
    
    D_006C0538 = NULL;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern Sint32 (*D_006C0538)();

Sint32 SVM_SetCbTestAndSet(Sint32 (*callback)()) {
    if (D_006C0538 != NULL) {
        return 0;
    }

    D_006C0538 = callback;
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_UnlockVar() {
    svm_unlock(2);
}
