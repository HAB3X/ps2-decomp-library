/* cvfserror: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsCallUsrErrFn(void *obj, const Sint8 *msg, void *hndl);                   
static void *cvfs_errobj;

// 100% matching!
void cvFsError(const Sint8 *msg)
{
    cvFsCallUsrErrFn(&cvfs_errobj, msg, NULL);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void cvFsCallUsrErrFn(void*, const Char8*, s32);                     /* extern */
extern void* cvfs_errobj;

void cvFsError(const Char8* msg) {
    cvFsCallUsrErrFn(&cvfs_errobj, msg, 0);
}
