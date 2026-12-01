/* htcientryerrfunc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
CVF_FS_ERRFN htg_ci_err_func;
void *htg_ci_err_obj;

// 100% matching!
void htCiEntryErrFunc(CVF_FS_ERRFN errfn, void *obj)
{
    htg_ci_err_func = errfn;
    htg_ci_err_obj = obj;
}
