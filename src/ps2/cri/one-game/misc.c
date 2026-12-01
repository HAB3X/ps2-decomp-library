/* misc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    void (*unk0)();
    Sint32 unk4;
} UNK;

extern UNK D_006C0520;
extern volatile s32 svm_lock_level;
extern volatile s32 svm_locking_type;

void _svm_lock(s32 type) {
    if (D_006C0520.unk0 == NULL) {
        return;
    }

    D_006C0520.unk0(D_006C0520.unk4);

    if (svm_lock_level == 0) {
        svm_locking_type = type;
    }

    svm_lock_level += 1;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_CallErr(Char8*, s32, s32);                        /* extern */

typedef struct {
    void (*unk0)();
    Sint32 unk4;
} UNK;

extern UNK D_006C0528;
extern volatile s32 svm_lock_level;
extern volatile s32 svm_locking_type;

void _svm_unlock(s32 type) {
    if (D_006C0528.unk0 == NULL) {
        return;
    }

    svm_lock_level -= 1;
    
    if (svm_lock_level == 0) {
        if (svm_locking_type != type) {
            SVM_CallErr("2103102:SVM:svm_unlock:lock type miss match.(type org=%d, type now=%d)", svm_locking_type, type);
        }
        
        svm_locking_type = 0;
    }

    D_006C0528.unk0(D_006C0528.unk4);
}
