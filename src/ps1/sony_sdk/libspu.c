/* libspu: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void SpuGetReverbModeType(long* type)
{
    *type = _spu_rev_attr.mode;
}

// cc: cc1-psx-26
void SpuGetVoiceAttr(SpuVoiceAttr* arg) {
    s32 voice;
    s32 i;

    voice = -1;
    for (i = 0; i < NUM_SPU_CHANNELS; i++) {
        if (arg->voice & (1 << i)) {
            voice = i;
            break;
        }
    }

    if (voice != -1) {
        SpuNGetVoiceAttr(voice, arg);
    }
}

// cc: MASPSX
void SpuGetVoiceEnvelope(s32 voice, u16 *env) {
    *env = D_8006AE10[voice * 8 + 6];
}

// cc: unknown
void SpuGetVoiceEnvelopeAttr(int vNum, long* keyStat, short* envx) {
    u_short volx;
    long offset;

    offset = (vNum * SPU_VOICE_REG_SIZE) + SPU_VOICE_REG_VOLUMEX;
    volx = _spu_RXX->raw[offset];

    *envx = volx;
    if (_spu_keystat & (1 << vNum)) {
        if ((volx << 16) > 0) {
            *keyStat = SPU_ON;
        } else {
            *keyStat = SPU_ON_ENV_OFF;
        }
    } else if ((volx << 16) > 0) {
        *keyStat = SPU_OFF_ENV_ON;
    } else {
        *keyStat = SPU_OFF;
    }
}

// cc: cc1-psx-26
long SpuMallocWithStartAddr(unsigned long _addr, long size) {
    s32 temp_a2;
    s32 addr;
    s32 var_s2;
    s32 i;

    if (_spu_rev_reserve_wa == 0) {
        var_s2 = 0;
    } else {
        var_s2 = (0x10000 - _spu_rev_offsetaddr) << _spu_mem_mode_plus;
    }

    size += (size & ~_spu_mem_mode_unitM) ? _spu_mem_mode_unitM : 0;
    size >>= _spu_mem_mode_plus;
    size <<= _spu_mem_mode_plus;

    addr = _addr;
    addr += (addr & ~_spu_mem_mode_unitM) ? _spu_mem_mode_unitM : 0;
    addr >>= _spu_mem_mode_plus;
    addr <<= _spu_mem_mode_plus;

    if (addr < 0x1010) {
        return -1;
    }

    if (addr + size > (0x10000 << _spu_mem_mode_plus) - var_s2) {
        return -1;
    }

    if (_spu_memList[0].addr & 0x40000000) {
        temp_a2 = _spu_memList[0].size - (addr - 0x1010) - size;
        if ((addr - 0x1010) > 0) {
            if ((D_8003355C - 2) < D_80033560) {
                return -1;
            }
            _spu_memList[0].addr = 0x80001010;
            _spu_memList[0].size = addr - 0x1010;

            _spu_memList[1].addr = addr;
            _spu_memList[1].size = size;

            _spu_memList[2].addr = (addr + size) | 0x40000000;
            _spu_memList[2].size = temp_a2;

            D_80033560 = 2;
        } else {
            if ((D_8003355C - 1) < D_80033560) {
                return -1;
            }
            _spu_memList[0].addr = addr;
            _spu_memList[0].size = size;

            _spu_memList[1].addr = (addr + size) | 0x40000000;
            _spu_memList[1].size = temp_a2;

            D_80033560 = 1;
        }
        _spu_gcSPU();
        return addr;
    }

    _spu_gcSPU();
    for (i = 0; true;) {
        if (_spu_memList[i].addr & 0x80000000) {
            if (addr >= (_spu_memList[i].addr & 0x0FFFFFFF)) {
                if (addr >= (_spu_memList[i].addr & 0x0FFFFFFF) +
                                _spu_memList[i].size) {
                    if (!(_spu_memList[i + 1].addr & 0x40000000)) {
                        i++;
                        continue;
                    }
                }
                temp_a2 = _spu_memList[i].size -
                          (addr - (_spu_memList[i].addr & 0x0FFFFFFF));
                if (temp_a2 < size) {
                    i++;
                    continue;
                }
                addr = _SpuMallocSeparateTo3(i, addr, size);
                break;
            }
            temp_a2 = _spu_memList[i].size;
            if (temp_a2 < size) {
                i++;
                continue;
            }
            addr = _SpuMallocSeparateTo3(
                i, _spu_memList[i].addr & 0x0FFFFFFF, size);
            break;
        }
        if (!(_spu_memList[i].addr & 0x40000000)) {
            i++;
            continue;
        } else {
            temp_a2 = _spu_memList[i].size - var_s2;
            if (temp_a2 < size) {
                return -1;
            }

            addr = _SpuMallocSeparateTo3(
                i, _spu_memList[i].addr & 0x0FFFFFFF, size);
            break;
        }
    }

    _spu_gcSPU();
    return addr;
}

// cc: cc1-psx-26
static inline void SpuNGetVoiceAttr(s32 vNum, SpuVoiceAttr* arg) {
    s16 var_a0;
    s16 var_a1;
    s32 temp_s2;
    s32 note;
    u16 adsr0;
    u16 adsr1;
    u16 voll;
    u16 volr;
    s32 temp_t0;

    var_a1 = 0;

    voll = _spu_RXX->raw[vNum * 8 + 0];
    volr = _spu_RXX->raw[vNum * 8 + 1];
    temp_s2 = vNum * 8;
    temp_t0 = vNum * 2;

    if (voll & 0x8000) {
        switch (voll & 0xF000) {
        case 0x8000:
            var_a1 = 1;
            break;
        case 0x9000:
            var_a1 = 2;
            break;
        case 0xA000:
            var_a1 = 3;
            break;
        case 0xB000:
            var_a1 = 4;
            break;
        case 0xC000:
            var_a1 = 5;
            break;
        case 0xD000:
            var_a1 = 6;
            break;
        case 0xE000:
            var_a1 = 7;
            break;
        case 0xF000:
            var_a1 = 7;
            break;
        }
        voll &= 0xFFF;
    }

    var_a0 = 0;
    if (volr & 0x8000) {
        switch (volr & 0xF000) {
        case 0x8000:
            var_a0 = 1;
            break;
        case 0x9000:
            var_a0 = 2;
            break;
        case 0xA000:
            var_a0 = 3;
            break;
        case 0xB000:
            var_a0 = 4;
            break;
        case 0xC000:
            var_a0 = 5;
            break;
        case 0xD000:
            var_a0 = 6;
            break;
        case 0xE000:
            var_a0 = 7;
            break;
        case 0xF000:
            var_a0 = 7;
            break;
        }
        volr &= 0xFFF;
    }

    {
        u32 x = 0x8000;
        u32 y = voll;
        arg->volume.left = (voll < 0x4000) ? voll : (y - x);
    }
    {
        u32 x = 0x8000;
        u32 y = volr;
        arg->volume.right = (volr < 0x4000) ? volr : (y - x);
    }

    arg->volmode.right = var_a0;
    arg->volmode.left = var_a1;

    arg->volumex.left = _spu_RXX->raw[temp_t0 + 0x100];
    arg->volumex.right = _spu_RXX->raw[temp_t0 + 0x101];

    arg->pitch = _spu_RXX->raw[temp_s2 + 2];

    note = _spu_pitch2note(_spu_voice_centerNote[vNum] >> 8,
                           _spu_voice_centerNote[vNum] & 0xFF, arg->pitch);

    if (note >= 0) {
        arg->note = note;
    } else {
        arg->note = 0;
    }

    arg->sample_note = _spu_voice_centerNote[vNum];
    arg->envx = _spu_RXX->raw[temp_s2 + 6];
    arg->addr = _spu_RXX->raw[temp_s2 + 3] << _spu_mem_mode_plus;
    arg->loop_addr = _spu_RXX->raw[temp_s2 + 7] << _spu_mem_mode_plus;
    adsr0 = _spu_RXX->raw[temp_s2 + 4];
    adsr1 = _spu_RXX->raw[temp_s2 + 5];

    if (adsr0 & 0x80) {
        arg->a_mode = 5;
    } else {
        arg->a_mode = 1;
    }

    if (adsr1 & 0x300) {
        arg->s_mode = 7;
    } else if (adsr1 & 0x200) {
        arg->s_mode = 5;
    } else if (adsr1 & 0x100) {
        arg->s_mode = 3;
    } else {
        arg->s_mode = 1;
    }

    if (adsr1 & 0x20) {
        arg->r_mode = 7;
    } else {
        arg->r_mode = 3;
    }

    arg->ar = adsr0 >> 8;
    arg->dr = (adsr0 & 0xF0) >> 4;
    arg->sr = (adsr1 >> 6) & ~0x300;
    arg->rr = adsr1 & 0x1F;
    arg->sl = adsr0 & 0xF;
    arg->adsr1 = adsr0;
    arg->adsr2 = adsr1;
}

// cc: cc1-psx-26
void SpuQuit(void) {
    if (_spu_isCalled == 1) {
        _spu_isCalled = 0;
        EnterCriticalSection();
        _spu_transferCallback = NULL;
        _spu_IRQCallback = NULL;
        _SpuDataCallback(0);
        CloseEvent(_spu_EVdma);
        DisableEvent(_spu_EVdma);
        ExitCriticalSection();
    }
}

// cc: gcc-2.7.2-psx
long SpuReserveReverbWorkArea(long on_off) {
    if (on_off != 0 && _SpuIsInAllocateArea_(_spu_rev_offsetaddr) == 0) {
        _spu_rev_reserve_wa = 1;
        return 1;
    }
    _spu_rev_reserve_wa = 0;
    return 0;
}

// cc: cc1-psx-26
s32 SpuSetAnyVoice(s32 on_off, u32 bits, s32 addr1, s32 addr2) {
    s32 var_t0;

    var_t0 = ((_spu_RXX->raw[addr2] & 0xFF) << 0x10) | _spu_RXX->raw[addr1];
    switch (on_off) {
    case 1:
        var_t0 |= bits & 0xFFFFFF;
        _spu_RXX->raw[addr1] |= bits;
        _spu_RXX->raw[addr2] |= ((bits >> 0x10) & 0xFF);
        break;

    case 0:
        var_t0 &= ~(bits & 0xFFFFFF);
        _spu_RXX->raw[addr1] &= ~bits;
        _spu_RXX->raw[addr2] &= ~((bits >> 0x10) & 0xFF);
        break;
    }
    return var_t0 & 0xFFFFFF;
}

// cc: cc1-psx-26
s32 SpuSetIRQ(s32 arg0) {
    u32 var_v1;

    if ((arg0 == 0) || (arg0 == 3)) {
        _spu_RXX->rxx.spucnt &= ~0x40;
        for (var_v1 = 0; _spu_RXX->rxx.spucnt & 0x40; var_v1++) {
            if (var_v1 + 1 > 0xF00) {
                printf("SPU: time out: wait (IRQ/ON)");
                return -1;
            }
        }
    }
    if ((arg0 == 1) || (arg0 == 3)) {
        _spu_RXX->rxx.spucnt |= 0x40;
        for (var_v1 = 0; !(_spu_RXX->rxx.spucnt & 0x40); var_v1++) {
            if (var_v1 + 1 > 0xF00) {
                printf("SPU: time out: wait (IRQ/OFF)");
                return -1;
            }
        }
    }
    return arg0;
}

// cc: MASPSX
s32 SpuSetIRQAddr(u32 addr) {
    if (addr > 0x7FFF8) {
        return 0;
    }
    return _spu_FsetRXXa(0xD2, addr);
}

// cc: MASPSX
void *SpuSetIRQCallback(void *f) {
    void *old = D_8006AE4C;
    if (f != old) {
        D_8006AE4C = f;
        func_8004BC34(f);
    }
    return old;
}

// cc: unknown
void SpuSetReverbModeDelayTime(long delay) {
    ReverbPreset preset;
    s32 scaledDelay;
    s32 scaledDelay2;

    if (_spu_rev_attr.mode > SPU_REV_MODE_DELAY) {
        return;
    }

    if (_spu_rev_attr.mode < SPU_REV_MODE_ECHO) {
        return;
    }

    _memcpy(&preset, &_spu_rev_param[_spu_rev_attr.mode], sizeof(ReverbPreset));

    preset.m_Mask = SPU_REV_MASK_mLSAME
        | SPU_REV_MASK_mRSAME
        | SPU_REV_MASK_mLCOMB1
        | SPU_REV_MASK_dLSAME
        | SPU_REV_MASK_mLAPF1
        | SPU_REV_MASK_mRAPF1;

    scaledDelay  = (delay << 12) / 127;  /* delay * 4096 / 127 */
    scaledDelay2 = (delay << 13) / 127;  /* delay * 8192 / 127 */

    preset.m_Regs.m_mLSAME  = scaledDelay2 - preset.m_Regs.m_dAPF1;
    preset.m_Regs.m_mRSAME  = scaledDelay  - preset.m_Regs.m_dAPF2;
    preset.m_Regs.m_mLCOMB1 = preset.m_Regs.m_mRCOMB1 + scaledDelay;
    preset.m_Regs.m_dLSAME  = preset.m_Regs.m_dRSAME + scaledDelay;
    preset.m_Regs.m_mLAPF1  = preset.m_Regs.m_mLAPF2 + scaledDelay;
    preset.m_Regs.m_mRAPF1  = preset.m_Regs.m_mRAPF2 + scaledDelay;

    _spu_rev_attr.delay = delay;
    _spu_setReverbAttr(&preset);
}

