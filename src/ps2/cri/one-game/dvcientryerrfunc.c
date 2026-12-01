/* dvcientryerrfunc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
CVF_FS_ERRFN dvg_ci_err_func;
void *dvg_ci_err_obj;

// 100% matching!
void dvCiEntryErrFunc(CVF_FS_ERRFN errfn, void *obj)
{
    dvg_ci_err_func = errfn;
    dvg_ci_err_obj = obj;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 dvg_ci_err_func;
extern s32 dvg_ci_err_obj;

void dvCiEntryErrFunc(void (*func)(void *, const Char8 *), void *obj) {
    dvg_ci_err_func = func;
    dvg_ci_err_obj = obj;
}
