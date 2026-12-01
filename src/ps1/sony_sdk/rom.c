/* rom: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
int CdAsyncBackward(void)
{
    switch (cd_state) {
    case 3:
    case 4:
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    *CD_INDEX = 0;
    *CD_REG1 = 5;               /* Backward */
    cd_state = 5;
    return 1;
}

// cc: unknown
int CdAsyncDemute(void)
{
    switch (cd_state) {
    case 3:
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB || cd_state == 3)
        cd_pending_state = cd_state;
    *CD_INDEX = 0;
    *CD_REG1 = 0x0C;               /* Demute */
    cd_state = 0x0C;
    return 1;
}

// cc: unknown
int CdAsyncForward(void)
{
    switch (cd_state) {
    case 3:
    case 5:
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    *CD_INDEX = 0;
    *CD_REG1 = 4;               /* Forward */
    cd_state = 4;
    return 1;
}

// cc: unknown
int CdAsyncGetID(unsigned char *buf, unsigned char *err)
{
    if (cd_state != 0xFFFF)
        return 0;
    cd_undeliver_all();
    cd_int2_resp_buf = buf;
    cd_int5_resp_buf = err;
    *CD_INDEX = 0;
    cd_state = 0x1A;
    *CD_REG1 = 0x1A;            /* GetID */
    return 1;
}

// cc: unknown
int CdAsyncGetLocL(unsigned char *buf)
{
    switch (cd_state) {
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB)
        cd_pending_state = cd_state;
    cd_getloc_buf = buf;
    *CD_INDEX = 0;
    *CD_REG1 = 0x10;            /* GetlocL */
    cd_state = 0x10;
    return 1;
}

// cc: unknown
int CdAsyncGetLocP(unsigned char *buf)
{
    switch (cd_state) {
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB)
        cd_pending_state = cd_state;
    cd_getloc_buf = buf;
    *CD_INDEX = 0;
    *CD_REG1 = 0x11;            /* GetlocP */
    cd_state = 0x11;
    return 1;
}

// cc: unknown
int CdAsyncGetParam(unsigned char *buf)
{
    if (cd_state != 0xFFFF)
        return 0;
    cd_undeliver_all();
    cd_resp_first_buf = buf;
    *CD_INDEX = 0;
    cd_state = 0x0F;
    *CD_REG1 = 0x0F;            /* Getparam */
    return 1;
}

// cc: unknown
int CdAsyncGetSector(long addr)
{
    if (cd_state != 0xEB && cd_state != 0xE6 && cd_pending_state != 0xEB && cd_pending_state != 0xE6)
        return 0;
    if (cd_dma_flag != 0)
        return 0;
    cd_undeliver_nodr();
    cd_dma_sectors_left = 1;
    cd_dma_flag = 1;
    *CD_INDEX = 0;
    *CD_INDEX;
    *CD_REG3 = 0;
    *CD_REG3;
    *CD_INDEX = 0;
    *CD_REG3 = 0x80;
    *DMA3_MADR = 0x20943;
    *DMA3_BCR = 0x132C;
    cd_dma_start(addr, cd_sector_words);
    return 1;
}

// cc: unknown
int CdAsyncGetStatus(unsigned char *status)
{
    if (cd_state != 0xFFFF)
        return 0;
    cd_undeliver_all();
    cd_status_ptr = status;
    *CD_INDEX = 0;
    cd_state = 1;
    *CD_REG1 = 1;               /* Getstat */
    return 1;
}

// cc: unknown
int CdAsyncGetToc(unsigned char *toc)
{
    unsigned char st;
    int i;

    if (cd_state != 0xFFFF)
        return 0;
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    cd_undeliver_all();
    cd_toc_buf = toc;
    for (i = 0; i < 99; i++) {
        toc[i * 3] = 0;
        toc[i * 3 + 1] = 0;
        toc[i * 3 + 2] = 0;
    }
    *CD_INDEX = 0;
    *CD_REG2 = 1;
    cd_state = 0x12;
    *CD_REG1 = 0x12;            /* SetSession 1, then the TOC */
    return 1;
}

// cc: unknown
int CdAsyncGetToc2(int session, unsigned char *toc)
{
    unsigned char st;
    int i;

    if (cd_state != 0xFFFF)
        return 0;
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    cd_undeliver_all();
    cd_toc_buf = toc;
    for (i = 0; i < 99; i++) {
        toc[i * 3] = 0;
        toc[i * 3 + 1] = 0;
        toc[i * 3 + 2] = 0;
    }
    *CD_INDEX = 0;
    *CD_REG2 = session & 0xFF;
    cd_state = 0x12;
    *CD_REG1 = 0x12;            /* SetSession */
    return 1;
}

// cc: unknown
int CdAsyncMute(void)
{
    switch (cd_state) {
    case 3:
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB || cd_state == 3)
        cd_pending_state = cd_state;
    *CD_INDEX = 0;
    *CD_REG1 = 0x0B;               /* Mute */
    cd_state = 0x0B;
    return 1;
}

// cc: unknown
int CdAsyncPause(void)
{
    switch (cd_state) {
    case 3:
    case 4:
    case 5:
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB || cd_state == 3 || cd_state == 4 || cd_state == 5)
        cd_pending_state = cd_state;
    *CD_INDEX = 0;
    *CD_REG1 = 9;               /* Pause */
    cd_state = 9;
    return 1;
}

// cc: unknown
int CdAsyncPlay(void)
{
    switch (cd_state) {
    case 4:
    case 5:
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    *CD_INDEX = 0;
    *CD_REG1 = 3;               /* Play */
    cd_state = 3;
    return 1;
}

// cc: unknown
int CdAsyncReadSector(int count, long addr, int mode)
{
    unsigned char st;

    if (cd_state != 0xFFFF || count <= 0)
        return 0;
    cd_undeliver_all();
    cd_dma_sectors_left = count;
    cd_sectors_left = count;
    cd_xfer_addr = addr;
    cd_mode = mode;
    cd_data_ready = 0;
    if (mode & 0x10)
        cd_sector_words = 0x246;
    else if (mode & 0x20)
        cd_sector_words = 0x249;
    else
        cd_sector_words = 0x200;
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    *CD_INDEX = 0;
    *CD_REG2 = mode & 0xFF;
    cd_state = 0xFE;
    *CD_REG1 = 0x0E;            /* Setmode */
    return 1;
}

// cc: unknown
int CdAsyncReadSector2(int mode)
{
    unsigned char st;

    if (cd_state != 0xFFFF)
        return 0;
    cd_undeliver_all();
    cd_mode = mode;
    cd_dma_flag = 0;
    cd_data_ready = 0;
    if (mode & 0x10)
        cd_sector_words = 0x246;
    else if (mode & 0x20)
        cd_sector_words = 0x249;
    else
        cd_sector_words = 0x200;
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    *CD_INDEX = 0;
    *CD_REG2 = mode & 0xFF;
    cd_state = 0xEE;
    *CD_REG1 = 0x0E;            /* Setmode */
    return 1;
}

// cc: unknown
int CdAsyncResume(void)
{
    unsigned char cmd;

    switch (cd_pending_state) {
    case 0xE6:
        cmd = 6;                /* ReadN */
        break;
    case 0xEB:
        cmd = 0x1B;             /* ReadS */
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    cd_state = 0x50;
    *CD_INDEX = 0;
    *CD_REG1 = cmd;
    return 1;
}

// cc: unknown
int CdAsyncSeekL(unsigned char *msf)
{
    unsigned char st;

    switch (cd_state) {
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB)
        cd_pending_state = cd_state;
    *CD_INDEX = 0;
    *CD_REG2 = msf[0];
    *CD_REG2 = msf[1];
    *CD_REG2 = msf[2];
    *CD_REG1 = 2;       /* Setloc */
    cd_state = 0xF2;
    return 1;
}

// cc: unknown
int CdAsyncSeekP(unsigned char *msf)
{
    unsigned char st;

    switch (cd_state) {
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB)
        cd_pending_state = cd_state;
    *CD_INDEX = 0;
    *CD_REG2 = msf[0];
    *CD_REG2 = msf[1];
    *CD_REG2 = msf[2];
    *CD_REG1 = 2;       /* Setloc */
    cd_state = 0xE2;
    return 1;
}

// cc: unknown
int CdAsyncSetMode(int mode)
{
    unsigned char st;

    if (cd_state != 0xFFFF)
        return 0;
    cd_undeliver_all();
    cd_mode = mode;
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    *CD_INDEX = 0;
    *CD_REG2 = mode & 0xFF;
    cd_state = 0x0E;
    *CD_REG1 = 0x0E;
    return 1;
}

// cc: unknown
int CdAsyncStandby(void)
{
    if (cd_state != 0xFFFF)
        return 0;
    cd_undeliver_all();
    *CD_INDEX = 0;
    cd_state = 7;
    *CD_REG1 = 7;               /* MotorOn (libcd's cd_cmd_standby) */
    return 1;
}

// cc: unknown
int CdAsyncStop(void)
{
    switch (cd_state) {
    case 3:
    case 4:
    case 5:
    case 0xE6:
    case 0xEB:
        if (cd_data_ready == 0)
            return 0;
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    cd_undeliver_comp();
    if (cd_state == 0xE6 || cd_state == 0xEB || cd_state == 3 || cd_state == 4 || cd_state == 5)
        cd_pending_state = cd_state;
    *CD_INDEX = 0;
    *CD_REG1 = 8;               /* Stop */
    cd_state = 8;
    return 1;
}

// cc: unknown
int CdAsyncTest(unsigned char *param, unsigned char *resp)
{
    unsigned char st;
    unsigned char n;
    int i;

    if (cd_state != 0xFFFF)
        return 0;
    if (((st = *CD_INDEX) & 0x10) != 0x10)
        return 0;
    cd_undeliver_all();
    cd_resp_bytes_buf = resp;
    cd_test_param = param;
    n = param[1];
    *CD_INDEX = 0;
    *CD_REG2 = param[0];
    i = 0;
    for (;;) {
        if (n == 0)
            break;
        *CD_REG2 = param[i + 2];
        n--;
        i++;
    }
    cd_state = 0x19;
    *CD_REG1 = 0x19;            /* Test */
    return 1;
}

// cc: unknown
int CdAsyncXfer(long buf, int size)
{
    if (cd_state != 0xFFFF)
        return 0;
    if (size % 0x920 != 0)
        return 0;
    cd_undeliver_all();
    cd_xfer_count = size / 0x920;
    cd_xfer_buf = buf;
    *CD_INDEX = 0;
    cd_state = 0x100;
    *CD_REG1 = 1;
    return 1;
}

// cc: unknown
int CdAsyncXferEnd(void)
{
    if (cd_state != 0x100 || cd_state != 0xFFFF)   /* (sic): never true */
        return 0;
    *CD_INDEX = 1;
    *CD_REG3 = 0x20;
    cd_state = 0xFFFF;
    return 1;
}

// cc: unknown
int CdGetLbn(char *name)
{
    int i;

    if ((CdGetStatus() & 0x10) && cdfs_read_pvd() == 0) {
        cd_errno = 16;
        return -1;
    }
    if ((i = cdfs_lookup(0, name)) == 0) {
        cd_errno = 2;
        return -1;
    }
    return cd_dir[i].lba;
}

// cc: unknown
int CdGetReport(unsigned char *buf)
{
    int i;

    if (cd_state != 0xFFFF)
        return 0;
    for (i = 0; i < 8; i++)
        buf[i] = cd_resp_dr8_buf[i];
    return 1;
}

// cc: unknown
int CdGetStatus(void)
{
    unsigned char status;
    unsigned char r;
    int i;

    status = 0;
    i = 9;
#ifdef BIOS_DTLH2000
    while ((r = CdAsyncGetStatus(&status)) == 0)
        if (--i <= 0)
            break;
    while (i > 0) {
        if ((r = B_TestEvent(cd_ev_complete)) == 1)
            break;
        if ((r = B_TestEvent(cd_ev_timeout)) == 1) {
            printf(" ERROR\n");
            return -1;
        }
    }
#else
    while ((r = A_CdAsyncGetStatus(&status)) == 0)
        if (--i <= 0)
            break;
    if (i <= 0) {
        SystemError('D', 0x1F);
        return -1;
    }
    while (i > 0) {
        if ((r = B_TestEvent(cd_ev_complete)) == 1)
            break;
        if ((r = B_TestEvent(cd_ev_timeout)) == 1) {
            SystemError('D', 0x20);
            return -1;
        }
    }
#endif
    return status;
}

// cc: unknown
int CdGetTrackRange(unsigned char *first, unsigned char *last)
{
    if (cd_state != 0xFFFF)
        return 0;
    *first = cd_first_track;
    *last = cd_last_track;
    return 1;
}

// cc: unknown
int CdInitSubFunc(void)
{
    long v;
    int i;

    cd_init_state = 0;
    cd_init_busy = 0;
    cd_unused_91cc = 0;
    EnterCriticalSection();
    I_REG[1] &= ~4;
    I_REG[1] &= ~8;
    I_REG[0] = ~4;
    I_REG[0] = ~8;
    cd_auto_abort[1] = 1;
    cd_auto_abort[0] = 1;
    *DMA_DPCR = 0x9099;
    v = *DMA_DICR & 0xFFFFFF;
    v |= 0x88000000;
    *DMA_DICR = v;
    cd_pending_state = 0xFFFF;
    cd_state = 0xCCC;
    cd_dma_flag = 0;
    cd_data_ready = 0;
    cd_irq_ack_all();
    cd_irq_enable();
    I_REG[0] = ~4;
    I_REG[1] |= 4;
    I_REG[1] |= 8;
    ExitCriticalSection();
    *CD_INDEX = 0;
    i = 30000;
    *CD_REG1 = 0x0A;            /* Init */
    for (;;) {
        if (cd_init_state == 1)
            return 1;
        if (i == 0 || cd_init_state == 2)
            return 0;
        i--;
    }
}

// cc: unknown
int CdReadSector(int count, int sector, void *buf)
{
    int unused1;
    unsigned char msf[3];
    int tries, i, r;
    int unused2;
#ifdef BIOS_DTLH2000
    int n;                      /* events seen */
#endif
    volatile int t;
#ifdef BIOS_DTLH2000

    tries = 0;
    sector += 150;
retry:
    if (tries++ >= 10)
        return -1;
    t = sector / 4500;
    msf[0] = t % 10 + (t / 10) * 16;
    sector -= t * 4500;
    t = sector / 75;
    msf[1] = t % 10 + (t / 10) * 16;
    t = sector - t * 75;
    msf[2] = t % 10 + (t / 10) * 16;
    while (CdAsyncSeekL(msf) == 0)
        ;
    for (;;) {
        if (B_TestEvent(cd_ev_complete) == 1)
            break;
        if (B_TestEvent(cd_ev_timeout) == 1) {
            printf(" ERROR\n");
            goto retry;
        }
    }
    i = 99999;
    n = 0;
    while ((r = CdAsyncReadSector(count, buf, 0x80)) == 0)
        if (--i <= 0)
            break;
    while (i > 0) {
        if (B_TestEvent(cd_ev_complete) == 1 && ++n >= 2) {     /* two events: completion */
            r = count;
            break;
        }
        if (B_TestEvent(cd_ev_ready) == 1 && ++n >= 2) {        /* or data ready */
            r = count;
            break;
        }
        if (B_TestEvent(cd_ev_timeout) == 1) {
            printf(" ERROR\n");
            goto retry;
        }
        if (B_TestEvent(cd_ev_error) == 1) {
            printf(" DATA END\n");
            return -1;
        }
    }
    return r;
#else

    tries = 0;
    sector += 150;
retry:
    if (tries++ >= 10) {
        SystemError('D', 0xC);
        return -1;
    }
    i = 99999;
    t = sector / 4500;
    msf[0] = t % 10 + (t / 10) * 16;
    sector -= t * 4500;
    t = sector / 75;
    msf[1] = t % 10 + (t / 10) * 16;
    t = sector - t * 75;
    msf[2] = t % 10 + (t / 10) * 16;
    while (A_CdAsyncSeekL(msf) == 0)
        if (--i <= 0)
            break;
    if (i <= 0) {
        SystemError('D', 0xB);
        return -1;
    }
    for (;;) {
        if (B_TestEvent(cd_ev_complete) == 1)
            break;
        if (B_TestEvent(cd_ev_timeout) == 1) {
            SystemError('D', 0xC);
            goto retry;
        }
    }
    i = 99999;
    while ((r = A_CdAsyncReadSector(count, buf, 0x80)) == 0)
        if (--i <= 0)
            break;
    if (i <= 0) {
        SystemError('D', 0xC);
        return -1;
    }
    while (i > 0) {
        if (B_TestEvent(cd_ev_complete) == 1) {
            r = count;
            break;
        }
        if (B_TestEvent(cd_ev_timeout) == 1) {
            SystemError('D', 0x16);
            goto retry;
        }
        if (B_TestEvent(cd_ev_error) == 1) {
            SystemError('D', 0x17);
            return -1;
        }
    }
    return r;
#endif
}