// cc: unknown
void SpuSetReverbModeDepth(short DepthL, short DepthR)
{
    short* RL = &_spu_RXX->_rxx.rev_vol.left;
    short* RR = &_spu_RXX->_rxx.rev_vol.right;
    *RL = DepthL;
    *RR = DepthR;
    _spu_rev_attr.depth.left = DepthL;
    _spu_rev_attr.depth.right = DepthR;
}

// cc: unknown
void SpuSetReverbModeFeedback(long feedback) {
    ReverbPreset preset;

    if (_spu_rev_attr.mode > SPU_REV_MODE_DELAY) {
        return;
    }

    if (_spu_rev_attr.mode < SPU_REV_MODE_ECHO) {
        return;
    }

    _memcpy(&preset, &_spu_rev_param[_spu_rev_attr.mode], sizeof(ReverbPreset));

    _spu_rev_attr.feedback = feedback;
    preset.m_Mask = SPU_REV_MASK_vWALL;
    preset.m_Regs.m_vWALL = (feedback * 0x8100) / 127;
    _spu_setReverbAttr(&preset);
}

// cc: unknown
long SpuSetReverbModeType(long mode) {
    ReverbPreset preset;
    s32 bClearWorkArea;
    u32 bMasterReverbEnableFlag;
    u16 spucnt;

    bClearWorkArea = 0;

    if (mode & SPU_REV_MODE_CLEAR_WA) {
        mode &= ~SPU_REV_MODE_CLEAR_WA;
        bClearWorkArea = 1;
    }

    if (mode < 0 || mode >= SPU_REV_MODE_MAX) {
        return SPU_ERROR;
    }

    if (_SpuIsInAllocateArea_(_spu_rev_startaddr[mode])) {
        return SPU_ERROR;
    }

    _spu_rev_attr.mode = mode;
    _spu_rev_offsetaddr = _spu_rev_startaddr[mode];

    _memcpy(&preset, &_spu_rev_param[mode], sizeof(ReverbPreset));

    preset.m_Mask = 0;
    switch (mode) {
        case SPU_REV_MODE_ECHO:
            _spu_rev_attr.feedback = 0x7F;
            _spu_rev_attr.delay = 0x7F;
            break;
        case SPU_REV_MODE_DELAY:
            _spu_rev_attr.feedback = 0;
            _spu_rev_attr.delay = 0x7F;
            break;
        default:
            _spu_rev_attr.feedback = 0;
            _spu_rev_attr.delay = 0;
            break;
    }

    bMasterReverbEnableFlag = (_spu_RXX->rxx.spucnt & SPU_CTRL_MASK_REVERB_MASTER_ENABLE) != 0;
    if (bMasterReverbEnableFlag) {
        spucnt = _spu_RXX->rxx.spucnt;
        spucnt &= ~SPU_CTRL_MASK_REVERB_MASTER_ENABLE;
        _spu_RXX->rxx.spucnt = spucnt;
    }

    _spu_RXX->rxx.rev_vol.left = 0;
    _spu_RXX->rxx.rev_vol.right = 0;
    _spu_rev_attr.depth.left = 0;
    _spu_rev_attr.depth.right = 0;

    _spu_setReverbAttr(&preset);

    if (bClearWorkArea) {
        SpuClearReverbWorkArea(mode);
    }

    _spu_FsetRXX(SPU_RXX_REV_WA_START_ADDR, _spu_rev_offsetaddr, 0);

    if (bMasterReverbEnableFlag) {
        spucnt = _spu_RXX->rxx.spucnt;
        spucnt |= SPU_CTRL_MASK_REVERB_MASTER_ENABLE;
        _spu_RXX->rxx.spucnt = spucnt;
    }
    return SPU_SUCCESS;
}

// cc: maspsx
void SpuSetVoiceVolumeAttr(int voice, u16 left, u16 right, s16 leftMode, u16 rightMode) {
    SpuVoiceWaitWork work;
    unsigned int leftFlags;
    unsigned int rightFlags;
    int current;

    left &= 0x7FFF;
    leftFlags = 0;
    /* The original index is measured in halfword registers. */
    voice *= sizeof(SpuVoiceRegs) / sizeof(u16);
    switch ((s16)(leftMode - 1)) {
    case 0: leftFlags = 0x8000; break;
    case 1: leftFlags = 0x9000; break;
    case 2: leftFlags = 0xA000; break;
    case 3: leftFlags = 0xB000; break;
    case 4: leftFlags = 0xC000; break;
    case 5: leftFlags = 0xD000; break;
    case 6: leftFlags = 0xE000; break;
    }
    leftMode = right & 0x7FFF;
    rightFlags = 0;
    ((SpuVoiceRegs *)((u16 *)_spu_RXX + voice))->volume_left = left | leftFlags;
    switch ((s16)(rightMode - 1)) {
    case 0: rightFlags = 0x8000; break;
    case 1: rightFlags = 0x9000; break;
    case 2: rightFlags = 0xA000; break;
    case 3: rightFlags = 0xB000; break;
    case 4: rightFlags = 0xC000; break;
    case 5: rightFlags = 0xD000; break;
    case 6: rightFlags = 0xE000; break;
    }
    ((SpuVoiceRegs *)((u16 *)_spu_RXX + voice))->volume_right = leftMode | rightFlags;
    work.value = 1;
    /* Keep the counter initialization after the delay seed store. */
    asm volatile("" : : : "memory");
    *(int *)&work.i = 0;
    while (work.i < 2) {
        current = work.value;
        work.value = (((current << 1) + current) << 2) + current;
        work.i = work.i + 1;
    }
}

// cc: unknown
long SpuTransferStatus(long addr, long mode) {
    long size;
    u_long status;

    switch (mode) {
    case 5:
        mode = 0;
        size = 0x20;
        break;
    case 6:
        mode = 0x100;
        addr += 0x800;
        size = 0x20;
        break;
    default:
        mode = 0;
        size = 0x40;
        break;
    }

    _spu_startDmaTransfer(addr, mode, size);
    status = g_SpuRegBase->raw[0xD7] & 0x800;
    return status > 0;
}

// cc: gcc-2.5.7
void SpuVmKeyOffNow(void) {
    u16 voice;
    s32 var_a3;
    s32 var_a2;
    u16 temp_a0;
    u16 temp_a1;

    voice = g_spu_vm_last_voice[0];
    if (voice < 0x10) {
        var_a3 = 1 << voice;
        var_a2 = 0;
    } else {
        var_a3 = 0;
        var_a2 = 1 << (voice - 0x10);
    }
    g_spu_vm_voice_auto_flag[voice].value = 0;
    g_spu_vm_voice_pitch[voice].value = 0;
    g_spu_vm_voice_table[voice].value = 0;
    temp_a0 = var_a3 | g_spu_vm_active_mask_lo;
    g_spu_vm_active_mask_lo = temp_a0;
    temp_a1 = var_a2 | g_spu_vm_active_mask_hi;
    g_spu_vm_active_mask_hi = temp_a1;
    g_spu_vm_key_on_lo &= ~temp_a0;
    g_spu_vm_key_on_hi &= ~temp_a1;
}

