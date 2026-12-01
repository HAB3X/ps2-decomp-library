/* SLUS_006_28: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-4.5
void GsInitGraph(u_short x, u_short y, u_short intmode, u_short dith, u_short varmmode)
{
    func_8008EB6C(x, y, intmode, dith, varmmode);
    gte_init();
    D_800E6FD4 = 0;
    func_8008ECF0(x, y);
    GsSetDrawBuffClip();
    GsSetDrawBuffOffset();
}

// cc: psyq-4.5
void GsInitGraph2(u_short x, u_short y, u_short intmode, u_short dith, u_short varmmode)
{
    D_800E6F50.tpage = 0;
    D_800E6F50.dtd = dith;
    D_800E6F50.dfe = 0;
    D_800E6F50.isbg = 0;
    D_800E6FB0.disp.w = x;
    D_800E6FB0.disp.h = y;
    D_800E6FB0.isinter = intmode & 1;
    D_800E6FD6 = intmode & 4;
    D_800E6FB0.isrgb24 = varmmode;
    func_8008ECF0(x, y);
}

// cc: psyq-4.5
void GsSetClip2D(RECT *rectp)
{
    D_800E6FC8.x = rectp->x;
    D_800E6FC8.y = rectp->y;
    D_800E6FC8.w = rectp->w;
    D_800E6FC8.h = rectp->h;
}

// cc: psyq-4.5
int GsSetFlatLight(int id, GsF_LIGHT *lt)
{
    MATRIX lm;
    MATRIX cm;
    u_char r, g, b;
    long len;

    r = lt->r;
    g = lt->g;
    b = lt->b;
    lm = D_800E6FF0;
    func_8008FB14(&cm);
    len = SquareRoot0(lt->vx * lt->vx + lt->vy * lt->vy + lt->vz * lt->vz);
    if (len == 0) {
        return -1;
    }
    switch (id) {
    case 0:
        lm.m[0][0] = (-lt->vx << 12) / len;
        lm.m[0][1] = (-lt->vy << 12) / len;
        lm.m[0][2] = (-lt->vz << 12) / len;
        cm.m[0][0] = (r << 12) / 255;
        cm.m[1][0] = (g << 12) / 255;
        cm.m[2][0] = (b << 12) / 255;
        break;
    case 1:
        lm.m[1][0] = (-lt->vx << 12) / len;
        lm.m[1][1] = (-lt->vy << 12) / len;
        lm.m[1][2] = (-lt->vz << 12) / len;
        cm.m[0][1] = (r << 12) / 255;
        cm.m[1][1] = (g << 12) / 255;
        cm.m[2][1] = (b << 12) / 255;
        break;
    case 2:
        lm.m[2][0] = (-lt->vx << 12) / len;
        lm.m[2][1] = (-lt->vy << 12) / len;
        lm.m[2][2] = (-lt->vz << 12) / len;
        cm.m[0][2] = (r << 12) / 255;
        cm.m[1][2] = (g << 12) / 255;
        cm.m[2][2] = (b << 12) / 255;
        break;
    }
    D_800E6FF0 = lm;
    func_8008FAB0(&cm);
    return 0;
}

// cc: psyq-4.5
void GsSortClear(u_char r, u_char g, u_char b, GsOT *otp)
{
    D_800E6F18[D_800E6FD4].r0 = r;
    D_800E6F18[D_800E6FD4].g0 = g;
    D_800E6F18[D_800E6FD4].b0 = b;
    D_800E6F18[D_800E6FD4].x0 = D_800E6F38[D_800E6FD4];
    D_800E6F18[D_800E6FD4].y0 = D_800E6F3C[D_800E6FD4];
    D_800E6F18[D_800E6FD4].h = D_800E6FDC;
    if (D_800E6FB0.isrgb24) {
        D_800E6F18[D_800E6FD4].w = D_800E6FD8 * 3 / 2;
    } else {
        D_800E6F18[D_800E6FD4].w = D_800E6FD8;
    }
    AddPrim(otp->tag, &D_800E6F18[D_800E6FD4]);
}

// cc: psyq-4.5
void GsSwapDispBuff(void)
{
    D_800E6FB0.disp.x = D_800E6F38[D_800E6FD4];
    D_800E6FB0.disp.y = D_800E6F3C[D_800E6FD4];
    PutDispEnv(&D_800E6FB0);
    SetDispMask(1);
    D_800E6FD0++;
    D_800E6FD0 = D_800E6FD0 ? D_800E6FD0 : 1;
    D_800E6FD4 = (D_800E6FD4 == 0 ? 1 : 0);
    GsSetDrawBuffClip();
    GsSetDrawBuffOffset();
}

// cc: psyq-4.5
void Gssub_make_matrix(MATRIX *m, short s, short c, s8 axis)
{
    *m = D_800E7050;
    switch (axis) {
    case 'X':
    case 'x':
        m->m[1][1] = c;
        m->m[2][2] = c;
        m->m[1][2] = -s;
        m->m[2][1] = s;
        break;
    case 'Y':
    case 'y':
        m->m[0][0] = c;
        m->m[2][2] = c;
        m->m[0][2] = s;
        m->m[2][0] = -s;
        break;
    case 'Z':
    case 'z':
        m->m[0][0] = c;
        m->m[1][1] = c;
        m->m[0][1] = -s;
        m->m[1][0] = s;
        break;
    }
}

// cc: psyq-4.5
void InitHeap2(u_long *head, u_long size)
{
    D_800E55BC = head;
    D_800E55B8 = head;
    *head = -2;
    D_800E55C0 = head + (size >> 2) + 1;
    D_800E55C4 = 0;
    D_800E55BC++;
}

// cc: psyq-4.5
s32 MemCardAccept(s32 chan)
{
    if (D_800EA960.cmd > 0) {
        printf(D_80013964);
        return 0;
    }
    D_800EA960.cmd = 2;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.chan = chan;
    UserFuncOpen(func_800A1D94);
    return 1;
}

// cc: psyq-4.5
MemCB MemCardCallback(MemCB func)
{
    MemCB old;

    old = D_800EA960.func;
    D_800EA960.func = func;
    return old;
}

// cc: psyq-4.5
void MemCardClose(void)
{
    if (D_800EA960.fd >= 0) {
        close(D_800EA960.fd);
        D_800EA960.fd = -1;
    }
}

// cc: psyq-4.5
s32 MemCardDeleteFile(s32 chan, char *file)
{
    char path[32];
    s32 rslt;
    s32 nerr;
    s32 nretry;
    s32 i;
    s32 fd;

    nerr = 0;
    nretry = 0;
    rslt = 0;
    if (D_800EA960.cmd != 0) {
        printf(D_80013B08);
        return -1;
    }
    _make_file_discrpt(chan, path);
    strcat(path, file);
    D_800EA960.mask |= 1 << chan;
    for (i = 0; i < 4; i++) {
        if ((fd = open(path, 1)) >= 0) {
            break;
        }
    }
    if (fd < 0) {
        D_800EA9B8 = MemCardCallback(0);
        mcrd_accept(chan);
        mcrd_sync(0, 0, &rslt);
        MemCardCallback(D_800EA9B8);
        if (rslt == 0 || rslt == 3) {
            rslt = 5;
        }
        return rslt;
    }
    close(fd);
    for (;;) {
        _clr_card_event();
        rslt = erase(path);
        if (rslt == 1) {
            return 0;
        }
        rslt = _get_card_event_x();
        switch (rslt) {
        case 0:
            nretry = 0;
            D_800EA9B8 = MemCardCallback(0);
            mcrd_accept(chan);
            mcrd_sync(0, 0, &rslt);
            MemCardCallback(D_800EA9B8);
            if (rslt != 4) {
                rslt = 0;
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                _clr_card_event();
                _card_info(chan);
                rslt = _get_card_event_x();
            }
            D_800EA9B8 = MemCardCallback(0);
            mcrd_accept(chan);
            mcrd_sync(0, 0, &rslt);
            MemCardCallback(D_800EA9B8);
            nretry++;
            if (nretry < 4) {
                continue;
            }
            rslt = 2;
            break;
        case 4:
            nretry = 0;
            nerr = 0;
            _clr_card_event();
            _card_clear(chan);
            _get_card_event_x();
            continue;
        default:
            nretry = 0;
            nerr++;
            if (nerr < 4) {
                continue;
            }
            rslt = func_800A34BC(rslt);
            break;
        }
        break;
    }
    return rslt;
}

// cc: psyq-4.5
void MemCardEnd(void) {
    StopCARD();
}

// cc: psyq-4.5
s32 MemCardExist(s32 chan)
{
    if (D_800EA960.cmd > 0) {
        printf(D_80013964);
        return 0;
    }
    D_800EA960.cmd = 1;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.chan = chan;
    UserFuncOpen(func_800A1A10);
    return 1;
}

// cc: psyq-4.5
s32 MemCardGetDirentry(s32 chan, char *name, struct DIRENTRY *dir, s32 *files, s32 ofs, s32 max)
{
    char path[32];
    struct DIRENTRY ent;
    s32 rslt;
    struct DIRENTRY *p;
    s32 retry;
    s32 i;
    s32 n;

    if (D_800EA960.cmd != 0) {
        printf(D_80013B08);
        return -1;
    }
    _make_file_discrpt(chan, path);
    strcat(path, name);
    retry = 0;
    rslt = 0;
    D_800EA960.mask |= 1 << chan;
    n = 0;
    for (i = 0; i < ofs + max; i++) {
        if (i == 0) {
            for (;;) {
                _clr_card_event();
                p = firstfile((s8 *)path, &ent);
                if (p != 0) {
                    break;
                }
                rslt = func_800A34BC(_get_card_event_x());
                if (rslt == 0) {
                    break;
                }
                retry++;
                if (retry >= 4) {
                    D_800EA9B8 = MemCardCallback(0);
                    mcrd_accept(chan);
                    MemCardSync(0, 0, &rslt);
                    MemCardCallback(D_800EA9B8);
                    return rslt;
                }
            }
        } else {
            p = nextfile(&ent);
        }
        if (p == 0) {
            break;
        }
        if (i >= ofs && dir != 0) {
            dir[n] = ent;
            n++;
        }
    }
    if (files != 0) {
        *files = n;
    }
    return 0;
}

// cc: psyq-4.5
void MemCardInit(long val) {
    InitCARD(val);
    StartCARD();
    _bu_init();
}

// cc: psyq-4.5
s32 MemCardOpen(s32 chan, char *file, s32 flag)
{
    s32 rslt;
    s32 retry;
    s32 fd;

    retry = 0;
    if (D_800EA960.fd >= 0) {
        printf(D_80013A60);
        return -1;
    }
    _make_file_discrpt(chan, D_800EA960.file);
    strcat(D_800EA960.file, file);
    D_800EA960.chan = chan;
    for (;;) {
        fd = open(D_800EA960.file, 1);
        if (fd < 0) {
            D_800EA9B8 = MemCardCallback(0);
            mcrd_accept(chan);
            MemCardSync(0, 0, &rslt);
            MemCardCallback(D_800EA9B8);
            if (rslt == 3) {
                continue;
            }
            if (rslt == 2) {
                if (++retry < 5) {
                    continue;
                }
            }
            if (rslt == 0) {
                rslt = 5;
            }
            return rslt;
        }
        close(fd);
        _clr_card_event();
        D_800EA960.fd = open(D_800EA960.file, flag | 0x8000);
        break;
    }
    return 0;
}

// cc: psyq-4.5
s32 MemCardReadData(u32 *adrs, s32 ofs, s32 bytes)
{
    if (D_800EA960.fd < 0) {
        printf(D_80013A88);
        return 0;
    }
    if (D_800EA960.cmd > 0) {
        printf(D_80013964);
        return 0;
    }
    if (bytes & 0x7F) {
        printf(D_80013AAC);
        return 0;
    }
    if (ofs & 0x7F) {
        printf(D_80013AD8);
        return 0;
    }
    D_800EA960.cmd = 5;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.ofs = ofs;
    D_800EA960.adrs = adrs;
    D_800EA960.bytes = bytes;
    UserFuncOpen(func_800A22C0);
    return 1;
}

// cc: psyq-4.5
s32 MemCardReadFile(s32 chan, char *file, u32 *adrs, s32 ofs, s32 bytes)
{
    if (D_800EA960.cmd > 0) {
        printf(D_80013B08);
        return 0;
    }
    if (D_800EA960.fd >= 0) {
        printf(D_80013A60);
        return 0;
    }
    if (bytes & 0x7F) {
        printf(D_80013AAC);
        return 0;
    }
    if (ofs & 0x7F) {
        printf(D_80013AD8);
        return 0;
    }
    _make_file_discrpt(chan, D_800EA960.file);
    strcat(D_800EA960.file, file);
    D_800EA960.cmd = 3;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.ofs = ofs;
    D_800EA960.adrs = adrs;
    D_800EA960.bytes = bytes;
    D_800EA960.chan = chan;
    UserFuncOpen(func_800A2708);
    return 1;
}

// cc: psyq-4.5
void MemCardStart(void)
{
    D_800EA960.mask = 0;
    D_800EA960.func = 0;
    UserFuncInit();
    D_800EA960.cmd = 0;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.frames[0] = D_800EA960.frames[1] = 0;
    D_800EA960.fd = -1;
    D_800EA960.new_card[0] = D_800EA960.new_card[1] = 1;
    _card_start();
    VSyncCallbacks(7, func_800A3510);
}

// cc: psyq-4.5
void MemCardStop(void)
{
    while (D_800EA960.cmd != 0) {
    }
    VSyncCallbacks(7, 0);
    _card_stop();
}

// cc: psyq-4.5
s32 MemCardUnformat(s32 chan)
{
    s8 buf[128];
    s32 i;

    if (D_800EA960.cmd != 0) {
        printf(D_80013B08);
        return -1;
    }
    for (i = 0; i < 128; i++) {
        buf[i] = 0xFF;
    }
    for (i = 0; i < 15; i++) {
        _clr_card_event();
        _new_card();
        _card_write(chan, i, buf);
        if (_get_card_event_x() != 0) {
            return 0;
        }
    }
    return 1;
}

// cc: psyq-4.5
s32 MemCardWriteData(u32 *adrs, s32 ofs, s32 bytes)
{
    if (D_800EA960.fd < 0) {
        printf(D_80013A88);
        return 0;
    }
    if (D_800EA960.cmd > 0) {
        printf(D_80013964);
        return 0;
    }
    if (bytes & 0x7F) {
        printf(D_80013AAC);
        return 0;
    }
    if (ofs & 0x7F) {
        printf(D_80013AD8);
        return 0;
    }
    D_800EA960.cmd = 6;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.ofs = ofs;
    D_800EA960.adrs = adrs;
    D_800EA960.bytes = bytes;
    UserFuncOpen(func_800A24B4);
    return 1;
}

// cc: psyq-4.5
s32 MemCardWriteFile(s32 chan, char *file, u32 *adrs, s32 ofs, s32 bytes)
{
    if (D_800EA960.cmd > 0) {
        printf(D_80013B08);
        return 0;
    }
    if (D_800EA960.fd >= 0) {
        printf(D_80013A60);
        return 0;
    }
    if (bytes & 0x7F) {
        printf(D_80013AAC);
        return 0;
    }
    if (ofs & 0x7F) {
        printf(D_80013AD8);
        return 0;
    }
    _make_file_discrpt(chan, D_800EA960.file);
    strcat(D_800EA960.file, file);
    D_800EA960.cmd = 4;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.ofs = ofs;
    D_800EA960.adrs = adrs;
    D_800EA960.bytes = bytes;
    D_800EA960.chan = chan;
    UserFuncOpen(func_800A2960);
    return 1;
}

// cc: psyq-4.5
unsigned long SpuGetNoiseVoice(void) {
    return _SpuGetAnyVoice(0xCA, 0xCB);
}

// cc: psyq-4.5
unsigned long SpuGetReverbVoice(void) {
    return _SpuGetAnyVoice(0xCC, 0xCD);
}

// cc: psyq-4.5
void SpuSetCommonCDMix(long cd_mix)
{
    if (cd_mix == 0) {
        D_800B7BB0->rxx.spucnt &= ~1;
    } else {
        D_800B7BB0->rxx.spucnt |= 1;
    }
}

// cc: psyq-4.5
void SpuSetCommonCDReverb(long cd_reverb)
{
    if (cd_reverb == 0) {
        D_800B7BB0->rxx.spucnt &= ~4;
    } else {
        D_800B7BB0->rxx.spucnt |= 4;
    }
}

// cc: psyq-4.5
void SpuSetCommonCDVolume(short cd_left, short cd_right)
{
    D_800B7BB0->rxx.cd_vol.left = cd_left;
    D_800B7BB0->rxx.cd_vol.right = cd_right;
}

// cc: psyq-4.5
void SpuSetCommonMasterVolume(short mvol_left, short mvol_right)
{
    D_800B7BB0->rxx.main_vol.left = mvol_left & 0x7FFF;
    D_800B7BB0->rxx.main_vol.right = mvol_right & 0x7FFF;
}

// cc: psyq-4.5
u16 SsPitchFromNote(s16 note, s16 fine, u8 center, u8 shift)
{
    s16 n;
    s16 f;
    s16 octave;
    s16 semi;
    u32 pitch;

    f = fine + shift;
    n = note + f / 128 - center;
    f %= 128;
    if (f < 0) {
        f += 128;
        n--;
        n += f / 128;
    }
    octave = n / 12 - 2;
    semi = n % 12;
    if (semi < 0) {
        semi += 12;
        octave--;
    }
    pitch = (D_800B7A10[semi] * D_800B7A28[f]) >> 16;
    if (octave >= 0) {
        pitch = 0x3FFF;
    } else {
        pitch += 1 << (-octave - 1);
        pitch >>= -octave;
    }
    return pitch;
}

// cc: psyq-4.5
u32 UserFuncComplete(void)
{
    return D_800B8470 < 0;
}

// cc: psyq-4.5
void UserFuncExecute(void)
{
    if (D_800B8470 >= 0) {
        if (D_800EAA30[D_800B8470](D_800EA9F0[D_800B8470]) != 0) {
            D_800B8470--;
        }
    }
}

// cc: psyq-4.5
void UserFuncInit(void)
{
    D_800B8470 = -1;
}

// cc: psyq-4.5
void UserFuncOpen(s32 (*func)(s32 *step))
{
    s32 n;
    s32 i;

    n = D_800B8470 + 1;
    if (n >= 4) {
        printf(D_80013BF4);
        return;
    }
    D_800B8470 = n;
    D_800EAA30[n] = func;
    for (i = 3; i >= 0; i--) {
        D_800EA9F0[n][i] = 0;
    }
}

// cc: psyq-4.5
u_long *_ExpAndAlloc(u_long size)
{
    u_long *p;
    u_long *top;

    if (size > (D_800E55C0 - D_800E55BC) * sizeof(u_long) - 8) {
        return 0;
    }
    top = D_800E55BC;
    p = top - 1;
    *p = size;
    top += (size >> 2) + 1;
    D_800E55BC = top;
    top[-1] = -2;
    return p;
}

// cc: psyq-4.5
void _GPU_ResetCallback(void)
{
    DMACallback(2, (Callback)func_8008DC4C);
}

// cc: psyq-4.5
s32 _SpuGetAnyVoice(s32 addr1, s32 addr2) {
    return (D_800B7BB0->raw[addr2] & 0xFF) << 16 | D_800B7BB0->raw[addr1];
}

// cc: psyq-4.5
void _SsContPanpot(s16 seq_no, s16 sep_no, u8 data)
{
    SsScore *score;
    u8 ch;

    score = &D_800E9628[seq_no][sep_no];
    ch = score->channel;
    _SsVmSetVol(seq_no | (sep_no << 8), score->vab_id, score->programs[ch], score->vol[ch], data);
    score->panpot[ch] = data;
    score->delta_value = _SsReadDeltaValue(seq_no, sep_no);
}

// cc: psyq-4.5
void _SsSetNrpnVabAttr17(s16 vabId, s16 prog, s16 tone, VagAtr vagatr, s16 fn_idx, u8 data)
{
    SsUtSetReverbFeedback(data);
}

// cc: psyq-4.5
void _SsSetNrpnVabAttr18(s16 vabId, s16 prog, s16 tone, VagAtr vagatr, s16 fn_idx, u8 data)
{
    SsUtSetReverbDelay(data);
}

// cc: psyq-4.5
void _SsSetNrpnVabAttr19(s16 vabId, s16 prog, s16 tone, VagAtr vagatr, s16 fn_idx, u8 data)
{
    SsUtSetReverbDelay(data);
}

// cc: psyq-4.5
s16 _SsVabOpenHeadWithMode(u8 *addr, s16 vabid, s32 (*alloc)(s32, s32, s16), s32 sbaddr)
{
    int vagLens[256];
    s32 i;
    s32 total;
    s16 vabId_2;
    u16 len;
    u16 *vagOff;
    u32 magic;
    u32 spuAddr;
    u8 numVags;
    ProgAtr *pg;
    u8 *p;
    VabHdr *vh;

    vabId_2 = 16;
    if (_spu_getInTransfer() == 1) {
        return -1;
    }
    _spu_setInTransfer(1);
    if (vabid >= 16) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (vabid == -1) {
        for (i = 0; i < 16; i++) {
            if (D_800EA710[i] == 0) {
                D_800EA710[i] = 1;
                vabId_2 = i;
                D_800EA768++;
                break;
            }
        }
    } else {
        if (D_800EA710[vabid] == 0) {
            D_800EA710[vabid] = 1;
            vabId_2 = vabid;
            D_800EA768++;
        }
    }
    if (vabId_2 >= 16) {
        _spu_setInTransfer(0);
        return -1;
    }
    p = addr;
    D_800EA648[vabId_2] = (VabHdr *)p;
    D_800EA6E8 = 0;
    p += 0x20;
    vh = (VabHdr *)addr;
    magic = vh->form;
    if ((magic >> 8) != 0x564142) {
        D_800EA710[vabId_2] = 0;
        _spu_setInTransfer(0);
        D_800EA768--;
        return -1;
    }
    if ((magic & 0xFF) == 'p') {
        if (vh->ver >= 5) {
            D_800EA6D2 = 0x80;
        } else {
            D_800EA6D2 = 0x40;
        }
    } else {
        D_800EA6D2 = 0x40;
    }
    if (vh->ps > D_800EA6D2) {
        D_800EA710[vabId_2] = 0;
        _spu_setInTransfer(0);
        D_800EA768--;
        return -1;
    }
    D_800EA608[vabId_2] = (ProgAtr *)p;
    pg = (ProgAtr *)p;
    p += D_800EA6D2 * 0x10;
    total = 0;
    for (i = 0; i < D_800EA6D2; i++) {
        pg[i].reserved1 = total;
        if (pg[i].tones != 0) {
            total++;
        }
    }
    total = 0;
    D_800EA690[vabId_2] = (VagAtr *)p;
    vagOff = (u16 *)(p + (vh->ps << 9));
    numVags = vh->vs;
    for (i = 0; i < 256; i++) {
        if (numVags >= i) {
            len = *vagOff;
            if (vh->ver >= 5) {
                vagLens[i] = len * 8;
            } else {
                vagLens[i] = len * 4;
            }
            total += vagLens[i];
        }
        vagOff++;
    }
    total = (total + 0x3F) & ~0x3F;
    spuAddr = alloc(total, sbaddr, vabId_2);
    if (spuAddr == -1) {
        return -1;
    }
    if ((spuAddr + total) > 0x80000U) {
        D_800EA710[vabId_2] = 0;
        _spu_setInTransfer(0);
        D_800EA768--;
        return -1;
    }
    D_800EA770[vabId_2] = spuAddr;
    total = 0;
    for (i = 0; i <= numVags; i++) {
        total += vagLens[i];
        if (!(i & 1)) {
            AS(SvmVagAddrs, pg[i / 2].reserved2).odd = (spuAddr + total) >> 3;
        } else {
            AS(SvmVagAddrs, pg[i / 2].reserved2).even = (spuAddr + total) >> 3;
        }
    }
    D_800EA728[vabId_2] = total;
    D_800EA710[vabId_2] = 2;
    return vabId_2;
}

// cc: psyq-4.5
int _SsVmSetVol(short seq_sep_num, short vab_id, short prog, unsigned short vol, unsigned short pan)
{
    SsScore *score;
    int count;
    short voice;
    int v;
    int vm;
    unsigned int vl;
    unsigned int vr;
    unsigned int l;
    unsigned int r;
    u8 pv;

    count = 0;
    score = &D_800E9628[seq_sep_num & 0xFF][(seq_sep_num & 0xFF00) >> 8];
    _SsVmVSetUp(vab_id, prog);
    D_800EA6F0.seq_sep = seq_sep_num;
    if (pan == 0) {
        pan = 1;
    }
    if (vol == 0) {
        vol = 1;
    }
    for (voice = 0; voice < D_800EA6E4; voice++) {
        if ((D_800B79C0 & (1 << voice)) == 0
            && D_800E9EC0[voice].seq_sep == seq_sep_num
            && D_800E9EC0[voice].pg == prog
            && D_800E9EC0[voice].vab_id == vab_id) {
            /* Dead copy of the three statements after the channel fix: with
               the signed /127 and /16129 magics seen twice loop.c hoists
               them, as the target does (original construct unknown). */
            v = (D_800E9EC0[voice].vol * vol) / 127;
            vm = D_800EA6DC->mvol * 0x3FFF;
            vl = (v * vm) / 16129;
            if (score->vol[score->channel] != vol && score->vol[score->channel] == 0) {
                score->vol[score->channel] = 1;
            }
            v = (D_800E9EC0[voice].vol * vol) / 127;
            vm = D_800EA6DC->mvol * 0x3FFF;
            vl = (v * vm) / 16129;
            vl = (vl * D_800EA6D4[prog].mvol
                  * D_800EA6E0[D_800E9EC0[voice].prog * 16 + D_800E9EC0[voice].tone].vol) / 16129;
            vr = vl;
            vl = (vl * score->voll) / 127;
            vr = (vr * score->volr) / 127;
            pv = D_800EA6E0[D_800E9EC0[voice].prog * 16 + D_800E9EC0[voice].tone].pan;
            if (pv < 64) {
                l = vl;
                r = (vr * pv) / 63;
            } else {
                l = (vl * (127 - pv)) / 63;
                r = vr;
            }
            /* The two double do-while wrappers add no code; they weight the
               references to voice and pan for global-alloc's ordering
               (original construct unknown). */
            /* CODEGEN FORCING DEVICE (do-while(0) wrapper), not recovered source:
               the block runs once, so behaviour is the same without the
               `do` / `while (0)`, but then 20 of this function's 348 instruction lines
               differ. */
            do {
                /* CODEGEN FORCING DEVICE (do-while(0) wrapper), not recovered source:
                   the block runs once, so behaviour is the same without
                   the `do` / `while (0)`, but then 20 of this function's 348 instruction
                   lines differ. */
                do {
                    pv = D_800EA6D4[D_800E9EC0[voice].pg].mpan;
                } while (0);
            } while (0);
            if (pv < 64) {
                r = (r * pv) / 63;
            } else {
                l = (l * (127 - pv)) / 63;
            }
            /* CODEGEN FORCING DEVICE (do-while(0) wrapper), not recovered source:
               the block runs once, so behaviour is the same without the
               `do` / `while (0)`, but then 11 of this function's 348 instruction lines
               differ. */
            do {
                /* CODEGEN FORCING DEVICE (do-while(0) wrapper), not recovered source:
                   the block runs once, so behaviour is the same without
                   the `do` / `while (0)`, but then 11 of this function's 348 instruction
                   lines differ. */
                do {
                    pv = pan;
                } while (0);
            } while (0);
            if (pv < 64) {
                r = (r * pv) / 63;
            } else {
                l = (l * (127 - pv)) / 63;
            }
            if (D_800EA6D0 == 1) {
                if (l < r) {
                    l = r;
                } else {
                    r = l;
                }
            }
            l = (l * l) / 16383;
            r = (r * r) / 16383;
            D_800EA420[voice * 8 + 0] = l;
            D_800EA420[voice * 8 + 1] = r;
            D_800EA400[voice] |= 3;
            count++;
            __asm__ volatile(""); /* zero-byte barrier: one more insn for a global-alloc tie - original construct unknown */
        }
    }
    return count;
}

