/* mwsfsvm: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void MWSFSVM_Init(void)
{
    func_0033BE80();
    D_00760D80 = 0;
    D_00760D84 = 0;
    D_00760D88 = 0;
    D_00760D8C = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFSVM_EntryVint(void (*fn)(void *obj), void *obj)
{
    mwsfsvr_vint_svr_id = SVM_SetCbSvr(SVM_SVR_VINT, fn, obj);
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFSVM_EntryVfunc(SvmSvrFunc fn, void *obj)
{
    mwsfsvr_vsync_svr_id = SVM_SetCbSvr(SVM_SVR_VSYNC, fn, obj);
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFSVM_EntryIdVfunc(int id, SvmSvrFunc fn, void *obj)
{
    SVM_SetCbSvrId(SVM_SVR_VSYNC, id, fn, obj);
    mwsfsvr_vsync_svr_id = id;
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFSVM_EntryIdleFunc(SvmSvrFunc fn, void *obj)
{
    mwsfsvr_mwidle_svr_id = SVM_SetCbSvr(SVM_SVR_MWIDLE, fn, obj);
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj)
{
    mwsfsvr_main_svr_id = SVM_SetCbSvr(SVM_SVR_MAIN, fn, obj);
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFSVM_Error(void *a0, ...) {
    func_003A52F0(D_00760C80, 0, 0x100);
    func_003A7AE8((void*)D_00760C80, a0, (char*)__builtin_next_arg(a0) - 0x38);
    Forward33B790_348C98(D_00760C80);
}
