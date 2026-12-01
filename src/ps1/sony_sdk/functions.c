/* functions: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
s32 CdGetSector2(u8* madr, s32 size) { return CD_getsector2(madr, size) == 0; }

// cc: MASPSX
s32 CdGetToc(CdlLOC* loc) { return CdGetToc2(1, loc); }

// cc: MASPSX
s32 CdGetToc2(s32 session, CdlLOC* loc) {
    u8 param[4];
    u8 result[8];
    CdlCB old_cb;
    s32 track_first;
    s32 track_last;
    s32 track;
    s32 i;
    s32 ntoc;

    param[0] = 1;
    old_cb = CdSyncCallback(0);
    if (!CdControlB(0x13, 0, result)) {
        goto error;
    }
    track_first = (result[1] / 16) * 10 + (result[1] % 16);
    track_last = (result[2] / 16) * 10 + (result[2] % 16);
    if (D_80075FF8 >= 2) {
        printf(D_800697F8, track_first, track_last);
    }
    param[0] = 0;
    if (!CdControlB(0x14, param, result)) {
        goto error;
    }
    loc->minute = result[1];
    loc->second = result[2];
    loc->sector = 0;
    for (i = 1, track = track_first; track <= track_last; i++, track++) {
        param[0] = (track / 10) * 16 + (track % 10);
        if (!CdControlB(0x14, param, result)) {
            goto error;
        }
        loc[i].minute = result[1];
        loc[i].second = result[2];
        loc[i].sector = 0;
    }
    ntoc = i - 1;
    if (D_80075FF8 >= 2) {
        for (i = 0; i <= ntoc; i++) {
            printf(D_80069808, loc[i].minute, loc[i].second);
        }
    }
    CdSyncCallback(old_cb);
    return ntoc;
error:
    if (D_80075FF8) {
        printf(D_80069824);
    }
    CdSyncCallback(old_cb);
    return 0;
}

// cc: MASPSX
void CdReadBreak(void) {
    if (D_80076318.read_mode & 1) {
        CdDataSync(0);
    }
    D_80076318.remaining = 0;
    CdSyncCallback(D_80076318.sync_callback);
    CdReadyCallback(D_80076318.ready_callback);
    if (D_80076318.read_mode & 1) {
        CdDataCallback(D_80076318.data_callback);
    }
    CdControlF(CdlPause, 0);
}

// cc: MASPSX
s32 CdReadMode(s32 mode) {
    s32 prev = D_80076318.read_mode;

    D_80076318.read_mode = mode;
    return prev;
}

// cc: MASPSX
CdlFILE* CdSearchFile(CdlFILE* fp, char* name) {
    s8 buf[32];
    s32 dir;
    s32 i;
    s8* namePtr;
    s8* bufPtr;

    if (D_80076308 != D_80076004) {
        if (func_800628E0() == 0) {
            return 0;
        }
        D_80076308 = D_80076004;
    }
    if (((s8*)name)[0] != '\\') {
        return 0;
    }
    buf[0] = 0;
    dir = 1;
    namePtr = (s8*)name;
    for (i = 0; i < 8; i++) {
        bufPtr = buf;
        while (*namePtr != '\\') {
            if (*namePtr == 0) {
                goto out;
            }
            *bufPtr++ = *namePtr++;
        }
        if (*namePtr == 0) {
            goto out;
        }
        namePtr++;
        *bufPtr = 0;
        dir = func_80062BA4(dir, (char*)buf);
        if (dir == -1) {
            buf[0] = 0;
            break;
        }
    }
out:
    if (i >= 8) {
        if (D_80075FF8 > 0) {
            printf(D_80069AB8, name, i);
        }
        return 0;
    }
    if (buf[0] == 0) {
        if (D_80075FF8 > 0) {
            printf(D_80069AD4, name);
        }
        return 0;
    }
    *bufPtr = 0;
    if (func_80062C48(dir) == 0) {
        if (D_80075FF8 > 0) {
            printf(D_80069AEC);
        }
        return 0;
    }
    if (D_80075FF8 > 1) {
        printf(D_80069B08, buf);
    }
    for (i = 0; i < 64; i++) {
        if ((s8)D_800786E0[i].name[0] == 0) {
            break;
        }
        if (func_800628C0(D_800786E0[i].name, (char*)buf)) {
            if (D_80075FF8 > 1) {
                printf(D_80069B28, buf);
            }
            *fp = D_800786E0[i];
            return &D_800786E0[i];
        }
    }
    if (D_80075FF8 > 0) {
        printf(D_80069B34, buf);
    }
    return 0;
}

// cc: MASPSX
s32 ClearImage2(RECT* rect, u8 r, u8 g, u8 b) {
    func_8005A078(D_80069624, rect);
    return D_80075470->addque2(
        (s32 (*)(u32, u32))D_80075470->clr, (u32)rect, sizeof(RECT),
        0x80000000 | (b << 16) | (g << 8) | r);
}

// cc: MASPSX
void DecDCTvlcBuild(u8* dst) {
    s32 offset = 0;
    u8* src = D_80076654;
    u8* out = dst;
    s32 len;
    s32 count;
    // !FAKE: the limit lives in a variable so that its `ori` lands in the
    // preheader of the second loop.
    s32 limit;
    u8 token;

    for (;;) {
        token = *src;
        src++;
        len = token;
        if ((u32)len < 0xF0) {
            if (offset != 0) {
                while (len >= 0) {
                    *out = *(out - offset);
                    out++;
                    len--;
                }
            } else {
                while (len >= 0) {
                    *out = *src;
                    src++;
                    out++;
                    len--;
                }
            }
        } else {
            // An else-if chain lays out the branches differently.
            offset = 0;
            if (len != 0xF0) {
                offset = ((len << 8) | *src) - 0xF0FF;
                src++;
            }
        }
        if (offset == 0xF00) {
            break;
        }
    }

    count = 4;
    limit = 0x87FF;
    dst += 8;
    do {
        *(u16*)dst ^= *(u16*)(dst - 8);
        dst += 2;
        count++;
    } while (count <= limit);
}

// cc: MASPSX
s32 DrawOTag2(u32* p) {
    if (D_80075478.level >= 2) {
        D_80075474(D_80069684, p);
    }
    gpu_set_alarm();
    while ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    DMACallback(2, func_8005CC50);
    D_80075470->cwc(p);
    return 0;
}

// cc: MASPSX
s32 LoadImage(RECT* rect, u32* p) {
    func_8005A078(D_80069630, rect);
    return D_80075470->addque2(
        (s32 (*)(u32, u32))D_80075470->dws, (u32)rect, sizeof(RECT), (u32)p);
}

// cc: MASPSX
s32 LoadImage2(RECT* rect, u32* p) {
    func_8005A078(D_80069718, rect);
    gpu_set_alarm();
    while ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    DMACallback(2, func_8005CC50);
    D_80075470->dws(rect, p);
    return 0;
}

// cc: MASPSX
s32 MoveImage2(RECT* rect, s32 x, s32 y) {
    func_8005A078(D_80069648, rect);
    gpu_set_alarm();
    while ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    DMACallback(2, func_8005CC50);
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    D_80075510[2] = *(u32*)&rect->x;
    D_80075510[3] = (y << 16) | (x & 0xFFFF);
    D_80075510[4] = *(u32*)&rect->w;
    D_80075470->cwc(D_80075510);
    return 0;
}

// cc: MASPSX
s32 PadChkMtap(s32 port) {
    if (D_80076478 != 0) {
        return D_80076460[port >> 4].cur_id == 8;
    }
    return 0;
}

// cc: MASPSX
s32 PadChkVsync(void) { return _padChkVsync(); }

// cc: MASPSX
u32 PadEnableCom(u32 mode) {
    u32 old = (D_80076480 << 1) | (D_8007647C == 0);

    if (old == mode) {
        return old;
    }
    D_80076464 = 0;
    if (mode & 1) {
        D_8007647C = 0;
        if (D_8007AB10[0] >= 150) {
            D_80076430(&D_80076460[0]);
        }
        D_8007AB10[0] = 0;
    } else {
        D_8007647C = 1;
    }
    if (mode & 2) {
        D_80076480 = 1;
        if (D_8007AB10[1] >= 150) {
            D_80076430(&D_80076460[1]);
        }
        D_8007AB10[1] = 0;
    } else {
        D_80076480 = 0;
    }
    D_80076464 = 1;
    return old;
}

// cc: MASPSX
s32 PadGetState(s32 port) {
    PadInfo* p = D_80076440(port);

    if (p->cmd_queued != 0 || p->cmd_taken != 0 ||
        (p != p->head && p->unk_39 != 0) || *p->rx_buf != 0) {
        // Merging cases 2 and 3 does not match.
        switch (p->state) {
        case 2:
            return 1;
        case 3:
            return 1;
        case 6:
            return 4;
        }
    }
    return p->state;
}

// cc: MASPSX
s32 PadInfoComb(s32 port, s32 listno, s32 offs) {
    PadInfo* p = D_80076440(port);
    PadCombInfo* comb;

    if (listno < 0) {
        return p->comb_num;
    }
    if (listno < p->comb_num) {
        comb = &p->comb_table[listno];
        if (offs < 0) {
            return comb->num;
        }
        if (offs < comb->num) {
            return comb->list[offs];
        }
    }
    return 0;
}

// cc: MASPSX
s32 PadInfoMode(s32 port, s32 term, s32 offs) {
    PadInfo* p = D_80076440(port);

    switch (term) {
    case 1:
        return p->cur_id;
    case 2:
        return p->cur_ex_id;
    case 3:
        return p->cur_ex_offs;
    case 4:
        if (offs < 0) {
            return p->id_num;
        }
        if (offs < p->id_num) {
            return p->id_table[offs];
        }
        break;
    case 100:
        return p->fail_count;
    }
    return 0;
}

// cc: MASPSX
void PadInitDirect(u8* pad1, u8* pad2) {
    PadInfo* p;
    u8* align;
    s32 i;
    s32 j;

    D_80076464 = 0;
    D_80076478 = 0;
    _padInitDirSeq();
    D_80076460 = D_8007ABC0;
    D_8007642C = func_80066DC0;
    D_80076430 = func_80066D58;
    D_80076434 = func_80066EC4;
    D_80076438 = func_80066F80;
    D_8007643C = func_800671FC;
    D_80076440 = func_80067234;
    D_80076450 = func_80066EB4;
    bzero(D_8007ABC0, sizeof(D_8007ABC0));
    D_8007ABC0[0].rx_buf = pad1;
    D_8007ABC0[1].rx_buf = pad2;
    for (i = 0, p = D_8007ABC0; i < 2; i++, p++) {
        p->tap_info = 0;
        p->head = p;
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->recv_buf = D_8007AB30[i];
        p->send_buf = D_8007AB78[i];
        align = p->act_align;
        for (j = 0; j < 6; j++) {
            *align++ = 0xFF;
        }
    }
    _padSetVsyncParam();
    D_80076464 = 1;
}

// cc: MASPSX
void PadSetAct(s32 port, u8* data, s32 len) {
    _padSetAct(D_80076440(port), data, len);
}

// cc: MASPSX
s32 PadSetActAlign(s32 port, u8* data) {
    return _padSetActAlign(D_80076440(port), data);
}

// cc: MASPSX
s32 PadSetMainMode(s32 port, s32 offs, s32 lock) {
    return _padSetMainMode(D_80076440(port), offs, lock);
}

// cc: MASPSX
void PadStartCom(void) { _padStartCom(); }

// cc: MASPSX
void PadStopCom(void) { _padStopCom(); }

// cc: MASPSX
u32 SpuFlush(u32 ev) {
    s32 i;
    u32 var_a2;
    u32 var_a1;

    var_a2 = 0;
    var_a1 = ev;

    if (((var_a1 == 0) || (var_a1 & 2)) && (D_80075E20 & 2)) {
        D_80075E20 &= ~2;
        var_a2 = 2;
        D_80075E68->rxx.chan_fm[0] = D_8007C8A8[4];
        D_80075E68->rxx.chan_fm[1] = D_8007C8A8[5];
    }

    if (((var_a1 == 0) || (ev & 4)) && (D_80075E20 & 4)) {
        D_80075E20 &= ~4;
        var_a2 |= 4;
        D_80075E68->rxx.noise_mode[0] = D_8007C8A8[6];
        D_80075E68->rxx.noise_mode[1] = D_8007C8A8[7];
    }

    if (((var_a1 == 0) || (ev & 8)) && (D_80075E20 & 8)) {
        D_80075E20 &= ~8;
        var_a2 |= 8;
        D_80075E68->rxx.rev_mode[0] = D_8007C8A8[8];
        D_80075E68->rxx.rev_mode[1] = D_8007C8A8[9];
    }

    if (((var_a1 == 0) || (ev & 1)) && (D_80075E20 & 1)) {
        D_80075E20 &= ~1;
        D_80075E68->rxx.key_on[0] = D_8007C8A8[0];
        D_80075E68->rxx.key_on[1] = D_8007C8A8[1];
        D_80075E68->rxx.key_off[0] = D_8007C8A8[2];
        D_80075E68->rxx.key_off[1] = D_8007C8A8[3];

        for (i = 0; i < 4; i++) {
            D_8007C8A8[i] = 0;
        }

        var_a2 |= 1;

        if (D_80075E54 & 1) {
            D_80075DF4 = D_80075E1C;
        }
    }

    return var_a2;
}

// cc: MASPSX
void SpuGetAllKeysStatus(char* status) { spu_rgetallkeysstatus(0, 24, status); }

// cc: MASPSX
void SpuGetCommonCDVolume(s16* left, s16* right) {
    *left = D_80075E68->rxx.cd_vol.left;
    *right = D_80075E68->rxx.cd_vol.right;
}

// cc: MASPSX
void SpuGetCommonMasterVolume(s16* mvol_left, s16* mvol_right) {
    u16 var_a2;
    u16 var_v1;

    var_v1 = D_80075E68->rxx.main_vol.left;
    var_a2 = D_80075E68->rxx.main_vol.right;

    if (var_v1 & 0x8000) {
        var_v1 &= 0xFFF;
    }

    if (var_a2 & 0x8000) {
        var_a2 &= 0xFFF;
    }

    {
        u32 x = 0x8000;
        u32 y = var_v1;

        if (y >= 0x4000) {
            *mvol_left = y - x;
        } else {
            *mvol_left = var_v1;
        }
    }

    {
        u32 x = 0x8000;
        u32 y = var_a2;

        if (y >= 0x4000) {
            *mvol_right = y - x;
        } else {
            *mvol_right = var_a2;
        }
    }
}

// cc: MASPSX
s32 SpuGetKeyStatus(u32 voice_bit) {
    s32 var_a1;
    s32 var_v1;
    u16 temp_a0;

    var_a1 = -1;
    for (var_v1 = 0; var_v1 < 24; var_v1++) {
        if (voice_bit & (1 << var_v1)) {
            var_a1 = var_v1;
            break;
        }
    }

    if (var_a1 == -1) {
        return -1;
    }

    temp_a0 = D_80075E68->raw[var_a1 * 8 + 6];
    if (D_80075DF4 & (1 << var_a1)) {
        if (temp_a0 != 0) {
            return 1;
        } else {
            return 3;
        }
    } else {
        if (temp_a0 != 0) {
            return 2;
        } else {
            return 0;
        }
    }
}

// cc: MASPSX
s32 SpuIsTransferCompleted(s32 flag) {
    s32 ev;

    if (D_80075DF8 == 1 || D_80075E9C == 1) {
        return 1;
    }
    ev = TestEvent(D_80075DF0);
    if (flag == 1) {
        if (ev == 0) {
            do {
            } while (TestEvent(D_80075DF0) == 0);
        }
        ev = 1;
        D_80075E9C = ev;
        return ev;
    }
    if (ev == 1) {
        D_80075E9C = ev;
    }
    return ev;
}

// cc: MASPSX
s32 SpuRGetAllKeysStatus(s32 min, s32 max, char* status) {
    s32 voice;
    u16 volume;

    if (min < 0) {
        min = 0;
    }
    if (min >= 24) {
        return -3;
    }
    if (max >= 24) {
        max = 24 - 1;
    }
    if (max < 0) {
        return -3;
    }
    if (max < min) {
        return -3;
    }
    max++;
    for (voice = min; voice < max; voice++) {
        volume = D_80075E68->raw[(8 * voice) + 6];
        if (D_80075DF4 & (1 << voice)) {
            if (volume != 0) {
                status[voice] = 1;
            } else {
                status[voice] = 3;
            }
        } else if (volume != 0) {
            status[voice] = 2;
        } else {
            status[voice] = 0;
        }
    }
    return 0;
}

// cc: MASPSX
void SpuSetCommonCDMix(s32 cd_mix) {
    if (cd_mix == 0) {
        D_80075E68->rxx.spucnt &= ~1;
    } else {
        D_80075E68->rxx.spucnt |= 1;
    }
}

// cc: MASPSX
void SpuSetCommonCDVolume(s16 left, s16 right) {
    D_80075E68->rxx.cd_vol.left = left;
    D_80075E68->rxx.cd_vol.right = right;
}

// cc: MASPSX
void SpuSetCommonMasterVolume(s32 left, s32 right) {
    D_80075E68->rxx.main_vol.left = left & 0x7FFF;
    D_80075E68->rxx.main_vol.right = right & 0x7FFF;
}

// cc: MASPSX
void SpuSetKey(s32 on_off, u32 voice_bit) {
    u32 lo;
    u32 hi;

    lo = voice_bit & 0xFFFFFF;
    hi = lo >> 16;
    switch (on_off) {
    case 1:
        if (D_80075E54 & 1) {
            D_8007C8A8[0] = lo;
            D_8007C8A8[1] = hi;
            D_80075E20 |= 1;
            D_80075E1C |= lo;
            if (D_8007C8A8[2] & lo) {
                D_8007C8A8[2] &= ~lo;
            }
            if (D_8007C8A8[3] & hi) {
                D_8007C8A8[3] &= ~hi;
            }
        } else {
            D_80075E68->rxx.key_on[0] = lo;
            D_80075E68->rxx.key_on[1] = hi;
            D_80075DF4 |= lo;
        }
        break;
    case 0:
        if (D_80075E54 & 1) {
            D_8007C8A8[2] = lo;
            D_8007C8A8[3] = hi;
            D_80075E20 |= 1;
            D_80075E1C &= ~lo;
            if (D_8007C8A8[0] & lo) {
                D_8007C8A8[0] &= ~lo;
            }
            if (D_8007C8A8[1] & hi) {
                D_8007C8A8[1] &= ~hi;
            }
        } else {
            D_80075E68->rxx.key_off[0] = lo;
            D_80075E68->rxx.key_off[1] = hi;
            D_80075DF4 &= ~lo;
        }
        break;
    }
}

// cc: MASPSX
u32 SpuSetTransferStartAddr(u32 addr) {
    if (addr < 0x1010 || addr > 0x7FFF8) {
        return 0;
    }
    D_80075E80 = _spu_FsetRXXa(-1, addr);
    return D_80075E80 << D_80075E90;
}

// cc: MASPSX
void SpuSetVoiceADSRAttr(s32 vNum, u16 ar, u16 dr, u16 sr, u16 rr, u16 sl,
                         s32 arMode, s32 srMode, s32 rrMode) {
    u16 adsr1;
    u16 adsr2;
    s32 mode;
    s32 pos;

    pos = vNum * 8;
    mode = 0;
    if (arMode == 5) {
        mode = 0x8000;
    }
    adsr1 = ((ar & 0x7F) << 8) | ((dr & 0xF) << 4) | (sl & 0xF) | mode;
    adsr2 = ((sr & 0x7F) << 6) | (rr & 0x1F);
    D_80075E68->raw[pos + 4] = adsr1;
    mode = 0x4000;
    switch (srMode) {
    case 1:
        mode = 0;
        break;
    case 5:
        mode = 0x8000;
        break;
    case 7:
        mode = 0xC000;
        break;
    }
    if (rrMode == 7) {
        mode |= 0x20;
    }
    adsr2 |= mode;
    D_80075E68->raw[pos + 5] = adsr2;
    spu_short_delay();
}

// cc: MASPSX
void SpuSetVoicePitch(s32 vNum, u16 pitch) {
    D_80075E68->raw[vNum * 8 + 2] = pitch;
    spu_short_delay();
}

// cc: MASPSX
void SpuSetVoiceStartAddr(s32 vNum, u32 startAddr) {
    _spu_FsetRXXa(vNum * 8 + 3, startAddr);
    spu_short_delay();
}

// cc: MASPSX
void SpuSetVoiceVolume(s32 vNum, s16 volL, s16 volR) {
    volL &= 0x7FFF;
    volR &= 0x7FFF;
    D_80075E68->raw[vNum * 8 + 0] = volL;
    D_80075E68->raw[vNum * 8 + 1] = volR;
    spu_short_delay();
}

// cc: MASPSX
void SpuStart(void) {
    if (D_80075E58 == 0) {
        D_80075E58 = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        D_80075DF0 = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(D_80075DF0);
        ExitCriticalSection();
    }
}

// cc: MASPSX
s32 StoreImage2(RECT* rect, u32* p) {
    func_8005A078(D_8006963C, rect);
    gpu_set_alarm();
    while ((*D_8007558C & 0x01000000) || !(*D_80075580 & 0x04000000)) {
        if (func_8005C654()) {
            return -1;
        }
    }
    DMACallback(2, func_8005CC50);
    D_80075470->drs(rect, p);
    return 0;
}

// cc: MASPSX
void _SpuInit(s32 bHot) {
    s32 i;

    ResetCallback();
    _spu_init(bHot);
    if (bHot == 0) {
        for (i = 0; i < 24; i++) {
            D_80075E24[i] = 0xC000;
        }
    }
    SpuStart();
    D_80075DFC = 0;
    D_80075E00 = 0;
    D_80075E08.mode = 0;
    D_80075E08.depth.left = 0;
    D_80075E08.depth.right = 0;
    D_80075E08.delay = 0;
    D_80075E08.feedback = 0;
    D_80075E04 = D_80075ED8[0];
    _spu_FsetRXX(0xD1, D_80075E04, 0);
    D_80075EC8 = 0;
    D_80075ECC = 0;
    D_80075ED0 = 0;
    D_80075DF8 = 0;
    D_80075E84 = 0;
    D_80075DF4 = 0;
    D_80075E20 = 0;
    D_80075E1C = 0;
    D_80075E54 = 0;
}