// cc: gcc-2.5.7
s32 SpuVmSelectToneAndVag(u8 *tones,u8 *channels) {
    u8 count=0;
    u8 tone=0;
    u8 *state=g_midi_sep;
    u8 *program;
    u8 *count_state;
    u8 *attrs;
    u8 note;
    s32 channel_index;
    u32 lower;
    u8 output;
    if (state[0]!=0) {
        program=state+7;
        count_state=state;
        do {
            attrs=g_ns_vpage_pool+((*program*16+(tone&0xFF))<<5);
            lower=attrs[6];
            note = *(program - 5);
            if (note>=lower) {
                if (attrs[7]>=note) {
                    channel_index=count&0xFF;
                    output=count;
                    count++;
                    channels[channel_index]=attrs[0x16];
                    tones[output&0xFF]=tone;
                }
            }
            tone++;
        } while ((u32)(tone&0xFF)<count_state[0]);
    }
    return count&0xFF;
}

// cc: cc1-psx-26
u32 SpuWritePartly(u8* addr, u32 size) {
    s32 temp_s0;

    if (size > 0x7F000) {
        size = 0x7F000;
    }
    temp_s0 = _spu_tsa << _spu_mem_mode_plus;
    _spu_write(addr, size);
    _spu_tsa = _spu_FsetRXXa(-1, temp_s0 + size);
    if (_spu_transferCallback == NULL) {
        _spu_inTransfer = 0;
    }
    return size;
}

// cc: unknown
u_long Spu_ReadFromSpu(long addr, u_long requested) {
    u_long size = requested;

    if (0x7F000 < size) {
        size = 0x7F000;
    }

    _spu_Fw(addr, size);

    if (g_SpuTransferCallback == 0) {
        g_SpuTransferCompleted = 0;
    }

    return size;
}

// cc: gcc-2.5.7
s16 SsSepOpen(void *data_address, s16 mode, s16 channel_count) {
    s16 next_channel;
    s16 candidate_id;
    s16 channel;
    s16 sequence_id;
    s32 bytes_consumed;
    s32 found;
    s32 cursor;

    cursor = (s32)data_address;
    if (g_ss_open_seq_mask == -1) {
        BIOS_Printf(g_str_ss_sep_open_err);
failed:
        return -1;
    }
    candidate_id = 0;
    found = 0;
    g_Snd_FnTable[0] = &_SsNoteOn;
    g_ss_fn_note_off = &_SsNoteOff;
    g_ss_fn_meta_event = &_SsGetMetaEvent;
    g_ss_fn_pitch_bend = &_SsSetPitchBend;
    g_ss_fn_control_change = &_SsGetSeqData;
    g_ss_fn_program_change = &_SsSetProgramChange;
    g_ss_cc_main_vol = &_SsContModulation;
    g_ss_cc_panpot = &_SsContPortaTime;
    g_ss_cc_damper = &_SsContPortamento;
    g_ss_cc_nrpn_lsb = &_SsContNrpn1;
    g_ss_cc_nrpn_msb = &_SsContNrpn2;
    g_ss_cc_rpn_lsb = &_SsContRpn1;
    g_ss_cc_rpn_msb = &_SsContRpn2;
    g_ss_cc_reverb = &_SsContResetAll;
    g_ss_cc_reset_all = &_SsContDataEntry;
    g_ss_cc_data_entry = &_SsSetControlChange;
    g_ss_nrpn_attr_fn_00[0] = &Cd_Stub_01;
    g_ss_nrpn_attr_fn_01 = &Cd_Stub_02;
    g_ss_nrpn_attr_fn_02 = &Cd_Stub_03;
    g_ss_nrpn_attr_fn_03 = &Cd_Stub_04;
    g_ss_nrpn_attr_fn_04 = &Cd_Stub_05;
    g_ss_nrpn_attr_fn_05 = &Cd_Stub_06;
    g_ss_nrpn_attr_fn_06 = &Cd_Stub_07;
    g_ss_nrpn_attr_fn_07 = &Cd_Stub_08;
    g_ss_nrpn_attr_fn_08 = &Cd_Stub_09;
    g_ss_nrpn_attr_fn_09 = &Cd_Stub_10;
    g_ss_nrpn_attr_fn_10 = &Cd_Stub_11;
    g_ss_nrpn_attr_fn_11 = &Cd_Stub_12;
    g_ss_nrpn_attr_fn_12 = &Cd_Stub_13;
    g_ss_nrpn_attr_fn_13 = &Cd_Stub_14;
    g_ss_nrpn_attr_fn_14 = &Cd_Stub_15;
    g_ss_nrpn_attr_fn_15 = &Cd_Stub_16;
    g_ss_nrpn_attr_fn_16 = &Cd_Stub_17;
    g_ss_nrpn_attr_fn_17 = &Cd_Stub_18;
    g_ss_nrpn_attr_fn_18 = &Cd_Stub_19;
    g_ss_nrpn_attr_fn_19 = &Cd_Stub_20;
    do {
        if (!((1 << candidate_id) & g_ss_open_seq_mask)) {
            sequence_id = candidate_id;
            found = 1;
        }
        candidate_id += 1;
    } while ((found & 255) == 0);
    g_ss_open_seq_mask |= 1 << sequence_id;
    channel = 0;
    if (channel_count > 0) {
        do {
            bytes_consumed = _SsInitSoundSep(sequence_id, channel, mode, (u8 *)cursor);
            if (bytes_consumed == -1) goto failed;
            next_channel = channel + 1;
            channel = next_channel;
            cursor += bytes_consumed;
        } while (next_channel < channel_count);
    }

    return sequence_id;
}

// cc: gcc-2.5.7
void SsSepSetCrescendo(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    _SsSndSetCres(arg0, arg1, arg2, arg3);
}

// cc: gcc-2.5.7
void SsSeqSetCrescendo(s16 a,s16 b,s32 c) {_SsSndSetCres(a,0,b,c);}

// cc: MASPSX
void SsSetMarkCallback(short a0, short a1, int a2) { _SsMarkCallback[a0][a1] = a2; }

// cc: MASPSX
s32 VsGetAddr(u32 bytes, s32 address, s16 bank) {
    (void)bytes;
    (void)bank;
    return address;
}

// cc: cc1-psx-26
s32 _SpuIsInAllocateArea(u32 arg0) {
    s32 i;

    for (i = 0; true; i++) {
        if (_spu_memList[i].addr & 0x80000000) {
            continue;
        }
        if (_spu_memList[i].addr & 0x40000000) {
            break;
        }
        if (arg0 <= (_spu_memList[i].addr & 0x0FFFFFFF)) {
            return 1;
        }
        if (arg0 < (_spu_memList[i].addr & 0x0FFFFFFF) + _spu_memList[i].size) {
            return 1;
        }
    }
    return 0;
}

// cc: cc1-psx-26
s32 _SpuIsInAllocateArea_(u32 arg0) {
    s32 i;

    arg0 <<= _spu_mem_mode_plus;
    for (i = 0; true; i++) {
        if (_spu_memList[i].addr & 0x80000000) {
            continue;
        }
        if (_spu_memList[i].addr & 0x40000000) {
            break;
        }
        if (arg0 <= (_spu_memList[i].addr & 0x0FFFFFFF)) {
            return 1;
        }
        if (arg0 < (_spu_memList[i].addr & 0x0FFFFFFF) + _spu_memList[i].size) {
            return 1;
        }
    }
    return 0;
}

// cc: cc1-psx-26
s32 _SpuMallocSeparateTo3(s32 arg0, u32 addr, s32 size) {
    s32 temp_t1;
    s32 temp_t3;
    s32 temp_t4;
    s32 var_a3;
    s32 var_v1;
    int a1 = addr;

    temp_t4 = _spu_memList[arg0].size;
    temp_t3 = _spu_memList[arg0].addr;
    temp_t1 = a1 - (_spu_memList[arg0].addr & 0x0FFFFFFF);

    if (_spu_rev_reserve_wa == 0) {
        var_v1 = 0;
    } else {
        var_v1 = (0x10000 - _spu_rev_offsetaddr) << _spu_mem_mode_plus;
    }

    if (temp_t3 & 0x40000000) {
        var_a3 = (temp_t4 - temp_t1) - var_v1;
    } else {
        var_a3 = temp_t4 - temp_t1;
    }

    if (var_a3 < size) {
        return -1;
    }

    if (temp_t3 & 0x40000000) {
        if (temp_t1 > 0) {
            if ((D_8003355C - 2) < D_80033560) {
                return -1;
            }
            _spu_memList[D_80033560].size = temp_t1;
            _spu_memList[D_80033560].addr &= 0x0FFFFFFF;
            _spu_memList[D_80033560].addr |= 0x80000000;
            D_80033560++;
            _spu_memList[D_80033560].addr = a1;
            _spu_memList[D_80033560].size = size;
        } else {
            if ((D_8003355C - 1) < D_80033560) {
                return -1;
            }
            _spu_memList[D_80033560].size = size;
            _spu_memList[D_80033560].addr &= 0x0FFFFFFF;
        }

        D_80033560++;
        _spu_memList[D_80033560].addr = (temp_t3 & 0x0FFFFFFF) + temp_t1 + size;
        _spu_memList[D_80033560].addr |= 0x40000000;
        _spu_memList[D_80033560].size = (temp_t4 - temp_t1) - size;
        _spu_gcSPU();
        return a1;
    }
    if (temp_t1 > 0) {
        if (var_a3 == size) {
            if ((D_8003355C - 2) < D_80033560) {
                return -1;
            }
        } else {
            if ((D_8003355C - 1) < D_80033560) {
                return -1;
            }
        }
        _spu_memList[arg0].size = temp_t1;
        {
            int temp_v1_3 = _spu_memList[D_80033560].addr;
            int var_a0 = _spu_memList[D_80033560].size;
            _spu_memList[D_80033560].addr = a1;
            _spu_memList[D_80033560].size = size;
            _spu_memList[D_80033560 + 1].addr = temp_v1_3;
            _spu_memList[D_80033560 + 1].size = var_a0;
            D_80033560++;
            if (var_a3 >= size) {
                u32 swapAddr = _spu_memList[D_80033560].addr;
                u32 swapSize = _spu_memList[D_80033560].size;
                _spu_memList[D_80033560].addr =
                    (temp_t3 & 0x0FFFFFFF) + temp_t1 + size;
                _spu_memList[D_80033560].addr |= 0x80000000;
                _spu_memList[D_80033560].size = var_a3 - size;
                _spu_memList[D_80033560 + 1].addr = swapAddr;
                _spu_memList[D_80033560 + 1].size = swapSize;
                D_80033560++;
            }

            _spu_gcSPU();
            return a1;
        }
    } else {
        if ((size < var_a3) && ((D_8003355C - 1) < D_80033560)) {
            return -1;
        }

        _spu_memList[arg0].size = size;
        _spu_memList[arg0].addr &= 0x0FFFFFFF;
        if (size < var_a3) {
            u32 swapAddr = _spu_memList[D_80033560].addr;
            u32 swapSize = _spu_memList[D_80033560].size;

            _spu_memList[D_80033560].addr = (temp_t3 & 0x0FFFFFFF) + size;
            _spu_memList[D_80033560].addr |= 0x80000000;
            _spu_memList[D_80033560].size = var_a3 - size;
            _spu_memList[D_80033560 + 1].addr = swapAddr;
            _spu_memList[D_80033560 + 1].size = swapSize;
            D_80033560++;
        }

        _spu_gcSPU();
        return a1;
    }

    return -1;
}

