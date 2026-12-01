/* libcomb: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PsyQ 4.0
void AddCOMB(void) {
    s32 intr;

    intr = EnterCriticalSection();
    AddDrv(&sio_dcb);
    if (intr == 1) {
        ExitCriticalSection();
    }
}

// cc: PsyQ 4.0
void ChangeClearSIO(s32 val) {}

// cc: PsyQ 4.0
void DelCOMB(void) {
    s32 intr;

    intr = EnterCriticalSection();
    DelDrv(sio_name);
    FlushCache();
    if (intr == 1) {
        ExitCriticalSection();
    }
}

// cc: PsyQ 4.0
static s32 EvalpSio(void) {
    if (!(comb_intr[0] & comb_intr[1] & 0x100)) {
        return 0;
    }
    if (sen.flag && (sio1->stat & 1)) {
        sio1->ctrl &= ~0x400;
    }
    return 1;
}

// cc: PsyQ 4.0
static s32 HandleSio(void) {
    s32 size;

    if (*comb_intr & 0x100) {
        *comb_intr = ~0x100;
    }
    if (sio1->stat & 0x38) {
        sio1->ctrl &= ~0x820;
        rcv.len = 0;
        rcv.flag = 0;
        sio1->ctrl;
        sio1->ctrl = 0x50;
        sio1->mode = regs.mode;
        sio1->baud = regs.baud;
        sio1->ctrl |= 0x10;
        DeliverEvent(0xF000000B, 0x8000);
        return 0;
    }
    if (rcv.flag && rcv.len && (sio1->stat & 2)) {
        size = comb_rx_size[(regs.ctrl & 0x300) >> 8];
        switch (size) {
        case 1:
            rcv.buf[0] = sio1->data;
            break;
        case 2:
            rcv.buf[0] = sio1->data;
            rcv.buf[1] = sio1->data;
            break;
        case 4:
            ((u32 *)rcv.buf)[0] = *sio1_word;
            break;
        case 8:
            ((u32 *)rcv.buf)[0] = *sio1_word;
            ((u32 *)rcv.buf)[1] = *sio1_word;
            break;
        }
        rcv.buf += size;
        rcv.len -= size;
        if (rcv.len == 0) {
            rcv.flag = 0;
            sio1->ctrl &= ~0x820;
            DeliverEvent(0xF000000B, 0x400);
        }
        sio1->ctrl ^= 2;
    }
    if (sen.flag && (sio1->stat & 1) && (sio1->stat & 0x80) == sen.dsr) {
        if (sen.len == 0) {
            sen.flag = 0;
            DeliverEvent(0xF000000B, 0x800);
        } else {
            sen.dsr ^= 0x80;
            sio1->data = *sen.buf;
            sen.buf++;
            sen.len--;
            sio1->ctrl |= 0x400;
        }
    }
    sio1->ctrl |= 0x10;
    return 0;
}

// cc: PsyQ 4.0
static s32 SioAnsyncRead(u8 *buf, s32 len) {
    if (rcv.flag) {
        return -1;
    }
    rcv.len = len;
    rcv.buf = buf;
    rcv.flag = 1;
    sio1->ctrl |= 0x800;
    sio1->ctrl |= 0x20;
    return 0;
}

// cc: PsyQ 4.0
static s32 SioAnsyncWrite(u8 *buf, s32 len) {
    if (sen.flag) {
        return -1;
    }
    sen.len = len;
    sen.buf = buf;
    sen.flag = 1;
    sen.dsr = sio1->stat & 0x80;
    sio1->ctrl |= 0x400;
    return 0;
}

// cc: PsyQ 4.0
static s32 SioSyncroRead(u8 *buf, s32 len) {
    s32 i;
    s32 cnt = 0;
    s32 size;
    u16 ctrl;

    if (rcv.flag) {
        return -1;
    }
    size = comb_rx_size[(regs.ctrl & 0x300) >> 8];
    rcv.len = len;
    rcv.buf = buf;
    rcv.flag = 0;
    sio1->ctrl |= 0x20;
    i = 0;
    while (rcv.len) {
        if (sio1->stat & 0x38) {
            ctrl = sio1->ctrl;
            sio1->ctrl = 0x50;
            sio1->mode = regs.mode;
            sio1->baud = regs.baud;
            sio1->ctrl |= 0x10;
            sio1->ctrl = ctrl;
            sio1->ctrl &= ~0x20;
            DeliverEvent(0xF000000B, 0x8000);
            return len - rcv.len;
        }
        while (!(sio1->stat & 2)) {
            if (CombWaitCallback && (*CombWaitCallback)(1, cnt++) == 0) {
                sio1->ctrl &= ~0x20;
                DeliverEvent(0xF000000B, 0x100);
                return len - rcv.len;
            }
        }
        *rcv.buf = sio1->data;
        rcv.buf++;
        rcv.len--;
        if (++i == size) {
            i = 0;
            sio1->ctrl ^= 2;
        }
    }
    sio1->ctrl &= ~0x20;
    return len - rcv.len;
}

// cc: PsyQ 4.0
static s32 SioSyncroWrite(u8 *buf, s32 len) {
    s32 i;
    s32 cnt = 0;
    s32 size;

    if (sen.flag) {
        return -1;
    }
    size = comb_rx_size[(regs.ctrl & 0x300) >> 8];
    sen.len = len;
    sen.buf = buf;
    i = 0;
    while (sen.len) {
        while ((sio1->stat & 5) != 5) {
            if (CombWaitCallback && (*CombWaitCallback)(2, cnt++) == 0) {
                DeliverEvent(0xF000000B, 0x100);
                return len - sen.len;
            }
        }
        if (i == 0) {
            sen.dsr = sio1->stat & 0x80;
        }
        sio1->data = *sen.buf;
        sen.buf++;
        sen.len--;
        if (++i == size) {
            while ((sio1->stat & 0x80) == sen.dsr) {
                if (CombWaitCallback && (*CombWaitCallback)(2, cnt++) == 0) {
                    DeliverEvent(0xF000000B, 0x100);
                    return len - sen.len - 1;
                }
            }
            i = 0;
        }
    }
    return len - sen.len;
}

// cc: PsyQ 4.0
static s32 __nulldev(void) { return 0; }

// cc: PsyQ 4.0
s32 _comb_control(u32 cmd, u32 arg, u32 param) {
    s32 ret = 0;

    switch (cmd) {
    case 0:
        switch (arg) {
        case 0:
            ret = sio1->stat;
            break;
        case 1:
            ret = (sio1->ctrl >> 1) & 1;
            if (sio1->ctrl & 0x20) {
                ret |= 2;
            }
            break;
        case 2:
            ret = regs.mode;
            break;
        case 3:
            ret = 2073600 / regs.baud;
            break;
        case 4:
            ret = 1;
            break;
        case 5:
            if (param == 0) {
                ret = sen.len;
            } else {
                ret = rcv.len;
            }
            break;
        case 6:
            ret = (param == 0 ? sen.flag : rcv.flag) != 0;
            break;
        }
        break;
    case 1:
        switch (arg) {
        case 0:
            break;
        case 1:
            regs.ctrl = sio1->ctrl & ~0x22;
            regs.ctrl |= ((param & 1) ? 2 : 0) | ((param & 2) ? 0x20 : 0);
            sio1->ctrl = regs.ctrl;
            break;
        case 2:
            regs.mode = param;
            sio1->mode = regs.mode;
            break;
        case 3:
            if (2073600 % param) {
                ret = -1;
                break;
            }
            regs.baud = 2073600 / param;
            sio1->baud = regs.baud;
            sio1->ctrl |= 0x10;
            break;
        case 4:
            if (param != 0 && param < 9) {
                ret = comb_rx_bits[param];
                if (ret >= 0) {
                    regs.ctrl &= ~0x300;
                    regs.ctrl |= ret;
                    sio1->ctrl = regs.ctrl;
                }
            }
            break;
        }
        break;
    case 2:
        switch (arg) {
        case 0: {
            s32 intr = EnterCriticalSection();

            sio1->ctrl |= 0x50;
            sio1->mode = regs.mode;
            sio1->ctrl = regs.ctrl;
            sio1->baud = regs.baud;
            sio1->ctrl |= 0x10;
            ret = 0;
            if (intr == 1) {
                ExitCriticalSection();
            }
            break;
        }
        case 1:
            sio1->ctrl |= 0x10;
            ret = 0;
            break;
        case 2: {
            s32 intr = EnterCriticalSection();

            sio1->ctrl &= ~0x400;
            sen.flag = 0;
            sen.len = 0;
            if (intr == 1) {
                ExitCriticalSection();
            }
            break;
        }
        case 3: {
            s32 intr = EnterCriticalSection();

            sio1->ctrl &= ~0x820;
            rcv.flag = 0;
            rcv.len = 0;
            if (intr == 1) {
                ExitCriticalSection();
            }
            break;
        }
        }
        break;
    case 3:
        switch (arg) {
        case 0:
            if (param) {
                sio1->ctrl |= 0x20;
            } else {
                sio1->ctrl &= ~0x20;
            }
            break;
        case 1:
            if (sio1->stat & 0x100) {
                ret = 1;
            }
            break;
        }
        break;
    case 4:
        if (arg == 0) {
            /* FAKE: ret = CombWaitCallback; CombWaitCallback = param; */
            s32 (**slot)(s32, s32) = &CombWaitCallback;

            ret = (s32)*slot;
            *slot = (s32(*)(s32, s32))param;
        }
        break;
    case 5:
        if (arg == 0) {
            ResetGraph(5);
        }
        break;
    }
    return ret;
}

