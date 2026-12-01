/* srd: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void srd_reset_obj(int a0, int a1, int a2, int a3) {
    int tmp = D_003D8448;
    (void)tmp;
    func_003A52F0(&D_003D8410, 0, 0x38, a3);
}

// cc: ee-gcc2.96 -O2 -G0
SrdObj *SRD_Create(void)
{
    SrdObj *srd = 0;

    SVM_LockVar();
    if (srd_obj.used == 0) {
        srd_reset_obj();
        srd_obj.used = 1;
        srd_obj.stat = 0;
        srd_obj.mode = -1;
        srd_obj.abort_request = 0;
        srd_create_cnt++;
        srd = &srd_obj;
    }
    SVM_UnlockVar();
    return srd;
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_Destroy(SrdObj *h)
{
    SVM_LockVar();
    if (h != &srd_obj) {
        scePrintf("SRD: SRD_Destroy, invalidate srd handle. hn=%0x, srd_obj=%08x\r\n", h, &srd_obj);
    } else {
        if (h->stat != 0 && h->stat != 3 && h->stat != 9) {
            scePrintf("SRD: invalid SRD_Destroy.\r\n");
        }
        srd_reset_obj();
        srd_obj.used = 0;
        srd_destroy_cnt++;
    }
    SVM_UnlockVar();
}

// cc: ee-gcc2.96 -O2 -G0
Bool SRD_ReqRdDvd(SRD srd, Uint32 lsn, Uint32 nsct, void *buf, sceCdRMode *mode)
{
    Bool ret;
    int busy;

    ret = 0;
    PushGlobalD8478History_331C78(0x1200);
    busy = func_00398DA0(1);
    PushGlobalD8478History_331C78(0x1201);
    if (busy == 1) {
        return 0;
    }
    Forward33B568_33B688();
    if (srd->stat == 0 || srd->stat == 3 || srd->stat == 9) {
        srd->devtype = 1;
        srd->stat = 1;
        srd->d_lsn = lsn;
        srd->d_mode = *mode;
        srd->d_sct = nsct;
        srd->d_buf = buf;
        srd->break_flg = 0;
        ret = 1;
    }
    Forward33B5C8_33B6B8();
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
Bool SRD_ReqRdHst(SRD srd, int h_fd, Sint32 h_skpos, Uint64 h_byte, void *h_buf)
{
    Bool ret;

    ret = 0;
    Forward33B568_33B688();
    if (srd->stat == 0 || srd->stat == 3 || srd->stat == 9) {
        srd->devtype = 2;
        srd->stat = 1;
        srd->h_fd = h_fd;
        srd->h_buf = h_buf;
        srd->h_byte = h_byte;
        srd->h_skpos = h_skpos;
        srd->break_flg = 0;
        ret = 1;
    }
    Forward33B5C8_33B6B8();
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
void srd_wait(void)
{
    int i;

    for (i = 0x3FFF; i > -1; i -= 32) {
    }
}

// cc: ee-gcc2.96 -O2 -G0
void srd_wait_dvd(void) {
    PushGlobalD8478History_331C78(0x1300);
    func_00398DA0(0);
    PushGlobalD8478History_331C78(0x1301);
}

// cc: ee-gcc2.96 -O2 -G0
void srd_wait_hst(IopReq *req)
{
    int busy = 1;
    int n = 0;
    int r;

    for (;;) {
        if (busy != 1)
            return;
        PushGlobalD8478History_331C78(0x1100);
        r = func_00331E70(req->handle, 1, &busy);
        PushGlobalD8478History_331C78(0x1101);
        if (r < 0) {
            req->state = 9;
            req->err = r;
            return;
        }
        func_003312B8();
        n++;
        if (n > 0x9000) {
            func_003B1F28(D_00453E90);
            return;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_WaitComplete(IopReq *r)
{
    short i;
    signed char state;
    IopReqMgr *m;

    for (i = 0; i < 1000; i++) {
        Forward33B568_33B658();
        if (D_003D844C == 1) {
            Forward33B5C8_33B670();
            func_003312B8();
            continue;
        }
        D_003D844C = 1;
        Forward33B5C8_33B670();
        break;
    }
    state = r->state;
    if (state == 2) {
        m = &D_003D8410;
        if (m->mode == 1)
            srd_wait_dvd(r);
        if (m->mode == state)
            srd_wait_hst(r);
        if (r->state != 9) {
            r->state = 3;
            D_003D846C++;
        }
    }
    D_003D844C = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void srd_exec_hst(SrdObj *srd)
{
    long ret;
    int busy;

    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case 2:
            srd_wait_hst(srd);
            srd->stat = 0;
            srd_debug_rded_cnt++;
            /* fall through */
        case 1:
        case 3:
        case 9:
            srd->stat = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        srd->abort_request = 0;
    }
    if (srd->stat == 1) {
        SRD_SetHistory(0x2000);
        ret = SRD_SceLseek(srd->fd, srd->host_sector << 11, 0);
        SRD_SetHistory(0x2001);
        if (ret < 0) {
            srd->stat = 9;
            srd->error = (int) ret;
        }
        SRD_SetHistory(0x2100);
        ret = SRD_SceRead(srd->fd, srd->host_buf, srd->host_size);
        SRD_SetHistory(0x2101);
        if (ret >= 0) {
            srd->stat = 2;
            srd_debug_rdbg_cnt++;
        } else {
            srd->stat = 9;
            srd->error = (int) ret;
        }
    }
    if (srd->stat == 2) {
        SRD_SetHistory(0x2200);
        if (SRD_SceIoctl(srd->fd, 1, &busy) < 0) {
            SRD_SetHistory(0x2201);
            srd->stat = 9;
            srd->error = -1;
        } else {
            SRD_SetHistory(0x2202);
            if (busy == 0) {
                srd->stat = 3;
                srd_debug_rded_cnt++;
            }
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_ExecServer(void)
{
    SrdObj *srd = &srd_obj;

    if (SVM_TestAndSet(&srd_enter_fg) == 0) {
        return;
    }
    if (srd->devtype == 1) {
        if (srd_dvd_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_dvd(srd);
        if (srd_dvd_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    if (srd->devtype == 2) {
        if (srd_hst_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_hst(srd);
        if (srd_hst_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    srd_enter_fg = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_CallForGetError(int value)
{
    SRD_WaitForExecServer();
    srd_geterror_call = (char)value;
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_CallForGetError(int value)
{
    SRD_WaitForExecServer();
    srd_geterror_call = (char)value;
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_CallForGetError(int value)
{
    SRD_WaitForExecServer();
    srd_geterror_call = (char)value;
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_CallForGetError(int value)
{
    SRD_WaitForExecServer();
    srd_geterror_call = (char)value;
}

// cc: ee-gcc2.96 -O2 -G0
int SRD_GetReadStatusDvd(void)
{
    int busy;

    SRD_SetHistory(0x2300);
    busy = sceCdSync(1);
    SRD_SetHistory(0x2301);
    return busy;
}

// cc: ee-gcc2.96 -O2 -G0
int SRD_GetReadStatusHost(void)
{
    int status;

    if (srd_obj.stat == 2) {
        SVM_Lock();
        SRD_SetHistory(0x2400);
        if (SRD_SceIoctl(srd_obj.fd, 1, &status) < 0) {
            SRD_SetHistory(0x2401);
        } else {
            SRD_SetHistory(0x2402);
            if (status != 0) {
                SVM_Unlock();
                return 1;
            }
        }
        SVM_Unlock();
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SRD_GetReadStatus(void)
{
    if (srd_obj.devtype == 1) {
        return SRD_GetReadStatusDvd() * 2;
    }
    if (srd_obj.devtype == 2) {
        return SRD_GetReadStatusHost();
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SRD_DebugPrint(void)
{
    scePrintf("SRD: SRD Info.\n");
    scePrintf(" srd_enter_fg       = %d\n", srd_enter_fg);
    scePrintf(" srd_debug_geterror = %d\n", srd_debug_geterror);
    scePrintf(" srd_obj.stat       = %d\n", srd_obj.stat);
    if (srd_obj.devtype == 1) {
        scePrintf(" srd_obj.devtype    = DVD\n");
    }
    if (srd_obj.devtype == 2) {
        scePrintf(" srd_obj.devtype    = HOST\n");
    }
    scePrintf(" Read Status(DVD=2/HST=1) = %d\n", SRD_GetReadStatus());
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_SetFilesystem64(int value)
{
    D_003D8480 = value;
    if (value == 1)
        func_003B1F28(D_00454098);
}

// cc: ee-gcc2.96 -O2 -G0
void SRD_SetLockHost(int a0) {
    D_003D8454 = (char)a0;
    D_003D8484 = D_003D8454;
    if (a0 == 1) {
        func_003B1F28(D_004540B8);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int SRD_SetDvdSeekPos(int lsn)
{
    int ok;
    int err;
    int ret;

    ret = SVM_TestAndSet(&srd_enter_fg);
    err = 0;
    if (ret != 0) {
        SRD_SetHistory(0x9600);
        ok = sceCdSeek(lsn);
        SRD_SetHistory(0x9601);
        if (ok == 0) {
            err = sceCdGetError();
        }
        srd_enter_fg = 0;
        ret = err;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
long long SRD_SceLseek(int fd, long long offset, int whence)
{
    long long ret;

    srd_sw_lock();
    if (srd_filesystem64 == 1) {
        ret = sceLseek64(fd, offset, whence);
        if (ret < 0) {
            scePrintf("SRD: sceLseek64 error = %d\r\n", ret);
        }
    } else {
        ret = sceLseek(fd, offset, whence);
        if (ret < 0) {
            scePrintf("SRD: sceLseek error = %d\r\n", ret);
        }
    }
    srd_sw_unlock();
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int SRD_SceOpen(int a0, int a1) {
    int s0;
    func_00331D40();
    s0 = func_003B4220(a0, a1);
    if (s0 < 0) {
        func_003B1F28(&D_00454130, s0);
    }
    func_00331D78();
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
int SRD_SceClose(int a0) {
    int s0;
    func_00331D40(a0);
    s0 = func_003B44B0(a0);
    if (s0 < 0) {
        func_003B1F28(D_00454150, s0);
    }
    func_00331D78();
    return s0;
}