// cc: cc1-psx-26
s32 _SpuSetVoiceAttr(SpuVoiceAttr* attr, s32 min, s32 max, s32 arg3) {
    volatile s32 sp10;
    volatile s32 sp14;
    s32 bSetAll;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    u16 volmode_left;
    u16 volmode_right;
    s32 voice;
    u16 temp_a1;
    u16 temp_a3;
    u16 var_a2;
    u16 vol_right;
    u16 vol_left;
    u32 mask;
    s32 pos;
    s32 adsr;

    vol_left = 0;
    vol_right = 0;
    mask = attr->mask;
    bSetAll = attr->mask == 0;

    if (min < 0) {
        min = 0;
    }
    if (min >= NUM_SPU_CHANNELS) {
        return -3;
    }
    if (max >= NUM_SPU_CHANNELS) {
        max = NUM_SPU_CHANNELS - 1;
    }
    if (max < 0 || max < min) {
        return -3;
    }
    max++;
    for (voice = min; voice < max; voice++) {
        if (((1 << voice) & attr->voice) == 0) {
            continue;
        }
        pos = voice * 8;

        if (bSetAll || mask & SPU_VOICE_PITCH) {
            _spu_RXX->raw[pos + 2] = attr->pitch;
        }
        if (bSetAll || mask & SPU_VOICE_SAMPLE_NOTE) {
            _spu_voice_centerNote[voice] = attr->sample_note;
        }
        if (bSetAll || mask & SPU_VOICE_NOTE) {
            temp_a1 = _spu_voice_centerNote[voice];
            temp_a3 = attr->note;
            _spu_RXX->raw[pos + 2] = _spu_note2pitch(
                temp_a1 >> 8, temp_a1 & 0xFF, temp_a3 >> 8, temp_a3 & 0xFF);
        }
        if (bSetAll || mask & SPU_VOICE_WDSA) {
            var_a1_3 = pos | 3;
            _spu_FsetRXXa(var_a1_3, attr->addr);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_AR) {
            if (bSetAll || mask & SPU_VOICE_ADSR_AMODE) {
                switch (attr->a_mode) {
                case 1:
                    var_a1_2 = 0;
                    break;
                case 5:
                    var_a1_2 = 0x80;
                    break;
                default:
                    var_a1_2 = 0;
                    break;
                }
            } else {
                var_a1_2 = 0;
            }
            if (attr->ar > 0x7F) {
                var_a2 = 0x7F;
            } else {
                var_a2 = attr->ar;
            }
            adsr = _spu_RXX->raw[pos + 4];
            adsr &= 0x00FF;
            _spu_RXX->raw[pos + 4] = adsr | ((var_a2 | var_a1_2) << 8);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_DR) {
            if (attr->dr > 0xF) {
                var_a2 = 0xF;
            } else {
                var_a2 = attr->dr;
            }
            adsr = _spu_RXX->raw[pos + 4];
            adsr &= 0xFF0F;
            _spu_RXX->raw[pos + 4] = adsr | (var_a2 << 4);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_SL) {
            if (attr->sl > 0xF) {
                var_a2 = 0xF;
            } else {
                var_a2 = attr->sl;
            }
            adsr = _spu_RXX->raw[pos + 4];
            _spu_RXX->raw[pos + 4] = (adsr & 0xFFF0) | var_a2;
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_SR) {
            if (bSetAll || mask & SPU_VOICE_ADSR_SMODE) {
                switch (attr->s_mode) {
                case 1:
                    var_a1_3 = 0;
                    break;
                case 3:
                    var_a1_3 = 0x100;
                    break;
                case 5:
                    var_a1_3 = 0x200;
                    break;
                case 7:
                    var_a1_3 = 0x300;
                    break;
                default:
                    var_a1_3 = 0x100;
                    break;
                }
            } else {
                var_a1_3 = 0;
            }
            if (attr->sr > 0x7F) {
                var_a2 = 0x7F;
            } else {
                var_a2 = attr->sr;
            }
            adsr = _spu_RXX->raw[pos + 5];
            adsr &= 0x003F;
            _spu_RXX->raw[pos + 5] = adsr | ((var_a2 | var_a1_3) << 6);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_RR) {
            if (bSetAll || mask & SPU_VOICE_ADSR_RMODE) {
                switch (attr->r_mode) {
                case 3:
                    var_a1_4 = 0;
                    break;
                case 7:
                    var_a1_4 = 0x20;
                    break;
                default:
                    var_a1_4 = 0;
                    break;
                }
            } else {
                var_a1_4 = 0;
            }
            if (attr->rr > 0x1F) {
                var_a2 = 0x1F;
            } else {
                var_a2 = attr->rr;
            }
            adsr = _spu_RXX->raw[pos + 5];
            adsr &= 0xFFC0;
            _spu_RXX->raw[pos + 5] = adsr | (var_a2 | var_a1_4);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_ADSR1) {
            _spu_RXX->raw[pos + 4] = attr->adsr1;
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_ADSR2) {
            _spu_RXX->raw[pos + 5] = attr->adsr2;
        }
        if (bSetAll || mask & SPU_VOICE_LSAX) {
            _spu_FsetRXXa(pos | 7, attr->loop_addr);
        }
        if (bSetAll || mask & SPU_VOICE_VOLL) {
            if (bSetAll || mask & SPU_VOICE_VOLMODEL) {
                switch ((s16)attr->volmode.left) {
                case 1:
                    volmode_left = 0x8000;
                    break;
                case 2:
                    volmode_left = 0x9000;
                    break;
                case 3:
                    volmode_left = 0xA000;
                    break;
                case 4:
                    volmode_left = 0xB000;
                    break;
                case 5:
                    volmode_left = 0xC000;
                    break;
                case 6:
                    volmode_left = 0xD000;
                    break;
                case 7:
                    volmode_left = 0xE000;
                    break;
                case 0:
                    vol_left = attr->volume.left;
                    volmode_left = 0;
                    break;
                default:
                    vol_left = attr->volume.left;
                    volmode_left = 0;
                    break;
                }
            } else {
                vol_left = attr->volume.left;
                volmode_left = 0;
            }
            if (volmode_left != 0) {
                if ((s16)attr->volume.left >= 0x80) {
                    vol_left = 0x7F;
                } else if ((s16)attr->volume.left < 0) {
                    vol_left = 0;
                } else {
                    vol_left = attr->volume.left;
                }
            }
            _spu_RXX->raw[pos + 0] = inline_fn(vol_left, 0x7FFF) | volmode_left;
        }
        if (bSetAll || mask & SPU_VOICE_VOLR) {
            if (bSetAll || mask & SPU_VOICE_VOLMODER) {
                switch ((s16)attr->volmode.right) {
                case 1:
                    volmode_right = 0x8000;
                    break;
                case 2:
                    volmode_right = 0x9000;
                    break;
                case 3:
                    volmode_right = 0xA000;
                    break;
                case 4:
                    volmode_right = 0xB000;
                    break;
                case 5:
                    volmode_right = 0xC000;
                    break;
                case 6:
                    volmode_right = 0xD000;
                    break;
                case 7:
                    volmode_right = 0xE000;
                    break;
                case 0:
                    vol_right = attr->volume.right;
                    volmode_right = 0;
                    break;
                default:
                    vol_right = attr->volume.right;
                    volmode_right = 0;
                    break;
                }
            } else {
                vol_right = attr->volume.right;
                volmode_right = 0;
            }
            if (volmode_right != 0) {
                if ((s16)attr->volume.right > 0x7F) {
                    vol_right = 0x7F;
                } else if ((s16)attr->volume.right < 0) {
                    vol_right = 0;
                } else {
                    vol_right = attr->volume.right;
                }
            }
            _spu_RXX->raw[pos + 1] =
                inline_fn(vol_right, 0x7FFF) | volmode_right;
        }
    }
    if (arg3 == 0) {
        sp14 = 1;
        for (sp10 = 0; sp10 < 2; sp10++) {
            sp14 *= 0xD;
        }
    }
    return 0;
}

// cc: gcc-2.5.7
void _SpuVmSetNoiseVoice(s32 a,s32 b) {_SpuSetAnyVoice(a,b,0xca,0xcb);}