// cc: psyq-4.5
void _card_close(void) {
    StopCARD();
}

// cc: psyq-4.5
s32 _card_create2(s32 chan, char *name, s32 blocks)
{
    s32 n = 0;
    s32 k = 0;
    s32 i;
    s32 j;
    s32 ret;
    s32 prev;

    bzero(D_800EACC0, 0x80);
    ret = card_frame_read(chan, 0, D_800EACC0);
    if (ret != 0) {
        return ret;
    }
    if (D_800EACC0[0] != 'M' || D_800EACC0[1] != 'C') {
        return -2;
    }
    for (i = 0; i < 15; i++) {
        D_800EACB0[i] = 0;
        bzero(D_800EACC0, 0x80);
        ret = card_frame_read(chan, i + 1, D_800EACC0);
        if (ret != 0) {
            return ret;
        }
        memcpy(&D_800EAA80[i], D_800EACC0, 0x20);
    }
    for (i = 0; i < 15; i++) {
        if (D_800EAA80[i].state == 0x51) {
            D_800EACB0[i] = 1;
            j = i;
            while (D_800EAA80[j].next != 0xFFFF) {
                j = D_800EAA80[j].next;
                if ((u32)j >= 15) {
                    break;
                }
                D_800EACB0[j] = 1;
            }
        }
    }
    for (i = 0; i < 15; i++) {
        if (D_800EACB0[i] == 0) {
            D_800EAA80[i].state = 0xA0;
        }
    }
    for (i = 0; i < 15; i++) {
        if (D_800EAA80[i].state == 0x51 && strcmp(D_800EAA80[i].name, name) == 0) {
            printf(D_80013C14, D_800EAA80[i].name, name);
            return -3;
        }
    }
    for (i = 0; i < 15; i++) {
        D_800EACB0[i] = 0;
        if ((D_800EAA80[i].state & 0xF0) == 0xA0) {
            n++;
        }
    }
    if (n < blocks) {
        return -1;
    }
    n = 0;
    prev = 0;
    for (i = 0; i < 15; i++) {
        if ((D_800EAA80[i].state & 0xF0) == 0xA0) {
            if (n == 0) {
                D_800EAA80[i].state = 0x51;
                D_800EAA80[i].size = blocks << 13;
                strncpy(D_800EAA80[i].name, name, 0x14);
                prev = i;
                D_800EACB0[i] = 1;
            } else {
                D_800EAA80[prev].next = i;
                D_800EAA80[i].state = 0x52;
                prev = i;
                D_800EACB0[i] = 1;
            }
            n++;
            if (n >= blocks) {
                D_800EAA80[i].next = 0xFFFF;
                if (n >= 2) {
                    D_800EAA80[i].state = 0x53;
                }
                break;
            }
        }
    }
    for (i = 14; i >= 0; i--) {
        if (D_800EACB0[i] != 0) {
            bzero(D_800EACC0, 0x80);
            memcpy(D_800EACC0, &D_800EAA80[i], 0x20);
            ret = card_frame_write(chan, i + 1, D_800EACC0);
            if (ret != 0) {
                return ret;
            }
        }
    }
    do {
        _clr_card_event();
        _card_load(chan);
        ret = _get_card_event();
        if (ret == 0) {
            return 0;
        }
        _clr_card_event();
        _card_clear(chan);
        _get_card_event_x();
        k++;
    } while (k < 8);
    return ret;
}

