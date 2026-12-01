/* adxm: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void adxm_unlock(int arg)
{
    if (--D_003C80E0 == 0) {
        adxm_SuspendThread(D_003C8138);
        D_003C8138;
        ChangeThreadPriority(GetThreadId(), D_003CF9D0);
    }
    if (D_003C80E0 < 0) {
        D_003C80E0 = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_safe_proc(void)
{
    while (D_003C8158 == 0) {
        Obj0000_Increment_D_003C8100_324E98();
    }
    D_003C8160 = 1;
    ExitDeleteThread();
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_usrvsync_proc(void *arg) {
    while (adxm_usrvsync_exit_request == 0) {
        adxm_usrvsync_count++;
        ADXM_SET_BUSY(adxm_usrvsync_busy);
        SVM_ExecSvrUsrVsync();
        adxm_usrvsync_busy = 0;
        adxm_SleepThread();
    }
    adxm_usrvsync_exited = 1;
    ExitDeleteThread();
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_fs_proc(void *arg)
{
    while (adxm_fs_exit_request == 0) {
        adxm_fs_count++;
        adxm_fs_busy = 1;
        if (adxm_fs_bgcolor != 0) {
            *(volatile unsigned long long *)0x120000E0 = adxm_fs_bgcolor;
        }
        SVM_ExecSvrFs();
        if (adxm_fs_bgcolor != 0) {
            *(volatile unsigned long long *)0x120000E0 = 0;
        }
        adxm_fs_busy = 0;
        adxm_SleepThread();
    }
    adxm_fs_exited = 1;
    ExitDeleteThread();
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_usridle_thrd(void *arg)
{
    int busy;
    while (adxm_usridle_exit_request == 0) {
        adxm_usridle_count++;
        ADXM_SET_BUSY(adxm_usridle_busy);
        busy = SVM_ExecSvrUsrIdle();
        adxm_usridle_busy = 0;
        if (adxm_border_request == 1) {
            adxm_border_request = 0;
            adxm_SleepThread();
        }
        if (busy == 0) {
            adxm_SleepThread();
        }
    }
    adxm_usridle_exited = 1;
    ExitDeleteThread();
}

// cc: ee-gcc2.96 -O2 -G0
int adxm_ResumeThread(int thid)
{
    struct ThreadParam info;
    int ret = 0;
    if (thid != 0) {
        ReferThreadStatus(thid, &info);
        if (info.status == 8 || info.status == 0xC) ret = ResumeThread(thid);
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int adxm_SuspendThread(int a0) {
    struct ThreadParam info;
    int s0;
    int s1;
    int v1;
    s0 = a0;
    s1 = 0;
    if (s0 != 0) {
        ReferThreadStatus(s0, &info);
        v1 = info.status;
        if (v1 != 8) {
            if (v1 != 12) {
                s1 = SuspendThread(s0);
            }
        }
    }
    return s1;
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_SetupSafeThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_safe_proc;
    param.stack = adxm_safe_stack;
    param.stackSize = 2048;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_safe_thid = CreateThread(&param);
    adxm_safe_thid; /* matching construct: retail re-reads the thread id after each use (dead load) */
    _StartThread(adxm_safe_thid, 0);
    if (adxm_safe_thid != 0) {
        adxm_SuspendThread(adxm_safe_thid);
        adxm_safe_thid; /* matching construct: dead re-read, as above */
    }
    ChangeThreadPriority(adxm_safe_thid, adxm_tprm.safePrio);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXM_ExecSvrAll(void) {
    SVM_ExecSvrUsrVsync();
    SVM_ExecSvrVsync();
    SVM_ExecSvrMain();
    SVM_ExecSvrMwIdle();
    SVM_ExecSvrUsrIdle();
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_ShutdownPreProcedure(void) {
    adxm_safe_exit_request = 1;
    adxm_usrvsync_exit_request = 1;
    adxm_vsync_exit_request = 1;
    adxm_fs_exit_request = 1;
    adxm_mwidle_exit_request = 1;
    adxm_usridle_exit_request = 1;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXM_ShutdownThrd(void)
{
    if (--D_003C80A4 == 0) {
        func_003257C8();
        func_003258B8();
        func_00325A58();
        func_00325988();
        func_00325B90();
        ChangeThreadPriority(D_003C8148, D_003CF9D8);
        Obj0000_Set_D_007588A0_Pair_33BC18(0, 0);
        Obj0000_Set_D_007588A8_XY_33BC30(0, 0);
        SVM_Finish();
    }
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_ShutdownFsThrd(void) {
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, 1);
        WakeupThread(adxm_fs_thid);
        adxm_ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_ShutdownFsThrd(void) {
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, 1);
        WakeupThread(adxm_fs_thid);
        adxm_ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_ShutdownFsThrd(void) {
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, 1);
        WakeupThread(adxm_fs_thid);
        adxm_ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_ShutdownFsThrd(void) {
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, 1);
        WakeupThread(adxm_fs_thid);
        adxm_ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_ShutdownFsThrd(void) {
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, 1);
        WakeupThread(adxm_fs_thid);
        adxm_ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void adxm_ShutdownFsThrd(void) {
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, 1);
        WakeupThread(adxm_fs_thid);
        adxm_ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXM_ShutdownThrdEx(void) {
    if (--adxm_setup_count == 0) {
        adxm_ShutdownPreProcedure();
        adxm_delete_usridle_thrd();
        adxm_ShutdownMwIdleThrd();
        adxm_ShutdownFsThrd();
        adxm_ShutdownVsyncThrd();
        adxm_delete_usrvsync_thrd();
        adxm_ShutdownSafeThrd();
        ChangeThreadPriority(adxm_main_thid, adxm_main_init_prio);
        SVM_SetCbLock(0, 0);
        SVM_SetCbUnlock(0, 0);
        adxm_usridle_mode = 0;
        SVM_Finish();
    }
}