// cc: gcc-2.5.7
s32 _SsInitSoundSep(s16 arg0, s16 arg1, s16 arg2, u8 *arg3) {
    s32 fifteen_ticks;
    u32 tempo_mid;
    s32 temp_lo;
    s32 temp_s2;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s1;
    s32 var_a1;
    u32 temp_lo_2;
    u32 temp_lo_3;
    u32 temp_lo_4;
    u32 temp_a2;
    u32 temp_a3;
    u8 temp_v1;
    u8 *temp_a0;
    /* The parser cursor and clock divisor occupy separate phases. */
    union {
        u8 *bytes;
        u32 divisor;
    } operand;
    SequenceState *temp_s0;
    SequenceState *temp_v0;
    u8 *temp_v1_2;
    u8 *var_v1;

    temp_s0 = g_ss_score_table[arg0] + arg1;
    var_s1 = 0;
    temp_s0->nrpn1 = 0;
    temp_s0->last_status = 0;
    temp_s0->channel = 0;
    temp_s0->rpn_flag = 0;
    temp_s0->nrpn_voice = 0;
    temp_s0->nrpn2 = 0;
    temp_s0->rpn1 = 0;
    temp_s0->rpn2 = 0;
    temp_s0->data_entry = 0;
    temp_s0->nrpn_mode = 0;
    temp_s0->nrpn_count = 0;
    temp_s0->play_mode = 0;
    temp_s0->loop_count = 0;
    temp_s0->delta_step = 1;
    temp_s0->resolution = 0;
    temp_s0->vab_id = arg2;
    temp_s0->tick_init = 0U;
    temp_s0->tempo_base = 0;
    temp_s0->delta_value = 0;
    temp_s0->init_bpm = 0;
    temp_s0->step_counter = 0;
    temp_s0->velocity = 0x7F;
    temp_s0->channel_mute = 0;
    var_a1 = 0;
    var_v1 = (u8 *)temp_s0;
    do {
        temp_v0 = (SequenceState *)((u32)temp_s0 + var_a1);
        temp_v0->panpot[0] = 0x40;
        temp_v0->programs[0] = var_a1;
        ((s16 *)var_v1)[0x27] = 0x7F;
        var_a1 += 1;
        var_v1 += 2;
    } while (var_a1 < 0x10);
    temp_s0->read_pos = arg3;
    if ((arg1 << 0x10) == 0) {
        temp_v1 = arg3[0x0];
        switch (temp_v1) {
        case 0x53:
        case 0x70:
            temp_s0->read_pos = (u8 *) (arg3 + 6);
            if (arg3[0x5] != 0) {
                BIOS_Printf(g_jtbl_ss_meta_event);
                return -1;
            }
            temp_s0->read_pos = (u8 *) (arg3 + 8);
            var_s1 += 8;
            goto block_9;
        }
        goto block_9;
    }
    temp_s0->read_pos = (u8 *) (arg3 + 2);
    var_s1 += 2;
block_9:
    temp_v1_2 = temp_s0->read_pos;
    temp_s0->read_pos = temp_v1_2 + 1;
    temp_a2 = temp_v1_2[0];
    temp_s0->read_pos = temp_v1_2 + 2;
    temp_s0->resolution = temp_v1_2[1] | (temp_a2 << 8);
    temp_a0 = temp_s0->read_pos;
    temp_s0->read_pos = temp_a0 + 1;
    temp_a3 = temp_a0[0];
    temp_s0->read_pos = temp_a0 + 2;
    tempo_mid = temp_a0[1];
    temp_s0->read_pos = (u8 *) (temp_a0 + 3);
    temp_v0_2 = (temp_a3 << 16) | (tempo_mid << 8) | temp_a0[0x2];
    temp_lo = 0x03938700 / temp_v0_2;
    temp_s0->init_bpm = temp_v0_2;
    var_s1 += 5;
    if ((s32) ((u32) temp_v0_2 >> 1) < (0x03938700 % temp_v0_2)) {
        temp_s0->init_bpm = (s32) (temp_lo + 1);
    } else {
        temp_s0->init_bpm = temp_lo;
    }
    operand.bytes = temp_s0->read_pos;
    temp_s0->cur_bpm = (s32) temp_s0->init_bpm;
    temp_s0->read_pos = (u8 *) (operand.bytes + 3);
    temp_a2 = operand.bytes[0x2];
    temp_s0->read_pos = operand.bytes + 4;
    temp_v1 = operand.bytes[3];
    temp_s0->read_pos = (u8 *) (operand.bytes + 5);
    temp_a3 = operand.bytes[0x4];
    temp_s0->read_pos = (u8 *) (operand.bytes + 6);
    temp_s2 = (temp_a2 << 0x18) + (temp_v1 << 16) + (temp_a3 << 8) + operand.bytes[0x5];
    temp_v0_3 = _SsReadDeltaValue(arg0, arg1);
    temp_v1_2 = temp_s0->read_pos;
    var_s1 += 6;
    temp_lo_2 = temp_s0->resolution * temp_s0->init_bpm;
    temp_s0->tempo_base = temp_v0_3;
    temp_a0 = temp_s0->read_pos;
    temp_s0->step_counter = temp_v0_3;
    temp_s0->loop_pos = temp_a0;
    fifteen_ticks = g_spawns_base << 4;
    fifteen_ticks -= g_spawns_base;
    operand.divisor = clock_divisor(fifteen_ticks);
    temp_s0->start_pos = temp_v1_2;
    if ((u32) (temp_lo_2 * 0xA) < operand.divisor) {
        temp_lo_3 = (u32) (g_spawns_base * 0x258) / temp_lo_2;
        temp_s0->delta_step = (s16) temp_lo_3;
        temp_s0->tick_rem = (u16) temp_lo_3;
    } else {
        temp_lo_4 = (u32) (temp_s0->resolution * temp_s0->init_bpm * 0xA) / operand.divisor;
        temp_s0->delta_step = -1;
        temp_s0->tick_rem = (u16) temp_lo_4;
        if ((u32) (fifteen_ticks * 2) < (u32) ((u32) (temp_s0->resolution * temp_s0->init_bpm * 0xA) % operand.divisor)) {
            temp_s0->tick_rem = (u16) (temp_lo_4 + 1);
        }
    }
    temp_s0->tick_init = (u16) temp_s0->tick_rem;
    return var_s1 + temp_s2;
}

// cc: gcc-2.5.7
void _SsNoteOff(s16 sequence,s16 channel,u8 value) {
    SequenceState *state=g_ss_score_table[sequence]+channel;
    state->programs[state->channel]=value;
    state->step_counter=_SsReadDeltaValue(sequence,channel);
}

// cc: gcc-2.5.7
void _SsSndSetCres(s16 sequence,s16 channel,s16 value,u32 duration) {
    _SsSndSetVolData(sequence,channel,value,duration);
    g_ss_score_table[sequence][channel].flags |= 0x10;
    g_ss_score_table[sequence][channel].flags &= ~0x20;
}

// cc: gcc-2.5.7
void _SsSndSetRit(s16 arg0, s16 arg1) {
    s32 temp_t0;
    s32 var_v0_2;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_lo;
    u32 temp_v0;
    u32 temp_v1;
    u32 var_v0;
    SequenceState *temp_a3;

    temp_a3 = &g_ss_score_table[(s16)arg0][arg1];
    temp_t0 = temp_a3->tempo_diff;
    temp_v0 = temp_a3->tempo_cnt - 1;
    temp_a3->tempo_cnt = temp_v0;
    if (temp_t0 > 0) {
        if ((temp_v0 % (u32) temp_t0) == 0) {
            temp_v1 = temp_a3->cur_bpm;
            temp_a0 = temp_a3->tempo_ticks;
            if (temp_a0 < temp_v1) {
                var_v0 = temp_v1 - 1;
                goto update_tempo;
            }
            if (temp_v1 < temp_a0) {
                var_v0 = temp_v1 + 1;
update_tempo:
                temp_a3->cur_bpm = var_v0;
            }
            goto block_11;
        }
    } else {
        temp_v1 = temp_a3->cur_bpm;
        temp_a0_2 = temp_a3->tempo_ticks;
        if (temp_a0_2 < temp_v1) {
            temp_a3->cur_bpm = temp_t0 + temp_v1;
            var_v0_2 = temp_a3->cur_bpm < temp_a0_2;
            goto block_9;
        }
        if (temp_v1 < temp_a0_2) {
            temp_a3->cur_bpm = temp_v1 - temp_t0;
            temp_a0_2 = temp_a3->tempo_ticks;
            var_v0_2 = temp_a0_2 < temp_a3->cur_bpm;
block_9:
            if (var_v0_2 != 0) {
                temp_a3->cur_bpm = temp_a0_2;
            }
        }
block_11:
        temp_lo = (u32) (temp_a3->resolution * temp_a3->cur_bpm * 0xA) / (u32) (g_spawns_base * 0x3C);
        temp_a3->tick_rem = (s16) temp_lo;
        if ((s32)(temp_lo << 16) <= 0) {
            temp_a3->tick_rem = 1;
        }
        if ((temp_a3->tempo_cnt == 0) || (temp_a3->cur_bpm == temp_a3->tempo_ticks)) {
            g_ss_score_table[arg0][arg1].flags &= ~0x40;
            g_ss_score_table[arg0][arg1].flags &= ~0x80;
        }
    }
}

// cc: gcc-2.5.7
void _SsSndSetVolData(s32 arg0, s16 arg1, s16 arg2, u32 arg3) {
    s32 var_v1;
    s32 temp_v1;
    SequenceState *temp_a0;

    temp_a0 = &g_ss_score_table[(s16)arg0][arg1];
    temp_v1 = temp_a0->flags;
    if (temp_v1 & 4) return;
    if (temp_v1 & 0x100) return;
    if (arg2 == 0) return;
    {
        temp_a0->crescendo_step = arg2;
        temp_a0->crescendo_ticks = arg3;
        temp_a0->crescendo_target = arg2;
        var_v1 = arg2 < 0 ? -(s32)arg2 : (s32)arg2;
        temp_a0->crescendo_cnt = arg3;
        if (arg3 >= (u32) var_v1) {
            temp_a0->tempo_step = (s16) (arg3 / (u32) var_v1);
            return;
        }
        temp_a0->tempo_step = (s16) -(s16) ((u32) var_v1 / arg3);
    }
}

// cc: PsyQ 4.0
inline u32 _spu_2pitch(u32 atten, u32 rem) {
    u32 lower = atten << 12;
    u32 ratio = 0x103B;
    u32 upper = atten * ratio;
    s32 steps = rem / 32;
    s32 frac = rem % 32;
    s32 i;

    for (i = 0; i < steps; i++) {
        lower = atten * ratio;
        ratio *= 0x103B;
        ratio >>= 12;
        upper = atten * ratio;
    }
    return (lower + (((upper - lower) >> 5) * frac)) >> 12;
}

