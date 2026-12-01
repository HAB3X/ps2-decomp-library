/* libcdvd: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01 -O2 -G0
void _sceCd_cd_callback(void *data)
{
    int *result = data;

    sceCdCbfunc_num = result[0];
    *(volatile int *)&sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == 11) {
        sceCdCbfunc_num = 0;
        *(volatile int *)&_sceCd_c_cb_sem = 0;
        return;
    }
    iSignalSema(*(volatile int *)&_sceCd_ncmd_semid);
    if (cb_thread_id != 0 && cd_cbfunc != 0) {
        iSignalSema(*(volatile int *)&cb_semid);
    } else {
        _sceCd_c_cb_sem = 0;
    }
    sceCdCbfunc_num = 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
static void cmd_sem_init(void)
{
    struct SemaParam sema;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || _sceCd_rcmd_semid == -1) {
        sema.option = 0;
        sema.initCount = 1;
        sema.maxCount = 1;
        _sceCd_ncmd_semid = CreateSema(&sema);
        _sceCd_scmd_semid = CreateSema(&sema);
        _sceCd_rcmd_semid = CreateSema(&sema);
        sema.initCount = 0;
        cb_semid = CreateSema(&sema);
        _sceCd_c_cb_sem = 0;
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
CdPowerOffCallback sceCdPOffCallback(CdPowerOffCallback func, void *data)
{
    CdPowerOffCallback old;
    int enabled;

    if (_icmd_bind < 0) {
        PowerOffCB();
    }
    enabled = DIntr();
    old = sceCdPoffCbfunc;
    sceCdPoffCbdata = data;
    sceCdPoffCbfunc = func;
    __asm__("sw $28,%0" : : "m"(sceCdCbPoff_Gp));
    if (enabled) {
        EIntr();
    }
    return old;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceCdNcmdDiskReady(void)
{
    int *p;
    int v;
    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }
    p = _sceCd_ncmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 0xE, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return v;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _sceCdSC(int cmd, int *result)
{
    *result = cmd == 0x8001 ? _sceCd_ncmd_semid
            : cmd == 0x8003 ? (int)_sceCd_ncmdrdata
            : cmd == 0x8002 ? (int)_sceCd_ncmdsdata
            : cmd == 0x8004 ? (int)&_sceCd_cd_ncmd
            : cmd == 0x8011 ? _sceCd_scmd_semid
            : cmd == 0x8013 ? (int)_sceCd_scmdrdata
            : cmd == 0x8012 ? (int)_sceCd_scmdsdata
            : cmd == 0x8014 ? (int)&_sceCd_cd_scmd
            : 0;
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceCdRead(int lsn, int sectors, void *buf, CdRMode *mode)
{
    CdReadCmd *sd = (CdReadCmd *)_sceCd_ncmdsdata;
    int size;

    if ((_sceCd_ee_read_mode & 1) == 0) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    if (_sceCd_ncmd_prechk(4) == 0) {
        return 0;
    }
    sd->lsn = lsn;
    sd->sectors = sectors;
    sd->buf = buf;
    sd->trycount = mode->trycount;
    sd->spindlctrl = mode->spindlctrl;
    sd->datapattern = mode->datapattern;
    sd->intr_data = _sceCd_rd_intr_data;
    sd->cur_pos = _sceCd_Read_cur_pos;
    switch (mode->datapattern) {
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    case 0:
    default:
        size = sectors * 2048;
        break;
    }
    _sceCd_Read_cur_pos[0] = 0;
    if ((_sceCd_ee_read_mode & 2) == 0) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(_sceCd_rd_intr_data, 144);
    sceSifWriteBackDCache(sd, 24);
    sceSifWriteBackDCache(_sceCd_Read_cur_pos, 4);
    if (SCE_CD_debug > 0) {
        scePrintf("call cdread cmd\n");
    }
    sceCdCbfunc_num = 1;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 1, 1, sd, 24, 0, 0, _sceCd_cd_read_intr,
                      _sceCd_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(*(volatile int *)&_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("cdread end\n");
    }
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceCdSeek(unsigned int lbn)
{
    int *send = _sceCd_ncmdsdata;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(CD_PRECHK_SEEK) == 0) {
        return 0;
    }
    send[0] = lbn;
    sceSifWriteBackDCache(send, 4);
    sceCdCbfunc_num = SCECdFuncSeek;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_SEEK, SIF_RPCM_NOWAIT, send, 4, 0, 0,
                      _sceCd_cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceCdGetError(void)
{
    int *p;
    int v;
    if (_sceCd_scmd_prechk(3) == 0) {
        return -1;
    }
    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 4, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return v;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceCdBreak(void)
{
    int *p;
    int v;
    if (_sceCd_scmd_prechk(0x1E) == 0) {
        return 0;
    }
    p = _sceCd_scmdrdata;
    sceCdCbfunc_num = 8;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x16, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);
        sceCdCbfunc_num = 0;
        return 0;
    }
    sceCdCbfunc_num = 0;
    v = *(int *)((int)p | 0x20000000);
    SignalSema(*(volatile int *)&_sceCd_scmd_semid);
    return v;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
s32 sceCdPowerOff(s32 *result)
{
    s32 ret;

    if (!_sceCd_scmd_prechk(33)) {
        return 0;
    }
    if (sceSifCallRpc(&cdvdScmdClient, 33, 0, 0, 0, cdvdScmdReply, 8, 0, 0) < 0) {
        SignalSema(cdvdScmdLockSema);
        return 0;
    }
    *result = UNCACHED(cdvdScmdReply + 1)[0];
    ret = UNCACHED(cdvdScmdReply)[0];
    SignalSema(cdvdScmdLockSema);
    return ret;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceCdReadClock(sceCdCLOCK *clock)
{
    int *p;
    int v;
    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("Libcdvd call Clock read 1\n");
    }
    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 1, 0, 0, 0, p, 0x10, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);
        return 0;
    }
    *clock = *(sceCdCLOCK *)((int)(p + 1) | 0x20000000);
    if (SCE_CD_debug > 0) {
        scePrintf("Libcdvd call Clock read 2\n");
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(*(volatile int *)&_sceCd_scmd_semid);
    return v;
}
