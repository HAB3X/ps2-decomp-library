/* mwsfsvr: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int mwsfsvr_IdleSvr(void *obj)
{
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1 && mwsfsvr_IsDecSvr() != thrd) {
        result = mwsfsvr_ExecServer(obj);
    }
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
void mwsfsvr_SetSvrHooks(void (*preFn)(void *obj), void *preObj, void (*postFn)(void *obj), void *postObj)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->preSvrFn = preFn;
    work->preSvrObj = preObj;
    work->postSvrFn = postFn;
    work->postSvrObj = postObj;
}

// cc: ee-gcc2.96 -O2 -G0
void mwsfsvr_ExecCbFnDecSvrTop(void)
{
    char *s = GetD003EC7E0_3452B0();
    void (*fp)(int) = *(void (**)(int))(s + 0x40);
    int arg = *(int *)(s + 0x44);
    if (fp) fp(arg);
}

// cc: ee-gcc2.96 -O2 -G0
void mwsfsvr_ExecCbFnDecSvrEnd(void)
{
    char *s = GetD003EC7E0_3452B0();
    void (*fp)(int) = *(void (**)(int))(s + 0x48);
    int arg = *(int *)(s + 0x4C);
    if (fp) fp(arg);
}

// cc: ee-gcc2.96 -O2 -G0
int MWSFSVR_IsSvrBdrHndl(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E2011101: MWSFSVR_IsSvrBdrHndl: handle is invalid.");
        return 0;
    }
    return MWSFSVR_GetHnMwplySvrFlg(ply) != 1;
}