// cc: MASPSX
s32 _spu_FgetRXXa(s32 reg, s32 mode) {
    u16 v = D_8006AE10_n[reg];
    if (mode == -1) {
        return v;
    }
    return v << D_8006AE38;
}

// cc: cc1-psx-26
void _spu_FiDMA(void) {
    volatile s32 sp0;
    volatile s32 sp4;
    s32 i;

    if (D_80033550 == 0) {
        WASTE_TIME();
        WASTE_TIME();
        WASTE_TIME();
    }

    _spu_RXX->rxx.spucnt &= 0xFFCF;

    i = 0;
    while (_spu_RXX->rxx.spucnt & 0x30) {
        if (++i > 0xF00) {
            break;
        }
    }

    if (_spu_transferCallback) {
        _spu_transferCallback();
        return;
    }
    DeliverEvent(HwSPU, EvSpCOMP);
}

// cc: MASPSX
s32 _spu_Fr(void *addr, s32 size) {
    _spu_t_q(2, D_8006AE28_q << D_8006AE38);
    _spu_t_q(0);
    _spu_t_q(3, addr, size);
    return size;
}

// cc: unknown
void _spu_Fr_(s32 madr, u16 trans_addr, s32 bcr) {
    _spu_RXX->rxx.trans_addr = trans_addr;
    _spu_Fw1ts();
    _spu_RXX->rxx.spucnt |= SPU_CTRL_TRANSFER_MODE_DMA_READ;
    _spu_Fw1ts();
    _spu_FsetDelayR();
    *_spu_madr = madr;
    *_spu_bcr = (bcr << 16) | 16;
    _spu_dma_mode = SPU_DMA_MODE_READ;
    *_spu_chcr = DMA_CHCR_SPU_READ;
}

// cc: cc1-psx-26
static inline void _spu_FsetDelayR(void) {
    *D_80033518 = (*D_80033518 & 0xF0FFFFFF) | 0x22000000;
}

// cc: cc1-psx-26
static inline void _spu_FsetDelayW(void) {
    *D_80033518 = (*D_80033518 & 0xF0FFFFFF) | 0x20000000;
}

// cc: MASPSX
void _spu_FsetPCR(s32 on) {
    *D_8006AE20_r &= 0xFFF8FFFF;
    if (on) {
        *D_8006AE20_r |= 0x30000;
    } else {
        *D_8006AE20_r |= 0x50000;
    }
}

// cc: MASPSX
void _spu_FsetRXX(s32 reg, u32 val, s32 mode) {
    if (mode == 0) {
        D_8006AE10_n[reg] = val;
    } else {
        D_8006AE10_n[reg] = val >> D_8006AE38;
    }
}

// cc: cc1-psx-26
u32 _spu_FsetRXXa(s32 arg0, u32 arg1) {
    u32 temp_a3;
    u32 var_a1;

    var_a1 = arg1;
    if ((_spu_mem_mode != 0) && ((var_a1 % _spu_mem_mode_unit) != 0)) {
        var_a1 += _spu_mem_mode_unit;
        var_a1 &= ~_spu_mem_mode_unitM;
    }
    temp_a3 = var_a1 >> _spu_mem_mode_plus;

    switch (arg0) {
    case -1:
        return temp_a3 & 0xFFFF;
    case -2:
        return var_a1;
    default:
        _spu_RXX->raw[arg0] = temp_a3;
        return var_a1;
    }
}

// cc: MASPSX
s32 _spu_Fw(void *addr, s32 size) {
    if (D_8006AE2C_w == 0) {
        _spu_t_w(2, D_8006AE28_w << D_8006AE38);
        _spu_t_w(1);
        _spu_t_w(3, addr, size);
    } else {
        func_80028BB4_w(addr, size);
    }
    return size;
}

// cc: unknown
void _spu_Fw1ts(void) {
    volatile s32 counter;
    volatile s32 value;

    value = 13;
    counter = 0;

    while (counter < 60) {
        value = value * 13;
        counter++;
    }
}

// cc: gcc-2.7.2-psx
void _spu_FwaitFs(void) {
    volatile int i;
    volatile int sp4;

    sp4 = 13;
    for (i = 0; i < 0xF0; i++) {
        sp4 *= 3;
    }
}

// cc: unknown
static void _spu_FwriteByIO(void* data, u32 size) {
    u16 initStatus;
    s32 dmaTimer;
    s32 blockSize;
    u16 spucnt;
    u16* data16 = data;

	// TODO(jperos): 0x7FF is the 11 lowest bits. Should macro this in a way that makes sense for whatever this represents
    initStatus = _spu_RXX->rxx.spustat & 0x7FF;
    _spu_RXX->rxx.trans_addr = _spu_tsa;
    _spu_Fw1ts();

    while (size != 0)
    {
		// TODO(jperos): I've seen 0x40 in a few other transfers - is this max chunk size?
        if (size <= 0x40)
        {
            blockSize = size;
        }
        else
        {
            blockSize = 0x40;
        }

        dmaTimer = 0;
        while (dmaTimer < blockSize)
        {
            _spu_RXX->rxx.trans_fifo = *data16++;
             dmaTimer += 2;
        }

        spucnt = _spu_RXX->rxx.spucnt;
        spucnt &= ~SPU_CTRL_TRANSFER_MODE_DMA_READ;
        spucnt |= SPU_CTRL_TRANSFER_MODE_MANUAL_WRITE;
        _spu_RXX->rxx.spucnt = spucnt;
        _spu_Fw1ts();

        dmaTimer = 0;
        while (_spu_RXX->rxx.spustat & SPU_STAT_MASK_DATA_TRANSFER_BUSY)
        {
            if (++dmaTimer > DMA_TIMEOUT)
            {
                printf("SPU:T/O [%s]\n", "wait (wrdy H -> L)");
                break;
            }
        }

        _spu_Fw1ts();
        _spu_Fw1ts();

        size -= blockSize;
    }

    spucnt = _spu_RXX->rxx.spucnt;
    spucnt &= ~SPU_CTRL_TRANSFER_MODE_DMA_READ;
    spucnt |= SPU_CTRL_TRANSFER_MODE_STOP;
    _spu_RXX->rxx.spucnt = spucnt;

    dmaTimer = 0;
    while ((_spu_RXX->rxx.spustat & 0x7FF) != initStatus)
    {
        if (++dmaTimer > DMA_TIMEOUT)
        {
            printf("SPU:T/O [%s]\n", "wait (dmaf clear/W)");
            break;
        }
    }
}

// cc: cc1-psx-26
void _spu_gcSPU(void) {
    s32 i, j;

    for (i = 0; i <= D_80033560;) {
        if (_spu_memList[i].addr & 0x80000000) {
            for (j = i + 1; true; j++) {
                if (_spu_memList[j].addr != 0x2FFFFFFF) {
                    break;
                }
            }
            if ((_spu_memList[j].addr & 0x80000000) &&
                ((_spu_memList[j].addr & 0x0FFFFFFF) ==
                 ((_spu_memList[i].addr & 0x0FFFFFFF) +
                  _spu_memList[i].size))) {
                _spu_memList[j].addr = 0x2FFFFFFF;
                _spu_memList[i].size += _spu_memList[j].size;
                continue;
            }
        }
        i++;
    }
    for (i = 0; i <= D_80033560; i++) {
        if (_spu_memList[i].size == 0) {
            _spu_memList[i].addr = 0x2FFFFFFF;
        }
    }
    for (i = 0; i <= D_80033560; i++) {
        if (_spu_memList[i].addr & 0x40000000) {
            break;
        }
        for (j = i + 1; j <= D_80033560; j++) {
            if (_spu_memList[j].addr & 0x40000000) {
                break;
            }
            if ((_spu_memList[j].addr & 0x0FFFFFFF) <
                (_spu_memList[i].addr & 0x0FFFFFFF)) {
                u32 swapAddr = _spu_memList[i].addr;
                u32 swapSize = _spu_memList[i].size;
                _spu_memList[i].addr = _spu_memList[j].addr;
                _spu_memList[i].size = _spu_memList[j].size;
                _spu_memList[j].addr = swapAddr;
                _spu_memList[j].size = swapSize;
            }
        }
    }
    for (i = 0; i <= D_80033560; i++) {
        if (_spu_memList[i].addr & 0x40000000) {
            break;
        }
        if (_spu_memList[i].addr == 0x2FFFFFFF) {
            _spu_memList[i].addr = _spu_memList[D_80033560].addr;
            _spu_memList[i].size = _spu_memList[D_80033560].size;
            D_80033560 = i;
            break;
        }
    }
    for (i = D_80033560 - 1; i >= 0; i--) {
        if (!(_spu_memList[i].addr & 0x80000000)) {
            break;
        }
        _spu_memList[i].addr &= 0x0FFFFFFF;
        _spu_memList[i].addr |= 0x40000000;
        _spu_memList[i].size += _spu_memList[D_80033560].size;
        D_80033560 = i;
    }
}

