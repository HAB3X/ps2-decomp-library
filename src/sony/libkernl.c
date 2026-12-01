/* libkernl: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01 -O2 -G0
int write(int fd, const void *buf, int size)
{
    if (fd - 1 < 2U) {
        if (tty_opened == 0) {
            if (sceTtyInit() == 0) {
                return -1;
            }
            tty_opened = 1;
        }
        return sceTtyWrite(buf, size);
    }
    return -1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int read(int fd, void *buf, int size)
{
    if (fd == 0) {
        if (tty_opened == 0) {
            if (sceTtyInit() == 0) {
                return -1;
            }
            tty_opened = 1;
        }
        return sceTtyRead(buf, size);
    }
    return -1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int open(void)
{
    *(int *)__errno() = 5;
    return -1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int kill(int pid, int sig)
{
    if (pid == 1) {
        Exit(sig);
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int open(void)
{
    *(int *)__errno() = 5;
    return -1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int open(void)
{
    *(int *)__errno() = 5;
    return -1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int DisableDmac(int channel)
{
    int eie;
    int rv;
    MFC0_STATUS(eie);
    eie &= COP0_STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _DisableDmac(channel);
    SYNC();
    if (eie) {
        EIntr();
    }
    return rv;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int DisableDmac(int channel)
{
    int eie;
    int rv;
    MFC0_STATUS(eie);
    eie &= COP0_STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _DisableDmac(channel);
    SYNC();
    if (eie) {
        EIntr();
    }
    return rv;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int DisableDmac(int channel)
{
    int eie;
    int rv;
    MFC0_STATUS(eie);
    eie &= COP0_STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _DisableDmac(channel);
    SYNC();
    if (eie) {
        EIntr();
    }
    return rv;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int DisableDmac(int channel)
{
    int eie;
    int rv;
    MFC0_STATUS(eie);
    eie &= COP0_STATUS_EIE;
    if (eie) {
        DIntr();
    }
    rv = _DisableDmac(channel);
    SYNC();
    if (eie) {
        EIntr();
    }
    return rv;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void topThread(void *arg)
{
    KernEventRing *ring = (KernEventRing *)arg;
    int i;

    while (1) {
        WaitSema(kernEventSema);
        i = ring->ridx & 0x1FF;
        ring->ridx = i + 1;
        switch (ring->ent[i].code) {
        case 0:
            WakeupThread(ring->ent[i].id);
            break;
        case 1:
            RotateThreadReadyQueue(ring->ent[i].id);
            break;
        case 2:
            SuspendThread(ring->ent[i].id);
            break;
        default:
            kprintf("## internel error in libkernl.a!\n");
            break;
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int InitThread(void)
{
    struct ThreadParam th;
    struct SemaParam sm;
    int tid;

    if (kernEventThreadId > 0) {
        return -1;
    }

    sm.maxCount = 0xFF;
    sm.initCount = 0;
    kernEventSema = CreateSema(&sm);
    if (kernEventSema < 0) {
        return -1;
    }

    th.entry = topThread;
    th.stack = kernEventStack;
    th.stackSize = 0x400;
    th.gpReg = _gp;
    th.initPriority = 0;
    tid = CreateThread(&th);
    kernEventThreadId = tid;
    if (tid < 0) {
        DeleteSema(kernEventSema);
        return -1;
    }

    kernEventRing.ridx = 0;
    kernEventRing.widx = 0;
    StartThread(tid, &kernEventRing);
    ChangeThreadPriority(GetThreadId(), 1);
    return kernEventThreadId;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int iWakeupThread(int id)
{
    int r;
    int i;
    SYSCALL_INLINE(-0x2F, r);
    if (r != id) {
        return _iWakeupThread();
    }
    if ((unsigned int)r >= 0x100) {
        goto fail;
    }
    if (kernEventThreadId != 0) {
        goto post;
    }
fail:
    return -1;
post:
    i = kernEventRing.widx & 0x1FF;
    kernEventRing.widx = i + 1;
    kernEventRing.ent[i].code = 0;
    kernEventRing.ent[i].id = r;
    iSignalSema(kernEventSema);
    return r;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int iRotateThreadReadyQueue(int id)
{
    int i;
    if ((unsigned int)id >= 0x80) {
        goto fail;
    }
    if (kernEventThreadId != 0) {
        goto post;
    }
fail:
    return -1;
post:
    i = kernEventRing.widx & 0x1FF;
    kernEventRing.widx = i + 1;
    kernEventRing.ent[i].code = 1;
    kernEventRing.ent[i].id = id;
    iSignalSema(kernEventSema);
    return id;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int iSuspendThread(int id)
{
    int r;
    int i;
    SYSCALL_INLINE(-0x2F, r);
    if (r != id) {
        return _iSuspendThread();
    }
    if ((unsigned int)r >= 0x100) {
        goto fail;
    }
    if (kernEventThreadId != 0) {
        goto post;
    }
fail:
    return -1;
post:
    i = kernEventRing.widx & 0x1FF;
    kernEventRing.widx = i + 1;
    kernEventRing.ent[i].code = 2;
    kernEventRing.ent[i].id = r;
    iSignalSema(kernEventSema);
    return r;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceDeci2Open(unsigned short protocol, void *opt, void *handler)
{
    int args[4];
    args[0] = protocol;
    args[1] = (int)opt;
    args[2] = (int)handler;
    args[3] = (int)deci2Buffer | 0x20000000;
    return Deci2Call(1, args);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceDeci2ReqSend(int s, signed char a1)
{
    int args[4];
    args[0] = s;
    args[1] = a1;
    return Deci2Call(3, args);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceDeci2GrpOpen(unsigned char group, void *opt, void (*handler)(int event, int param, void *opt))
{
    int args[8];
    args[0] = group;
    args[1] = (int)opt;
    args[2] = (int)handler;
    return Deci2Call(DECI2_GRP_OPEN, args);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceDeci2ExRecv(int s, void *buf, unsigned short len)
{
    int args[4];
    args[0] = s;
    args[1] = (int)buf;
    args[2] = len;
    return Deci2Call(-5, args);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceDeci2ExSend(int s, void *buf, unsigned short len)
{
    int args[4];
    args[0] = s;
    args[1] = (int)buf;
    args[2] = len;
    return Deci2Call(-6, args);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceDeci2ExReqSend(int s, signed char a1)
{
    int args[4];
    args[0] = s;
    args[1] = a1;
    Deci2Call(-7, args);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void QueuePeekWriteDone(TtyQueue *q)
{
    int count = q->count + 1;
    char *wp = q->wp + 1;
    int cap = q->size;
    q->count = count;
    cap += 0x10;
    {
        char *end = (char *)q + cap;
        q->wp = wp;
        if (wp == end) {
            q->wp = q->buf;
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void QueuePeekReadDone(TtyQueue *q)
{
    q->count--;
    q->rp++;
    if (q->rp == (char *)q + (q->size + 0x10)) {
        q->rp = q->buf;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceTtyHandler(int event, int param, void *opt)
{
    TtyRec *tty = opt;
    int n;
    int i;
    char *hdr;

    switch (event) {
    case 1:
    case 2:
        if (param != 0) {
            if (320 < (unsigned int)(tty->rlen + param)) {
                kprintf("TTY: packet size larger than expect\n");
            }
            i = sceDeci2ExRecv(tty->s, tty->rbuf + tty->rlen, (unsigned short)param);
            if (i < 0) {
                kprintf("TTY: receive error");
            }
            tty->rlen = tty->rlen + i;
            return;
        }
        hdr = tty->rbuf;
        for (i = 12; i < *(unsigned short *)hdr; i++) {
            *tty->q->wp = tty->rbuf[i];
            QueuePeekWriteDone(tty->q);
        }
        tty->rlen = 0;
        return;

    case 3:
        n = sceDeci2ExSend(tty->s, tty->wbuf, (unsigned short)tty->wlen);
        if (n < 0) {
            kprintf("TTY: send err %d\n", n);
            break;
        }
        tty->wbuf = tty->wbuf + n;
        tty->wlen = tty->wlen - n;
        return;

    case 4:
        if (tty->wlen != 0) {
            kprintf("TTY: err ti->wlen=%08x\n", tty->wlen);
        }
        break;

    default:
        return;
    }
    tty->busy = 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceTtyWrite(char *buf, int n)
{
    int written = 0;
    int datalen = 0;
    int intr;
    TtyPacket *packet;
    char *data;

    if (tinfo.writing) {
        return -1;
    }
    intr = DIntr();
    tinfo.writing = 1;
    tinfo.wptr = UNCACHED(wbuf);
    packet = (TtyPacket *)tinfo.wptr;
    data = packet->data;
    while (n--) {
        if (*buf == '\n') {
            *data++ = '\r';
            datalen++;
            if (datalen >= TTY_MAX_DATA) {
                break;
            }
        }
        *data++ = *buf++;
        datalen++;
        written++;
        if (datalen >= TTY_MAX_DATA) {
            break;
        }
    }
    tinfo.wlen = sizeof(sceDeci2Hdr) + sizeof(u_int) + datalen;
    packet->hdr.len = tinfo.wlen;
    if (sceDeci2ReqSend(tinfo.s, packet->hdr.destination) < 0) {
        tinfo.writing = 0;
        if (intr) {
            EIntr();
        }
        return -1;
    }
    while (tinfo.writing) {
        sceDeci2Poll(tinfo.s);
    }
    if (intr) {
        EIntr();
    }
    return written;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceTtyRead(void *buf, int size)
{
    int i;
    char *p;

    for (i = 0; i < size; i++) {
        p = (char *)buf + i;
        /* the queue's count, which the tty handler raises from interrupt
           level */
        while (((volatile TtyQueue *)tty_rec.q)->count == 0) {}
        *p = *tty_rec.q->rp;
        QueuePeekReadDone(tty_rec.q);
        if (*p == '\n' || *p == '\r') {
            return i + 1;
        }
    }
    return i;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceTtyInit(void)
{
    char *snd;
    char *rcv;

    FlushCache(0);
    tty_rec.s = sceDeci2Open(0x210, &tty_rec, sceTtyHandler);
    if (tty_rec.s < 0) {
        return 0;
    }
    tty_rec.busy = 0;
    rcv = (char *)((unsigned int)tty_rbuf | 0x20000000);
    snd = (char *)((unsigned int)tty_sbuf | 0x20000000);
    tty_rec.wlen = 0;
    tty_rec.rlen = 0;
    tty_rec.rbuf = rcv;
    tty_rec.wbuf = snd;
    *(short *)(snd + 4) = 0x210;
    snd[6] = 'E';
    snd[7] = 'H';
    *(short *)(snd + 2) = 0;
    *(int *)(snd + 8) = 0;
    tty_rec.q = QueueInit(256);
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void deci2Putchar(int c)
{
    int n;

    if (deci2_count >= 0x7E) {
        deci2_count = 0;
        deci2_line[0x7F] = 0;
        kputs(deci2_line);
    }
    n = deci2_count;
    if (c == 0xA) {
        deci2_count = 0;
        deci2_line[n] = c;
        deci2_line[n + 1] = 0;
        kputs(deci2_line);
    } else {
        deci2_count = n + 1;
        deci2_line[n] = c;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void serialPutchar(int c)
{
    if (c == 0xA) {
        kputchar(0xD);
        kputchar(0xA);
    } else {
        kputchar(c);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int ftoi(unsigned long long a)
{
    unsigned long long m = a;
    long long e;

    e = (long long)((m << 1) >> 53);
    e -= 1075;
    if (e < -53) {
        return 0;
    }
    if (e >= 13) {
        return 9999;
    }
    m = (m << 12) >> 12;
    m |= (unsigned long long)1 << 52;
    if (e < 0) {
        int s;

        e = -e;
        s = e - 2;
        m >>= s;
        if ((m & 3) == 3) {
            m = (m >> 2) + 1;
        } else {
            m >>= 2;
        }
    } else {
        m <<= e;
    }
    return (int)m;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void printfloat(double v)
{
    double zero = 0.0;
    int e = 0;
    int n;

    if (v < zero) {
        v = zero - v;
        putchar_fn('-');
    }
    if (v < 0.1) {
        while (v < 0.1) {
            v *= 10.0;
            e--;
        }
    } else if (v >= 1.0) {
        while (v >= 1.0) {
            v /= 10.0;
            e++;
        }
    }
    v *= 1000000.0;
    n = ftoi(v);
    kprintf("0.%d", n);
    if (e >= 0) {
        kprintf("e+%d", e);
    } else {
        kprintf("e%d", e);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void kprintf(char *fmt, ...)
{
    void *va = (char *)__builtin_next_arg(fmt) - 0x38;
    _printf(fmt, va);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void scePrintf(char *fmt, ...)
{
    void *va = (char *)__builtin_next_arg(fmt) - 0x38;
    PutcharFn save = putchar_fn;

    putchar_fn = deci2Putchar;
    _printf(fmt, va);
    putchar_fn = save;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceSifInitCmd(void)
{
    int i;

    DIntr();
    if (_cmd_init_check) {
        EIntr();
        return;
    }
    _cmd_init_check = 1;
    /* matching construct: permutation search — field store order */
    _data_table.pktbuf = UNCACHED(_pckt_buffer);
    _data_table.unused = UNCACHED(_send_buffer);
    _data_table.sysCount = SIF_SYS_CMD_MAX;
    _data_table.iopbuf = 0;
    _data_table.sysTable = _sys_buffer;
    _data_table.userTable = 0;
    _data_table.userCount = 0;
    _data_table.sregs = soft_reg;
    for (i = 0; i < SIF_SYS_CMD_MAX; i++) {
        _sys_buffer[i].func = 0;
        _sys_buffer[i].data = 0;
    }
    for (i = 0; i < 32; i++) {
        soft_reg[i] = 0;
    }
    _sys_buffer[0].func = (sceSifCmdHandler)_change_addr;
    _sys_buffer[0].data = &_data_table;
    _sys_buffer[1].func = (sceSifCmdHandler)_set_sreg;
    _sys_buffer[1].data = &_data_table;
    EIntr();
    FlushCache(0);
    if (D_STAT & D_STAT_CIS_SIF0) {
        D_STAT = D_STAT_CIS_SIF0;
    }
    if (!(D5_CHCR & D_CHCR_STR)) {
        sceSifSetDChain();
    }
    sif0_handleid = AddDmacHandler(DMAC_SIF0, _sceSifCmdIntrHdlr, 0);
    EnableDmac(DMAC_SIF0);
    _data_table.iopbuf = (void *)sceSifGetReg(SIF_SYSREG_SUBADDR);
    if (_data_table.iopbuf) {
        _csdata.iopbuf = _pckt_buffer;
        sceSifSendCmd(SIF_CMD_SYSTEM, &_csdata, sizeof(_csdata), 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_CMDINIT));
    _data_table.iopbuf = (void *)sceSifGetReg(SIF_REG_SUBADDR);
    sceSifSetReg(SIF_SYSREG_SUBADDR, (unsigned int)_data_table.iopbuf);
    sceSifSetReg(SIF_SYSREG_MAINADDR, (unsigned int)&_data_table);
    _csdata.iopbuf = _pckt_buffer;
    _csdata.hdr.opt = 0;
    sceSifSendCmd(SIF_CMD_INIT_CMD, &_csdata, sizeof(_csdata), 0, 0, 0);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceSifExitCmd(void)
{
    DisableDmac(5);
    RemoveDmacHandler(5, cmdDmacId);
    cmd_inited = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int _sceSifSendCmd(int cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size)
{
    sceSifDmaData dmat[2];
    SifCmdHeader *header;
    int count;

    if (pktsize < 16 || pktsize > 112) {
        return 0;
    }
    header = pkt;
    count = 0;
    if (size > 0) {
        header->dsize = size;
        dmat[0].src = (unsigned int)src;
        dmat[0].dest = (unsigned int)dest;
        dmat[0].size = size;
        header->dest = dest;
        dmat[0].u.attr = 0;
        count = 1;
        if (mode & 4) {
            sceSifWriteBackDCache(src, size);
        }
    } else {
        header->dsize = 0;
        header->dest = 0;
    }
    dmat[count].src = (unsigned int)pkt;
    dmat[count].dest = cmdData.iopbuf;
    dmat[count].size = pktsize;
    header->cid = cid;
    header->psize = pktsize;
    dmat[count].u.attr = 0x44;
    count++;
    sceSifWriteBackDCache(pkt, pktsize);
    if (mode & 1) {
        return isceSifSetDma(dmat, count);
    }
    return sceSifSetDma(dmat, count);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size)
{
    return _sceSifSendCmd(cid, 0, pkt, pktsize, src, dest, size);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
unsigned int isceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size)
{
    return _sceSifSendCmd(cid, 1, pkt, pktsize, src, dest, size);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
static int _sceSifCmdIntrHdlr(int channel)
{
    quadword packet[SIF_CMD_PACKET_MAX / sizeof(quadword)];
    sceSifCmdState *state = &_data_table;
    volatile sceSifCmdHdr *hdr = _data_table.pktbuf;
    quadword *src;
    sceSifCmdHandler func;
    /* matching construct: global-alloc trace — one int holds the packet size, its quadword count and
     * the command index */
    int n, i;

    if ((n = hdr->psize) == 0) {
        return 0;
    }
    n = (n + 15) / 16;
    hdr->psize = 0;
    src = (quadword *)hdr;
    for (i = 0; i < n; i++) {
        packet[i] = *src++;
    }
    isceSifSetDChain();
    hdr = (sceSifCmdHdr *)packet;
    if (hdr->cid & SIF_CMD_SYSTEM) {
        n = hdr->cid & ~SIF_CMD_SYSTEM;
        if (n < state->sysCount && (func = state->sysTable[n].func)) {
            void *gp = SetGp(state->sysTable[n].gp);

            func(packet, state->sysTable[n].data);
            SetGp(gp);
        }
    } else {
        n = hdr->cid;
        if (n < state->userCount && (func = state->userTable[n].func)) {
            void *gp = SetGp(state->userTable[n].gp);

            func(packet, state->userTable[n].data);
            SetGp(gp);
        }
    }
    __asm__("sync.l; ei");
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceSifInitRpc(int mode)
{
    SifCmdHeader *hdr;

    DIntr();
    if (rpc_inited != 0) {
        EIntr();
        return;
    }
    rpc_inited = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();
    rpc_data.pkt_table = (void *)((unsigned int)rpc_pkt_table | 0x20000000);
    rpc_data.pkt_table_len = 32;
    rpc_data.unused1 = 0;
    rpc_data.unused2 = 0;
    rpc_data.rdata_table = (unsigned char *)((unsigned int)rpc_rdata_table | 0x20000000);
    rpc_data.rdata_table_len = 32;
    rpc_data.client_table = (unsigned char *)((unsigned int)rpc_client_table | 0x20000000);
    rpc_data.client_table_len = 32;
    rpc_data.rdata_table_idx = 0;
    rpc_data.pid = 1;
    sceSifAddCmdHandler(0x80000008, _request_end, &rpc_data);
    sceSifAddCmdHandler(0x80000009, _request_bind, &rpc_data);
    sceSifAddCmdHandler(0x8000000A, _request_call, &rpc_data);
    sceSifAddCmdHandler(0x8000000C, _request_rdata, &rpc_data);
    EIntr();
    if (sceSifGetReg(0x80000002) != 0) {
        return;
    }
    hdr = &rpc_pkt_table[1].rpch.header;
    hdr->opt = 1;
    sceSifSendCmd(0x80000002, hdr, 0x10, 0, 0, 0);
    while (sceSifGetSreg(0) == 0) {}
    sceSifSetReg(0x80000002, 1);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void *_sceRpcGetPacket(SifRpcData *rd)
{
    SifRpcPkt *p;
    int i;
    int sid;

    DIntr();
    p = rd->pkt_table;
    for (i = 0; i < rd->pkt_table_len; i++) {
        if ((p->rpch.recId & 1) == 0) {
            p->rpch.recId = (i << 16) | 5;
            ++rd->pid;
            if (rd->pid == 1) {
                ++rd->pid;
                sid = 1;
            } else {
                sid = rd->pid;
            }
            p->rpch.pktAddr = p;
            p->rpch.rpcId = sid;
            EIntr();
            return p;
        }
        p++;
    }
    EIntr();
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void *_sceRpcGetFPacket(SifRpcData *rd)
{
    int rem = rd->rdata_table_idx % rd->rdata_table_len;
    void *ret = rd->rdata_table + rem * 64;
    rd->rdata_table_idx = rem + 1;
    return ret;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void *_sceRpcGetFPacket2(SifRpcData *rd, int rid)
{
    if (rid < 0) {
        goto err;
    }
    if (rid < rd->client_table_len) {
        goto elem;
    }
err:
    return _sceRpcGetFPacket(rd);
elem:
    return rd->client_table + rid * 64;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, int mode)
{
    /* the request fields the SIF command callback reads back (see
       _request_end): written through a volatile view of the record, as
       sceSifCallRpc writes its four */
    volatile sceSifReceiveData *vrd = rd;
    SifRpcOtherDataPkt *pkt;
    struct SemaParam buf;
    int pid;

    pkt = _sceRpcGetPacket(&rpc_data);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    vrd->pkt = pkt;
    vrd->pid = pid;
    pkt->src = src;
    pkt->dest = dest;
    pkt->size = size;
    pkt->rpch.pktAddr = pkt;
    pkt->receive = rd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        rd->sema = CreateSema(&buf);
        if (rd->sema < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(rd->sema);
            return -2;
        }
        WaitSema(rd->sema);
        DeleteSema(rd->sema);
        return 0;
    }
    rd->sema = -1;
    if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void *_search_svdata(unsigned int sid, SifRpcData *rd)
{
    sceSifQueueData *q;
    sceSifServeData *s;
    for (q = rd->active_queue; q != 0; q = q->next) {
        for (s = q->link; s != 0; s = s->link) {
            if (s->command == sid) {
                return s;
            }
        }
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifBindRpc(sceSifRpcClientData *cd, unsigned int sid, int mode)
{
    /* the request fields the SIF command callback reads back (see
       _request_end): written through a volatile view of the client record,
       as sceSifCallRpc writes its four */
    volatile sceSifRpcClientData *vcd = cd;
    SifRpcBindPkt *pkt;
    struct SemaParam buf;
    int pid;

    cd->command = 0;
    cd->serve = 0;
    pkt = _sceRpcGetPacket(&rpc_data);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    vcd->pkt = pkt;
    vcd->pid = pid;
    pkt->sid = sid;
    pkt->rpch.pktAddr = pkt;
    pkt->client = cd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        cd->sema = CreateSema(&buf);
        if (cd->sema < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(cd->sema);
            return -2;
        }
        WaitSema(cd->sema);
        DeleteSema(cd->sema);
        return 0;
    }
    cd->sema = -1;
    if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void _request_call(void *pkt, void *data)
{
    int *req = pkt;
    int *sd = (int *)req[13];
    int *q = (int *)sd[16];
    int *start = (int *)q[3];
    if (start == 0) {
        q[3] = (int)sd;
    } else {
        ((int *)q[4])[15] = (int)sd;
    }
    q[4] = (int)sd;
    {
        int paddr = req[5], client = req[7];
        sd[8] = paddr;
        sd[7] = client;
    }
    sd[9] = req[8];
    sd[3] = req[9];
    sd[10] = req[10];
    sd[11] = req[11];
    sd[12] = req[12];
    sd[13] = req[4];
    if (q[0] < 0) {
        return;
    }
    if (q[1] != 0) {
        return;
    }
    iWakeupThread(q[0]);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceSifCallRpc(sceSifClientData *client, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *receive, int rsize, sceSifEndFunc end_function, void *end_param)
{
    struct SemaParam param;
    sceSifRpcPacket *packet;

    packet = _sceRpcGetPacket(&_data_table);
    if (packet == 0) {
        return -1;
    }
    client->rpcd.paddr = packet;
    client->rpcd.pid = packet->rpch.rpc_id;
    client->func = end_function;
    client->para = end_param;
    client->gp = GetGp();
    packet->req.call.fno = fno;
    packet->req.call.ssize = ssize;
    packet->req.call.receive = (unsigned int)receive;
    packet->req.call.rsize = rsize;
    packet->rpch.pkt_addr = packet;
    packet->req.call.serve = client->serve;
    packet->req.call.client = client;
    if (!(mode & SIF_RPCM_NOWBDC)) {
        if (send == receive) {
            sceSifWriteBackDCache(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0) {
                sceSifWriteBackDCache(send, ssize);
            }
            if (rsize > 0) {
                sceSifWriteBackDCache(receive, rsize);
            }
        }
    }
    if (mode & SIF_RPCM_NOWAIT) {
        if (end_function == 0) {
            packet->req.call.rmode = 0;
        } else {
            packet->req.call.rmode = 1;
        }
        client->rpcd.tid = -1;
        if (sceSifSendCmd(SIF_CMD_RPC_CALL, packet, SIF_CMD_PACKET_SIZE, send, client->buff, ssize)) {
            return 0;
        }
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    param.initCount = 0;
    param.maxCount = 1;
    client->rpcd.tid = CreateSema(&param);
    if (client->rpcd.tid < 0) {
        _sceRpcFreePacket(&packet->rpch);
        return -3;
    }
    packet->req.call.rmode = 1;
    if (!sceSifSendCmd(SIF_CMD_RPC_CALL, packet, SIF_CMD_PACKET_SIZE, send, client->buff, ssize)) {
        DeleteSema(client->rpcd.tid);
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    WaitSema(client->rpcd.tid);
    DeleteSema(client->rpcd.tid);
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifCheckStatRpc(sceSifRpcClientData *cd)
{
    SifRpcPkt *p = cd->pkt;
    if (p == 0)
        goto ret0;
    if (cd->pid != p->rpch.rpcId)
        goto ret0;
    if (p->rpch.recId & 1)
        goto ret1;
ret0:
    return 0;
ret1:
    return 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceSifSetRpcQueue(sceSifQueueData *qd, int key)
{
    sceSifQueueData *q;

    DIntr();
    qd->key = key;
    qd->active = 0;
    qd->link = 0;
    qd->start = 0;
    qd->end = 0;
    qd->next = 0;
    if (rpc_data.active_queue == 0) {
        rpc_data.active_queue = qd;
    } else {
        for (q = rpc_data.active_queue; q->next != 0; q = q->next) {
            ;
        }
        q->next = qd;
    }
    EIntr();
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceSifRegisterRpc(sceSifServeData *sd, unsigned int sid, sceSifRpcFunc func, void *buff,
                       sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd)
{
    sceSifServeData *q;

    DIntr();
    sd->next = 0;
    sd->link = 0;
    sd->command = sid;
    sd->func = func;
    sd->buff = buff;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->base = qd;
    if (qd->link == 0) {
        qd->link = sd;
    } else {
        for (q = qd->link; q->link != 0; q = q->link) {
            ;
        }
        q->link = sd;
    }
    EIntr();
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd)
{
    sceSifServeData *q;
    DIntr();
    q = qd->link;
    if (q == sd) {
        qd->link = sd->link;
    } else {
        while (q != 0) {
            if (q->link == sd) {
                q->link = sd->link;
                break;
            }
            q = q->link;
        }
    }
    EIntr();
    return q;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd)
{
    sceSifQueueData *q;
    DIntr();
    q = rpc_data.active_queue;
    if (q == qd) {
        rpc_data.active_queue = qd->next;
    } else {
        while (q != 0) {
            if (q->next == qd) {
                q->next = qd->next;
                break;
            }
            q = q->next;
        }
    }
    EIntr();
    return q;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd)
{
    sceSifServeData *p;
    sceSifServeData *v;
    DIntr();
    p = qd->start;
    if (p == 0) {
        qd->active = 0;
        goto after;
    }
    v = p->next;
    qd->active = 1;
    qd->start = v;
after:
    EIntr();
    return p;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceSifRpcLoop(sceSifQueueData *qd)
{
    sceSifServeData *item;
    for (;;) {
        while ((item = sceSifGetNextRequest(qd)) != 0) {
            sceSifExecRequest(item);
        }
        SleepThread();
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void _sceFsIobSemaMK(void)
{
    struct SemaParam args;
    if (iob_sema == -1) {
        args.option = 0;
        args.initCount = 1;
        args.maxCount = 1;
        iob_sema = CreateSema(&args);
        q_sema = CreateSema(&args);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void *new_iob(void)
{
    char *p;
    char *end;
    _sceFsIobSemaMK();
    WaitSema(iob_sema);
    p = fsIobTab;
    end = p + 0x200;
    while (p < end) {
        if (*(int *)(p + 4) == 0) {
            *(int *)(p + 4) = 0x10000000;
            SignalSema(iob_sema);
            return p;
        }
        p += 0x10;
    }
    SignalSema(iob_sema);
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void *get_iob(unsigned int i)
{
    char *p;
    _sceFsIobSemaMK();
    WaitSema(iob_sema);
    if (i < 0x20) {
        goto ok;
    }
    SignalSema(iob_sema);
    return 0;
ok:
    p = &fsIobTab[i * 16];
    SignalSema(iob_sema);
    return p;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sceFs_Rcv_Intr(sceSifCmdHdr *packet)
{
    int sema;
    int command;
    int *result;
    int resultSize;
    char *buf;
    void *dst;
    unsigned int size;
    int i;

    ee_retbuf_sel = _fs_rcv_bufdbl ? packet->opt : 0;
    buf = UNCACHED(&_rcv_data_cmd[ee_retbuf_sel]);
    memcpy(&sema, buf, 4);
    memcpy(&command, buf + 4, 4);
    memcpy(&result, buf + 8, 4);
    memcpy(&resultSize, buf + 12, 4);
    if (sema >= 0) {
        memcpy(result, buf + 16, resultSize);
    }
    switch (command) {
    case FS_READ: {
        /* the bytes the IOP could not DMA into the caller's buffer, written to both of its views */
        FsReadReply *reply = (FsReadReply *)(buf + 20);
        char *cached;
        char *uncached;

        if (reply->headSize > 0) {
            cached = reply->head;
            uncached = UNCACHED(cached);
            for (i = 0; i < reply->headSize; i++) {
                cached[i] = uncached[i] = reply->headData[i];
            }
        }
        if (reply->tailSize > 0) {
            cached = reply->tail;
            uncached = UNCACHED(cached);
            for (i = 0; i < reply->tailSize; i++) {
                cached[i] = uncached[i] = reply->tailData[i];
            }
        }
        break;
    }
    case FS_DREAD:
        if (*result > 0) {
            memcpy(&dst, buf + 20, 4);
            *(FsDirentBlock *)dst = *(FsDirentBlock *)(buf + 24);
        }
        break;
    case FS_GETSTAT:
        memcpy(&dst, buf + 20, 4);
        *(FsStatBlock *)dst = *(FsStatBlock *)(buf + 24);
        break;
    case FS_DEVCTL:
    case FS_READLINK:
    case FS_IOCTL2:
        memcpy(&dst, buf + 20, 4);
        memcpy(&size, buf + 24, 4);
        if (size > FS_PATH_MAX) {
            size = FS_PATH_MAX;
        }
        memcpy(dst, buf + 28, size);
        break;
    }
    if (sema < 0) {
        sema = -sema;
        for (i = 0; i < FS_NOWAIT_SLOTS; i++) {
            if (_sceFs_q[i] == sema) {
                _sceFs_q[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(sema);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void _sceFsSemInit(void)
{
    struct SemaParam self;
    if (fs_sema == -1) {
        self.initCount = 1;
        self.maxCount = 1;
        self.option = 0;
        fs_sema = CreateSema(&self);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int _sceFsWaitS(int arg)
{
    _sceFsSemInit();
    WaitSema(fs_sema);
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int _lf_version(void)
{
    void *s3 = __ps2_klibinfo__ + 12;
    void *s1 = lf_iopVersion;
    int s2 = 0;
    char *v;
    if (memcmp(s1, s3, 4) == 0)
        goto done;
    v = lf_stamp;
    if (memcmp(s1, v, 4) == 0)
        goto done;
    v = lf_stamp;
    s2 = (0 < (unsigned int)memcmp(s3, v, 4));
done:
    return s2;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceFsReset(void)
{
    fs_inited = 0;
    memset(fsVersion, 0, 4);
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceOpen(const char *name, int flag, ...)
{
    FsOpenCallRequest *req = (FsOpenCallRequest *)&_send_data;
    _sceFsIob *io;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int index;
    int mode;
    int i;
    _sceFsWaitS(FS_OPEN);
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return SCE_EVERSION;
    }
    io = new_iob();
    if (io == 0) {
        _sceFsSigSema();
        return SCE_ENODEV;
    }
    mode = FIRST_VARARG(flag, int);
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    req->flag = flag & 0x7fffffff;
    req->mode = mode;
    index = io - _iob;
    req->iob = index;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    if (sceSifCallRpc(&_cd, FS_OPEN, 0, &_send_data, sizeof(FsOpenCallRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    WaitSema(sema);
    DeleteSema(sema);
    if (result < 0) {
        WaitSema(_fs_iob_semid);
        io->mode = 0;
        SignalSema(_fs_iob_semid);
        return result;
    }
    sent = index;
    WaitSema(_fs_iob_semid);
    io->fd = result;
    io->mode |= flag;
    SignalSema(_fs_iob_semid);
    return sent;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceClose(unsigned int fd)
{
    int *g = fsSendBuf.w;
    SceIob *iob;
    int handle;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(1);
    if (fs_inited == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || iob->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }
    handle = iob->fd;
    g[3] = handle;
    g[4] = iob - (SceIob *)fsIobTab;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    fsSendBuf.w[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&fsClient, 1, 0, g, 0x14, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    iob->inuse = 0;
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        return result;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceRead(int fd, void *buf, int size)
{
    _sceFsIob *io = get_iob(fd);
    FsReadRequest *req = (FsReadRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int mode;
    int i;
    _sceFsWaitS(FS_READ);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->fd = io->fd;
    req->iob = io - _iob;
    req->buf = buf;
    req->size = size;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (!(mode & SCE_NOWBDC)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(req, sizeof(FsReadRequest));
    if (sceSifCallRpc(&_cd, FS_READ, 0, &_send_data, sizeof(FsReadRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    /* matching construct: manual spelling search — keeps gcse from reusing the first test's result */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceIoctl(int fd, int cmd, void *arg)
{
    static int *ip0;
    _sceFsIob *io = get_iob(fd);
    FsIoctl2Request *req = (FsIoctl2Request *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    /* sceIoctl has no SCE_NOWAIT form: unlike the read and write calls it always waits for the reply.
     * matching construct: manual spelling search — the flag's 1 is the register the switch compares
     * the request against */
    int wait = 1;
    _sceFsWaitS(FS_IOCTL);
    ip0 = arg;
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (io == 0 || io->mode == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->buf = 0;
    req->buflen = 0;
    switch (cmd) {
    case SCE_FS_EXECUTING:
        /* whether any call made with SCE_NOWAIT is still waiting for its reply */
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < FS_NOWAIT_SLOTS; i++) {
            if (_sceFs_q[i] != -1) {
                break;
            }
        }
        if (i == FS_NOWAIT_SLOTS) {
            *ip0 = 0;
        } else {
            *ip0 = 1;
        }
        SignalSema(_fs_fsq_semid);
        _sceFsSigSema();
        return 0;
    case FS_IOCTL_RESULT:
        /* the result word of the last reply */
        *(int *)arg = *(int *)UNCACHED(&_rcv_data_cmd[ee_retbuf_sel][16]);
        _sceFsSigSema();
        return 0;
    case FS_IOCTL_RESULT64:
        *(long long *)arg = *(long long *)UNCACHED(&_rcv_data_cmd[ee_retbuf_sel][16]);
        _sceFsSigSema();
        return 0;
    }
    req->fd = io->fd;
    req->cmd = cmd;
    if (arg == 0) {
        req->arglen = 0;
    } else {
        req->arglen = FS_PATH_MAX;
        *(FsIoctlArg *)req->arg = *(FsIoctlArg *)arg;
    }
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->resultSize = 4;
    req->result = &result;
    req->sema = sema;
    sceSifWriteBackDCache(&_send_data, sizeof(FsIoctl2Request));
    if (sceSifCallRpc(&_cd, FS_IOCTL, 0, &_send_data, sizeof(FsIoctl2Request), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    if (!wait) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceIoctl2(int fd, int cmd, void *arg, unsigned int arglen, void *buf, unsigned int buflen)
{
    _sceFsIob *io = get_iob(fd);
    FsIoctl2Request *req = (FsIoctl2Request *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    _sceFsWaitS(FS_IOCTL2);
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (io == 0 || io->mode == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    if (arglen > FS_PATH_MAX || buflen > FS_PATH_MAX) {
        _sceFsSigSema();
        return SCE_EINVAL;
    }
    if (arg == 0) {
        req->arglen = 0;
    } else {
        memcpy(req->arg, arg, arglen);
    }
    req->fd = io->fd;
    req->cmd = cmd;
    req->arglen = arglen;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->buflen = buflen;
    req->result = &result;
    req->resultSize = 4;
    req->buf = buf;
    req->sema = sema;
    sceSifWriteBackDCache(&_send_data, sizeof(FsIoctl2Request));
    if (sceSifCallRpc(&_cd, FS_IOCTL2, 0, &_send_data, sizeof(FsIoctl2Request), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int _sceCallCode(void *name, int code)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(code);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = ((char *)name)[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        *((char *)g + 0x40B) = 0;
        i = 0x3FF;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&fsClient, code, 0, fsSendBuf.w, i + 0xD, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceMkdir(char *name, int mode)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(7);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0x10) = name[i];
        if (*((char *)g + i + 0x10) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        *((char *)g + 0x40F) = 0;
        i = 0x3FF;
    }
    g[3] = mode;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&fsClient, 7, 0, fsSendBuf.w, i + 0x11, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceFormat(unsigned char *dev, unsigned char *blockdev, unsigned char *arg, int arglen)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xE);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = dev[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    if (blockdev == 0) {
        ((char *)g)[0x40C] = 0;
    } else {
        for (i = 0; i < 0x400; i++) {
            char *d = (char *)g + 0x40C;
            d[i] = blockdev[i];
            if (d[i] == 0) {
                break;
            }
        }
        if (i == 0x400) {
            ((char *)g)[0x80B] = 0;
        }
    }
    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < arglen; i++) {
        char *d = (char *)g + 0x80C;
        d[i] = arg[i];
    }
    g[0x303] = arglen;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(fsSendBuf.w, 0xC10);
    rc = sceSifCallRpc(&fsClient, 0xE, 0, fsSendBuf.w, 0xC10, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceAddDrv(void *drv)
{
    FsAddDrvReq *g = &fsSendBuf.drv;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xF);
    if (fs_inited == 0) {
        sceFsInit();
    }
    g->drv = drv;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    fsSendBuf.drv.sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&fsClient, 0xF, 0, g, 0x10, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -1;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -1;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceDclose(unsigned int fd)
{
    int *g = fsSendBuf.w;
    void *obj;
    int handle;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    obj = get_iob(fd);
    _sceFsWaitS(0xA);
    if (fs_inited == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (obj == 0 || ((int *)obj)[1] == 0) {
        _sceFsSigSema();
        return -9;
    }
    handle = ((int *)obj)[0];
    g[3] = handle;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    fsSendBuf.w[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&fsClient, 0xA, 0, g, 0x14, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    ((int *)obj)[1] = 0;
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        return result;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceDread(unsigned int fd, int dbuf)
{
    int *g = fsSendBuf.w;
    void *obj;
    int handle;
    int uv;
    int rc;
    int result;
    struct SemaParam buf;

    obj = get_iob(fd);
    _sceFsWaitS(0xB);
    if (fs_inited == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (obj == 0 || ((int *)obj)[1] == 0) {
        _sceFsSigSema();
        return -9;
    }
    handle = ((int *)obj)[0];
    g[4] = dbuf;
    g[3] = handle;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    fsSendBuf.w[0] = dbuf = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&fsClient, 0xB, 0, g, 0x20, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        WaitSema(dbuf);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(dbuf);
        return -0xB;
    }
    WaitSema(dbuf);
    DeleteSema(dbuf);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGetstat(unsigned char *name, void *stat)
{
    FsGetstatReq *g = &fsSendBuf.st;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xC);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        g->name[0x3FF] = 0;
        i = 0x3FF;
    }
    g->stat = stat;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&fsClient, 0xC, 0, &fsSendBuf.st, i + 0x11, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceChstat(unsigned char *name, void *stat, int mask)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xD);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((unsigned char *)g + i + 0x50) = name[i];
        if (*((unsigned char *)g + i + 0x50) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        *((char *)g + 0x44F) = 0;
        i = 0x3FF;
    }
    *(SceFsStat *)((char *)g + 0x10) = *(SceFsStat *)stat;
    g[3] = mask;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(fsSendBuf.w, 0x450);
    rc = sceSifCallRpc(&fsClient, 0xD, 0, fsSendBuf.w, i + 0x51, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceRename(unsigned char *oldname, unsigned char *newname)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x11);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = oldname[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    for (i = 0; i < 0x400; i++) {
        char *d = (char *)g + 0x40C;
        d[i] = newname[i];
        if (d[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x80B] = 0;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(fsSendBuf.w, 0x80C);
    rc = sceSifCallRpc(&fsClient, 0x11, 0, fsSendBuf.w, 0x80C, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSync(unsigned char *name, int flag)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x13);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0x14) = name[i];
        if (*((char *)g + i + 0x14) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x413] = 0;
    }
    g[4] = flag;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&fsClient, 0x13, 0, fsSendBuf.w, 0x414, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceMount(unsigned char *fsname, unsigned char *devname, int flag, unsigned char *arg,
             int arglen)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x14);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = fsname[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    for (i = 0; i < 0x400; i++) {
        char *d = (char *)g + 0x40C;
        d[i] = devname[i];
        if (d[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x80B] = 0;
    }
    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < arglen; i++) {
        char *d = (char *)g + 0x80C;
        d[i] = arg[i];
    }
    g[0x304] = arglen;
    g[0x303] = flag;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(fsSendBuf.w, 0xC14);
    rc = sceSifCallRpc(&fsClient, 0x14, 0, fsSendBuf.w, 0xC14, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceDevctl(const char *name, int cmd, const void *arg, unsigned int arglen, void *buf, unsigned int buflen)
{
    FsDevctlRequest *req = (FsDevctlRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int i;
    _sceFsWaitS(FS_DEVCTL);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    if (arglen > FS_PATH_MAX || buflen > FS_PATH_MAX) {
        _sceFsSigSema();
        return SCE_EINVAL;
    }
    for (i = 0; i < arglen; i++) {
        req->arg[i] = ((const unsigned char *)arg)[i];
    }
    req->arglen = arglen;
    req->cmd = cmd;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    req->buf = buf;
    req->buflen = buflen;
    sceSifWriteBackDCache(&_send_data, sizeof(FsDevctlRequest));
    if (sceSifCallRpc(&_cd, FS_DEVCTL, 0, &_send_data, sizeof(FsDevctlRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSymlink(unsigned char *existing, unsigned char *newpath)
{
    int *g = fsSendBuf.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x11);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = existing[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    for (i = 0; i < 0x400; i++) {
        char *d = (char *)g + 0x40C;
        d[i] = newpath[i];
        if (d[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x80B] = 0;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&fsClient, 0x18, 0, fsSendBuf.w, 0x80C, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceReadlink(unsigned char *name, void *buf, unsigned int len)
{
    FsReadlinkReq *g = &fsSendBuf.rl;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam sema;

    _sceFsWaitS(0x11);
    if (fs_inited == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        g->name[0x3FF] = 0;
    }
    if (len >= 0x400) {
        len = 0x3FF;
    }
    g->buf = buf;
    g->len = len;
    sceSifWriteBackDCache(buf, len);
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    g->sema = h = CreateSema(&sema);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&fsClient, 0x19, 0, &fsSendBuf.rl, 0x80C, fsRecvBuf, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)fsRecvBuf | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifAllocIopHeap(int size)
{
    int ret = iopheap_bind;
    if (ret < 0)
        return 0;
    heapAllocArg = size;
    ret = sceSifCallRpc(&heapClient, 1, 0, &heapAllocArg, 4, &heapRecv, 4, 0, 0);
    if (ret >= 0)
        return heapRecv;
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void *sceSifAllocSysMemory(int type, unsigned int size, void *addr)
{
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = size;
    sdata[1] = type;
    sdata[2] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_ALLOC_SYSMEM, 0, sdata, 12, rdata, 4, 0, 0) < 0) {
        return 0;
    }
    return (void *)rdata[0];
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifFreeIopHeap(int addr)
{
    int v2 = iopheap_bind;
    if (v2 < 0)
        return 0;
    heapFreeArg = addr;
    v2 = sceSifCallRpc(&heapClient, 2, 0, &heapFreeArg, 4, &heapRecv, 4, 0, 0);
    if (v2 < 0)
        return -1;
    return heapRecv;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifLoadIopHeap(char *name, void *addr)
{
    int i;

    if (iopheap_bind < 0) {
        return 0;
    }
    /* the terminator test reads the byte back out of the destination */
    for (i = 0; i < 252; i++) {
        heapLoadReq.name[i] = name[i];
        if (heapLoadReq.name[i] == 0) {
            break;
        }
    }
    if (i == 252) {
        heapLoadReq.name[251] = 0;
        i = 251;
    }
    heapLoadReq.addr = (int)addr;
    heapLoadReq.name[251] = 0;
    if (sceSifCallRpc(&heapClient, 3, 0, &heapLoadReq, i + 5, &heapRecv, 4, 0, 0) >= 0) {
        return heapRecv;
    }
    return -1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
unsigned int sceSifQueryMemSize(void)
{
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MEM_SIZE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
unsigned int sceSifQueryMaxFreeMemSize(void)
{
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_MAX_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
unsigned int sceSifQueryTotalFreeMemSize(void)
{
    if (_bind < 0) {
        return 0;
    }
    if (sceSifCallRpc(&cd, IH_QUERY_TOTAL_FREE, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
unsigned int sceSifQueryBlockTopAddress(void *addr)
{
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_QUERY_BLOCK_TOP, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
unsigned int sceSifQueryBlockSize(void *addr)
{
    if (_bind < 0) {
        return 0;
    }
    sdata[0] = (unsigned int)addr;
    if (sceSifCallRpc(&cd, IH_QUERY_BLOCK_SIZE, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return rdata[0];
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int _lf_version(void)
{
    void *s3 = __ps2_klibinfo__ + 12;
    void *s1 = lf_iopVersion;
    int s2 = 0;
    char *v;
    if (memcmp(s1, s3, 4) == 0)
        goto done;
    v = lf_stamp;
    if (memcmp(s1, v, 4) == 0)
        goto done;
    v = lf_stamp;
    s2 = (0 < (unsigned int)memcmp(s3, v, 4));
done:
    return s2;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifLoadFileReset(void)
{
    lf_bind_state = -1;
    memset(lf_iopVersion, 0, 4);
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceSifUnloadModule(int modid)
{
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    _lf_senddata.module.result = modid;
    if (sceSifCallRpc(&_lf_cd, LF_UNLOAD_MODULE, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceSifSearchModuleByName(const char *name)
{
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    strncpy(_lf_senddata.module.path, name, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_NAME, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceSifSearchModuleByAddress(const void *addr)
{
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    _lf_senddata.module.result = (int)addr;
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_ADDRESS, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int _sceSifLoadElfPart(void *name, int sec, int out, int rpcno)
{
    char *buf;
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy((lf_buf + 8), (char *)name, 252);
    buf = (lf_buf + 8) - 8;
    buf[0x103] = 0;
    strncpy((lf_buf + 8) + 252, (char *)sec, 252);
    buf[0x1FF] = 0;
    if (sceSifCallRpc(&lf_cd, rpcno, 0, buf, 0x200, buf, 0x10, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = *(int *)buf;
    if (r == 0) {
        return 0xFFFEFFFD;
    }
    ((int *)out)[0] = r;
    ((int *)out)[1] = *(int *)(buf + 4);
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifLoadElf(void *name, int out)
{
    return _sceSifLoadElfPart(name, (int)"all", out, 1);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifGetIopAddr(int addr, void *data, int type)
{
    int r;
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if ((unsigned int)type >= 3) {
        return 0xFFFEFFFE;
    }
    *(int *)(lf_buf + 0) = addr;
    *(int *)(lf_buf + 4) = type;
    r = sceSifCallRpc(&lf_cd, 3, 0, lf_buf, 0x20, lf_buf, 0x20, 0, 0);
    if (r < 0) {
        return 0xFFFEFFFF;
    }
    if (type == 0) {
        *(unsigned char *)data = *(unsigned char *)lf_buf;
    } else if (type == 1) {
        *(unsigned short *)data = *(unsigned short *)lf_buf;
    } else if (type == 2) {
        *(int *)data = *(int *)lf_buf;
    } else {
        return 0xFFFEFFFE;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifSetIopAddr(int addr, void *data, int type)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    *(int *)(lf_buf + 0) = addr;
    *(int *)(lf_buf + 4) = type;
    if (type == 0) {
        *(unsigned char *)(lf_buf + 8) = *(unsigned char *)data;
    } else if (type == 1) {
        *(unsigned short *)(lf_buf + 8) = *(unsigned short *)data;
    } else if (type == 2) {
        *(int *)(lf_buf + 8) = *(int *)data;
    } else {
        return 0xFFFEFFFE;
    }
    if (sceSifCallRpc(&lf_cd, 2, 0, lf_buf, 0x20, lf_buf, 0x10, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifIsAliveIop(void)
{
    int t = sceSifGetReg(4) & 0x10000;
    return t != 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceSifRebootIop(const char *arg)
{
    char buf[80];
    char *s = "rom0:UDNL ";
    char *d;
    char *p;

    for (p = (char *)arg; *p != 0; p++) {}
    /* the ten characters of "rom0:UDNL " plus the terminator */
    if ((unsigned int)(p + 11 - (char *)arg) > 80) {
        printf("too long parameter '%s'\n", arg);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = buf;
    while (*s != 0) {
        *d++ = *s++;
    }
    while (*arg != 0) {
        *d++ = *arg++;
    }
    *d = 0;
    return sceSifResetIop(buf, 0);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void *SetTLBHandler(void *handler)
{
    _kTLBRefillHandler = (int)handler;
    SetVTLBRefillHandler(1, _kTLBException);
    SetVTLBRefillHandler(2, _kTLBException);
    SetVTLBRefillHandler(3, _kTLBException);
    return handler;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int SetDebugHandler(int cause, int handler)
{
    int old;
    int orig = cause;
    unsigned int err = 0xFFFFFFFF;
    if ((unsigned)(cause - 1) >= 13) {
        return (int)err;
    }
    old = _kDebugHandler[orig];
    _kDebugHandler[orig] = handler;
    if ((unsigned)(cause - 1) < 3) {
        SetVTLBRefillHandler(orig, (void *)_kDebugException);
    } else {
        SetVCommonHandler(orig, (void *)_kDebugException);
    }
    return old;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int kCopy(int *dst, int *src, unsigned int n)
{
    unsigned int i;
    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int SetTLBEntry(int index, u_int pagemask, u_int hi, u_int lo0, u_int lo1)
{
    int result;
    if ((unsigned int)(index - TLB_USER_FIRST) >= TLB_USER_COUNT) {
        result = -1;
    } else {
        result = _SetTLBEntry(index, pagemask, hi, lo0, lo1);
    }
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
static void supplement_crt0(void)
{
    struct SemaParam sema;
    struct SemaParam eh_sema;
    sema.maxCount = 1;
    sema.initCount = 1;
    eh_sema.maxCount = 1;
    eh_sema.initCount = 1;
    __sce_sema_id = CreateSema(&sema);
    __sce_eh_sema_id = CreateSema(&eh_sema);
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int kCopy(int *dst, int *src, unsigned int n)
{
    unsigned int i;
    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void *GetSystemCallEntry(int number)
{
    void *entry;
    Copy(&entry, _SyscallEntry + number, 4);
    return entry;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int kCopy(int *dst, int *src, unsigned int n)
{
    unsigned int i;
    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
static char *SetArg(const char *filename, int argc, char **argv)
{
    char **slot = (char **)_kExecArg;
    char *data = (char *)(slot + EXEC_ARG_SLOTS);
    char *strings = data;
    int length;
    int i;
    setup(SysEntry_exit.number, SysEntry_exit.handler);
    if (argc > EXEC_ARGC_MAX) argc = EXEC_ARGC_MAX;
    Copy(slot, &data, 4);
    slot++;
    length = strlen(filename) + 1;
    Copy(data, filename, length);
    data += length;
    for (i = 0; i < argc; i++) {
        Copy(slot, &data, 4);
        slot++;
        length = strlen(argv[i]) + 1;
        Copy(data, argv[i], length);
        data += length;
    }
    return strings;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int ExecPS2(void *entry, void *gp, int argc, char **argv)
{
    int result;
    SetArg("", argc, argv);
    TerminateLibrary();
    result = _ExecPS2(entry, gp, argc, (char **)(_kExecArg + 4));
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void LoadExecPS2(const char *filename, int argc, char **argv)
{
    char *name = SetArg(filename, argc, argv);
    TerminateLibrary();
    _LoadExecPS2(name, argc, (char **)(_kExecArg + 4));
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void ExecOSD(int argc, char **argv)
{
    SetArg("", argc, argv);
    TerminateLibrary();
    _ExecOSD(argc, (char **)(_kExecArg + 4));
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int kCopy(int *dst, int *src, unsigned int n)
{
    unsigned int i;
    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int EndTimer(void)
{
    int intr;
    if (g_Timer.intcHandler < 0) {
        return KE_ERROR;
    }
    if (g_Timer.usedCounters != 0) {
        return KE_BUSY;
    }
    intr = DIntr();
    if (RemoveIntcHandler(INTC_TIM2, g_Timer.intcHandler) == 0) {
        DisableIntc(INTC_TIM2);
        SetT2_MODE(T_MODE_OVFF | T_MODE_EQUF);
        SetT2_COUNT(0);
    }
    g_Timer.overflows = 0;
    g_Timer.intcHandler = -1;
    if (intr) {
        EIntr();
    }
    return KE_OK;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int GetTimerPreScaleFactor(void)
{
    if (g_Timer.intcHandler < 0) {
        return KE_ERROR;
    }
    return T2_MODE & T_MODE_CLKS;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int StopTimerSystemTime(void)
{
    int intr = DIntr();
    int mode = T2_MODE;
    if (!(mode & T_MODE_CUE)) {
        if (intr) {
            EIntr();
        }
        return 0;
    }
    SetT2_MODE(mode & ~(T_MODE_OVFF | T_MODE_EQUF | T_MODE_CUE));
    if (intr) {
        EIntr();
    }
    return 1;
}
