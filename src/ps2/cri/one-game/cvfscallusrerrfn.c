/* cvfscallusrerrfn: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static CVF_FS_ERRFN cvfs_errfn;
static void *cvfs_errobj;

// 100% matching!
void cvFsCallUsrErrFn(void *obj, const Sint8 *msg, void *hndl)
{
    if (cvfs_errfn != NULL) 
    {
        cvfs_errfn(cvfs_errobj, msg, hndl);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void (*cvfs_errfn)(void*, s32);
extern void* cvfs_errobj;

void cvFsCallUsrErrFn(void* object, s32 code, s32 arg2) {
    if (cvfs_errfn != NULL) {
        cvfs_errfn(cvfs_errobj, code);
    }
}