// cc: unknown
long _spu_init(long bHot) {
    u32 dmaTimer;
    int i;

    *_spu_sys_pcr |= DMA_DPCR_SPU_PRIORITY_HIGH | DMA_DPCR_MASK_DMA4_ENABLE;
    _spu_RXX->rxx.main_vol.left = 0;
    _spu_RXX->rxx.main_vol.right = 0;
    _spu_RXX->rxx.spucnt = 0;
    _spu_transMode = 0;
    _spu_addrMode = 0;
    _spu_tsa = 0;
    _spu_Fw1ts();
    _spu_RXX->rxx.main_vol.left = 0;
    _spu_RXX->rxx.main_vol.right = 0;

    dmaTimer = 0;
    while (_spu_RXX->rxx.spustat & 0x7FF)
    {
        if (++dmaTimer > DMA_TIMEOUT)
        {
            printf("SPU:T/O [%s]\n", "wait (reset)");
            break;
        }
    }

	// TODO(jperos): These are definitely macros
    _spu_mem_mode = 2;
    _spu_mem_mode_plus = 3;
    _spu_mem_mode_unit = 8;
    _spu_mem_mode_unitM = 7;
    _spu_RXX->rxx.data_trans = 4;

    _spu_RXX->rxx.rev_vol.left = 0;
    _spu_RXX->rxx.rev_vol.right = 0;
    _spu_RXX->rxx.key_off[0] = 0xFFFF;
    _spu_RXX->rxx.key_off[1] = 0xFFFF;
    _spu_RXX->rxx.rev_mode[0] = 0;
    _spu_RXX->rxx.rev_mode[1] = 0;

    for (i = 0; i < 10; i++)
    {
        _spu_RQ[i] = 0;
    }

    if (!bHot)
    {
        _spu_RXX->rxx.chan_fm[0] = 0;
        _spu_RXX->rxx.chan_fm[1] = 0;
        _spu_RXX->rxx.noise_mode[0] = 0;
        _spu_RXX->rxx.noise_mode[1] = 0;
        _spu_RXX->rxx.cd_vol.left = 0;
        _spu_RXX->rxx.cd_vol.right = 0;
        _spu_RXX->rxx.ex_vol.left = 0;
        _spu_RXX->rxx.ex_vol.right = 0;
        _spu_tsa = _SPU_DEFAULT_ADDR;

        _spu_FwriteByIO(&_spu_dummy, ARRAY_COUNT(_spu_dummy));

        for(i = 0; i < NUM_VOICES; i++)
        {
            _spu_RXX->rxx.voice[i].volume.left = 0; /* left volume */
            _spu_RXX->rxx.voice[i].volume.right = 0; /* right volume */
            _spu_RXX->rxx.voice[i].pitch = 0x3fff;  /* pitch */
            _spu_RXX->rxx.voice[i].addr = _SPU_DEFAULT_ADDR;  /* addr */
            _spu_RXX->rxx.voice[i].adsr[0] = 0; /* adsr1 */
            _spu_RXX->rxx.voice[i].adsr[1] = 0; /* adsr2 */
        }

        _spu_RXX->rxx.key_on[0] = 0xFFFF;
        _spu_RXX->rxx.key_on[1] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_RXX->rxx.key_off[0] = 0xFFFF;
        _spu_RXX->rxx.key_off[1] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }

    _spu_inTransfer = 1;
    _spu_RXX->rxx.spucnt = SPU_CTRL_MASK_MUTE_SPU | SPU_CTRL_MASK_SPU_ENABLE;
    _spu_transferCallback = NULL;
    _spu_IRQCallback = NULL;
    return 0;
}

// cc: unknown
u_long _spu_isTransferIdle(void) {
    return g_SpuTransferCompleted == 0;
}

// cc: cc1-psx-26
void _spu_r_(s32 arg0, u16 arg1, s32 arg2) {
    volatile s32 sp0;
    volatile s32 sp4;

    _spu_RXX->rxx.trans_addr = arg1;

    WASTE_TIME();
    WASTE_TIME();

    _spu_RXX->rxx.spucnt |= 0x30;

    WASTE_TIME();
    WASTE_TIME();

    _spu_FsetDelayR();
    *D_80033508 = arg0;
    *D_8003350C = (arg2 << 0x10) | 0x10;
    D_80033550 = 1;
    *D_80033510 = 0x01000200;
}

// cc: cc1-psx-26
s32 _spu_read(s32 arg0, u32 size) {
    _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(0);
    _spu_t(3, arg0, size);
    return size;
}

// cc: cc1-psx-26
s32 _spu_reset(void) {
    volatile s32 sp0;
    volatile s32 sp4;
    u16 cnt;

    cnt = _spu_RXX->rxx.spucnt;
    _spu_RXX->rxx.spucnt = cnt & 0x7FCF;
    WASTE_TIME();
    cnt &= 0xFFCF;
    _spu_RXX->rxx.spucnt = cnt;
    return 0;
}

// cc: unknown
long _spu_resetTransferControl(void) {
    volatile long i;
    volatile long delay;
    u_short cnt;

    cnt = g_SpuRegBase->raw[0xD5];
    g_SpuRegBase->raw[0xD5] = cnt & 0x7FCF;

    delay = 0xD;
    i = 0;
    while (i < 0xF0) {
        delay *= 3;
        i++;
    }

    {
        volatile u_short *base = g_SpuRegBase;

        cnt &= 0xFFCF;
        base[0xD5] = cnt;
    }
    return 0;
}

// cc: cc1-psx-26
void _spu_setReverbAttr(struct rev_param_entry* arg0) {
    u32 mask = arg0->flags;
    bool bSetAll = arg0->flags == 0;

    if (bSetAll || mask & SPU_REV_ATTR_DAPF1) {
        _spu_RXX->rxx.dAPF1 = arg0->dAPF1;
    }
    if (bSetAll || mask & SPU_REV_ATTR_DAPF2) {
        _spu_RXX->rxx.dAPF2 = arg0->dAPF2;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VIIR) {
        _spu_RXX->rxx.vIIR = arg0->vIIR;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VCOMB1) {
        _spu_RXX->rxx.vCOMB1 = arg0->vCOMB1;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VCOMB2) {
        _spu_RXX->rxx.vCOMB2 = arg0->vCOMB2;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VCOMB3) {
        _spu_RXX->rxx.vCOMB3 = arg0->vCOMB3;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VCOMB4) {
        _spu_RXX->rxx.vCOMB4 = arg0->vCOMB4;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VWALL) {
        _spu_RXX->rxx.vWALL = arg0->vWALL;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VAPF1) {
        _spu_RXX->rxx.vAPF1 = arg0->vAPF1;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VAPF2) {
        _spu_RXX->rxx.vAPF2 = arg0->vAPF2;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLSAME) {
        _spu_RXX->rxx.mLSAME = arg0->mLSAME;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRSAME) {
        _spu_RXX->rxx.mRSAME = arg0->mRSAME;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLCOMB1) {
        _spu_RXX->rxx.mLCOMB1 = arg0->mLCOMB1;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRCOMB1) {
        _spu_RXX->rxx.mRCOMB1 = arg0->mRCOMB1;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLCOMB2) {
        _spu_RXX->rxx.mLCOMB2 = arg0->mLCOMB2;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRCOMB2) {
        _spu_RXX->rxx.mRCOMB2 = arg0->mRCOMB2;
    }
    if (bSetAll || mask & SPU_REV_ATTR_DLSAME) {
        _spu_RXX->rxx.dLSAME = arg0->dLSAME;
    }
    if (bSetAll || mask & SPU_REV_ATTR_DRSAME) {
        _spu_RXX->rxx.dRSAME = arg0->dRSAME;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLDIFF) {
        _spu_RXX->rxx.mLDIFF = arg0->mLDIFF;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRDIFF) {
        _spu_RXX->rxx.mRDIFF = arg0->mRDIFF;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLCOMB3) {
        _spu_RXX->rxx.mLCOMB3 = arg0->mLCOMB3;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRCOMB3) {
        _spu_RXX->rxx.mRCOMB3 = arg0->mRCOMB3;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLCOMB4) {
        _spu_RXX->rxx.mLCOMB4 = arg0->mLCOMB4;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRCOMB4) {
        _spu_RXX->rxx.mRCOMB4 = arg0->mRCOMB4;
    }
    if (bSetAll || mask & SPU_REV_ATTR_DLDIFF) {
        _spu_RXX->rxx.dLDIFF = arg0->dLDIFF;
    }
    if (bSetAll || mask & SPU_REV_ATTR_DRDIFF) {
        _spu_RXX->rxx.dRDIFF = arg0->dRDIFF;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLAPF1) {
        _spu_RXX->rxx.mLAPF1 = arg0->mLAPF1;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRAPF1) {
        _spu_RXX->rxx.mRAPF1 = arg0->mRAPF1;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MLAPF2) {
        _spu_RXX->rxx.mLAPF2 = arg0->mLAPF2;
    }
    if (bSetAll || mask & SPU_REV_ATTR_MRAPF2) {
        _spu_RXX->rxx.mRAPF2 = arg0->mRAPF2;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VLIN) {
        _spu_RXX->rxx.vLIN = arg0->vLIN;
    }
    if (bSetAll || mask & SPU_REV_ATTR_VRIN) {
        _spu_RXX->rxx.vRIN = arg0->vRIN;
    }
}

// cc: unknown
void _spu_setTransferCompletionFlag(long completed) {
    if (completed == 1) {
        g_SpuTransferCompleted = 0;
    } else {
        g_SpuTransferCompleted = 1;
    }
}

// cc: unknown
void _spu_startDmaTransfer(u_long ramAddr, u_short spuAddr, u_long words) {
    u_long addr = ramAddr;
    volatile long i;
    volatile long delay;
    u_short cnt;
    u_long value;

    g_SpuRegBase->raw[0xD3] = spuAddr;

    delay = 0xD;
    i = 0;
    while (i < 0xF0) {
        delay *= 3;
        i++;
    }

    delay = 0xD;
    i = 0;
    while (i < 0xF0) {
        delay *= 3;
        i++;
    }

    cnt = g_SpuRegBase->raw[0xD5];
    g_SpuRegBase->raw[0xD5] = cnt | 0x30;

    delay = 0xD;
    i = 0;
    while (i < 0xF0) {
        delay *= 3;
        i++;
    }

    delay = 0xD;
    i = 0;
    while (i < 0xF0) {
        delay *= 3;
        i++;
    }

    value = *g_SpuDelayReg;
    value &= 0xF0FFFFFF;
    value |= 0x22000000;
    *g_SpuDelayReg = value;

    *g_SpuDmaMadr = addr;
    *g_SpuDmaBcr = (words << 0x10) | 0x10;
    g_SpuTransferIsRead = 1;
    *g_SpuDmaChcr = 0x01000200;
}

