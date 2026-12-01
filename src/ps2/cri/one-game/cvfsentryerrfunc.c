/* cvfsentryerrfunc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static CVF_FS_ERRFN cvfs_errfn;
static void *cvfs_errobj;

// 100% matching!
void cvFsEntryErrFunc(CVF_FS_ERRFN errfn, void *obj)
{
    if (errfn == NULL)
    {
        cvfs_errfn = NULL;
        cvfs_errobj = NULL;
    }
    else 
    {
        cvfs_errfn = errfn;
        cvfs_errobj = obj;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void cvFsEntryErrFunc(void (*function)(void*, const Char8*), void* object) {
    if (function == NULL) {
        cvfs_errfn = NULL;
        cvfs_errobj = NULL;
        return;
    }
    
    cvfs_errfn = function;
    cvfs_errobj = object;
}