// cc: psyq-4.5
s32 _card_format2(s32 chan)
{
    s32 k = 0;
    s32 i;
    s32 ret;

    for (i = 0; i < 15; i++) {
        bzero(D_800EACC0, 0x80);
        bzero(&D_800EAA80[i], 0x20);
        D_800EAA80[i].state = 0xA0;
        D_800EAA80[i].size = 0;
        D_800EAA80[i].next = 0xFFFF;
        memcpy(D_800EACC0, &D_800EAA80[i], 0x20);
        ret = card_frame_write(chan, i + 1, D_800EACC0);
        if (ret != 0) {
            goto end;
        }
    }
    for (i = 0; i < 20; i++) {
        D_800EAC60[i] = -1;
        bzero(D_800EACC0, 0x80);
        memcpy(D_800EACC0, &D_800EAC60[i], 4);
        ret = card_frame_write(chan, i + 0x10, D_800EACC0);
        if (ret != 0) {
            goto end;
        }
    }
    bzero(D_800EACC0, 0x80);
    D_800EACC0[0] = 'M';
    D_800EACC0[1] = 'C';
    ret = card_frame_write(chan, 0, D_800EACC0);
    if (ret != 0) {
        goto end;
    }
    do {
        _clr_card_event();
        _card_load(chan);
        ret = _get_card_event();
        if (ret == 0) {
            return 0;
        }
        _clr_card_event();
        _card_clear(chan);
        _get_card_event_x();
        k++;
    } while (k < 8);
end:
    return ret;
}

// cc: psyq-4.5
void _card_open(long val) {
    InitCARD(val);
    StartCARD();
    _bu_init();
}

// cc: psyq-4.5
void _card_start(void)
{
    s32 crit;

    crit = EnterCriticalSection();
    D_800EAA40 = OpenEvent(0xF4000001, 4, 0x1000, funcEvSpIOE);
    D_800EAA44 = OpenEvent(0xF4000001, 0x8000, 0x1000, funcEvSpError);
    D_800EAA48 = OpenEvent(0xF4000001, 0x100, 0x1000, funcEvSpTimeout);
    D_800EAA4C = OpenEvent(0xF4000001, 0x2000, 0x1000, funcEvSpNewcard);
    D_800EAA50 = OpenEvent(0xF0000011, 4, 0x1000, funcEvSpIOEx);
    D_800EAA54 = OpenEvent(0xF0000011, 0x8000, 0x1000, funcEvSpErrorx);
    D_800EAA58 = OpenEvent(0xF0000011, 0x100, 0x1000, funcEvSpTimeoutx);
    D_800EAA5C = OpenEvent(0xF0000011, 0x2000, 0x1000, funcEvSpNewcardx);
    EnableEvent(D_800EAA40);
    EnableEvent(D_800EAA44);
    EnableEvent(D_800EAA48);
    EnableEvent(D_800EAA4C);
    EnableEvent(D_800EAA50);
    EnableEvent(D_800EAA54);
    EnableEvent(D_800EAA58);
    EnableEvent(D_800EAA5C);
    _clr_card_event();
    if (crit == 1) {
        ExitCriticalSection();
    }
}

// cc: psyq-4.5
void _card_stop(void)
{
    s32 crit;

    crit = EnterCriticalSection();
    CloseEvent(D_800EAA40);
    CloseEvent(D_800EAA44);
    CloseEvent(D_800EAA48);
    CloseEvent(D_800EAA4C);
    CloseEvent(D_800EAA50);
    CloseEvent(D_800EAA54);
    CloseEvent(D_800EAA58);
    CloseEvent(D_800EAA5C);
    if (crit == 1) {
        ExitCriticalSection();
    }
}

// cc: psyq-4.5
s32 _chk_card_event(void)
{
    return D_800EAA60 + D_800EAA64 * 2 + D_800EAA68 * 4 + D_800EAA6C * 8;
}

// cc: psyq-4.5
s32 _chk_card_event_x(void)
{
    return D_800EAA70 + D_800EAA74 * 2 + D_800EAA78 * 4 + D_800EAA7C * 8;
}

// cc: psyq-4.5
void _clr_card_event(void)
{
    TestEvent(D_800EAA40);
    TestEvent(D_800EAA44);
    TestEvent(D_800EAA48);
    TestEvent(D_800EAA4C);
    TestEvent(D_800EAA50);
    TestEvent(D_800EAA54);
    TestEvent(D_800EAA58);
    TestEvent(D_800EAA5C);
    D_800EAA60 = D_800EAA64 = D_800EAA68 = D_800EAA6C = 0;
    D_800EAA70 = D_800EAA74 = D_800EAA78 = D_800EAA7C = 0;
}

// cc: psyq-4.5
s32 _get_card_event(void)
{
    s32 ret;

    do {
        ret = D_800EAA60 + D_800EAA64 * 2 + D_800EAA68 * 4 + D_800EAA6C * 8;
    } while (ret == 0);
    TestEvent(D_800EAA50);
    TestEvent(D_800EAA54);
    TestEvent(D_800EAA58);
    TestEvent(D_800EAA5C);
    D_800EAA60 = D_800EAA64 = D_800EAA68 = D_800EAA6C = 0;
    return ret >> 1;
}

// cc: psyq-4.5
s32 _get_card_event_x(void)
{
    s32 ret;

    do {
        ret = D_800EAA70 + D_800EAA74 * 2 + D_800EAA78 * 4 + D_800EAA7C * 8;
    } while (ret == 0);
    TestEvent(D_800EAA40);
    TestEvent(D_800EAA44);
    TestEvent(D_800EAA48);
    TestEvent(D_800EAA4C);
    D_800EAA70 = D_800EAA74 = D_800EAA78 = D_800EAA7C = 0;
    return ret >> 1;
}

// cc: psyq-4.5
void _make_file_discrpt(s32 chan, char *buf)
{
    memcpy(buf, D_80013BE8, 6);
    buf[2] = chan / 16 + '0';
    buf[3] = chan % 16 + '0';
}

// cc: psyq-4.5
s32 _padClrIntSio0(void)
{
    D_800B84E8->stat = ~0x80;
    while (D_800B84EC->stat & 0x80) {
        if (chkRC2wait()) {
            return 0;
        }
    }
    D_800B84EC->ctrl |= 0x10;
    return 1;
}

// cc: psyq-4.5
s32 _padIntPad(void)
{
    if (D_800B84EC->ctrl & 2) {
        D_800B84EC->ctrl = 0;
        return 0;
    }
    D_800B84F0 = 1;
    if (D_800B84D8 != 0) {
        if (D_800EAD50[0] < 150) {
            D_800EAD50[0]++;
        }
    }
    if (D_800B84DC == 0) {
        if (D_800EAD50[1] < 150) {
            D_800EAD50[1]++;
        }
    }
    if (D_800B84C0 != 0) {
        if (D_800B84D8 <= D_800B84DC) {
            D_800B84CC = 0;
            D_800B84C8 = D_800B84D8;
            if (_padInitSioMode(&D_800B84BC[D_800B84C8]) == 0) {
                D_800B8488(0xFFFF);
            }
            D_800B84D0 = 0;
            while (D_800B84C8 <= D_800B84DC) {
                func_800A594C(&D_800B84BC[D_800B84C8]);
            }
            D_800B84EC->baud = 0x88;
        }
    }
    return 0;
}

// cc: psyq-4.5
s32 _padIsVsync(void)
{
    if ((D_800B84E8->mask & 1) == 0 || (D_800B84E8->stat & 1) == 0) {
        return 0;
    }
    if (D_800B84B0 != 0) {
        D_800B84B0();
    }
    return 1;
}

// cc: psyq-4.5
s32 _padSioRW2(PadInfo *p, s32 data)
{
    s32 baud;
    s32 ret;
    s32 id;
    u32 now;

    id = *p->recv_buf;
    baud = 0x88;
    if ((id >> 4) == 8 && p->recv_len >= 9) {
        baud = 0x22;
    }
    do {
    } while (!(D_800B84EC->stat & 2));
    setRC2wait(0x190);
    ret = D_800B84EC->data;
    if (p->recv_len != 0 || (ret >> 4) != 8) {
        D_800B84EC->baud = baud;
    } else {
        D_800B84EC->baud = 0x22;
    }
    while (!(D_800B84E8->stat & 0x80)) {
        now = *(volatile u16 *)0x1F801120;
        if (now < D_800EAFE0) {
            if (*(volatile u16 *)0x1F801128 != 0) {
                now += *(volatile u16 *)0x1F801128;
            } else {
                now += 0x10000;
            }
        }
        if (*(volatile u16 *)0x1F801124 & 0x200) {
            if (now - D_800EAFE0 >= D_800EAFE4) {
                return -2;
            }
        } else {
            if ((now - D_800EAFE0) / 8 >= D_800EAFE4) {
                return -2;
            }
        }
    }
    if (p->cur_id != 8 && D_800B84CC == 2) {
        setRC2wait(0x3C);
        while (!chkRC2wait()) {
        }
    }
    D_800B84EC->data = data;
    if (D_800B84CC == 3 && ret == 0x80) {
        D_800B84E8->stat = ~0x80;
        D_800B84EC->ctrl |= 0x10;
    }
    p->send_len++;
    if (p->recv_len != 0xFF) {
        p->recv_buf[p->recv_len] = ret;
    }
    p->recv_len++;
    return ret;
}

// cc: psyq-4.5
void _padWaitRXready(void)
{
    while ((D_800B84EC->stat & 2) == 0) {
    }
}

// cc: psyq-4.5
void _putchar(s8 c)
{
    switch (c) {
    case '\n':
        _putchar('\r');
        D_800B6680 = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (D_800B6680 & 7);
        return;
    default:
        if (D_800B6691[(u8) c] & 0x97) {
            D_800B6680++;
        }
        break;
    }
    if (D_800B6684 >= 32) {
        write(1, D_800E7140, D_800B6684);
        D_800B6684 = 0;
    }
    D_800E7140[D_800B6684++] = c;
}

// cc: psyq-4.5
void _putchar_flash(void) {
    if (D_800B6684 > 0) {
        write(1, D_800E7140, D_800B6684);
        D_800B6684 = 0;
    }
}

// cc: psyq-4.5
static __inline__ void _spu_srmp_memcpy(char *dst, char *src, u32 size)
{
    while (size--) {
        *dst++ = *src++;
    }
}

// cc: psyq-4.5
static __inline__ void _spu_srmt_memcpy(char *dst, char *src, u32 size)
{
    while (size--) {
        *dst++ = *src++;
    }
}

// cc: psyq-4.5
u8 *bcopy(u8 *src, u8 *dst, s32 n)
{
    u8 *ret;

    if (src == 0) {
        return 0;
    }
    ret = src;
    while (n > 0) {
        *dst++ = *src++;
        n--;
    }
    return ret;
}

// cc: psyq-4.5
s8 *bzero(s8 *p, s32 n)
{
    s8 *ret;

    if (p == 0) {
        return 0;
    }
    ret = p;
    if (n <= 0) {
        return 0;
    }
    while (n > 0) {
        *p++ = 0;
        n--;
    }
    return ret;
}

// cc: psyq-4.5
static inline s32 card_frame_read(s32 chan, s32 blk, u8 *buf)
{
    s32 i = 0;
    s32 ret;

    bzero(buf, 0x80);
    for (; i < 8; i++) {
        _clr_card_event();
        _card_read(chan, blk, buf);
        ret = _get_card_event_x();
        if (ret == 0) {
            break;
        }
        if (ret == 4) {
            _clr_card_event();
            _card_clear(chan);
            _get_card_event_x();
        }
    }
    return ret;
}

// cc: psyq-4.5
static inline s32 card_frame_write(s32 chan, s32 blk, u8 *buf)
{
    s32 i = 0;
    u8 *p = buf;
    u8 sum = 0;
    s32 ret = 0;
    s32 c;

    for (c = 0; c < 0x7F; c++) {
        sum ^= *p++;
    }
    *p = sum;
    do {
        _clr_card_event();
        _card_write(chan, blk, buf);
        ret = _get_card_event_x();
        if (ret == 0) {
            break;
        }
        if (ret == 4) {
            _clr_card_event();
            _card_clear(chan);
            _get_card_event_x();
        }
        i++;
    } while (i < 8);
    return ret;
}