// cc: cc1-psx-26
s32 _spu_t(s32 arg0, ...) {
    s32 var_a2;
    s32 i;
    u32 addr;
    va_list args;
    u32 count;
    u16 ck2;
    u16 cnt;

    va_start(args, arg0);

    switch (arg0) {
    case 2:
        count = va_arg(args, u32);
        _spu_tsa = count >> _spu_mem_mode_plus;
        _spu_RXX->rxx.trans_addr = _spu_tsa;
        break;

    case 1:
        D_80033550 = 0;
        i = 0;
        while (_spu_RXX->rxx.trans_addr != _spu_tsa) {
            if (++i > 0xF00) {
                return -2;
            }
        }

        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x20;
        _spu_RXX->rxx.spucnt = cnt;
        break;

    case 0:
        D_80033550 = 1;

        i = 0;
        while (_spu_RXX->rxx.trans_addr != _spu_tsa) {
            if (++i > 0xF00) {
                return -2;
            }
        }

        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x30;
        _spu_RXX->rxx.spucnt = cnt;
        break;

    case 3:
        if (D_80033550 == 1) {
            ck2 = 0x30;
        } else {
            ck2 = 0x20;
        }

        i = 0;
        while ((_spu_RXX->rxx.spucnt & 0x30) != ck2) {
            if (++i > 0xF00) {
                return -2;
            }
        }

        if (D_80033550 == 1) {
            _spu_FsetDelayR();
        } else {
            _spu_FsetDelayW();
        }

        count = va_arg(args, u32);
        D_80033554 = count;
        count = va_arg(args, u32);
        D_80033558 = (count / 64);
        D_80033558 += ((count % 64) ? 1 : 0);
        *D_80033508 = D_80033554;
        *D_8003350C = (D_80033558 << 0x10) | 0x10;
        if (D_80033550 == 1) {
            var_a2 = 0x01000200;
        } else {
            var_a2 = 0x01000201;
        }
        *D_80033510 = var_a2;
        break;
    }
    return 0;
}

// cc: unknown
void _spu_transferCallback(void) {
    volatile long i;
    volatile long delay;
    u_short cnt;
    long wait;
    void (*callback)(void);

    if (g_SpuTransferIsRead == 0) {
        delay = 0xD;
        i = 0;
        while (i < 0xF0) {
            delay *= 3;
            i++;
        }

        delay = 0xD;
        i = 0;
        while (i < 0xF0) {
            delay *= 3;
            i++;
        }

        delay = 0xD;
        i = 0;
        while (i < 0xF0) {
            delay *= 3;
            i++;
        }
    }

    cnt = g_SpuRegBase->raw[0xD5];
    g_SpuRegBase->raw[0xD5] = cnt & 0xFFCF;

    wait = 0;
    if ((g_SpuRegBase->raw[0xD5] & 0x30) != 0) {
        while (1) {
            wait++;
            if (wait >= 0xF01) {
                break;
            }
            if ((g_SpuRegBase->raw[0xD5] & 0x30) == 0) {
                wait--;
                break;
            }
        }
    }

    if (g_SpuTransferCallback != 0) {
        callback = (void (*)(void))g_SpuTransferCallback;
        callback();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

// cc: cc1-psx-26
s32 _spu_write(u8* arg0, u32 size) {

    if (_spu_transMode != 0) {
        _spu_writeByIO(arg0, size);
        return size;
    }
    _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(1);
    _spu_t(3, arg0, size);
    return size;
}

// cc: gcc-2.7.2-psx
void _spu_writeByIO(unsigned char* addr, u_long size) {
    unsigned short spustat;
    int num_to_trans;
    unsigned short* cur_pos;
    int spustat_cur;
    int i;
    unsigned short cnt;
    unsigned timeout;

    cur_pos = (unsigned short*)addr;
    spustat = SPUR(spustat) & 0x7FF;
    SPUW(trans_addr, _spu_tsa);
    _spu_FwaitFs();
    while (size > 0) {
        num_to_trans = (size > 0x40) ? 0x40 : size;
        for (i = 0; i < num_to_trans; i += 2) {
            SPUW(trans_fifo, *cur_pos++);
        }
        cnt = SPUR(spucnt);
        cnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
        cnt |= SPU_CTRL_MASK_TRANSFER_MANUAL_WRITE;
        SPUW(spucnt, cnt);
        _spu_FwaitFs();
        timeout = 0;
        while (SPUR(spustat) & 0x400) {
            timeout++;
            if (timeout > 0xF00) {
                printf("SPU:T/O [%s]\n", "wait (wrdy H -> L)");
                break;
            }
        }
        _spu_FwaitFs();
        _spu_FwaitFs();
        size -= num_to_trans;
    }
    cnt = SPUR(spucnt);
    cnt &= ~SPU_CTRL_MASK_SRAM_TRANSFER_MODE;
    SPUW(spucnt, cnt);
    timeout = 0;
    spustat_cur = SPUR(spustat) & 0x7FF;
    while (spustat_cur != spustat) {
        timeout++;
        if (timeout > 0xF00) {
            printf("SPU:T/O [%s]\n", "wait (dmaf clear/W)");
            return;
        }
        spustat_cur = SPUR(spustat) & 0x7FF;
    }
}

// cc: gcc-2.8.1-psx
static inline void assign(u16 val, s16* out) {
    u32 offset = 0x8000;
    u32 uval = val;

    if (uval >= 0x4000) {
        *out = uval - offset;
    } else {
        *out = val;
    }
}

// cc: gcc-2.5.7
static inline u16 clamp_rate4(const u16 *rate) {
    u16 value = *rate;
    if (value < 16) return *rate;
    return 15;
}

// cc: gcc-2.5.7
static __inline__ u32 clock_divisor(u32 ticks) {
    return ticks << 2;
}

// cc: MASPSX
static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    for (n--; n != -1; n--) {
        *dst++ = *src++;
    }
}

// cc: unknown
static inline void copy_reverb_attr(SpuReverbRegAttr *dst, SpuReverbRegAttr *src) {
    u_char *d = (u_char *)dst;
    u_char *s = (u_char *)src;
    long size = sizeof(SpuReverbRegAttr) - 1;

    while (size != -1) {
        *d++ = *s++;
        size--;
    }
}

// cc: gcc-2.5.7
static inline u16 encode_attack(s32 mode) {
    switch (mode) {
    case 1: return 0;
    case 5: return 128;
    default: return 0;
    }
}

// cc: gcc-2.5.7
static inline u16 encode_release(s32 mode) {
    switch (mode) {
    case 3: return 0;
    case 7: return 32;
    default: return 0;
    }
}

// cc: gcc-2.5.7
static inline u16 encode_sustain(s32 mode) {
    switch (mode) {
    case 1: return 0;
    case 3: return 256;
    case 5: return 512;
    case 7: return 768;
    default: return 256;
    }
}

// cc: gcc-2.5.7
static __inline__ u32 finish_chunk(u32 remaining, s32 event) {
    _spu_crwa_cb(event);
    return remaining - 0x400;
}

// cc: MASPSX
void func_800293BC(void) {
    *D_8006AE24 = (*D_8006AE24 & 0xF0FFFFFF) | 0x20000000;
}

// cc: MASPSX
void func_800293E4(void) {
    *D_8006AE24 = (*D_8006AE24 & 0xF0FFFFFF) | 0x22000000;
}

// cc: MASPSX
void func_80029474(void *f) {
    DMACallback(4, f);
}

// cc: MASPSX
void func_8004BC34(void *f) {
    InterruptCallback(9, f);
}

// cc: MASPSX
u32 func_8004BCC4(void *addr, u32 size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fw_p(addr, size);
    if (D_8006AE48_p == 0) {
        D_8006AE44_p = 0;
    }
    return size;
}

// cc: MASPSX
void func_8004BD24(s32 v) {
    if (v != D_8006AE48) {
        D_8006AE48 = v;
    }
}

// cc: MASPSX
void func_80051F14(s32 *p) {
    *p = D_8006ADB4;
}

// cc: cc1-psx-26
static inline u16 inline_fn(u16 arg0, u16 arg1) { return arg0 & arg1; }

// cc: GCC 2.6.3
static inline void psyq_spu_copy_reverb_parameters(
    psyq_spu_reverb_parameters_t* destination, const psyq_spu_reverb_parameters_t* source) {
    u8* destination_bytes = (u8*)destination;
    const u8* source_bytes = (const u8*)source;
    u32 size = sizeof(*destination);
    while (size--)
        *destination_bytes++ = *source_bytes++;
}

// cc: unknown
void spu_delay()
{
    volatile int i;
    volatile int x;

    for (i = 0; i < 0xF0; i++)
        x = x * 3;
}

// cc: unknown
void spu_mem_compact()
{
    int i, j, n;
    BLK *tbl, *cur, *p;
    unsigned long a, b, size, t;

    i = 0;
    n = spu_malloc_max;
    tbl = spu_malloc_tbl;
    if (n > 0) {
        cur = tbl;
        do {
            a = cur->addr;
            j = i + 1;
            if (a & BLK_FREE) {
                p = tbl + j;
                while (1) {
                    b = p->addr;
                    if (b != BLK_DEAD)
                        break;
                    p++;
                }
                if ((b & BLK_FREE) && (b & BLK_MASK) == (a & BLK_MASK) + cur->size) {
                    p->addr = BLK_DEAD;
                    cur->size = cur->size + p->size;
                    continue;
                }
            }
            i = j;
            cur++;
        } while (i < n);
        i = 0;
    }
    if (n > 0) {
        cur = tbl;
        do {
            if (cur->addr & BLK_END)
                break;
            j = i + 1;
            if (i < n - 1) {
                p = tbl + j;
                do {
                    b = p->addr;
                    if (b & BLK_END)
                        break;
                    if ((b & BLK_MASK) < (cur->addr & BLK_MASK)) {
                        t = cur->addr;
                        cur->addr = b;
                        size = cur->size;
                        cur->size = p->size;
                        p->addr = t;
                        p->size = size;
                    }
                    j++;
                    p++;
                } while (j < n);
            }
            i = i + 1;
            cur++;
        } while (i < n);
        i = 0;
    }
    if (n > 0) {
        cur = tbl;
        do {
            if (cur->addr & BLK_END)
                break;
            if (cur->addr == BLK_DEAD) {
                p = tbl + spu_malloc_next;
                cur->addr = p->addr;
                cur->size = p->size;
                spu_malloc_next = i;
                break;
            }
            i++;
            cur++;
        } while (i != n);
    }
}

// cc: unknown
void spu_mem_dump()
{
    int i;

    spu_mem_compact();
    for (i = 0; i <= spu_malloc_max; i++) {
        printf(spu_malloc_dump_fmt, i, spu_malloc_tbl[i].addr, spu_malloc_tbl[i].size);
        if (spu_malloc_tbl[i].addr & BLK_END)
            return;
    }
}

// cc: unknown
int spu_transfer_pending()
{
    if (spu_transfer_idle == 0)
        return 1;
    return 0;
}