// cc: PsyQ 4.0
static s32 r_sioclose(void) { return 0; }

// cc: PsyQ 4.0
static s32 r_sioinit(void) {
    regs.ctrl = 5;
    regs.mode = 0xCE;
    regs.baud = 0xD8;
    sio1->ctrl = 0x50;
    sio1->mode = regs.mode;
    sio1->baud = regs.baud;
    sio1->ctrl |= 0x10;
    sio1->ctrl = regs.ctrl;
    SysDeqIntRP(3, &sio_handler);
    SysEnqIntRP(3, &sio_handler);
    comb_intr[1] |= 0x100;
    sen.flag = rcv.flag = 0;
    sen.buf = rcv.buf = 0;
    CombWaitCallback = 0;
    sen.len = rcv.len = 0;
    return 0;
}

// cc: PsyQ 4.0
static s32 r_sioopen(void) { return 0; }

// cc: PsyQ 4.0
static s32 r_sioremove(void) {
    comb_intr[1] &= ~0x100;
    sio1->ctrl |= 0x50;
    sio1->ctrl = regs.ctrl;
    SysDeqIntRP(3, &sio_handler);
    sen.flag = rcv.flag = 0;
    sen.len = rcv.len = 0;
    return 0;
}

// cc: PsyQ 4.0
static s32 r_siostrategy(Fcb *fcb, s32 mode) {
    fcb->error = 0;
    if (mode == 1) {
        s32 n;

        if (fcb->flags & 0x8000) {
            if (SioAnsyncRead(fcb->addr, fcb->count) != 0) {
                fcb->error = 0x10;
                return -1;
            }
            return 0;
        }
        n = SioSyncroRead(fcb->addr, fcb->count);
        if (n < 0) {
            fcb->error = 5;
        }
        return n;
    }
    if (mode == 2) {
        s32 n;

        if (fcb->flags & 0x8000) {
            if (SioAnsyncWrite(fcb->addr, fcb->count) != 0) {
                fcb->error = 0x10;
                return -1;
            }
            return 0;
        }
        n = SioSyncroWrite(fcb->addr, fcb->count);
        if (n < 0) {
            fcb->error = 5;
        }
        return n;
    }
    fcb->error = 0x16;
    return -1;
}