// cc: psyq-4.5
static inline int cd_get_alarm(void)
{
    /* -1 once the alarm's VSync count has passed or after 0x3C0000 polls: prints
       "CD timeout: " and "%s:(%s) Sync=%s, Ready=%s" (waiter, command name, the
       two interrupt-state names) and flushes the controller (CD_flush); else 0 */
    if (D_800E7120.time < VSync(-1) || D_800E7120.count++ > 0x3C0000)
    {
        puts(D_80013400);
        printf(D_80013410, D_800E7120.name, D_800B637C[D_800B6375],
                      D_800B63FC[D_800B6634[0]], D_800B63FC[D_800B6634[1]]);
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: psyq-4.5
static inline int cd_itob(int n)
{
    return ((n / 10) << 4) + (n % 10);
}

// cc: psyq-4.5
static inline void cd_memcpy(void *dst, void *src, u32 n)
{
    /* BIOS.OBJ's inlined result copy: nothing for a null destination */
    u8 *d = (u8 *)dst;
    u8 *s = (u8 *)src;

    if (d == 0)
    {
        return;
    }
    while (n--)
    {
        *d++ = *s++;
    }
}

// cc: psyq-4.5
static inline s32 cd_read_wait(void)
{
    /* CDREAD.OBJ's inlined wait for a pause it sent (CdReadBreak, CdRead): 1 at once when
       none is pending (state word [9]); else spin until the pause's sync callback
       (func_80092EF8) clears the flag, 0; after 120 vertical blanks give up: put the saved
       sync callback [10] back, clear the flag, -1 */
    s32 t;

    if (D_800B6730[9] == 0) {
        return 1;
    }
    t = VSync(-1);
    while (D_800B6730[9] != 0) {
        if ((u32) (VSync(-1) - t) > 120) {
            CdSyncCallback((CdlCB) D_800B6730[10]);
            D_800B6730[9] = 0;
            return -1;
        }
    }
    return 0;
}

// cc: psyq-4.5
static inline void cd_set_alarm(char *name)
{
    /* arm the timeout: 960 vertical blanks (16 s at 60 Hz) from now */
    D_800E7120.time = VSync(-1) + 960;
    D_800E7120.count = 0;
    D_800E7120.name = name;
}

// cc: psyq-4.5
static inline int dt_get_firstfile(void)
{
    struct device_table *dt;
    struct device_table *base;
    int n;

    base = *(struct device_table **)0x150;
    n = *(unsigned long *)0x154 / sizeof(struct device_table);
    for (dt = base; dt < base + n; dt++) {
        if (dt->dt_string != 0 && strcmp(dt->dt_string, (char *)D_800EA9C8) == 0) {
            D_800EA9C0 = dt->dt_firstfile;
            return 1;
        }
    }
    return 0;
}

// cc: psyq-4.5
static inline void dt_set_firstfile(int (*func)())
{
    struct device_table *dt;
    struct device_table *base;
    int n;

    base = *(struct device_table **)0x150;
    n = *(unsigned long *)0x154 / sizeof(struct device_table);
    for (dt = base; dt < base + n; dt++) {
        if (dt->dt_string != 0 && strcmp(dt->dt_string, (char *)D_800EA9C8) == 0) {
            dt->dt_firstfile = func;
            break;
        }
    }
}

// cc: psyq-4.5
void free2(u_long *p)
{
    p[-1] |= 1;
    p--;
    if (p < D_800E55C4) {
        D_800E55C4 = p;
    }
}

// cc: psyq-4.5
s32 funcEvSpError(void) {
    D_800EAA64 = 1;
    return 0;
}

// cc: psyq-4.5
s32 funcEvSpErrorx(void) {
    D_800EAA74 = 1;
    return 0;
}

// cc: psyq-4.5
s32 funcEvSpIOE(void) {
    D_800EAA60 = 1;
    return 0;
}

// cc: psyq-4.5
s32 funcEvSpIOEx(void) {
    D_800EAA70 = 1;
    return 0;
}

// cc: psyq-4.5
s32 funcEvSpNewcard(void) {
    D_800EAA6C = 1;
    return 0;
}

// cc: psyq-4.5
s32 funcEvSpNewcardx(void) {
    D_800EAA7C = 1;
    return 0;
}

// cc: psyq-4.5
s32 funcEvSpTimeout(void) {
    D_800EAA68 = 1;
    return 0;
}

// cc: psyq-4.5
s32 funcEvSpTimeoutx(void) {
    D_800EAA78 = 1;
    return 0;
}

// cc: psyq-4.5
void func_8008BC6C(char *log, RECT *r)
{
    switch (D_800B5FA0.level) {
    case 1:
        if (r->w > D_800B5FA0.w || r->w + r->x > D_800B5FA0.w || r->y > D_800B5FA0.h ||
            r->y + r->h > D_800B5FA0.h || r->w <= 0 || r->x < 0 || r->y < 0 ||
            r->h <= 0) {
            D_800B5F9C(D_80013094, log);
            D_800B5F9C(D_800130A0, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_800B5F9C(D_800130B4, log);
        D_800B5F9C(D_800130A0, r->x, r->y, r->w, r->h);
        break;
    }
}

// cc: psyq-4.5
void func_8008CC48(DR_ENV *dr_env, DRAWENV *env)
{
    DR_ENV *dr;
    int len;
    RECT rect;
    u_short w, h;

    len = 1;
    dr = dr_env;
    ((u_long *)dr)[len++] = func_8008CED8(env->clip.x, env->clip.y);
    ((u_long *)dr)[len++] = func_8008CF70(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    ((u_long *)dr)[len++] = func_8008D008(env->ofs[0], env->ofs[1]);
    ((u_long *)dr)[len++] = func_8008CEB8(env->dfe, env->dtd, env->tpage);
    ((u_long *)dr)[len++] = func_8008D024(&env->tw);
    ((u_long *)dr)[len++] = 0xE6000000;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        if (rect.w >= 0) {
            if (D_800B5FA0.w - 1 < rect.w) {
                w = D_800B5FA0.w - 1;
            } else {
                w = rect.w;
            }
        } else {
            w = 0;
        }
        rect.w = w;
        if (rect.h >= 0) {
            if (D_800B5FA0.h - 1 < rect.h) {
                h = D_800B5FA0.h - 1;
            } else {
                h = rect.h;
            }
        } else {
            h = 0;
        }
        rect.h = h;
        if (rect.x & 0x3F || rect.w & 0x3F) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            ((u_long *)dr)[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u_long *)dr)[len++] = *(u_long *)&rect.x;
            ((u_long *)dr)[len++] = *(u_long *)&rect.w;
        } else {
            ((u_long *)dr)[len++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u_long *)dr)[len++] = *(u_long *)&rect.x;
            ((u_long *)dr)[len++] = *(u_long *)&rect.w;
        }
    }
    ((P_TAG *)dr)->len = (u_char)(len - 1);
}

// cc: psyq-4.5
u_long func_8008CEB8(int dfe, int dtd, int tpage)
{
    return (dtd ? 0xE1000200 : 0xE1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}

// cc: psyq-4.5
u_long func_8008CED8(short x, short y)
{
    x = x < 0 ? 0 : (x > D_800B5FA0.w - 1 ? D_800B5FA0.w - 1 : x);
    y = y < 0 ? 0 : (y > D_800B5FA0.h - 1 ? D_800B5FA0.h - 1 : y);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

// cc: psyq-4.5
u_long func_8008CF70(short x, short y)
{
    x = x < 0 ? 0 : (x > D_800B5FA0.w - 1 ? D_800B5FA0.w - 1 : x);
    y = y < 0 ? 0 : (y > D_800B5FA0.h - 1 ? D_800B5FA0.h - 1 : y);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

// cc: psyq-4.5
u_long func_8008D008(short x, short y)
{
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

// cc: psyq-4.5
u_long func_8008D024(RECT *rect)
{
    u_long code[4];

    if (rect) {
        code[0] = (rect->x & 0xFF) >> 3;
        code[2] = (-rect->w & 0xFF) >> 3;
        code[1] = (rect->y & 0xFF) >> 3;
        code[3] = (-rect->h & 0xFF) >> 3;
        return 0xE2000000 | (code[1] << 15) | (code[0] << 10) | (code[3] << 5) | code[2];
    }
    return 0;
}

// cc: psyq-4.5
u_long func_8008D0A4(void)
{
    return *D_800B60A8;
}

// cc: psyq-4.5
int func_8008D0BC(u_long *ot, int n)
{
    *D_800B60C4 |= 0x08000000;
    *D_800B60C0 = 0;
    *D_800B60B8 = ot - 1 + n;
    *D_800B60BC = n;
    *D_800B60C0 = 0x11000002;
    set_alarm();
    while (*D_800B60C0 & 0x01000000) {
        if (func_8008E16C()) {
            return -1;
        }
    }
    return n;
}

// cc: psyq-4.5
int func_8008D19C(RECT *rect, u_long color)
{
    rect->w = rect->w < 0 ? 0 : (rect->w > D_800B5FA0.w - 1 ? D_800B5FA0.w - 1 : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > D_800B5FA0.h - 1 ? D_800B5FA0.h - 1 : rect->h);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_800E55C8[0] = ((u_long)D_800E55F0 & 0xFFFFFF) | 0x08000000;
        D_800E55C8[1] = 0xE3000000;
        D_800E55C8[2] = 0xE4FFFFFF;
        D_800E55C8[3] = 0xE5000000;
        D_800E55C8[4] = 0xE6000000;
        D_800E55C8[5] = 0xE1000000 | (*D_800B60A8 & 0x7FF) | ((color >> 31) << 10);
        D_800E55C8[6] = (color & 0xFFFFFF) | 0x60000000;
        D_800E55C8[7] = *(u_long *)&rect->x;
        D_800E55C8[8] = *(u_long *)&rect->w;
        D_800E55F0[0] = 0x03FFFFFF;
        D_800E55F0[1] = _param(3) | 0xE3000000;
        D_800E55F0[2] = _param(4) | 0xE4000000;
        D_800E55F0[3] = _param(5) | 0xE5000000;
    } else {
        D_800E55C8[0] = 0x05FFFFFF;
        D_800E55C8[1] = 0xE6000000;
        D_800E55C8[2] = 0xE1000000 | (*D_800B60A8 & 0x7FF) | ((color >> 31) << 10);
        D_800E55C8[3] = (color & 0xFFFFFF) | 0x02000000;
        D_800E55C8[4] = *(u_long *)&rect->x;
        D_800E55C8[5] = *(u_long *)&rect->w;
    }
    func_8008D900(D_800E55C8);
    return 0;
}

// cc: psyq-4.5
int func_8008D3CC(RECT *rect, u_long *data)
{
    int words;
    int blocks;
    int rest;
    int mode;

    mode = 0;
    set_alarm();
    rect->w = rect->w < 0 ? 0 : (rect->w > D_800B5FA0.w ? D_800B5FA0.w : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > D_800B5FA0.h ? D_800B5FA0.h : rect->h);
    words = (rect->w * rect->h + 1) / 2;
    if (words <= 0) {
        return -1;
    }
    rest = words % 16;
    blocks = words / 16;
    while (!(*D_800B60A8 & 0x04000000)) {
        if (func_8008E16C()) {
            return -1;
        }
    }
    *D_800B60A8 = 0x04000000;
    *D_800B60A4 = 0x01000000;
    *D_800B60A4 = mode ? 0xB0000000 : 0xA0000000;
    *D_800B60A4 = *(u_long *)&rect->x;
    *D_800B60A4 = *(u_long *)&rect->w;
    while (rest--) {
        *D_800B60A4 = *data++;
    }
    if (blocks) {
        *D_800B60A8 = 0x04000002;
        *D_800B60AC = data;
        *D_800B60B0 = (blocks << 16) | 0x10;
        *D_800B60B4 = 0x01000201;
    }
    return 0;
}

// cc: psyq-4.5
int func_8008D608(RECT *rect, u_long *data)
{
    int words;
    int blocks;
    int rest;

    set_alarm();
    rect->w = rect->w < 0 ? 0 : (rect->w > D_800B5FA0.w ? D_800B5FA0.w : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > D_800B5FA0.h ? D_800B5FA0.h : rect->h);
    words = (rect->w * rect->h + 1) / 2;
    if (words <= 0) {
        return -1;
    }
    rest = words % 16;
    blocks = words / 16;
    while (!(*D_800B60A8 & 0x04000000)) {
        if (func_8008E16C()) {
            return -1;
        }
    }
    *D_800B60A8 = 0x04000000;
    *D_800B60A4 = 0x01000000;
    *D_800B60A4 = 0xC0000000;
    *D_800B60A4 = *(u_long *)&rect->x;
    *D_800B60A4 = *(u_long *)&rect->w;
    while (!(*D_800B60A8 & 0x08000000)) {
        if (func_8008E16C()) {
            return -1;
        }
    }
    while (rest--) {
        *data++ = *D_800B60A4;
    }
    if (blocks) {
        *D_800B60A8 = 0x04000003;
        *D_800B60AC = data;
        *D_800B60B0 = (blocks << 16) | 0x10;
        *D_800B60B4 = 0x01000200;
    }
    return 0;
}

// cc: psyq-4.5
void func_8008D888(u_long word)
{
    *D_800B60A8 = word;
    D_800E5610[word >> 24] = word;
}

// cc: psyq-4.5
int func_8008D8AC(int n)
{
    return D_800E5610[n];
}

// cc: psyq-4.5
int func_8008D8C0(u_long *data, int n)
{
    int i;

    *D_800B60A8 = 0x04000000;
    for (i = n - 1; i != -1; i--) {
        *D_800B60A4 = *data++;
    }
    return 0;
}

// cc: psyq-4.5
void func_8008D900(u_long *p)
{
    *D_800B60A8 = 0x04000002;
    *D_800B60AC = p;
    *D_800B60B0 = 0;
    *D_800B60B4 = 0x01000401;
}

// cc: psyq-4.5
int func_8008D99C(int (*func)(u_long p1, u_long p2), u_long p1, int len, u_long p2)
{
    int i;

    set_alarm();
    while (((D_800B60C8 + 1) & 0x3F) == D_800B60CC) {
        if (func_8008E16C()) {
            return -1;
        }
        func_8008DC4C();
    }
    D_800B60D0 = SetIntrMask(0);
    D_800B5FA0.cb_pending = 1;
    if (D_800B5FA0.queue == 0 ||
        (D_800B60C8 == D_800B60CC && !(*D_800B60B4 & 0x01000000) && D_800B5FA0.drawsync == 0)) {
        while (!(*D_800B60A8 & 0x04000000)) {
        }
        func(p1, p2);
        SetIntrMask(D_800B60D0);
        return 0;
    }
    DMACallback(2, (Callback)func_8008DC4C);
    if (len) {
        for (i = 0; i < len / 4; i++) {
            D_800E5718[D_800B60C8].buf[i] = ((u_long *)p1)[i];
        }
        D_800E5718[D_800B60C8].p1 = (u_long)D_800E5718[D_800B60C8].buf;
    } else {
        D_800E5718[D_800B60C8].p1 = p1;
    }
    D_800E5718[D_800B60C8].p2 = p2;
    D_800E5718[D_800B60C8].func = func;
    D_800B60C8 = (D_800B60C8 + 1) & 0x3F;
    SetIntrMask(D_800B60D0);
    func_8008DC4C();
    return (D_800B60C8 - D_800B60CC) & 0x3F;
}

// cc: psyq-4.5
int func_8008DC4C(void)
{
    if (*D_800B60B4 & 0x01000000) {
        return 1;
    }
    D_800B60D4 = SetIntrMask(0);
    while (D_800B60C8 != D_800B60CC && !(*D_800B60B4 & 0x01000000)) {
        if (((D_800B60CC + 1) & 0x3F) == D_800B60C8 && D_800B5FA0.drawsync == 0) {
            DMACallback(2, 0);
        }
        while (!(*D_800B60A8 & 0x04000000)) {
        }
        D_800E5718[D_800B60CC].func(D_800E5718[D_800B60CC].p1, D_800E5718[D_800B60CC].p2);
        D_800B60CC = (D_800B60CC + 1) & 0x3F;
    }
    SetIntrMask(D_800B60D4);
    if (D_800B60C8 == D_800B60CC && !(*D_800B60B4 & 0x01000000)
        && D_800B5FA0.cb_pending && D_800B5FA0.drawsync) {
        D_800B5FA0.cb_pending = 0;
        D_800B5FA0.drawsync();
    }
    return (D_800B60C8 - D_800B60CC) & 0x3F;
}

// cc: psyq-4.5
int func_8008DEAC(int mode)
{
    D_800B60D8 = SetIntrMask(0);
    D_800B60CC = 0;
    D_800B60C8 = D_800B60CC;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_800B60B4 = 0x401;
        *D_800B60C4 |= 0x800;
        *D_800B60A8 = 0;
        func_8008E790(D_800E5610, 0, 0x100);
        func_8008E790((u_char *)D_800E5718, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_800B60B4 = 0x401;
        *D_800B60C4 |= 0x800;
        *D_800B60A8 = 0x02000000;
        *D_800B60A8 = 0x01000000;
        break;
    }
    SetIntrMask(D_800B60D8);
    return !(mode & 7) ? func_8008E2B0(mode) : 0;
}

// cc: psyq-4.5
int func_8008DFFC(int mode)
{
    int queued;

    if (mode == 0) {
        set_alarm();
        while (D_800B60C8 != D_800B60CC) {
            func_8008DC4C();
            if (func_8008E16C()) {
                return -1;
            }
        }
        while ((*D_800B60B4 & 0x01000000) || !(*D_800B60A8 & 0x04000000)) {
            if (func_8008E16C()) {
                return -1;
            }
        }
        return 0;
    }
    queued = (D_800B60C8 - D_800B60CC) & 0x3F;
    if (queued) {
        func_8008DC4C();
    }
    if ((*D_800B60B4 & 0x01000000) || !(*D_800B60A8 & 0x04000000)) {
        if (queued) {
            return queued;
        }
        return 1;
    }
    return queued;
}

// cc: psyq-4.5
int func_8008E16C(void)
{
    if (D_800B60DC < VSync(-1) || D_800B60E0[0]++ > 0xF0000) {
        *D_800B60A8;
        printf(D_80013184, (D_800B60C8 - D_800B60CC) & 0x3F, *D_800B60A8, *D_800B60B4, *D_800B60AC);
        gpu_reset(1);
        return -1;
    }
    return 0;
}

// cc: psyq-4.5
int func_8008E2B0(int mode)
{
    *D_800B60A8 = 0x10000007;
    if ((*D_800B60A4 & 0xFFFFFF) != 2) {
        *D_800B60A4 = 0xE1001000 | (*D_800B60A8 & 0x3FFF);
        *D_800B60A4;
        return 0;
    } else if (!(mode & 8)) {
        return 1;
    } else {
        *D_800B60A8 = 0x09000001;
        return 2;
    }
}

// cc: psyq-4.5
void func_8008E790(u_char *ptr, int value, int num)
{
    int i;

    for (i = num - 1; i != -1; i--) {
        *ptr++ = value;
    }
}

// cc: psyq-4.5
void func_8008EB6C(u_short x, u_short y, u_short intmode, u_short dith, u_short varmmode)
{
    ResetGraph(((intmode >> 4) & 3) == 3 ? 3 : 0);
    D_800E6F50.ofs[0] = D_800E6F50.ofs[1] = 0;
    D_800E6F50.tw.x = D_800E6F50.tw.y = D_800E6F50.tw.w = D_800E6F50.tw.h = 0;
    D_800E6F50.tpage = 0;
    D_800E6F50.dtd = dith;
    D_800E6F50.dfe = 0;
    D_800E6F50.isbg = 0;
    PutDrawEnv(&D_800E6F50);
    (&D_800E6FB0.disp)->x = (0), (&D_800E6FB0.disp)->y = (0), (&D_800E6FB0.disp)->w = (x), (&D_800E6FB0.disp)->h = (y);
    (&D_800E6FB0.screen)->x = (0), (&D_800E6FB0.screen)->y = (0), (&D_800E6FB0.screen)->w = (0), (&D_800E6FB0.screen)->h = (0);
    if (GetVideoMode() == 1) {
        D_800E6FB0.screen.y = 0x18;
        D_800E6FB0.pad0 = 1;
    }
    D_800E6FB0.isinter = intmode & 1;
    D_800E6FD6 = intmode & 4;
    D_800E6FB0.isrgb24 = varmmode;
    PutDispEnv(&D_800E6FB0);
}

// cc: psyq-4.5
void func_8008ECF0(u_short x, u_short y)
{
    D_800E6FD8 = x;
    D_800E6FDC = y;
    D_800E7050.m[2][2] = D_800E7050.m[1][1] = D_800E7050.m[0][0] = 4096;
    D_800E7050.m[0][1] = D_800E7050.m[0][2] = 0;
    D_800E7050.m[1][0] = D_800E7050.m[1][2] = 0;
    D_800E7050.m[2][0] = D_800E7050.m[2][1] = 0;
    D_800E7050.t[0] = D_800E7050.t[1] = D_800E7050.t[2] = 0;
    D_800E7090 = D_800E7050;
    D_800E6FF0 = D_800E7050;
    D_800E6FF0.m[0][0] = D_800E6FF0.m[1][1] = D_800E6FF0.m[2][2] = 0;
    D_800E7010 = D_800E6FF0;
    D_800E7090.m[1][1] = 4096 * 4 * D_800E6FDC / D_800E6FD8 / 3;
    D_800E6F40[0] = 0;
    D_800E6F40[1] = 0;
    D_800E6F44[0] = 0;
    D_800E6F44[1] = 0;
    D_800E6F48->offx = D_800E6F48->offy = 0;
    D_800E6FC8->x = D_800E6FC8->y = 0;
    D_800E6FC8->w = D_800E6FD8;
    D_800E6FC8->h = D_800E6FDC;
    (((P_TAG *)(&D_800E6F18[0]))->len = (u_char)(3));
    (((P_TAG *)(&D_800E6F18[0]))->code = (u_char)(2));
    (((P_TAG *)(&D_800E6F18[1]))->len = (u_char)(3));
    (((P_TAG *)(&D_800E6F18[1]))->code = (u_char)(2));
    D_800E6FD0 = 1;
}

// cc: psyq-4.5
void func_8008FAB0(MATRIX *m)
{
    D_800E7010 = *m;
    SetColorMatrix((const int *) m);
}

// cc: psyq-4.5
void func_8008FB14(MATRIX *m)
{
    *m = D_800E7010;
}

// cc: psyq-4.5
s32 func_80090388(void)
{
    if (CD_init()) {
        return 0;
    }
    if (CD_initvol()) {
        return 0;
    }
    return 1;
}

// cc: psyq-4.5
void func_800903EC(u_char intr, u_char *result)
{
    DeliverEvent(0xF0000003, 0x40);
}

// cc: psyq-4.5
void func_80090414(u_char intr, u_char *result)
{
    DeliverEvent(0xF0000003, 0x40);
}

// cc: psyq-4.5
s32 func_80090A68(void)
{
    volatile u8 intr;
    volatile u8 result[8];
    s32 i;
    s32 j;
    s32 err;

    *D_800B661C = 1;
    intr = *D_800B6628 & 7;
    err = 0;
    if (intr == 0)
    {
        return 0;
    }
    while (intr != (*D_800B6628 & 7))
    {
        intr = *D_800B6628 & 7;
    }
    for (i = 0; i < 8; i++)
    {
        if (!(*D_800B661C & 0x20))
        {
            break;
        }
        result[i] = *D_800B6620;
    }
    for (j = i; j < 8; j++)
    {
        result[j] = 0;
    }
    *D_800B661C = 1;
    *D_800B6628 = 7;
    *D_800B6624 = 7;
    if ((intr != 3) || (D_800B651C[D_800B6375] != 0))
    {
        if (!(D_800B6364 & 0x10) && (result[0] & 0x10))
        {
            D_800B636C++;
        }
        D_800B6364 = result[0];
        D_800B6368 = result[1];
        err = D_800B6364 & 0x1D;
    }
    if ((intr == 5) && (D_800B6360 >= 3))
    {
        printf(D_8001342C);
        if (D_800B6360 >= 3)
        {
            printf(D_80013438, D_800B637C[D_800B6375], D_800B6364,
                          D_800B6368);
        }
    }
    switch (intr)
    {
    case 3:
        if (err)
        {
            D_800B6634[0] = 5;
            cd_memcpy(D_800E7108, result, 8);
            return 2;
        }
        if (D_800B641C[D_800B6375])
        {
            D_800B6634[0] = 3;
            cd_memcpy(D_800E7108, result, 8);
            return 1;
        }
        D_800B6634[0] = 2;
        cd_memcpy(D_800E7108, result, 8);
        return 2;
    case 2:
        D_800B6634[0] = err ? 5 : 2;
        cd_memcpy(D_800E7108, result, 8);
        return 2;
    case 1:
        if (err && (i == 1))
        {
            err = 0;
        }
        D_800B6634[1] = err ? 5 : 1;
        cd_memcpy(D_800E7110, result, 8);
        *D_800B661C = 0;
        *D_800B6628 = 0;
        return 4;
    case 4:
        D_800B6634[1] = D_800B6634[2] = 4;
        cd_memcpy(D_800E7118, result, 8);
        cd_memcpy(D_800E7110, result, 8);
        return 4;
    case 5:
        D_800B6634[0] = D_800B6634[1] = 5;
        cd_memcpy(D_800E7108, result, 8);
        cd_memcpy(D_800E7110, result, 8);
        return 6;
    default:
        puts(D_80013454);
        printf(D_80013468, intr);
        return 0;
    }
}

// cc: psyq-4.5
void func_800920F8(void)
{
    int intr;
    u8 reg;

    reg = *D_800B661C & 3;
    while (1)
    {
        intr = func_80090A68();
        if (intr == 0)
        {
            break;
        }
        if ((intr & 4) && D_800B635C != 0)
        {
            D_800B635C(D_800B6634[1], D_800E7110);
        }
        if ((intr & 2) && D_800B6358 != 0)
        {
            D_800B6358(D_800B6634[0], D_800E7108);
        }
    }
    *D_800B661C = reg;
}

// cc: psyq-4.5
s32 func_80092AC4(s32 arg0, char *arg1)
{
    s32 i;

    for (i = 0; i < 128; i++) {
        if (D_800E7760[i].parent == 0) {
            return -1;
        }
        if (D_800E7760[i].parent != arg0) {
            continue;
        }
        if (strcmp(arg1, D_800E7760[i].name) == 0) {
            return i + 1;
        }
    }
    return -1;
}

// cc: psyq-4.5
void func_80092EF8(void)
{
    CdSyncCallback((CdlCB) D_800B6730[10]);
    D_800B6730[9] = 0;
}

// cc: psyq-4.5
void func_80092F2C(u8 intr, u8 *result)
{
    s32 pos[3];

    D_800B6730[13] = (s32) result;
    if (intr == 1) {
        if (D_800B6730[5] > 0) {
            if (D_800B6730[4] == 0x200) {
                if (D_800B62C4 & 1) {
                    CdDataCallback(0);
                    CdGetSector2(pos, 3);
                    CdDataSync(0);
                    CdDataCallback(func_800931A0);
                } else {
                    CdGetSector(pos, 3);
                }
                if (CdPosToInt(pos) != D_800B6730[8]) {
                    puts(D_80013724);
                    D_800B6730[5] = -1;
                }
            }
            if (D_800B62C4 & 1) {
                CdGetSector2(D_800B6730[2], D_800B6730[4]);
            } else {
                CdGetSector(D_800B6730[2], D_800B6730[4]);
                D_800B6730[2] += D_800B6730[4] * 4;
                D_800B6730[5]--;
                D_800B6730[8]++;
            }
        }
    } else {
        D_800B6730[5] = -1;
    }
    D_800B6730[6] = VSync(-1);
    if (D_800B6730[5] < 0) {
        func_80093270(1);
    }
    if (VSync(-1) > D_800B6730[7] + 1200) {
        D_800B6730[5] = -1;
    }
    if (D_800B6730[5] != 0 && VSync(-1) <= D_800B6730[7] + 1200) {
        return;
    }
    CdReadyCallback((CdlCB) D_800B6730[11]);
    if (D_800B62C4 & 1) {
        CdDataCallback((Callback) D_800B6730[12]);
    }
    CdSyncCallback((CdlCB) func_80092EF8);
    CdControlF(9, 0);
    D_800B6730[9] = 1;
    if (D_800B62C0 != 0) {
        D_800B62C0(D_800B6730[5] == 0 ? 2 : 5, result);
    }
}

// cc: psyq-4.5
void func_800931A0(void)
{
  D_800B6730[2] = (s32) (D_800B6730[2] + (D_800B6730[4] * 4));
  D_800B6730[5] = (s32) (D_800B6730[5] - 1);
  D_800B6730[8] = (s32) (D_800B6730[8] + 1);
  if (D_800B6730[5] == 0)
  {
    CdReadyCallback((CdlCB) D_800B6730[11]);
    if (D_800B62C4 & 1)
    {
      CdDataCallback((Callback) D_800B6730[12]);
    }
    CdSyncCallback((CdlCB) func_80092EF8);
    CdControlF(9, 0);
    D_800B6730[9] = 1;
    if (D_800B62C0 != 0)
    {
      D_800B62C0(2, (u_char *) D_800B6730[13]);
    }
  }
}

// cc: psyq-4.5
int func_80093270(int retry)
{
    u8 mode;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (D_800B62C4 & 1) {
        CdDataCallback(0);
    }
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts(D_8001373C);
        }
        CdControlF(1, 0);
        D_800B6730[7] = VSync(-1);
        D_800B6730[5] = -1;
        return D_800B6730[5];
    }
    if (retry) {
        puts(D_80013754);
        CdControl(9, 0, 0);
        if (CdControl(2, (s8 *) CdLastPos(), 0) == 0) {
            return D_800B6730[5] = -1;
        }
    }
    CdFlush();
    mode = D_800B6730[3];
    if (mode != CdMode() || retry) {
        if (CdControl(0xE, (s8 *) &mode, 0) == 0) {
            return D_800B6730[5] = -1;
        }
    }
    D_800B6730[8] = CdPosToInt(CdLastPos());
    CdReadyCallback(func_80092F2C);
    if (D_800B62C4 & 1) {
        CdDataCallback(func_800931A0);
    }
    D_800B6730[2] = D_800B6730[1];
    CdControlF(6, 0);
    D_800B6730[5] = D_800B6730[0];
    D_800B6730[6] = VSync(-1);
    return D_800B6730[5];
}

// cc: psyq-4.5
void func_8009394C(void) {
    StCdInterrupt();
}

// cc: psyq-4.5
void func_80094644(u32 *dst, u32 *src, u32 num, u32 mode)
{
    u32 i;

    for (i = 0; i < num; i++) {
        *dst++ = *src++;
    }
}

// cc: psyq-4.5
void func_80094670(s32 ch, u32 *madr, s32 blocks, s32 size, u32 chcr, u8 mode, s32 unused)
{
    volatile u32 dummy;
    s32 i;
    volatile u32 *p;
    u8 b;
    u32 n;
    u32 m;

    i = 0;
    while (*(volatile u32 *)(0x1F801088 + (ch << 4)) & 0x01000000) {
        if (i == 0x10000) {
            printf(D_80013774, *(volatile u32 *)(0x1F801088 + (ch << 4)));
            break;
        }
        i++;
    }
    if (mode == 1) {
        b = ((volatile u8 *)D_800B67FC)[2];
        b |= 1 << ch;
        ((volatile u8 *)D_800B67FC)[2] = b;
        dummy = *D_800B67FC;
    } else {
        b = ((volatile u8 *)D_800B67FC)[2];
        b &= ~(1 << ch);
        ((volatile u8 *)D_800B67FC)[2] = b;
        dummy = *D_800B67FC;
    }
    n = ch << 2;
    n += 3;
    m = 1;
    m <<= n;
    n = *D_800B67F8;
    n |= m;
    *D_800B67F8 = n;
    p = (volatile u32 *)((ch << 4) + 0x1F801080);
    *p++ = (u32)madr;
    *p++ = (blocks << 16) | size;
    while (!(*D_800B67E0 & 0x40)) {
    }
    *p = chcr;
    dummy = *p;
}

// cc: psyq-4.5
void func_80094B20(s32 count, s32 max)
{
    volatile s32 timeout = max << 15;

    while (D_800B7970 < count) {
        if (--timeout == -1) {
            puts(D_80013794);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

// cc: psyq-4.5
IntrEnv *func_80094D6C(void)
{
    if (D_800B68A8.interruptsInitialized) {
        return 0;
    }
    *D_800B7934 = *D_800B7938 = 0;
    *D_800B793C = 0x33333333;
    func_80095274(&D_800B68A8, sizeof(D_800B68A8) / sizeof(s32));
    if (setjmp(D_800B68A8.buf) != 0) {
        func_80094E44();
    }
    D_800B68A8.buf[1] = (s32)&D_800B68A8.stack[1004];
    HookEntryInt(D_800B68A8.buf);
    D_800B68A8.interruptsInitialized = 1;
    D_800B7930->VSyncCallbacks = startIntrVSync();
    D_800B7930->DMACallback = (void *(*)())startIntrDMA();
    _96_remove();
    ExitCriticalSection();
    return &D_800B68A8;
}

// cc: psyq-4.5
void func_80094E44(void)
{
    s32 i;
    u16 mask;

    if (!D_800B68A8.interruptsInitialized) {
        printf(D_800137D8, *D_800B7934);
        ReturnFromException();
    }
    D_800B68A8.inInterrupt = 1;
    while ((mask = (D_800B68A8.enabledInterruptsMask & *D_800B7934) & *D_800B7938) != 0) {
        for (i = 0; mask && i < 11; ++i, mask >>= 1) {
            if (mask & 1) {
                *D_800B7934 = ~(1 << i);
                if (D_800B68A8.handlers[i] != 0) {
                    D_800B68A8.handlers[i]();
                }
            }
        }
    }
    if (*D_800B7934 & *D_800B7938) {
        if (D_800B7940++ > 0x800) {
            printf(D_800137F4, *D_800B7934, *D_800B7938);
            D_800B7940 = 0;
            *D_800B7934 = 0;
        }
    } else {
        D_800B7940 = 0;
    }
    D_800B68A8.inInterrupt = 0;
    ReturnFromException();
}

// cc: psyq-4.5
IntrHandler func_80095014(s32 irq, IntrHandler handler)
{
    IntrHandler prev;
    s32 mask;

    prev = D_800B68A8.handlers[irq];
    if (handler != prev && D_800B68A8.interruptsInitialized) {
        mask = *D_800B7938;
        *D_800B7938 = 0;
        if (handler != 0) {
            D_800B68A8.handlers[irq] = handler;
            mask |= 1 << irq;
            D_800B68A8.enabledInterruptsMask |= 1 << irq;
        } else {
            D_800B68A8.handlers[irq] = 0;
            mask &= ~(1 << irq);
            D_800B68A8.enabledInterruptsMask &= ~(1 << irq);
        }
        if (irq == 0) {
            ChangeClearPAD(handler == 0);
            ChangeClearRCnt(3, handler == 0);
        }
        if (irq == 4) {
            ChangeClearRCnt(0, handler == 0);
        }
        if (irq == 5) {
            ChangeClearRCnt(1, handler == 0);
        }
        if (irq == 6) {
            ChangeClearRCnt(2, handler == 0);
        }
        *D_800B7938 = mask;
    }
    return prev;
}

// cc: psyq-4.5
IntrEnv *func_8009515C(void)
{
    if (!D_800B68A8.interruptsInitialized) {
        return 0;
    }
    EnterCriticalSection();
    D_800B68A8.savedMask = *D_800B7938;
    D_800B68A8.savedPcr = *D_800B793C;
    *D_800B7934 = *D_800B7938 = 0;
    *D_800B793C &= 0x77777777;
    ResetEntryInt();
    D_800B68A8.interruptsInitialized = 0;
    return &D_800B68A8;
}

// cc: psyq-4.5
IntrEnv *func_800951FC(void)
{
    if (D_800B68A8.interruptsInitialized) {
        return 0;
    }
    HookEntryInt(D_800B68A8.buf);
    D_800B68A8.interruptsInitialized = 1;
    *D_800B7938 = D_800B68A8.savedMask;
    *D_800B793C = D_800B68A8.savedPcr;
    ExitCriticalSection();
    return &D_800B68A8;
}

// cc: psyq-4.5
void func_80095274(void *ptr, u32 size)
{
    s32 *word = (s32 *)ptr;
    s32 left;

    for (left = size - 1; left != -1; left--) {
        *word++ = 0;
    }
}

// cc: psyq-4.5
void func_800953C0(void)
{
    int i;

    D_800B7970++;
    for (i = 0; i < 8; i++) {
        if (D_800B7950[i] != 0) {
            D_800B7950[i]();
        }
    }
}

// cc: psyq-4.5
void func_80095458(s32 *ptr, s32 size)
{
    s32 i;

    for (i = size - 1; i != -1; i--) {
        *ptr++ = 0;
    }
}

// cc: psyq-4.5
void func_800954D4(void)
{
    u32 mask;
    int i;

    while ((mask = (*D_800B7980 >> 24) & 0x7f) != 0) {
        for (i = 0; mask != 0 && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_800B7980 &= (0xffffff | (1 << (i + 24)));
                if (D_800B7984[i] != 0) {
                    D_800B7984[i]();
                }
            }
        }
    }

    if ((*D_800B7980 & 0xFF000000) == 0x80000000 || *D_800B7980 & 0x8000) {
        printf(D_80013814, *D_800B7980);
        for (i = 0; i < 7; i++) {
            printf(D_80013830, i, D_800B79A4[4 * i]);
        }
    }
}

// cc: psyq-4.5
Callback func_80095654(int index, Callback callback)
{
    Callback prev = D_800B7984[index];

    if (callback != prev) {
        if (callback != 0) {
            D_800B7984[index] = callback;
            *D_800B7980 = (*D_800B7980 & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            D_800B7984[index] = 0;
            *D_800B7980 = ((*D_800B7980 & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}

// cc: psyq-4.5
void func_80095700(s32 *ptr, s32 size)
{
    s32 i;

    for (i = size - 1; i != -1; i--) {
        *ptr++ = 0;
    }
}

// cc: psyq-4.5
void func_80095758(s16 seq_sep_num)
{
    s32 seq_num;

    _SsVmSetSeqVol(seq_sep_num, 0, 0, 1);
    _SsVmSeqKeyOff(seq_sep_num);
    D_800E9620 &= ~(1 << seq_sep_num);
    for (seq_num = 0; seq_num < D_800E9EAA; seq_num++) {
        D_800E9628[seq_sep_num][seq_num].flags = 0;
        D_800E9628[seq_sep_num][seq_num].next_seq = -1;
        D_800E9628[seq_sep_num][seq_num].next_sep = 0;
        D_800E9628[seq_sep_num][seq_num].cres_vol = 0;
        AS(u16, D_800E9628[seq_sep_num][seq_num].cres_done) = 0;
        D_800E9628[seq_sep_num][seq_num].cres_time = 0;
        D_800E9628[seq_sep_num][seq_num].cres_tick = 0;
        D_800E9628[seq_sep_num][seq_num].unk_4c = 0;
        D_800E9628[seq_sep_num][seq_num].tempo_goal = 0;
        D_800E9628[seq_sep_num][seq_num].tempo_count = 0;
        D_800E9628[seq_sep_num][seq_num].unk_a4 = 0;
        D_800E9628[seq_sep_num][seq_num].tempo_step = 0;
        D_800E9628[seq_sep_num][seq_num].voll = 127;
        D_800E9628[seq_sep_num][seq_num].volr = 127;
    }
}

// cc: psyq-4.5
void func_80098138(s32 use_vsync)
{
    u16 rcnt_target;
    s32 wait;
    u32 rcnt_spec;

    wait = 999;
    do {
        wait--;
    } while (wait >= 0);
    D_800B79F0.vsync_tick = 0;
    D_800B79F0.alarm_tick = 6;
    D_800B79F0.half_tick = 0;
    D_800B79F0.vsync_cb = 0;
    rcnt_spec = 0xF2000002;
    rcnt_target = 17640;
    switch (D_800B79F0.tick_mode) {
    case 0:
        D_800B79F0.alarm_tick = 127;
        return;
    case 5:
        D_800B79F0.alarm_tick = 0;
        if (use_vsync == 0) {
            D_800B79F0.vsync_tick = 1;
        } else {
            rcnt_spec = 0xF2000003;
            rcnt_target = 1;
        }
        break;
    case 3:
        rcnt_target = 35280;
        break;
    case 2:
        break;
    default:
        if (D_800B79F0.manual_tick) {
            return;
        }
        if (D_800B79F0.tick_mode < 70) {
            rcnt_target = 2116800 / D_800B79F0.tick_mode;
            D_800B79F0.half_tick++;
        } else {
            rcnt_target = 4233600 / D_800B79F0.tick_mode;
        }
        break;
    }

    if (D_800B79F0.vsync_tick) {
        EnterCriticalSection();
        VSyncCallback(D_800B79F0.tick_cb);
    } else {
        EnterCriticalSection();
        ResetRCnt(rcnt_spec);
        SetRCnt(rcnt_spec, rcnt_target, 0x1000);
        if (D_800B79F0.alarm_tick == 0) {
            D_800B79F0.vsync_cb = InterruptCallback(0, 0);
            InterruptCallback(D_800B79F0.alarm_tick, func_800983A8);
        } else if (D_800B79F0.half_tick == 0) {
            InterruptCallback(D_800B79F0.alarm_tick, D_800B79F0.tick_cb);
        } else {
            InterruptCallback(D_800B79F0.alarm_tick, func_800983F4);
        }
    }
    ExitCriticalSection();
}

// cc: psyq-4.5
void func_800983A8(void)
{
    if (D_800B79F0.vsync_cb != 0) {
        D_800B79F0.vsync_cb();
    }
    D_800B79F0.tick_cb();
}

// cc: psyq-4.5
void func_800983F4(void) {
    if (D_800B7A04 == 0) {
        D_800B7A04 = 1;
        return;
    }
    D_800B7A04 = 0;
    D_800B79F0.tick_cb();
}

// cc: psyq-4.5
s32 func_8009D71C(s32 size, s32 arg1, s16 vabId)
{
    s32 addr;

    addr = SpuMalloc(size);
    if (addr == -1) {
        D_800EA710[vabId] = 0;
        _spu_setInTransfer(0);
        D_800EA768--;
        return -1;
    }
    return addr;
}

// cc: psyq-4.5
s32 func_8009D7F0(s32 size, s32 sbaddr, s16 vabId)
{
    return sbaddr;
}

// cc: psyq-4.5
void func_8009E0F8(u8 *addr, u32 size)
{
    u16 spustat;
    s32 num_to_trans;
    u16 *cur_pos;
    s32 i;
    u32 n;
    u16 cnt;

    cur_pos = (u16 *)addr;
    spustat = D_800B7BB0->rxx.spustat & 0x7FF;
    D_800B7BB0->rxx.trans_addr = D_800B7BC8;
    _spu_Fw1ts();
    while (size != 0) {
        num_to_trans = (size > 0x40) ? 0x40 : size;
        for (i = 0; i < num_to_trans; i += 2) {
            D_800B7BB0->rxx.trans_fifo = *cur_pos++;
        }
        cnt = D_800B7BB0->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x10;
        D_800B7BB0->rxx.spucnt = cnt;
        _spu_Fw1ts();
        n = 0;
        while (D_800B7BB0->rxx.spustat & 0x400) {
            if (++n > 0xF00) {
                printf(D_800138D4, D_800138F4);
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        size -= num_to_trans;
    }
    cnt = D_800B7BB0->rxx.spucnt;
    cnt &= ~0x30;
    D_800B7BB0->rxx.spucnt = cnt;
    n = 0;
    while ((D_800B7BB0->rxx.spustat & 0x7FF) != spustat) {
        if (++n > 0xF00) {
            printf(D_800138D4, D_80013908);
            break;
        }
    }
}

// cc: psyq-4.5
void func_8009E900(void) {
    *D_800B7BC4 = (*D_800B7BC4 & 0xF0FFFFFF) | 0x20000000;
}

// cc: psyq-4.5
void func_8009E928(void) {
    *D_800B7BC4 = (*D_800B7BC4 & 0xF0FFFFFF) | 0x22000000;
}

// cc: psyq-4.5
s32 func_800A135C(void)
{
    EnterCriticalSection();
    pad_set_vsync();
    SysDeqIntRP(1, &D_800EA8E0);
    SysEnqIntRP(1, &D_800EA8E0);
    ExitCriticalSection();
    return 1;
}

// cc: psyq-4.5
s32 func_800A1A10(s32 *state)
{
    switch (*state) {
    case 0:
        D_800EA934 = 0;
        D_800EA930 = 0;
        *state = 10;
        D_800B8450 = D_800EA960.frames[D_800EA960.chan >> 4];
        D_800EA960.frames[D_800EA960.chan >> 4] = 0;
    case 10:
        _clr_card_event();
        _card_info(D_800EA960.chan);
        (*state)++;
        break;
    case 11:
        if (_chk_card_event() == 0)
            return 0;
        D_800EA934 = _get_card_event();
        D_800B8454 = D_800EA960.new_card[D_800EA960.chan >> 4];
        switch (D_800EA934) {
        case 4:
            if (D_800B8454 == 0 && D_800B8450 < 0x80) {
                _clr_card_event();
                _card_clear(D_800EA960.chan);
                *state = 21;
                break;
            }
            D_800EA960.new_card[D_800EA960.chan >> 4] = 1;
            D_800EA960.rslt = func_800A34BC(D_800EA934);
            return 1;
        case 0:
            if (!(AS(volatile u32, D_800EA960.mask) & (1 << D_800EA960.chan)))
                D_800EA934 = 4;
            D_800EA960.new_card[D_800EA960.chan >> 4] = 0;
            D_800EA960.rslt = func_800A34BC(D_800EA934);
            return 1;
        case 2:
            if (++D_800EA930 < 3) {
                *state = 10;
                break;
            }
            D_800EA960.new_card[D_800EA960.chan >> 4] = 1;
            D_800EA960.rslt = func_800A34BC(2);
            return 1;
        case 1:
            if (++D_800EA930 < 0x11) {
                *state = 10;
                break;
            }
            D_800EA960.rslt = func_800A34BC(1);
            D_800EA960.new_card[D_800EA960.chan >> 4] = 0;
            return 1;
        default:
            D_800EA960.rslt = func_800A34BC(D_800EA934);
            D_800EA960.new_card[D_800EA960.chan >> 4] = 0;
            return 1;
        }
        break;
    case 21:
        if (_chk_card_event_x() == 0)
            return 0;
        _get_card_event_x();
        *state = 0;
        break;
    default:
        printf(D_8001398C);
        break;
    }
    return 0;
}

// cc: psyq-4.5
s32 func_800A1D94(s32 *state)
{
    s32 ev;

    switch (*state) {
    case 0:
        D_800EA93C = 0;
        D_800EA940 = 0;
        D_800EA938 = 0;
        D_800EA948 = 0;
        D_800EA944 = 0;
        (*state)++;
    case 1:
        UserFuncOpen(func_800A1A10);
        *state = 10;
        break;
    case 10:
        switch (D_800EA960.rslt) {
        case 3:
            D_800EA948 = 1;
            D_800EA960.mask |= 1 << D_800EA960.chan;
            _clr_card_event();
            _card_clear(D_800EA960.chan);
            *state = 21;
            break;
        case 0:
            *state = 30;
            break;
        case 1:
        default:
            return 1;
        }
        break;
    case 21:
        if (_chk_card_event_x() == 0) {
            break;
        }
        _get_card_event_x();
        *state = 30;
    case 30:
        _clr_card_event();
        _card_load(D_800EA960.chan);
        (*state)++;
        break;
    case 31:
        if (_chk_card_event() == 0) {
            return 0;
        }
        ev = _get_card_event();
        D_800EA944 = ev;
        switch (ev) {
        case 0:
            D_800EA960.rslt = D_800EA948 ? 3 : 0;
            return 1;
        case 4:
            _clr_card_event();
            _card_info(D_800EA960.chan);
            *state = 50;
            break;
        case 2:
            *state = 1;
            break;
        case 1:
            if (++D_800EA93C < 17) {
                *state = 30;
                break;
            }
        default:
            D_800EA960.rslt = func_800A34BC(D_800EA944);
            return 1;
        }
        break;
    case 50:
        if (_chk_card_event() == 0) {
            return 0;
        }
        ev = _get_card_event();
        D_800EA944 = ev;
        if (ev == 0) {
            D_800EA960.rslt = 4;
            return 1;
        }
        *state = 1;
        break;
    }
    return 0;
}

// cc: psyq-4.5
s32 func_800A22C0(s32 *step)
{
    s32 ev;

    switch (*step) {
    case 0:
        D_800B8458 = 0;
        *step = 10;
    case 10:
        while (lseek(D_800EA960.fd, D_800EA960.ofs, 0) != D_800EA960.ofs) {
        }
        _clr_card_event();
        while (read(D_800EA960.fd, D_800EA960.adrs, D_800EA960.bytes) != 0) {
        }
        *step = 30;
        break;
    case 30:
        if (_chk_card_event() == 0) {
            break;
        }
        ev = _get_card_event();
        if (ev != 0) {
            if (++D_800B8458 < 4) {
                *step = 10;
                break;
            }
            D_800EA960.rslt = func_800A34BC(ev);
        } else {
            D_800EA960.rslt = func_800A34BC(0);
        }
        return 1;
    }
    return 0;
}

// cc: psyq-4.5
s32 func_800A24B4(s32 *step)
{
    s32 ev;

    switch (*step) {
    case 0:
        D_800B845C = 0;
        *step = 10;
        break;
    case 30:
        if (_chk_card_event() == 0) {
            break;
        }
        ev = _get_card_event();
        if (ev != 0) {
            if (++D_800B845C < 4) {
                *step = 10;
                break;
            }
            D_800EA960.rslt = func_800A34BC(ev);
        } else {
            D_800EA960.rslt = func_800A34BC(0);
        }
        return 1;
    case 10:
        while (lseek(D_800EA960.fd, D_800EA960.ofs, 0) != D_800EA960.ofs) {
        }
        _clr_card_event();
        while (write(D_800EA960.fd, D_800EA960.adrs, D_800EA960.bytes) != 0) {
        }
        *step = 30;
        break;
    }
    return 0;
}

// cc: psyq-4.5
s32 func_800A2708(s32 *step)
{
    switch (*step) {
    case 0:
        D_800B8460 = 0;
        UserFuncOpen(func_800A1A10);
        *step = 10;
        break;
    case 10:
        if (D_800EA960.rslt != 0) {
            return 1;
        }
        D_800EA960.fd = open(D_800EA960.file, 0x8001);
        if (D_800EA960.fd < 0) {
            D_800EA960.rslt = 5;
            return 1;
        }
    case 11:
        *step = 20;
        UserFuncOpen(func_800A22C0);
        break;
    case 20:
        if (D_800EA960.rslt == 3) {
            _clr_card_event();
            _card_clear(D_800EA960.chan);
            *step = 22;
            break;
        }
        close(D_800EA960.fd);
        D_800EA960.fd = -1;
        return 1;
    case 22:
        if (_chk_card_event_x() == 0) {
            break;
        }
        _get_card_event_x();
        *step = 11;
        break;
    }
    return 0;
}

// cc: psyq-4.5
s32 func_800A2960(s32 *step)
{
    switch (*step) {
    case 0:
        D_800B8464 = 0;
        UserFuncOpen(func_800A1A10);
        *step = 10;
        break;
    case 10:
        if (D_800EA960.rslt != 0) {
            return 1;
        }
        D_800EA960.fd = open(D_800EA960.file, 0x8001);
        if (D_800EA960.fd < 0) {
            D_800EA960.rslt = 5;
            return 1;
        }
    case 11:
        *step = 20;
        UserFuncOpen(func_800A24B4);
        break;
    case 20:
        if (D_800EA960.rslt == 3) {
            _clr_card_event();
            _card_clear(D_800EA960.chan);
            *step = 22;
            break;
        }
        close(D_800EA960.fd);
        D_800EA960.fd = -1;
        return 1;
    case 22:
        if (_chk_card_event_x() == 0) {
            break;
        }
        _get_card_event_x();
        *step = 11;
        break;
    }
    return 0;
}

// cc: psyq-4.5
s32 func_800A34BC(s32 rslt)
{
    s32 ret;

    ret = 0;
    switch (rslt) {
    case 0:
        break;
    case 2:
        ret = 1;
        break;
    case 4:
        ret = 3;
        break;
    case 1:
        ret = 2;
        break;
    default:
        ret = rslt | 0x8000;
        break;
    }
    return ret;
}

// cc: psyq-4.5
void func_800A3510(void)
{
    if (UserFuncComplete() == 0) {
        UserFuncExecute();
        if (UserFuncComplete() != 0) {
            D_800EA960.done = 1;
            D_800EA950[0] = D_800EA960.cmd;
            D_800EA950[1] = D_800EA960.rslt;
            D_800EA960.cmd = 0;
            D_800EA960.rslt = 0;
            if (D_800EA960.func != 0) {
                D_800EA960.func(D_800EA950[0], D_800EA950[1]);
            }
        }
    }
    D_800EA960.frames[0]++;
    D_800EA960.frames[1]++;
}

// cc: psyq-4.5
int func_800A37D4(struct iob *io, int arg1, int arg2)
{
    if (io->i_flgs == 0) {
        io->i_flgs = 1;
    }
    dt_set_firstfile(D_800EA9C0);
    return (*D_800EA9C0)(io, arg1, arg2);
}

// cc: psyq-4.5
void func_800A594C(PadInfo *p)
{
    s32 ret = D_800B8510[D_800B84CC++](p);

    if (ret >= 0) {
        if (D_800B84CC != 0) {
            if (D_800B84CC != 3 || *p->recv_buf != 0x80) {
                setRC2wait(0x3C);
                if (_padClrIntSio0() == 0) {
                    D_800B8488(-3);
                }
            }
        }
        if (D_800B84CC >= 5) {
            D_800B84CC--;
        }
    } else {
        D_800B8488(ret);
    }
}

// cc: psyq-4.5
void func_800A63A4(PadInfo *p)
{
    switch (p->seq) {
    case 2:
        func_800A6B10(p, p->index);
        break;
    case 3:
        func_800A6B30(p, p->index);
        break;
    case 4:
        if (p->count == 0) {
            func_800A6B50(p, p->index);
        } else {
            func_800A6B70(p);
        }
        break;
    }
}

// cc: psyq-4.5
s32 func_800A644C(PadInfo *p)
{
    PadActInfo *act;
    PadCombInfo *comb;
    u8 *src;
    s32 sub_sign;
    int n;

    switch (p->seq) {
    case 2:
        if (p->recv_buf[2] != 0 || p->recv_buf[3] != 0) {
            return 0;
        }
        p->id_table[p->index] = (p->recv_buf[4] << 8) + p->recv_buf[5];
        if (p->prev_reply != p->id_table[p->index]) {
            p->prev_reply = p->id_table[p->index];
            return 0;
        }
        p->prev_reply = 0;
        p->unk_eb = 0;
        if (++p->index < p->id_num) {
            return 0;
        }
        p->index = 0;
        break;
    case 3:
        if (p->recv_buf[2] != 0 || p->recv_buf[3] != 0) {
            return 0;
        }
        act = &p->act_table[p->index];
        if (act->func == p->recv_buf[4] && act->sub == (p->recv_buf[5] & 0x7F) && act->size == p->recv_buf[6]
            && act->curr == p->recv_buf[7] && act->sign == (sub_sign = p->recv_buf[5]) >> 7) {
            p->prev_reply = 0;
        } else {
            p->prev_reply = 0xFFFF;
        }
        act->func = p->recv_buf[4];
        act->sub = p->recv_buf[5] & 0x7F;
        act->size = p->recv_buf[6];
        act->curr = p->recv_buf[7];
        sub_sign = p->recv_buf[5];
        act->sign = sub_sign >> 7;
        if (p->prev_reply != 0) {
            return 0;
        }
        p->unk_eb = 0;
        if (++p->index < p->act_num) {
            return 0;
        }
        p->index = 0;
        p->count = 0;
        break;
    case 4:
        if (p->recv_buf[2] != 0) {
            p->count = 0;
            return 0;
        }
        comb = &p->comb_table[p->index];
        if (p->count == 0) {
            p->count = p->recv_buf[4];
            comb->num = p->count;
            src = p->recv_buf + 5;
            n = 3;
            if (p->index == 0) {
                D_800EAD60 = comb->list = (u8 *)&p->comb_table[p->comb_num];
            } else {
                D_800EAD60 = comb->list = comb[-1].list + ((comb[-1].num + 3) & ~3);
            }
        } else {
            n = 5;
            src = p->recv_buf + 3;
        }
        while (n-- != 0) {
            if (p->count == 0) {
                break;
            }
            if (D_800EAD60 >= p->info_buf + sizeof(p->info_buf)) {
                p->index = 0;
                p->count = 0;
                return 0;
            }
            if (*D_800EAD60 != *src) {
                p->prev_reply = 0xFFFF;
            }
            *D_800EAD60++ = *src++;
            p->count--;
        }
        if (p->count != 0) {
            return 0;
        }
        if (p->prev_reply != 0) {
            p->prev_reply = 0;
            p->count = 0;
            return 0;
        }
        if (++p->index >= p->comb_num) {
            p->state = 6;
            p->seq = 0xFE;
            p->unk_eb = 0;
            return 0;
        }
        p->count = 0;
        p->unk_eb = 0;
        return 0;
    }
    return 1;
}

// cc: psyq-4.5
void func_800A68AC(PadInfo *p)
{
    p->cmd_queued = 0x4D;
    p->cmd_data = p->align_data;
    p->cmd_len = 6;
}

// cc: psyq-4.5
s32 func_800A68C8(PadInfo *p)
{
    s32 i;
    s32 j;
    s32 n;
    s32 size;
    u8 *a;

    for (i = 0; i < p->act_num; i++) {
        a = p->align_data;
        n = 0;
        for (j = 0; j < 6; j++) {
            if (*a++ == i) {
                n++;
            }
        }
        size = p->act_table[i].size;
        a = p->align_data;
        if (size == 0) {
            size = 1;
        }
        for (j = 0; j < 6; j++) {
            if (*a++ == i) {
                if (n < size) {
                    p->act_align[j] = 0xFF;
                    n--;
                } else {
                    p->act_align[j] = i;
                }
            }
        }
    }
    p->seq = 0xFE;
    return 0;
}

// cc: psyq-4.5
void func_800A6A28(PadInfo *p)
{
    switch (p->seq) {
    case 2:
        p->cmd_queued = 0x44;
        p->cmd_data = &p->mode_offs;
        p->cmd_len = 2;
        break;
    case 3:
        p->cmd_queued = 0x4D;
        p->cmd_data = p->act_align;
        p->cmd_len = 6;
        break;
    }
}

// cc: psyq-4.5
s32 func_800A6A7C(PadInfo *p)
{
    if (p->mode_same != 0) {
        if (p->seq == 2) {
            return 1;
        }
        p->seq = 0xFE;
    } else {
        D_800B848C(p);
    }
    return 0;
}

// cc: psyq-4.5
void func_800A6AFC(PadInfo *p)
{
    p->cmd_queued = 0x45;
    p->cmd_data = 0;
    p->cmd_len = 0;
}

// cc: psyq-4.5
void func_800A6B10(PadInfo *p, s32 offs)
{
    p->cmd_param = offs;
    p->cmd_queued = 0x4C;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}

// cc: psyq-4.5
void func_800A6B30(PadInfo *p, s32 actno)
{
    p->cmd_param = actno;
    p->cmd_queued = 0x46;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}

// cc: psyq-4.5
void func_800A6B50(PadInfo *p, s32 combno)
{
    p->cmd_param = combno;
    p->cmd_queued = 0x47;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}

// cc: psyq-4.5
void func_800A6B70(PadInfo *p)
{
    p->cmd_queued = 0x4B;
    p->cmd_data = 0;
    p->cmd_len = 0;
}

// cc: psyq-4.5
s32 func_800A6B88(PadInfo *p)
{
    D_800B8508 = D_800B84A0(p);
    p->recv_buf[0] = 0;
    return _padSioRW(p, -2);
}

// cc: psyq-4.5
s32 func_800A6BD0(PadInfo *p)
{
    if (D_800B84C8 == D_800B84D8 && D_800B84C4 != 0) {
        D_800B84B8();
        D_800B84B4();
    }
    if (D_800B8508 != 0) {
        D_800B84A0(&p->tap_info[0]);
        D_800B84A0(&p->tap_info[1]);
    }
    if (p->cmd_queued != 0) {
        return _padSioRW2(p, p->cmd_queued);
    }
    return _padSioRW2(p, 0x42);
}

// cc: psyq-4.5
s32 func_800A6CA8(PadInfo *p)
{
    s32 ret;

    if (D_800B8508 != 0) {
        D_800B84A0(&p->tap_info[2]);
        D_800B84A0(&p->tap_info[3]);
    }
    ret = _padSioRW2(p, p->cmd_queued != 0 ? 0 : D_800B84D4);
    if (ret >= 0) {
        D_800B8500 = (ret & 0xF) * 2;
        if (D_800B8500 == 0) {
            D_800B8500 = 0x20;
        }
        ret = 0;
    }
    return ret;
}

// cc: psyq-4.5
s32 func_800A6D54(PadInfo *p)
{
    s32 mtap;
    s32 ret;

    mtap = 0;
    if (D_800B84D4 != 0 && (p->recv_buf[0] >> 4) == 8) {
        mtap = p->cmd_queued == 0;
    }
    D_800B850C = mtap;
    if (mtap == 0) {
        D_800B8494(p);
    }
    ret = _padSioRW2(p, D_800B8490(p, D_800B850C));
    if (ret == 0x5A || ret == 0 || ret < 0) {
        return ret;
    }
    return -4;
}

// cc: psyq-4.5
s32 func_800A6E18(PadInfo *p)
{
    s32 i;
    s32 ret;
    s32 mtap;
    s32 chan;
    PadInfo *q;

    if (D_800B850C != 0) {
        D_800B8494(p);
    }
    mtap = D_800B850C;
    if (mtap != 0) {
        for (i = -1; i < 4; i++) {
            if (--D_800B8500 <= 0) {
                break;
            }
            if (i >= 0) {
                D_800B8494(&p->tap_info[i]);
            }
            ret = _padSioRW2(p, D_800B8490(p, 1));
            if (ret < 0) {
                return ret;
            }
            setRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                return -3;
            }
        }
    }
    q = 0;
    chan = D_800B84C8 == 0;
    for (; D_800B8500 > 1; D_800B8500--) {
        if (D_800B84E0[chan] < 0) {
            break;
        }
        if (D_800B84E0[chan] > 0) {
            q = D_800B84BC[chan].tap_info + D_800B84E0[chan] - 1;
            D_800B84A8(q);
        }
        switch (D_800B84E0[chan]) {
        case 4:
            D_800B84E0[chan] = 3;
            break;
        case 3:
            D_800B84A8(q - 1);
            D_800B84E0[chan] = 1;
            break;
        case 0:
        case 1:
            q = &D_800B84BC[chan];
            D_800B84A8(q);
            D_800B84AC(q);
            D_800B84E0[chan] = -1;
            break;
        }
        ret = _padSioRW(p, D_800B8490(p, mtap));
        if (ret < 0) {
            return ret;
        }
        setRC2wait(0x3C);
        if (_padClrIntSio0() == 0) {
            return -3;
        }
    }
    while (--D_800B8500 > 0) {
        ret = _padSioRW(p, D_800B8490(p, mtap));
        if (ret < 0) {
            return ret;
        }
        if (D_800B8504->baud != 0x22) {
            setRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                return -3;
            }
        }
    }
    _padWaitRXready();
    p->recv_buf[p->recv_len++] = D_800B8504->data;
    D_800B8488(0);
    return 0;
}

// cc: psyq-4.5
void func_800A7318(PadInfo *p)
{
    u8 *align;
    s32 i;

    if (p->state != 0) {
        p->state = 0;
        p->seq = 0;
        p->cur_ex_id = 0;
        p->send_func = 0;
        p->recv_func = 0;
        p->id_num = 0;
        p->cur_ex_offs = 0;
        p->cur_ex_id = 0;
        p->act_num = 0;
        p->comb_num = 0;
        p->id_table = 0;
        p->act_table = 0;
        p->comb_table = 0;
        align = p->act_align;
        for (i = 0; i < 6; i++) {
            *align++ = 0xFF;
        }
    }
}

// cc: psyq-4.5
void func_800A7380(s32 result)
{
    PadInfo *p;
    s32 done;

    do {
        p = &D_800EAE00[D_800B84C8];
        if (result != -9) {
            if (result == 0) {
                D_800B84E0[D_800B84C8] = 0;
            } else {
                _dirFailAuto(p, result);
                func_800A7474(p);
            }
        }
        D_800B84CC = 0;
        D_800B8530->ctrl = 0;
        D_800B84C8++;
        done = (D_800B84C8 > D_800B84DC) ? 1 : _padInitSioMode(&D_800EAE00[D_800B84C8]);
        result = 0xFFFF;
    } while (done == 0);
}

// cc: psyq-4.5
void func_800A7474(PadInfo *p)
{
    u8 cmd = p->cmd_queued;

    p->cmd_queued = 0;
    p->cmd_taken = cmd;
}

// cc: psyq-4.5
u8 func_800A7484(PadInfo *p, s32 mtap)
{
    s32 n = p->send_len - 3;

    switch (p->cmd_queued) {
    case 0:
        if (n < 6 && p->act_enable[n] == 0) {
            return 0;
        }
        return (n < p->act_len) ? p->act_data[n] : 0;
    case 0x4D:
        return (n < p->cmd_len) ? p->cmd_data[n] : 0xFF;
    default:
        return (n < p->cmd_len) ? p->cmd_data[n] : 0;
    }
}

// cc: psyq-4.5
void func_800A7540(PadInfo *p)
{
    s32 i;
    s32 j;
    s32 found;
    s32 n;
    s32 mask;
    u8 *align;
    u8 *bp;

    bzero(p->act_enable, 6);
    if (p->cur_ex_id != 0 && p->act_data != 0) {
        n = (p->act_len < 7) ? p->act_len : 6;
        for (i = 0; i < p->act_num; i++) {
            found = 0;
            mask = (p->act_table[i].size != 0) ? 0xFF : 1;
            align = p->act_align;
            bp = p->act_data;
            for (j = 0; j < n; j++) {
                if (*align == i && (*bp & mask)) {
                    found = 1;
                    break;
                }
                align++;
                bp++;
            }
            if (found) {
                if (D_800B84D0 + p->act_table[i].curr < 61) {
                    D_800B84D0 += p->act_table[i].curr;
                } else {
                    found = 0;
                }
            }
            if (found) {
                align = p->act_align;
                bp = p->act_enable;
                for (j = 0; j < n; j++) {
                    if (*align++ == i) {
                        *bp = 1;
                    }
                    bp++;
                }
            }
        }
    } else if ((p->cur_id == 4 || p->cur_id == 5 || p->cur_id == 7) && p->cur_ex_id == 0 && p->act_len >= 2) {
        if ((p->act_data[0] & 0xC0) == 0x40 && (p->act_data[1] & 1) && D_800B84D0 + 10 < 61) {
            p->act_enable[0] = p->act_enable[1] = 1;
            D_800B84D0 += 10;
        }
    } else if (p->cur_id == 3) {
        p->act_enable[0] = 1;
    } else if (p->cur_ex_id == 0) {
        for (j = 0; j < 6; j++) {
            p->act_enable[j] = 1;
        }
    }
}

// cc: psyq-4.5
s32 func_800A77BC(PadInfo *p)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p == &D_800EAE00[i]) {
            return (i + 1) << 4;
        }
    }
    return 0xFF;
}

// cc: psyq-4.5
PadInfo *func_800A77F4(s32 port)
{
    PadInfo *p = D_800EAE00;

    if (port & 0xF0) {
        p++;
    }
    return p;
}

// cc: psyq-4.5
s32 func_800A784C(PadInfo *p)
{
    if (*p->recv_buf == 0xF3) {
        if (p->cur_id == 0) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->seq == 0xFF) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->state == 2) {
            D_800B848C(p);
        }
    }
    switch (p->seq) {
    case 0:
        break;
    case 1:
        _padCmdParaMode(p, 1);
        break;
    case 0xFE:
        _padCmdParaMode(p, 0);
        break;
    case 0xFF:
        break;
    default:
        if (p->send_func != 0) {
            p->send_func(p);
        } else {
            _padSendAtLoadInfo(p);
        }
        break;
    }
    return 0;
}

// cc: psyq-4.5
void func_800A795C(PadInfo *p)
{
    u8 old_id;
    s32 i;

    if ((*p->recv_buf & 0xF0) == 0) {
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->cur_id = 0;
        p->rx_len = 0;
        D_800B848C(p);
        return;
    }
    old_id = p->cur_id;
    p->cur_id = *p->recv_buf >> 4;
    if (p->cur_id == 0xF) {
        p->cur_id = old_id;
    } else {
        p->rx_buf[0] = 0;
        p->rx_buf[1] = *p->recv_buf;
        p->rx_len = p->recv_len;
        for (i = 2; i < p->recv_len; i++) {
            p->rx_buf[i] = p->recv_buf[i];
        }
    }
    if ((p->recv_buf[1] == 0 && (p->seq != 1 || p->send_func != 0) && p->unk_50 == 0) || p->cur_id != old_id) {
        D_800B848C(p);
    }
    p->retry = 0;
    if (p->seq == 0xFF) {
        return;
    }
    if (p->seq != 0 && p->cmd_queued == 0) {
        return;
    }
    if (p->seq >= 2 && p->seq < 0xFE && *p->recv_buf != 0xF3) {
        D_800B848C(p);
        return;
    }
    switch (p->seq) {
    case 0:
        p->state = 1;
        p->seq++;
        break;
    case 1:
        p->index = 0;
        p->seq++;
        break;
    case 0xFE:
        p->seq = 0xFF;
        break;
    default:
        if (p->recv_func != 0) {
            p->seq += p->recv_func(p);
        } else {
            p->seq += _padRecvAtLoadInfo(p);
        }
        break;
    }
}

// cc: psyq-4.5
s32 func_800A7CA0(PadInfo *p)
{
    if (p->cur_ex_id == 0 || p->seq != 0xFF) {
        return 1;
    }
    return 0;
}

// cc: psyq-4.5
static inline int gpu_reset(int mode)
{
    /* sys.o's _reset (out of line at func_8008DEAC in libgpu_sys_3.c, the same
       statements), inlined by get_alarm, which sys.c defines after it */
    D_800B60D8 = SetIntrMask(0);
    D_800B60CC = 0;
    D_800B60C8 = D_800B60CC;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_800B60B4 = 0x401;
        *D_800B60C4 |= 0x800;
        *D_800B60A8 = 0;
        func_8008E790(D_800E5610, 0, 0x100);
        func_8008E790((u_char *)D_800E5718, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_800B60B4 = 0x401;
        *D_800B60C4 |= 0x800;
        *D_800B60A8 = 0x02000000;
        *D_800B60A8 = 0x01000000;
        break;
    }
    SetIntrMask(D_800B60D8);
    return !(mode & 7) ? func_8008E2B0(mode) : 0;
}

// cc: psyq-4.5
static inline void gpu_set_alarm(void)
{
    /* sys.o's set_alarm (out of line at set_alarm), inlined by the functions
       defined after it: arm the GPU timeout 240 vertical blanks from now */
    D_800B60DC = VSync(-1) + 0xF0;
    D_800B60E0[0] = 0;
}

// cc: psyq-4.5
u_long *malloc2(u_long size)
{
    u_long *p;
    u_long *q;
    u_long *r;
    u_long f;
    s32 retry;

    retry = 1;
    if (size == 0) {
        return 0;
    }
    size += 3;
    size &= ~3;
    f = size | 1;
    p = D_800E55C4;
    if (p == 0) {
        p = D_800E55B8;
    }
    for (;;) {
        if (*p & 1) {
            if (D_800E55C4 == 0) {
                D_800E55C4 = p;
            }
            if (*p == f) {
                *p &= ~1;
                q = p + 1;
                break;
            }
            if (*p > size) {
                q = p + 1;
                r = p + (size >> 2) + 1;
                *r = *p - size - 4;
                *p = size;
                break;
            }
            if (*p < size) {
                q = p + (*p >> 2) + 1;
                if (*q == -2) {
                    *p = -2;
                    D_800E55BC = p + 1;
                } else if (*q & 1) {
                    *p += (*q & ~1) + 4;
                } else {
                    p = q;
                }
            }
        } else if (*p != -2) {
            p = p + (*p >> 2) + 1;
        } else {
            r = _ExpAndAlloc(size);
            if (r != 0) {
                D_800E55C4 = D_800E55BC - 1;
                q = r + 1;
                break;
            }
            if (--retry < 0) {
                q = 0;
                break;
            }
            p = D_800E55B8;
            D_800E55C4 = 0;
        }
    }
    return q;
}

// cc: psyq-4.5
static inline s32 mcrd_accept(s32 chan)
{
    if (D_800EA960.cmd > 0) {
        printf(D_80013964);
        return 0;
    }
    D_800EA960.cmd = 2;
    D_800EA960.rslt = 0;
    D_800EA960.done = 0;
    D_800EA960.chan = chan;
    UserFuncOpen(func_800A1D94);
    return 1;
}

// cc: psyq-4.5
static inline s32 mcrd_sync(s32 mode, s32 *cmds, s32 *rslt)
{
    /* MemCardSync's source (MemCardSync), inlined at its three uses. */
    s32 c;
    s32 r;

    if (D_800EA960.cmd == 0 && D_800EA960.done == 0) {
        return -1;
    }
    c = D_800EA960.cmd;
    r = D_800EA960.rslt;
    if (mode == 0) {
        while (D_800EA960.done == 0) {
        }
        if (rslt != 0) {
            *rslt = D_800EA950[1];
        }
        if (cmds != 0) {
            *cmds = D_800EA950[0];
        }
        D_800EA960.done = 0;
        return 1;
    }
    if (D_800EA960.done == 0) {
        if (rslt != 0) {
            *rslt = r;
        }
        if (cmds != 0) {
            *cmds = c;
        }
        return 0;
    }
    if (rslt != 0) {
        *rslt = D_800EA950[1];
    }
    if (cmds != 0) {
        *cmds = D_800EA950[0];
    }
    D_800EA960.done = 0;
    return 1;
}

// cc: psyq-4.5
s8 *memset(s8 *p, s8 c, s32 n)
{
    s8 *ret;

    if (p == 0) {
        return 0;
    }
    ret = p;
    if (n <= 0) {
        return 0;
    }
    while (n > 0) {
        *p++ = c;
        n--;
    }
    return ret;
}

// cc: psyq-4.5
static inline void pad_set_vsync(void)
{
    D_800EA8E0.func2 = _Pad1;
    D_800EA8E0.func1 = _IsVSync;
    D_800EA8E0.next = 0;
    D_800EA8E0.unk_0c = 0;
}

// cc: psyq-4.5
static inline void pad_wait(volatile s32 n)
{
    while (--n != -1) {
    }
}

// cc: psyq-4.5
s8 *strcat(s8 *dst, s8 *src)
{
    s8 *ret;

    if (dst == 0 || src == 0) {
        return 0;
    }
    if (dst + strlen(dst) != src + strlen(src)) {
        ret = dst;
        while (*dst++ != 0) {
        }
        dst--;
        while ((*dst++ = *src++) != 0) {
        }
        return ret;
    }
    return 0;
}

// cc: psyq-4.5
s32 strcmp(s8 *s1, s8 *s2)
{
    if (s1 == 0 || s2 == 0) {
        if (s1 == s2) {
            return 0;
        }
        if (s1 == 0) {
            return -1;
        }
        return 1;
    }
    while (*s1 == *s2++) {
        if (*s1++ == 0) {
            return 0;
        }
    }
    return *s1 - *--s2;
}

// cc: psyq-4.5
s32 strncmp(s8 *s1, s8 *s2, s32 n)
{
    if (s1 == 0 || s2 == 0) {
        if (s1 == s2) {
            return 0;
        }
        if (s1 == 0) {
            return -1;
        }
        return 1;
    }
    while (--n >= 0 && *s1 == *s2++) {
        if (*s1++ == '\0') {
            return 0;
        }
    }
    return n < 0 ? 0 : *s1 - *--s2;
}

// cc: psyq-4.5
char *strncpy(char *dst, char *src, s32 n)
{
    char *ret;
    s32 i;

    if (dst == 0 || src == 0) {
        return 0;
    }
    ret = dst;
    for (i = 0; i < n; i++) {
        if ((*dst++ = *src++) == 0) {
            while (++i < n) {
                *dst++ = 0;
            }
            return ret;
        }
    }
    return ret;
}
