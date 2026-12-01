/* libsnd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void KeyOnCheck(void) {}

// cc: cc1-psx-26
void SeAutoPan(s16 voice, s16 start_pan, s16 end_pan, s16 delta_time) {
    if (start_pan != end_pan) {
        _svm_voice[voice].auto_pan = 1;
        _svm_voice[voice].start_pan = start_pan;
        _svm_voice[voice].end_pan = end_pan;

        if (klabs(start_pan - end_pan) < delta_time) {
            _svm_voice[voice].unk2a = 1;
            _svm_voice[voice].unk2c = delta_time / (start_pan - end_pan);
            _svm_voice[voice].unk2e = delta_time / (start_pan - end_pan);
        } else {
            _svm_voice[voice].unk2c = 0;
            _svm_voice[voice].unk2a = (start_pan - end_pan) / delta_time;
        }
    }
}

// cc: cc1-psx-26
void SeAutoVol(s16 voice, s16 start_vol, s16 end_vol, s16 delta_time) {
    if (start_vol != end_vol) {
        _svm_voice[voice].auto_vol = 1;
        _svm_voice[voice].start_vol = start_vol;
        _svm_voice[voice].end_vol = end_vol;

        if (klabs(start_vol - end_vol) < delta_time) {
            _svm_voice[voice].unk1e = 1;
            _svm_voice[voice].unk20 = delta_time / (start_vol - end_vol);
            _svm_voice[voice].unk22 = delta_time / (start_vol - end_vol);
        } else {
            _svm_voice[voice].unk20 = 0;
            _svm_voice[voice].unk1e = (start_vol - end_vol) / delta_time;
        }
    }
}

// cc: cc1-psx-26
void SePitchBend(u8 voice, s16 arg1) {
    s32 tone;
    u16 note;
    u16 pbend;
    int pos;
    pos = voice * 8;

    if (voice >= 0 && voice < NUM_SPU_CHANNELS) {
        _svm_cur.field_7_fake_program = _svm_voice[voice].unk10;
        _svm_cur.field_C_vag_idx = _svm_voice[voice].tone;
        _svm_cur.field_0x1a = voice;
        tone =
            _svm_cur.field_C_vag_idx + (_svm_cur.field_7_fake_program * 0x10);
        if (arg1 >= 0) {
            note = _svm_voice[voice].note + (arg1 * _svm_tn[tone].pbmax) / 0x7F;
            pbend = (arg1 * _svm_tn[tone].pbmax) % 0x7F;
        } else {
            note =
                (_svm_voice[voice].note + (arg1 * _svm_tn[tone].pbmin) / 0x7F) -
                1;
            pbend = ((arg1 * _svm_tn[tone].pbmin) / 0x7F) + 0x7F;
        }
        _svm_sreg_buf[pos + 2] = note2pitch2(note, pbend);
        _svm_sreg_dirty[voice] |= 4;
    }
}

// cc: cc1-psx-26
void SetAutoPan(s16 voice) {
    u32 voll_t, volr_t;
    u16 voll, volr;
    s16 pos;
    char new_var;
    u16 new_var2;
    s32 mvol_scaled;

    pos = voice * 8;
    if (_svm_voice[voice].unk2c != 0) {
        if (_svm_voice[voice].unk2e-- > 0) {
            return;
        }
        _svm_voice[voice].unk2e = _svm_voice[voice].unk2c;
    }
    _svm_voice[voice].start_pan += _svm_voice[voice].unk2a;
    if (_svm_voice[voice].unk2a > 0) {
        if (_svm_voice[voice].start_pan >= _svm_voice[voice].end_pan) {
            _svm_voice[voice].start_pan = _svm_voice[voice].end_pan;
            _svm_voice[voice].auto_pan = 0;
        }
    } else if (_svm_voice[voice].unk2a < 0) {
        if (_svm_voice[voice].start_pan <= _svm_voice[voice].end_pan) {
            _svm_voice[voice].start_pan = _svm_voice[voice].end_pan;
            _svm_voice[voice].auto_pan = 0;
        }
    }
    new_var = _svm_voice[voice].start_pan;
    _svm_cur.field_0x5 = new_var;
    mvol_scaled = _svm_vh->mvol * 0x3FFF;

    voll_t = ((_svm_cur.field_4_voll * mvol_scaled) / 0x7F) / 0x7F;
    volr_t = ((_svm_cur.field_4_voll * mvol_scaled) / 0x7F) / 0x7F;

    voll_t =
        ((voll_t * _svm_cur.field_A_mvol * _svm_cur.field_D_vol) / 0x7F) / 0x7F;
    volr_t =
        ((volr_t * _svm_cur.field_A_mvol * _svm_cur.field_D_vol) / 0x7F) / 0x7F;

    if (_svm_cur.field_E_pan < 0x40) {
        voll = voll_t;
        volr = (volr_t * _svm_cur.field_E_pan) / 0x40;
    } else {
        voll = (voll_t * (0x7F - _svm_cur.field_E_pan)) / 0x40;
        volr = volr_t;
    }

    if (_svm_cur.field_B_mpan < 0x40) {
        volr = (volr * _svm_cur.field_B_mpan) / 0x40;
    } else {
        voll = (voll * (0x7F - _svm_cur.field_B_mpan)) / 0x40;
    }
    new_var2 = new_var;
    if (new_var2 < 0x40) {
        volr = (volr * new_var2) / 0x40;
    } else {
        voll = (voll * (0x7F - new_var2)) / 0x40;
    }

    if (_svm_stereo_mono == 1) {
        if (volr > voll) {
            voll = volr;
        } else {
            volr = voll;
        }
    }
    _svm_sreg_buf[pos + 0] = voll;
    _svm_sreg_buf[pos + 1] = volr;
    _svm_sreg_dirty[voice] |= 3;
}

// cc: cc1-psx-26
void SetAutoVol(s16 voice) {
    s16 temp_v1_3;
    u32 voll_t, volr_t;
    u16 voll, volr;
    s16 pos;
    s32 mvol_scaled;

    pos = voice * 8;
    if (_svm_voice[voice].unk20 != 0) {
        if (_svm_voice[voice].unk22-- > 0) {
            return;
        }
        _svm_voice[voice].unk22 = _svm_voice[voice].unk20;
    }
    _svm_voice[voice].start_vol += _svm_voice[voice].unk1e;
    if (_svm_voice[voice].unk1e > 0) {
        if (_svm_voice[voice].start_vol >= _svm_voice[voice].end_vol) {
            _svm_voice[voice].start_vol = _svm_voice[voice].end_vol;
            _svm_voice[voice].auto_vol = 0;
        }
    } else if (_svm_voice[voice].unk1e < 0) {
        if (_svm_voice[voice].start_vol <= _svm_voice[voice].end_vol) {
            _svm_voice[voice].start_vol = _svm_voice[voice].end_vol;
            _svm_voice[voice].auto_vol = 0;
        }
    }
    temp_v1_3 = _svm_voice[voice].start_vol;
    _svm_cur.field_4_voll = temp_v1_3;
    mvol_scaled = _svm_vh->mvol * 0x3FFF;

    voll_t = ((temp_v1_3 * mvol_scaled) / 0x7F) / 0x7F;
    volr_t = ((temp_v1_3 * mvol_scaled) / 0x7F) / 0x7F;

    voll_t =
        ((voll_t * _svm_cur.field_A_mvol * _svm_cur.field_D_vol) / 0x7F) / 0x7F;
    volr_t =
        ((volr_t * _svm_cur.field_A_mvol * _svm_cur.field_D_vol) / 0x7F) / 0x7F;

    if (_svm_cur.field_E_pan < 0x40) {
        voll = voll_t;
        volr = (volr_t * _svm_cur.field_E_pan) / 0x40;
    } else {
        voll = (voll_t * (0x7F - _svm_cur.field_E_pan)) / 0x40;
        volr = volr_t;
    }

    if (_svm_cur.field_B_mpan < 0x40) {
        volr = (volr * _svm_cur.field_B_mpan) / 0x40;
    } else {
        voll = (voll * (0x7F - _svm_cur.field_B_mpan)) / 0x40;
    }

    if (_svm_cur.field_0x5 < 0x40) {
        volr = (volr * _svm_cur.field_0x5) / 0x40;
    } else {
        voll = (voll * (0x7F - _svm_cur.field_0x5)) / 0x40;
    }

    if (_svm_stereo_mono == 1) {
        if (volr > voll) {
            voll = volr;
        } else {
            volr = voll;
        }
    }
    _svm_sreg_buf[pos + 0] = voll;
    _svm_sreg_buf[pos + 1] = volr;
    _svm_sreg_dirty[voice] |= 3;
}

// cc: cc1-psx-26
void Snd_SetPlayMode(s16 arg0, s16 arg1, u8 arg2, s16 arg3) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];

    _ss_score[arg0][arg1].unk90 &= ~0x200;
    _ss_score[arg0][arg1].unk90 &= ~4;
    score->unk46 = arg3;

    if (arg2 == 1) {
        _ss_score[arg0][arg1].unk90 |= 1;
        score->unk48 = 0;
        score->unk2b = 1;
        SpuVmSetSeqVol(arg0 | (arg1 << 8), score->unk74, score->unk76, 0);
    } else if (arg2 == 0) {
        _ss_score[arg0][arg1].unk90 |= 2;
    }
}

// cc: MASPSX
void SpuSetVoiceAttr(SpuVoiceAttr *attributes) {
    volatile struct { int counter; unsigned int accumulator; } work;
    int voiceIndex;
    int registerIndex;
    unsigned int mask;
    int allFields;
    int volumeMode;
    unsigned int value;
    int envelopeMode;
    unsigned int note;
    /* ASM_BARRIER: Keep loaded hardware register in $v0 before masking into $v1. */
    register unsigned short currentEnvelope __asm__("$2");
    /* ASM_BARRIER: Keep masked hardware register in $v1 across envelope combine. */
    register unsigned int preservedBits __asm__("$3");

    mask = attributes->mask;
    allFields = (mask == 0);
    /* The address helper takes halfword indices. Convert that same index to
     * the complete channel block, preserving the live hardware-bank root. */
    for (voiceIndex = 0; voiceIndex < 24; voiceIndex++) {
        if (attributes->voice & (1 << voiceIndex)) {
            registerIndex = voiceIndex * 8;
            if (allFields || (mask & 0x10)) {
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->pitch = attributes->pitch;
            }
            if (allFields || (mask & 0x40)) {
                _spu_voice_centerNote[voiceIndex] = attributes->sample_note;
            }
            if (allFields || (mask & 0x20)) {
                value = _spu_voice_centerNote[voiceIndex];
                note = attributes->note;
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->pitch =
                    _spu_note2pitch(value >> 8, value & 0xFF, note >> 8, note & 0xFF);
            }
            if (allFields || (mask & 0x1)) {
                volumeMode = 0;
                value = attributes->volume.left & 0x7FFF;
                if (allFields || (mask & 0x4)) {
                    switch (attributes->volmode.left) {
                    case 1:
                        volumeMode = 0x8000;
                        break;
                    case 2:
                        volumeMode = 0x9000;
                        break;
                    case 3:
                        volumeMode = 0xA000;
                        break;
                    case 4:
                        volumeMode = 0xB000;
                        break;
                    case 5:
                        volumeMode = 0xC000;
                        break;
                    case 6:
                        volumeMode = 0xD000;
                        break;
                    case 7:
                        volumeMode = 0xE000;
                        break;
                    }
                }
                if (volumeMode != 0) {
                    if (attributes->volume.left >= 0x80) {
                        value = 0x7F;
                    } else if (attributes->volume.left < 0) {
                        value = 0;
                    }
                }
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->left = value | volumeMode;
            }
            if (allFields || (mask & 0x2)) {
                volumeMode = 0;
                value = attributes->volume.right & 0x7FFF;
                if (allFields || (mask & 0x8)) {
                    switch (attributes->volmode.right) {
                    case 1:
                        volumeMode = 0x8000;
                        break;
                    case 2:
                        volumeMode = 0x9000;
                        break;
                    case 3:
                        volumeMode = 0xA000;
                        break;
                    case 4:
                        volumeMode = 0xB000;
                        break;
                    case 5:
                        volumeMode = 0xC000;
                        break;
                    case 6:
                        volumeMode = 0xD000;
                        break;
                    case 7:
                        volumeMode = 0xE000;
                        break;
                    }
                }
                if (volumeMode != 0) {
                    if (attributes->volume.right >= 0x80) {
                        value = 0x7F;
                    } else if (attributes->volume.right < 0) {
                        value = 0;
                    }
                }
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->right = value | volumeMode;
            }
            if (allFields || (mask & 0x80)) {
                _spu_FsetRXXa(registerIndex | 3, attributes->addr);
            }
            if (allFields || (mask & 0x10000)) {
                _spu_FsetRXXa(registerIndex | 7, attributes->loop_addr);
            }
            if (allFields || (mask & 0x20000)) {
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr1 = attributes->adsr1;
            }
            if (allFields || (mask & 0x40000)) {
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr2 = attributes->adsr2;
            }
            if (allFields || (mask & 0x800)) {
                value = attributes->ar;
                if (value >= 0x80) {
                    value = 0x7F;
                }
                envelopeMode = 0;
                if (allFields || (mask & 0x100)) {
                    switch (attributes->a_mode) {
                    case 5:
                        envelopeMode = 0x80;
                        break;
                    }
                }
                currentEnvelope =
                    ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr1;
                preservedBits = currentEnvelope & 0xFF;
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr1 =
                    preservedBits | ((value | envelopeMode) << 8);
            }
            if (allFields || (mask & 0x1000)) {
                value = attributes->dr;
                if (value >= 0x10) {
                    value = 0xF;
                }
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr1 =
                    (((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr1 & 0xFF0F) | (value << 4);
            }
            if (allFields || (mask & 0x2000)) {
                value = attributes->sr;
                if (value >= 0x80) {
                    value = 0x7F;
                }
                envelopeMode = 0x100;
                if (allFields || (mask & 0x200)) {
                    switch (attributes->s_mode) {
                    case 1:
                        envelopeMode = 0;
                        break;
                    case 5:
                        envelopeMode = 0x200;
                        break;
                    case 7:
                        envelopeMode = 0x300;
                        break;
                    }
                }
                currentEnvelope =
                    ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr2;
                preservedBits = currentEnvelope & 0x3F;
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr2 =
                    preservedBits | ((value | envelopeMode) << 6);
            }
            if (allFields || (mask & 0x4000)) {
                value = attributes->rr;
                if (value >= 0x20) {
                    value = 0x1F;
                }
                envelopeMode = 0;
                if (allFields || (mask & 0x400)) {
                    switch (attributes->r_mode) {
                    case 3:
                        break;
                    case 7:
                        envelopeMode = 0x20;
                        break;
                    }
                }
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr2 =
                    (((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr2 & 0xFFC0) | (value | envelopeMode);
            }
            if (allFields || (mask & 0x8000)) {
                value = attributes->sl;
                if (value >= 0x10) {
                    value = 0xF;
                }
                ((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr1 =
                    (((SpuVoiceRegisters *)((u8 *)_spu_RXX + registerIndex * sizeof(u16)))->adsr1 & 0xFFF0) | value;
            }
        }
    }
    work.accumulator = 1;
    for (work.counter = 0; work.counter < 2; work.counter++) {
        work.accumulator *= 13;
    }
}

// cc: cc1-psx-26
u8 SpuVmAlloc(s32 arg0) {
    u8 var_t2;
    u16 var_t0;
    u16 var_t3;
    u8 cur_voice;
    u8 channel;
    u8 var_t1;
    u16 prior;

    channel = 99;
    var_t3 = -1;
    var_t2 = 0;
    var_t0 = 0;
    prior = _svm_cur.field_F_prior;
    var_t1 = 99;
    for (cur_voice = 0; cur_voice < spuVmMaxVoice; cur_voice++) {
        if (_svm_voice[cur_voice].unk1b == 0 &&
            _svm_voice[cur_voice].unk6 == 0) {
            channel = cur_voice;
            break;
        }
        if (_svm_voice[cur_voice].unk18 < prior) {
            prior = _svm_voice[cur_voice].unk18;
            var_t1 = cur_voice;
            var_t3 = _svm_voice[cur_voice].unk6;
            var_t0 = _svm_voice[cur_voice].unk2;
            var_t2 = 1;
        } else if (_svm_voice[cur_voice].unk18 == prior) {
            var_t2 += 1;
            if (_svm_voice[cur_voice].unk6 < var_t3) {
                var_t0 = _svm_voice[cur_voice].unk2;
                var_t3 = _svm_voice[cur_voice].unk6;
                var_t1 = cur_voice;
            } else if (_svm_voice[cur_voice].unk6 == var_t3) {
                if (var_t0 < _svm_voice[cur_voice].unk2) {
                    var_t0 = _svm_voice[cur_voice].unk2;
                    var_t1 = cur_voice;
                }
            }
        }
    }
    if (channel == 99) {
        if (var_t2 == 0) {
            channel = spuVmMaxVoice;
        } else {
            channel = var_t1;
        }
    }
    if (channel < spuVmMaxVoice) {
        for (cur_voice = 0; cur_voice < spuVmMaxVoice; cur_voice++) {
            _svm_voice[cur_voice].unk2++;
        }
        _svm_voice[channel].unk2 = 0;
        _svm_voice[channel].unk18 = _svm_cur.field_F_prior;
        if (_svm_voice[channel].unk1b == 2) {
            SpuSetNoiseVoice(0, 0xFFFFFF);
        }
    }
    return channel;
}

// cc: unknown
long SpuVmApplyPitchBendByTone(long note, long vab_id, long program, long bend) {
    long voice;
    long x;
    long y;
    long extra;
    long i;
    long sum;
    long bound;
    register long tmp asm("$2");
    long call_x;
    long call_y;

    voice = note;
    tmp = vab_id;
    call_x = (short)tmp;
    call_y = (short)program;
    x = tmp;
    y = program;
    extra = bend;

    SpuVmVSetUp(call_x, call_y);
    i = 0;
    sum = 0;
    bound = g_SndVoiceCount;
    __asm__ volatile("");
    tmp = voice;
    g_SndCurrentSeqSep = tmp;

    if ((short)i < bound) {
        voice <<= 16;
        do {
            sum += (short)SpuVmApplyPitchBendToVoice((short)i, (short)(voice >> 16), (short)x, (short)y, (u_short)extra);
            tmp = i + 1;
            i = tmp;
            __asm__("" : "=r"(i) : "0"(i));
        } while ((short)tmp < (bound = g_SndVoiceCount));
    }

    return sum;
}

// cc: unknown
long SpuVmApplyPitchBendToVoice(long voice, long note, long vab_id, long program, long bend) {
    register long raw asm("$10") = voice;
    register long value asm("$2") = 0xFFC0;
    long a4;
    register long i asm("$4");
    long t1;
    long off;
    long w, t, rem, f0;
    long bal;
    long base;
    long j, off2;
    u_char c;
    long ret;

    __asm__("" : "=r"(a4) : "0"(voice), "r"(value));
    i = (short)a4;
    t1 = bend + value;
    off = ((((i * 3) * 4) + i) * 4);

    if (*(short *)&((u_char *)g_SndVoiceState + 14)[off] == (short)note &&
        *(short *)&((u_char *)g_SndVoiceState + 22)[off] == (short)vab_id &&
        *(short *)&((u_char *)g_SndVoiceState + 18)[off] == (short)program) {

        t = *(u_short *)&((u_char *)g_SndVoiceState + 20)[off] + (g_SndCurrentProgActual * 16);
        f0 = *(u_short *)&((u_char *)g_SndVoiceState + 12)[off];
        w = (short)t1;

        if (w > 0) {
            i = w * ((u_char *)g_SndCurrentToneTable)[(((u_short)t) << 5) + 0xD];
            value = i / 63;
            base = f0 + value;
            bal = (i - value * 63) << 1;
        } else if (w < 0) {
            i = w * ((u_char *)g_SndCurrentToneTable)[(((u_short)t) << 5) + 0xC];
            value = i;
            if (i < 0) value = i + 0x3F;
            value = value >> 6;
            base = f0 + value - 1;
            value = i - value * 64;
            bal = (value << 1) + 0x7F;
        } else {
            base = f0;
            bal = 0;
        }

        j = (short)raw;
        off2 = ((((j * 3) * 4) + j) * 4);
        c = *(u_char *)&((u_char *)g_SndVoiceState + 20)[off2];
        g_SndCurrentVoice = raw;
        g_SndCurrentTone = c;
        ret = SpuVmCalculateTonePitch((u_short)base, (u_short)bal);
        *(short *)&((u_char *)g_SndVoiceRegs + 4)[j * 16] = ret;
        g_SndVoiceFlags[j] |= 4;
        return 1;
    }
    return 0;
}

// cc: unknown
void SpuVmAutoPan(long voiceArg, long startArg, long targetArg, long stepArg) {
    long voice;
    long start;
    long target;
    long step;
    long start16;
    long target16;
    long step16;

    voice = voiceArg;
    __asm__ volatile("" : "=r"(voice) : "0"(voice));
    start = startArg;
    __asm__ volatile("" : "=r"(start) : "0"(start));
    target = targetArg;
    __asm__ volatile("" : "=r"(target) : "0"(target));
    step = stepArg;

    start16 = (short)startArg;
    target16 = (short)targetArg;

    if (start16 == target16) {
        return;
    }

    {
    long offset = (short)voiceArg * 52;
    *(volatile short *)(((u_char *)g_SndVoiceState + 40) + offset) = 1;
    *(volatile short *)(((u_char *)g_SndVoiceState + 48) + offset) = start;
    *(volatile short *)(((u_char *)g_SndVoiceState + 50) + offset) = target;
    }

    __asm__ ("" : "=r"(stepArg) : "0"(stepArg));
    step16 = (short)stepArg;
    if (start16 - target16 >= 0) {
        if (start16 - target16 < step16) {
            goto small;
        }
    } else if (target16 - start16 < step16) {
        goto small;
    }
    goto big;

small:
    {
    long offset;
    long quotient;
    quotient = (short)step / ((short)start - (short)target);
    offset = (short)voice * 52;
    *(volatile short *)(((u_char *)g_SndVoiceState + 42) + offset) = 1;
    *(volatile short *)(((u_char *)g_SndVoiceState + 44) + offset) = quotient;
    *(volatile short *)(((u_char *)g_SndVoiceState + 46) + offset) = quotient;
    return;
    }

big:
    {
    long offset;
    long quotient;
    quotient = (short)start;
    quotient -= (short)target;
    quotient /= (short)step;
    offset = (short)voice * 52;
    *(volatile short *)(((u_char *)g_SndVoiceState + 44) + offset) = 0;
    *(volatile short *)(((u_char *)g_SndVoiceState + 42) + offset) = quotient;
    }
}

// cc: unknown
void SpuVmAutoPanTick(long voice) {
    long stack[6];
    long originalArg;
    long offset;
    long channel;
    long index8;
    u_short counter;
    long sum;
    long step;
    register long limit asm("$3");
    long current;
    register long positiveCompare asm("$2");
    register long clampValue asm("$4");
    u_long envelope;

    asm(".globl func_80075420\nfunc_80075420 = SpuVmAutoPanTick + 0x54");
    channel = (short)voice;
    index8 = channel * 8;
    offset = channel * 52;
    originalArg = voice;
    if (*(short *)&((u_char *)g_SndVoiceState + 44)[offset] != 0) {
        counter = *(u_short *)&((u_char *)g_SndVoiceState + 46)[offset];
        *(u_short *)&((u_char *)g_SndVoiceState + 46)[offset] = counter - 1;
        if ((short)counter > 0) {
            return;
        }
        *(u_short *)&((u_char *)g_SndVoiceState + 46)[offset] = *(u_short *)&((u_char *)g_SndVoiceState + 44)[offset];
    }

    step = *(short *)&((u_char *)g_SndVoiceState + 42)[offset];
    sum = *(u_short *)&((u_char *)g_SndVoiceState + 48)[offset] + *(u_short *)&((u_char *)g_SndVoiceState + 42)[offset];
    *(u_short *)&((u_char *)g_SndVoiceState + 48)[offset] = sum;
    switch (0) { default:
    if (!(step <= 0)) {
    current = (u_long)sum << 16;
    limit = *(short *)&((u_char *)g_SndVoiceState + 50)[offset];
    current >>= 16;
    positiveCompare = current < limit;
    clampValue = limit;
    if (positiveCompare) {
        break;
    }

    } else {
    if (step >= 0) {
        break;
    }
    current = (u_long)sum << 16;
    limit = *(short *)&((u_char *)g_SndVoiceState + 50)[offset];
    current >>= 16;
    clampValue = limit;
    limit = limit < current;
    if (limit) {
        break;
    }

    }
    *(u_short *)&((u_char *)g_SndVoiceState + 48)[offset] = clampValue;
    *(u_short *)&((u_char *)g_SndVoiceState + 40)[offset] = 0;

    }
    envelope = ((u_char *)g_SndVoiceState + 48)[(short)originalArg * 52];
    {
    u_char *base;
    long level;
    long scaledLevel;
    long masterVolume;
    u_long pan;
    u_long left;
    u_long right;
    long mixed;

    base = (u_char *)g_SndCurrentVabHeader;
    g_SndCurrentPan = envelope;
    level = base[0x18];
    masterVolume = g_SndCurrentVolume;
    scaledLevel = level * 16383;
    limit = masterVolume * scaledLevel;
    limit = limit / 16129;
    limit = limit * g_SndCurrentMasterVolume;
    limit = limit * g_SndCurrentToneVolume;
    limit = (u_long)limit / 16129U;

    pan = g_SndCurrentTonePan;
    left = limit;
    if (pan < 0x40) {
        asm("" : "=r"(limit) : "0"(limit));
        left = limit;
        right = ((u_long)(limit * pan)) >> 6;
    } else {
        asm("" : "=r"(left) : "0"(left));
        right = left;
        left = ((u_long)(left * (0x7F - pan))) >> 6;
    }

    pan = g_SndCurrentMasterPan;
    if (pan < 0x40) {
        mixed = (u_short)right * pan;
        if (mixed < 0) {
            mixed += 63;
        }
        right = (u_long)mixed / 64;
    } else {
        mixed = (u_short)left * (0x7F - pan);
        if (mixed < 0) {
            mixed += 63;
        }
        left = (u_long)mixed / 64;
    }
    pan = envelope;
    if (pan < 0x40) {
        mixed = (u_short)right * pan;
        if (mixed < 0) {
            mixed += 63;
        }
        right = (u_long)mixed / 64;
    } else {
        mixed = (u_short)left * (0x7F - pan);
        if (mixed < 0) {
            mixed += 63;
        }
        left = (u_long)mixed / 64;
    }

    if (g_SndMonoMode == 1) {
        limit = (u_short)right;
        positiveCompare = (u_short)left;
        if ((u_long)positiveCompare < (u_long)limit) {
            left = right;
        } else {
            right = left;
        }
    }

    clampValue = (short)index8 * 2;
    limit = (short)originalArg;
    *(u_short *)((u_char *)((u_char *)g_SndVoiceRegs + 2) + clampValue) = right;
    *(u_short *)((u_char *)g_SndVoiceRegs + clampValue) = left;
    g_SndVoiceFlags[limit] |= 3;
    }
}

// cc: unknown
void SpuVmAutoVol(long voiceArg, long startArg, long targetArg, long stepArg) {
    long voice;
    long start;
    long target;
    long step;
    long start16;
    long target16;
    long step16;

    voice = voiceArg;
    __asm__ volatile("" : "=r"(voice) : "0"(voice));
    start = startArg;
    __asm__ volatile("" : "=r"(start) : "0"(start));
    target = targetArg;
    __asm__ volatile("" : "=r"(target) : "0"(target));
    step = stepArg;

    start16 = (short)startArg;
    target16 = (short)targetArg;

    if (start16 == target16) {
        return;
    }

    {
    long offset = (short)voiceArg * 52;
    *(volatile short *)(((u_char *)g_SndVoiceState + 28) + offset) = 1;
    *(volatile short *)(((u_char *)g_SndVoiceState + 36) + offset) = start;
    *(volatile short *)(((u_char *)g_SndVoiceState + 38) + offset) = target;
    }

    __asm__ ("" : "=r"(stepArg) : "0"(stepArg));
    step16 = (short)stepArg;
    if (start16 - target16 >= 0) {
        if (start16 - target16 < step16) {
            goto small;
        }
    } else if (target16 - start16 < step16) {
        goto small;
    }
    goto big;

small:
    {
    long offset;
    long quotient;
    quotient = (short)step / ((short)start - (short)target);
    offset = (short)voice * 52;
    *(volatile short *)(((u_char *)g_SndVoiceState + 30) + offset) = 1;
    *(volatile short *)(((u_char *)g_SndVoiceState + 32) + offset) = quotient;
    *(volatile short *)(((u_char *)g_SndVoiceState + 34) + offset) = quotient;
    return;
    }

big:
    {
    long offset;
    long quotient;
    quotient = (short)start;
    quotient -= (short)target;
    quotient /= (short)step;
    offset = (short)voice * 52;
    *(volatile short *)(((u_char *)g_SndVoiceState + 32) + offset) = 0;
    *(volatile short *)(((u_char *)g_SndVoiceState + 30) + offset) = quotient;
    }
}

// cc: unknown
void SpuVmAutoVolTick(short voice) {
    short currentVolume;
    u_long leftVolumeTemp;
    u_long rightVolumeTemp;
    u_short leftVolume;
    u_short rightVolume;
    short registerOffset;
    long scaledMasterVolume;

    registerOffset = voice * 8;
    if (g_SndVoiceState[voice].volume_counter != 0) {
        if (g_SndVoiceState[voice].volume_counter_reload-- > 0) {
            return;
        }
        g_SndVoiceState[voice].volume_counter_reload =
            g_SndVoiceState[voice].volume_counter;
    }

    g_SndVoiceState[voice].start_volume += g_SndVoiceState[voice].volume_step;
    if (g_SndVoiceState[voice].volume_step > 0) {
        if (g_SndVoiceState[voice].start_volume >=
            g_SndVoiceState[voice].end_volume) {
            g_SndVoiceState[voice].start_volume =
                g_SndVoiceState[voice].end_volume;
            g_SndVoiceState[voice].auto_volume = 0;
        }
    } else if (g_SndVoiceState[voice].volume_step < 0) {
        if (g_SndVoiceState[voice].start_volume <=
            g_SndVoiceState[voice].end_volume) {
            g_SndVoiceState[voice].start_volume =
                g_SndVoiceState[voice].end_volume;
            g_SndVoiceState[voice].auto_volume = 0;
        }
    }

    currentVolume = g_SndVoiceState[voice].start_volume;
    g_SndCurrentAttr.volume = currentVolume;
    scaledMasterVolume = g_SndCurrentVabHeader->mvol * 0x3FFF;

    leftVolumeTemp =
        ((currentVolume * scaledMasterVolume) / 0x7F) / 0x7F;
    rightVolumeTemp =
        ((currentVolume * scaledMasterVolume) / 0x7F) / 0x7F;

    leftVolumeTemp =
        ((leftVolumeTemp * g_SndCurrentAttr.master_volume *
          g_SndCurrentAttr.tone_volume) /
         0x7F) /
        0x7F;
    rightVolumeTemp =
        ((rightVolumeTemp * g_SndCurrentAttr.master_volume *
          g_SndCurrentAttr.tone_volume) /
         0x7F) /
        0x7F;

    if (g_SndCurrentAttr.tone_pan < 0x40) {
        leftVolume = leftVolumeTemp;
        rightVolume =
            (rightVolumeTemp * g_SndCurrentAttr.tone_pan) / 0x40;
    } else {
        leftVolume =
            (leftVolumeTemp * (0x7F - g_SndCurrentAttr.tone_pan)) / 0x40;
        rightVolume = rightVolumeTemp;
    }

    if (g_SndCurrentAttr.master_pan < 0x40) {
        rightVolume = (rightVolume * g_SndCurrentAttr.master_pan) / 0x40;
    } else {
        leftVolume =
            (leftVolume * (0x7F - g_SndCurrentAttr.master_pan)) / 0x40;
    }

    if (g_SndCurrentAttr.pan < 0x40) {
        rightVolume = (rightVolume * g_SndCurrentAttr.pan) / 0x40;
    } else {
        leftVolume = (leftVolume * (0x7F - g_SndCurrentAttr.pan)) / 0x40;
    }

    if (g_SndMonoMode == 1) {
        if (rightVolume > leftVolume) {
            leftVolume = rightVolume;
        } else {
            rightVolume = leftVolume;
        }
    }

    ((u_short *)g_SndVoiceRegs)[registerOffset] = leftVolume;
    ((u_short *)g_SndVoiceRegs)[registerOffset + 1] = rightVolume;
    g_SndVoiceFlags[voice] |= 3;
}

// cc: unknown
u_short SpuVmCalculateCurrentPitch(void) {
    register long delta asm("a0");
    register long nibble asm("a2");
    register long temp asm("v0");
    long quotient;

    delta = (short)(g_SndCurrentNote + 0x3C - g_SndCurrentToneCenter);
    quotient = delta / 12;
    {
        register long raw asm("v1");
        raw = g_SndCurrentToneShift;
        nibble = raw >> 3;
    }
    delta -= quotient * 12;
    if (nibble >= 0x10U) {
        nibble = 0xF;
    }

    temp = (delta << 16) >> 12;
    {
        register long value asm("v1");
        value = g_SndPitchTable[nibble + temp];
        temp = (short)(quotient - 5);
        if (temp > 0) {
            value <<= temp;
        } else if (temp < 0) {
            value = (u_short)value;
            value >>= -temp;
        }
        return value;
    }
}

// cc: unknown
u_short SpuVmCalculateTonePitch(long center, long fine) {
    u_char *entry;
    long centerHold;
    long bank;
    long quotient8;
    long sum;
    register long nibble asm("a3");
    register long raw_delta asm("v0");
    long delta;
    long quotient;
    long table_index;
    long shift;

    entry = (u_char *)g_SndCurrentToneTable +
            (((g_SndCurrentTone + (g_SndCurrentProgActual << 4)) << 5));
    sum = (u_short)fine + entry[5];
    if (sum < 0) {
        centerHold = center;
        sum += 7;
    } else {
        centerHold = center;
    }

    quotient8 = sum >> 3;
    nibble = quotient8;
    bank = 0;
    if (quotient8 >= 0x10) {
        bank = 1;
        nibble = quotient8 - 0x10;
    }

    {
        long entry_value = *(entry + 4);
        raw_delta = centerHold + (0x3C - entry_value);
        raw_delta = bank + raw_delta;
    }
    raw_delta <<= 16;
    delta = raw_delta >> 16;
    quotient = delta / 12;
    __asm__ volatile("" : "=r"(quotient) : "0"(quotient));
    delta -= quotient * 12;
    table_index = (delta << 16) >> 12;
    {
        register long signed_nibble asm("v0") = (short)nibble;
        table_index += signed_nibble;
    }
    shift = (short)(quotient - 5);

    {
        register long value asm("v1");
        value = g_SndPitchTable[table_index];
        if (shift > 0) {
            value <<= shift;
        } else if (shift < 0) {
            value = (u_short)value;
            value >>= -shift;
        }
        return value;
    }
}

// cc: unknown
void SpuVmClearFinishedVoices(void) {
    short i;
    long offset;
    u_char *ptr;

    for (i = 0; i < g_SndVoiceCount; i++) {
        offset = i * 0x34;
        if (((u_char *)g_SndVoiceState + 27)[offset] == 2) {
            offset = ((u_char)i) * 0x34;
            ((u_char *)g_SndVoiceState + 27)[offset] = 0;
            ptr = g_SndSpuRegs;
            *(u_short *)(((u_char *)g_SndVoiceState + 4) + offset) = 0;
            *(u_short *)(ptr + 0x194) = 0;
            *(u_short *)(ptr + 0x196) = 0;
        }
    }
}

// cc: cc1-psx-26
void SpuVmDamperOff(void) { _svm_damper = 0; }

// cc: cc1-psx-26
void SpuVmDamperOn(void) { _svm_damper = 2; }

// cc: unknown
void SpuVmDamperStep(void) {
    if (g_SndUpdateLock != 1) {
        g_SndUpdateLock = 1;
        SsUtFlush();
        g_SndUpdateLock = 0;
    }
}

// cc: cc1-psx-26
void SpuVmDoAllocate(void) {
    s32 i;

    _svm_cur.field_0x1c = _svm_cur.field_0x1a * 8;
    _svm_cur.field_0x1e =
        _svm_cur.field_C_vag_idx + (_svm_cur.field_7_fake_program * 0x10);
    _svm_voice[_svm_cur.field_0x1a].unk6 = 0x7FFF;
    for (i = 0; i < 0x10; i++) {
        _svm_envx_hist[i] &= ~(1 << _svm_cur.field_0x1a);
    }
    if ((_svm_cur.field_18_voice_idx & 1) > 0) {
        _svm_sreg_buf[_svm_cur.field_0x1c + 3] =
            _svm_pg[(_svm_cur.field_18_voice_idx - 1) / 2].reserved2;
        _svm_sreg_dirty[_svm_cur.field_0x1a] |= 8;
    } else {
        _svm_sreg_buf[_svm_cur.field_0x1c + 3] =
            _svm_pg[(_svm_cur.field_18_voice_idx - 1) / 2].reserved3;
        _svm_sreg_dirty[_svm_cur.field_0x1a] |= 8;
    }

    _svm_sreg_buf[_svm_cur.field_0x1c + 4] =
        _svm_tn[(_svm_cur.field_7_fake_program * 0x10) +
                _svm_cur.field_C_vag_idx]
            .adsr1;
    _svm_sreg_buf[_svm_cur.field_0x1c + 5] =
        _svm_tn[(_svm_cur.field_7_fake_program * 0x10) +
                _svm_cur.field_C_vag_idx]
            .adsr2 +
        _svm_damper;
    _svm_sreg_dirty[_svm_cur.field_0x1a] |= 0x30;
}

// cc: cc1-psx-26
void SpuVmFlush(void) {
    u32 env_mask;
    s32 i;

    D_8003BD08 = (D_8003BD08 + 1) & 0xF;
    _svm_envx_hist[D_8003BD08] = 0;

    for (i = 0; i < spuVmMaxVoice; i++) {
        _svm_voice[i].unk6 = D_80032F10[i * 8 + 6];
        if (_svm_voice[i].unk6 == 0) {
            _svm_envx_hist[D_8003BD08] |= 1 << i;
        }
    }
    if (_svm_auto_kof_mode == 0) {
        env_mask = 0xFFFFFFFF;
        for (i = 0; i < 0xF; i++) {
            env_mask &= _svm_envx_hist[i];
        }

        for (i = 0; i < spuVmMaxVoice; i++) {
            if (env_mask & (1 << i)) {
                if (_svm_voice[i].unk1b == 2) {
                    SpuSetNoiseVoice(0, 0xFFFFFF);
                }
                _svm_voice[i].unk1b = 0;
            }
        }
    }

    _svm_okon1 &= ~_svm_okof1;
    _svm_okon2 &= ~_svm_okof2;
    for (i = 0; i < NUM_SPU_CHANNELS; i++) {
        if (_svm_voice[i].auto_vol != 0) {
            SetAutoVol(i);
        }
        if (_svm_voice[i].auto_pan != 0) {
            SetAutoPan(i);
        }
    }

    for (i = 0; i < NUM_SPU_CHANNELS; i++) {
        if (_svm_sreg_dirty[i] & 1) {
            D_80032F10[i * 8 + 0] = _svm_sreg_buf[i * 8 + 0];
            D_80032F10[i * 8 + 1] = _svm_sreg_buf[i * 8 + 1];
        }
        if (_svm_sreg_dirty[i] & 4) {
            D_80032F10[i * 8 + 2] = _svm_sreg_buf[i * 8 + 2];
        }
        if (_svm_sreg_dirty[i] & 8) {
            D_80032F10[i * 8 + 3] = _svm_sreg_buf[i * 8 + 3];
        }
        if (_svm_sreg_dirty[i] & 0x10) {
            D_80032F10[i * 8 + 4] = _svm_sreg_buf[i * 8 + 4];
            D_80032F10[i * 8 + 5] = _svm_sreg_buf[i * 8 + 5];
        }
        _svm_sreg_dirty[i] = 0;
    }

    D_80032F10[0x18C / 2] = _svm_okof1;
    D_80032F10[0x18E / 2] = _svm_okof2;
    D_80032F10[0x188 / 2] = _svm_okon1;
    D_80032F10[0x18A / 2] = _svm_okon2;
    D_80032F10[0x198 / 2] = _svm_orev1;
    D_80032F10[0x19A / 2] = _svm_orev2;
    _svm_okof1 = 0;
    _svm_okof2 = 0;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
}

// cc: cc1-psx-26
s32 SpuVmGetProgPan(s16 vabId, s16 prog) {
    if (SpuVmVSetUp(vabId, prog)) {
        return -1;
    }
    return _svm_pg[prog].mpan;
}

// cc: cc1-psx-26
s32 SpuVmGetProgVol(s16 vabId, s16 prog) {
    if (SpuVmVSetUp(vabId, prog)) {
        return -1;
    }
    return _svm_pg[prog].mvol;
}

// cc: cc1-psx-26
s16 SpuVmGetSeqLVol(s16 arg0) {
    struct SeqStruct* score = &_ss_score[arg0 & 0xFF][(arg0 & 0xFF00) >> 8];
    _svm_cur.field_16_vag_idx = arg0;
    return score->unk74;
}

// cc: cc1-psx-26
s16 SpuVmGetSeqRVol(s16 arg0) {
    struct SeqStruct* score = &_ss_score[arg0 & 0xFF][(arg0 & 0xFF00) >> 8];
    _svm_cur.field_16_vag_idx = arg0;
    return score->unk76;
}

// cc: cc1-psx-26
s32 SpuVmGetSeqVol(s16 arg0, s16* arg1, s16* arg2) {
    struct SeqStruct* score = &_ss_score[arg0 & 0xFF][(arg0 & 0xFF00) >> 8];
    _svm_cur.field_16_vag_idx = arg0;
    *arg1 = score->unk74;
    *arg2 = score->unk76;
    return _svm_cur.field_16_vag_idx;
}

// cc: unknown
short SpuVmGetSeqVolLeft(long seq_sep) {
    long index;
    long offset;
    u_char *ptr;

    offset = (seq_sep & 0xFF) << 2;
    ptr = *(u_char **)((u_char *)g_SndSeqTable + offset);
    g_SndCurrentSeqSep = seq_sep;
    index = (seq_sep & 0xFF00) >> 8;

    return *(short *)(ptr + (index * 0xAC) + 0x74);
}

// cc: unknown
short SpuVmGetSeqVolRight(long seq_sep) {
    long index;
    long offset;
    u_char *ptr;

    offset = (seq_sep & 0xFF) << 2;
    ptr = *(u_char **)((u_char *)g_SndSeqTable + offset);
    g_SndCurrentSeqSep = seq_sep;
    index = (seq_sep & 0xFF00) >> 8;

    return *(short *)(ptr + (index * 0xAC) + 0x76);
}

// cc: cc1-psx-26
void SpuVmInit(u8 arg0) {
    u16 temp_v1;
    u16 var_a1;
    u16* temp_a0;
    s32 var_a0;
    u16 bitsUpper;
    u16 bitsLower;
    u16 temp;
    _spu_setInTransfer(0);
    _svm_vcf = 0;
    _svm_damper = 0;
    SpuInitMalloc(0x20, _ss_spu_vm_rec);
    for (var_a1 = 0; var_a1 < 8 * NUM_SPU_CHANNELS; var_a1++) {
        _svm_sreg_buf[var_a1] = 0;
    }
    for (var_a1 = 0; var_a1 < NUM_SPU_CHANNELS; var_a1++) {
        _svm_sreg_dirty[var_a1] = 0;
    }

    _svm_vab_count = 0;

    for (var_a1 = 0; var_a1 < 16; var_a1++) {
        _svm_vab_used[var_a1] = 0;
    }

    var_a0 = arg0;
    if (arg0 >= NUM_SPU_CHANNELS) {
        spuVmMaxVoice = NUM_SPU_CHANNELS;
    } else {
        spuVmMaxVoice = var_a0;
    }
    for (var_a1 = 0; var_a1 < spuVmMaxVoice; var_a1++) {
        temp = var_a1 * 8;
        _svm_voice[var_a1].unk2 = 0x18;
        _svm_voice[var_a1].unke = -1;
        _svm_voice[var_a1].unk0 = 0xFF;
        _svm_voice[var_a1].unk1b = 0;
        _svm_voice[var_a1].unk04 = 0;
        _svm_voice[var_a1].unk6 = 0;
        _svm_voice[var_a1].unk10 = 0;
        _svm_voice[var_a1].prog = 0;
        _svm_voice[var_a1].tone = 0xff;
        _svm_voice[var_a1].unk8 = 0;
        _svm_voice[var_a1].unka = 0x40;
        _svm_voice[var_a1].auto_vol = 0;
        _svm_voice[var_a1].unk1e = 0;
        _svm_voice[var_a1].unk20 = 0;
        _svm_voice[var_a1].unk22 = 0;
        _svm_voice[var_a1].auto_pan = 0;
        _svm_voice[var_a1].unk2a = 0;
        _svm_voice[var_a1].unk2c = 0;
        _svm_voice[var_a1].unk2e = 0;
        _svm_voice[var_a1].start_pan = 0;
        _svm_voice[var_a1].start_vol = 0;

#ifdef PLATFORM_PSYZ
        write_16(0x1F801C00 + var_a1 * 0x10 + 6, 0x200, __FILE__, __LINE__);
        write_16(0x1F801C00 + var_a1 * 0x10 + 4, 0x1000, __FILE__, __LINE__);
        write_16(0x1F801C00 + var_a1 * 0x10 + 8, 0x80FF, __FILE__, __LINE__);
        write_16(0x1F801C00 + var_a1 * 0x10 + 0, 0, __FILE__, __LINE__);
        write_16(0x1F801C00 + var_a1 * 0x10 + 2, 0, __FILE__, __LINE__);
        write_16(0x1F801C00 + var_a1 * 0x10 + 10, 0x4000, __FILE__, __LINE__);
#else
        // pointer to 0x1F801C00
        temp_a0 = &D_80032F10[temp];
        temp_a0[3] = 0x200;
        temp_a0[2] = 0x1000;
        temp_a0[4] = 0x80FF;
        temp_a0[0] = 0;
        temp_a0[1] = 0;
        temp_a0[5] = 0x4000;
#endif

        _svm_cur.field_0x1a = var_a1;
        temp_v1 = get_field_0x1a();
        if (temp_v1 < 0x10) {
            bitsLower = 1 << temp_v1;
            bitsUpper = 0;
        } else {
            bitsLower = 0;
            bitsUpper = 1 << (temp_v1 - 0x10);
        }

        _svm_voice[temp_v1].unk1b = 0;
        _svm_voice[temp_v1].unk04 = 0;
        _svm_voice[temp_v1].unk0 = 0;

        _svm_okof1 |= bitsLower;
        _svm_okof2 |= bitsUpper;

        _svm_okon1 &= ~_svm_okof1;
        _svm_okon2 &= ~_svm_okof2;
    }
    _svm_rattr.depth.left = 0x3FFF;
    _svm_rattr.depth.right = 0x3FFF;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
    _svm_okof1 = 0;
    _svm_orev1 = 0;
    _svm_orev2 = 0;
    _svm_rattr.mask = 0;
    _svm_rattr.mode = 0;
    _svm_auto_kof_mode = 0;
    _svm_stereo_mono = 0;
    kMaxPrograms = 0x80;
    SpuVmFlush();
}

// cc: cc1-psx-26
s32 SpuVmKeyOff(s16 arg0, s16 vabId, s16 prog, u16 note) {
    u16 bitsUpper;
    u16 bitsLower;
    u8 voice;
    s32 var_t1;
    u16 temp_v1;

    var_t1 = 0;
    for (voice = 0; voice < spuVmMaxVoice; voice++) {
        if ((_svm_voice[voice].note == note) &&
            (_svm_voice[voice].prog == prog) &&
            (_svm_voice[voice].unke == arg0) &&
            (_svm_voice[voice].vabId == vabId)) {
            if (_svm_voice[voice].unk0 == 0xFF) {
                _svm_voice[voice].unk1b = 0;
                _svm_voice[voice].unk04 = 0;
                D_80032F10[202] = 0;
                D_80032F10[203] = 0;
            } else {
                _svm_cur.field_0x1a = voice;
                temp_v1 = get_field_0x1a();
                if (temp_v1 < 0x10) {
                    bitsLower = 1 << temp_v1;
                    bitsUpper = 0;
                } else {
                    bitsLower = 0;
                    bitsUpper = 1 << (temp_v1 - 0x10);
                }

                _svm_voice[temp_v1].unk1b = 0;
                _svm_voice[temp_v1].unk04 = 0;
                _svm_voice[temp_v1].unk0 = 0;

                _svm_okof1 |= bitsLower;
                _svm_okof2 |= bitsUpper;

                _svm_okon1 &= ~_svm_okof1;
                _svm_okon2 &= ~_svm_okof2;
            }
            var_t1++;
        }
    }
    return var_t1;
}

// cc: cc1-psx-26
s32 SpuVmKeyOn(s16 arg0, s16 vabId, s16 prog, u16 note, u16 voll, u16 volr) {
    struct SeqStruct* score = &_ss_score[arg0 & 0xFF][(arg0 & 0xFF00) >> 8];
    u8 vagIdx[0x80];
    u8 toneIdx[0x80];
    u8 i;
    s32 var_s2;
    s32 tone;
    u8 vagCount;

    var_s2 = 0;
    if (SpuVmVSetUp(vabId, prog)) {
        return -1;
    }
    _svm_cur.field_16_vag_idx = arg0;
    _svm_cur.field_2_note = note;
    _svm_cur.field_0x3 = 0;
    if (arg0 == 0x21) {
        _svm_cur.field_4_voll = voll;
    } else {
        _svm_cur.field_4_voll = (voll * score->vol[score->channel]) / 0x7F;
    }

    _svm_cur.field_0x5 = volr;
    _svm_cur.field_A_mvol = _svm_pg[prog].mvol;
    _svm_cur.field_B_mpan = _svm_pg[prog].mpan;
    _svm_cur.field_0_sep_sep_no_tonecount = _svm_pg[prog].tones;
    if (_svm_cur.field_7_fake_program >= _svm_vh->ps) {
        return -1;
    }
    if (voll == 0) {
        var_s2 = SpuVmKeyOff(arg0, vabId, prog, note);
    } else {
        vagCount = _SsVmSelectToneAndVag(toneIdx, vagIdx);
        for (i = 0; i < vagCount; i++) {
            _svm_cur.field_18_voice_idx = vagIdx[i];
            _svm_cur.field_C_vag_idx = toneIdx[i];

            tone = _svm_cur.field_C_vag_idx +
                   (_svm_cur.field_7_fake_program * 0x10);
            _svm_cur.field_F_prior = _svm_tn[tone].prior;
            _svm_cur.field_D_vol = _svm_tn[tone].vol;
            _svm_cur.field_E_pan = _svm_tn[tone].pan;
            _svm_cur.field_10_centre = _svm_tn[tone].center;
            _svm_cur.field_11_shift = _svm_tn[tone].shift;
            _svm_cur.field_14_seq_sep_no = _svm_tn[tone].mode;
            _svm_cur.field_12_mode = _svm_tn[tone].min;
            _svm_cur.field_0x13 = _svm_tn[tone].max;
            _svm_cur.field_0x1a = SpuVmAlloc(0);
            if (_svm_cur.field_0x1a < spuVmMaxVoice) {
                _svm_voice[_svm_cur.field_0x1a].unk1b = 1;
                _svm_voice[_svm_cur.field_0x1a].unk2 = 0;
                _svm_voice[_svm_cur.field_0x1a].unke = arg0;
                _svm_voice[_svm_cur.field_0x1a].vabId = _svm_cur.field_1_vabId;
                _svm_voice[_svm_cur.field_0x1a].unk10 =
                    _svm_cur.field_7_fake_program;
                _svm_voice[_svm_cur.field_0x1a].prog = prog;
                if (arg0 != 0x21) {
                    _svm_voice[_svm_cur.field_0x1a].unk8 = voll;
                }
                _svm_voice[_svm_cur.field_0x1a].unka = volr;
                _svm_voice[_svm_cur.field_0x1a].tone = _svm_cur.field_C_vag_idx;
                _svm_voice[_svm_cur.field_0x1a].note = note;
                _svm_voice[_svm_cur.field_0x1a].unk18 = _svm_cur.field_F_prior;
                _svm_voice[_svm_cur.field_0x1a].unk0 =
                    _svm_cur.field_18_voice_idx;
                SpuVmDoAllocate();
                if (_svm_cur.field_18_voice_idx == 0xFF) {
                    vmNoiseOn(_svm_cur.field_0x1a);
                } else {
                    SpuVmKeyOnNow(vagCount, note2pitch() & 0xFFFF);
                }
                var_s2 |= 1 << _svm_cur.field_0x1a;
            } else {
                var_s2 = -1;
            }
        }
    }
    return var_s2;
}

// cc: unknown
void SpuVmKeyOnCore(long voice, u_short note, u_short fine, u_short left, u_short right) {
    u_long rawVoice;
    register u_long index asm("$2");
    u_long lowMask;
    u_long highMask;
    u_long i;
    register u_long count asm("$4");
    register u_long voiceIndex asm("$3");
    u_char stackPad[8];

    rawVoice = voice;
    voice = (u8)rawVoice;
    index = voice * 16;
    *(u_short *)((u_char *)g_SndVoiceRegs + index + 2) = fine;
    g_SndVoiceFlags[voice] |= 3;
    *(u_short *)((u_char *)g_SndVoiceRegs + index) = note;

    if ((u_long)voice < 16) {
        index = 1;
        lowMask = index << voice;
        highMask = 0;
    } else {
        lowMask = 0;
        voiceIndex = voice - 16;
        index = 1;
        highMask = index << voiceIndex;
    }

    voiceIndex = (u8)rawVoice;
    index = ((voiceIndex * 3) << 2) + voiceIndex;
    index <<= 2;
    count = g_SndVoiceCount;
    i = 0;
    *(u_short *)&((u_char *)g_SndVoiceState + 4)[index] = 10;

    if (count != 0) {
        do {
            voiceIndex = (u_short)i;
            index = ((voiceIndex * 3) << 2) + voiceIndex;
            index <<= 2;
            ((u_char *)g_SndVoiceState + 4)[index + 0x17] &= 1;
            i++;
            voiceIndex = g_SndVoiceCount;
        } while ((u_short)i < voiceIndex);
    }

    voiceIndex = (u8)rawVoice;
    index = ((voiceIndex * 3) << 2) + voiceIndex;
    index <<= 2;
    ((u_char *)g_SndVoiceState + 4)[index + 0x17] = 2;
    voiceIndex = g_SndKeyOnLow;
    count = g_SndKeyOnHigh;
    *(u_short *)&((u_char *)g_SndVoiceState + 4)[index - 2] = 0;
    index = g_SndKeyOffLow;
    /* These barriers are load-bearing. Without them `combine` substitutes the
     * single-use `zero_extend(mem)` that defines the second operand into the
     * `ior`, which trips its "put the complex expression first" rule and swaps
     * the operands to `or rd,rt,rs`. Hiding the definition keeps the written
     * order, which is retail's `or rd,mask,bits`. */
    asm("" : "=r"(voiceIndex) : "0"(voiceIndex));
    voiceIndex = lowMask | voiceIndex;
    asm("" : "=r"(count) : "0"(count));
    count = highMask | count;
    g_SndKeyOnLow = voiceIndex;
    __asm__ volatile("" ::);
    index &= ~voiceIndex;
    g_SndKeyOnHigh = count;
    count = ~count;
    g_SndKeyOffLow = index;
    index = g_SndKeyOffHigh;
    voiceIndex = (long)g_SndSpuRegs;
    index &= count;
    g_SndKeyOffHigh = index;
    *(u_short *)(voiceIndex + 0x194) = lowMask;
    *(u_short *)(voiceIndex + 0x196) = highMask;

    (void)stackPad;
}

// cc: cc1-psx-26
void SpuVmKeyOnNow(u8 vagCount, u16 arg2) {
    struct SeqStruct* score =
        &_ss_score[_svm_cur.field_16_vag_idx & 0xFF]
                  [(_svm_cur.field_16_vag_idx & 0xFF00) >> 8];
    u16 pos;
    u16 bitsUpper;
    u16 bitsLower;
    u32 voll, volr;
    u32 voll_t, volr_t;
    s32 mvol_scaled;

    pos = _svm_cur.field_0x1a * 8;
    mvol_scaled = _svm_vh->mvol * 0x3FFF;
    voll_t = ((_svm_cur.field_4_voll * mvol_scaled) / 0x7F) / 0x7F;
    voll_t =
        ((voll_t * _svm_cur.field_A_mvol * _svm_cur.field_D_vol) / 0x7F) / 0x7F;
    volr_t = voll_t;

    if (_svm_cur.field_16_vag_idx != 0x21) {
        voll_t = (voll_t * score->unk74) / 0x7F;
        volr_t = (volr_t * score->unk76) / 0x7F;
    }

    if (_svm_cur.field_E_pan < 0x40) {
        voll = voll_t;
        volr = (volr_t * _svm_cur.field_E_pan) / 0x3F;
    } else {
        voll = (voll_t * (0x7F - _svm_cur.field_E_pan)) / 0x3F;
        volr = volr_t;
    }
    if (_svm_cur.field_B_mpan < 0x40) {
        volr = (volr * _svm_cur.field_B_mpan) / 0x3F;
    } else {
        voll = (voll * (0x7F - _svm_cur.field_B_mpan)) / 0x3F;
    }
    if (_svm_cur.field_0x5 < 0x40) {
        volr = (volr * _svm_cur.field_0x5) / 0x3F;
    } else {
        voll = (voll * (0x7F - _svm_cur.field_0x5)) / 0x3F;
    }
    if (_svm_stereo_mono == 1) {
        if (voll < volr) {
            voll = volr;
        } else {
            volr = voll;
        }
    }

    voll = (voll * voll) / 0x3FFF;
    volr = (volr * volr) / 0x3FFF;

    _svm_sreg_buf[pos + 2] = arg2;
    _svm_sreg_buf[pos + 0] = voll;
    _svm_sreg_buf[pos + 1] = volr;
    _svm_sreg_dirty[_svm_cur.field_0x1a] |= 7;

    _svm_voice[_svm_cur.field_0x1a].unk04 = arg2;
    _svm_voice[_svm_cur.field_0x1a].unk1b = 1;
    if (_svm_cur.field_0x1a < 0x10) {
        bitsLower = 1 << _svm_cur.field_0x1a;
        bitsUpper = 0;
    } else {
        bitsLower = 0;
        bitsUpper = 1 << (_svm_cur.field_0x1a - 0x10);
    }
    if (_svm_cur.field_14_seq_sep_no & 4) {
        _svm_orev1 |= bitsLower;
        _svm_orev2 |= bitsUpper;
    } else {
        _svm_orev1 &= ~bitsLower;
        _svm_orev2 &= ~bitsUpper;
    }
    _svm_okon1 |= bitsLower;
    _svm_okon2 |= bitsUpper;

    _svm_okof1 &= ~_svm_okon1;
    _svm_okof2 &= ~_svm_okon2;
}

// cc: unknown
void SpuVmKeyOnWithDefaultVol(long note, long fine) {
    long ret;

    g_SndCurrentPriority = 0x7F;
    ret = (u8)SpuVmAlloc(0xFF);
    *(u_short *)&g_SndCurrentVoice = ret;

    if (ret < g_SndVoiceCount) {
        SpuVmKeyOnCore(g_SndCurrentVoice, note, fine, 0x80FF, 0x5FC8);
    }
}

// cc: unknown
void SpuVmKeyOnWithVol(long note, long fine, long left, long right) {
    long ret;

    g_SndCurrentPriority = 0x7F;
    ret = (u8)SpuVmAlloc(0xFF);
    *(u_short *)&g_SndCurrentVoice = ret;

    if (ret < g_SndVoiceCount) {
        SpuVmKeyOnCore(g_SndCurrentVoice, note, fine, left, right);
    }
}

// cc: unknown
void SpuVmNoiseKeyOn(u_char voice) {
    SeqStruct *score =
        &g_SndSeqTable[g_SndCurrentAttr.seq_sep & 0xFF]
                    [(g_SndCurrentAttr.seq_sep & 0xFF00) >> 8];
    short current_voice;
    u_short bits_upper;
    u_short bits_lower;
    u_long left_temp;
    u_long right_temp;
    u_long left;
    u_long right;
    u_short control;
    u_long pan;

    control = ((u_short *)g_SndSpuRegs)[0x1AA / 2];

    left_temp = score->left_volume * 0x81;
    right_temp = score->right_volume * 0x81;

    left_temp = (left_temp * g_SndCurrentAttr.master_volume) / 0x7F;
    right_temp = (right_temp * g_SndCurrentAttr.master_volume) / 0x7F;

    left_temp = (left_temp * g_SndCurrentAttr.tone_volume) / 0x7F;
    right_temp = (right_temp * g_SndCurrentAttr.tone_volume) / 0x7F;

    pan = g_SndCurrentAttr.tone_pan;
    if (pan < 0x40) {
        left = left_temp;
        right = (right_temp * pan) / 0x3F;
    } else {
        left = (left_temp * (0x7F - pan)) / 0x3F;
        right = right_temp;
    }

    pan = g_SndCurrentAttr.master_pan;
    if (pan < 0x40) {
        right = (right * pan) / 0x3F;
    } else {
        left = (left * (0x7F - pan)) / 0x3F;
    }

    pan = g_SndCurrentAttr.pan;
    if (pan < 0x40) {
        right = (pan * right) / 0x3F;
    } else {
        left = (left * (0x7F - pan)) / 0x3F;
    }

    if (g_SndMonoMode == 1) {
        if (left < right) {
            left = right;
        } else {
            right = left;
        }
    }

    control &= ~0x3F00;
    control |= ((g_SndCurrentAttr.note - g_SndCurrentAttr.center) & 0x3F) << 8;
    ((u_short *)g_SndSpuRegs)[0x1AA / 2] = control;

    ((u_short *)g_SndVoiceRegs)[voice * 8] = left;
    ((u_short *)g_SndVoiceRegs)[voice * 8 + 1] = right;
    g_SndVoiceFlags[voice] |= 3;

    if (voice < 0x10) {
        bits_lower = 1 << voice;
        bits_upper = 0;
    } else {
        bits_lower = 0;
        bits_upper = 1 << (voice - 0x10);
    }

    g_SndVoiceState[voice].pitch = 0xA;
    for (current_voice = 0; current_voice < g_SndVoiceCount; current_voice++) {
        g_SndVoiceState[current_voice].active &= 1;
    }
    g_SndVoiceState[voice].active = 2;

    g_SndKeyOnLow |= bits_lower;
    g_SndKeyOnHigh |= bits_upper;
    g_SndKeyOffLow &= ~g_SndKeyOnLow;
    g_SndKeyOffHigh &= ~g_SndKeyOnHigh;

    if (g_SndCurrentAttr.mode & 4) {
        g_SndReverbOnLow |= bits_lower;
        g_SndReverbOnHigh |= bits_upper;
    } else {
        g_SndReverbOnLow &= ~bits_lower;
        g_SndReverbOnHigh &= ~bits_upper;
    }

    ((u_short *)g_SndSpuRegs)[0x194 / 2] = bits_lower;
    ((u_short *)g_SndSpuRegs)[0x196 / 2] = bits_upper;
}

// cc: cc1-psx-26
void SpuVmNoiseOff(void) {
    s16 i;
    for (i = 0; i < spuVmMaxVoice; i++) {
        if (_svm_voice[i].unk1b == 2) {
            _svm_voice[i & 0xFF].unk1b = 0;
            _svm_voice[i & 0xFF].unk04 = 0;
            // pointer to 0x1F801C00
            D_80032F10[0x194 / 2] = 0;
            D_80032F10[0x196 / 2] = 0;
        }
    }
}

// cc: cc1-psx-26
void SpuVmNoiseOn(s32 arg0, s32 arg1) {
    _svm_cur.field_F_prior = 0x7F;
    _svm_cur.field_0x1a = SpuVmAlloc(0xFF);
    if (_svm_cur.field_0x1a < spuVmMaxVoice) {
        vmNoiseOn2(_svm_cur.field_0x1a, arg0, arg1, 0x80FF, 0x5FC8);
    }
}

// cc: cc1-psx-26
void SpuVmNoiseOnWithAdsr(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_v0;

    _svm_cur.field_F_prior = 0x7F;
    temp_v0 = SpuVmAlloc(0xFF) & 0xFF;
    _svm_cur.field_0x1a = temp_v0;
    if (temp_v0 < (s32)spuVmMaxVoice) {
        vmNoiseOn2((u8)_svm_cur.field_0x1a, arg0, arg1, arg2, arg3);
    }
}

// cc: cc1-psx-26
s16 SpuVmPBVoice(
    s16 voice, s16 seq_sep_no, s16 vabId, s16 program, u16 amount) {
    s16 temp_t1;
    u16 temp_v1;
    u16 pbend;
    u16 temp_a1;
    u16 note;

    temp_t1 = amount - 0x40;
    if ((_svm_voice[voice].unke == seq_sep_no) &&
        (_svm_voice[voice].vabId == vabId) &&
        (_svm_voice[voice].prog == program)) {
        temp_a1 = _svm_voice[voice].note;
        temp_v1 =
            _svm_voice[voice].tone + (_svm_cur.field_7_fake_program * 0x10);
        if (temp_t1 > 0) {
            do {
                note = _svm_voice[voice].note +
                       ((temp_t1 * _svm_tn[temp_v1].pbmax) / 0x3F);
            } while (0);
            pbend = ((temp_t1 * _svm_tn[temp_v1].pbmax) % 0x3F) * 2;
        } else {
            note = temp_a1;
            if (temp_t1 < 0) {
                note = ((temp_t1 * _svm_tn[temp_v1].pbmin) / 0x40);
                note = (temp_a1 + note) - 1;
                pbend =
                    (((temp_t1 * _svm_tn[temp_v1].pbmin) % 0x40) * 2) + 0x7F;
            } else {
                pbend = 0;
            }
        }
        _svm_cur.field_C_vag_idx = _svm_voice[voice].tone;
        _svm_cur.field_0x1a = voice;
        _svm_sreg_buf[voice * 8 + 2] = note2pitch2(note, pbend);
        _svm_sreg_dirty[voice] |= 4;
        return 1;
    } else {
        return 0;
    }
}

// cc: cc1-psx-26
s32 SpuVmPitchBend(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 voice;
    s32 var_s1;

    SpuVmVSetUp(arg1, arg2);
    _svm_cur.field_16_vag_idx = arg0;
    var_s1 = 0;

    for (voice = 0; voice < spuVmMaxVoice; voice++) {
        var_s1 += SpuVmPBVoice(voice, arg0, arg1, arg2, arg3);
    }
    return var_s1;
}

// cc: unknown
void SpuVmPitchBendNoOpA(void) {
}

// cc: unknown
void SpuVmPitchBendNoOpB(void) {
}

// cc: unknown
void SpuVmPitchBendVoice(long voice, long bend) {
    long voiceCopy = voice;
    u_char voiceByte = voiceCopy;
    long dfIndex = voiceByte * 8;
    long voiceOffset;
    long x;
    long sh4;
    long seg;
    u_short note;
    u_short pitch;
    long beaVal;
    u_char *pBd7;

    if (voiceByte >= 0x18U) {
        return;
    }

    voiceOffset = ((((voiceByte * 3) << 2) + voiceByte) << 2);
    pBd7 = &g_SndCurrentProgActual;
    *pBd7 = ((u_char *)g_SndVoiceState + 16)[voiceOffset];
    g_SndCurrentTone = ((u_char *)g_SndVoiceState + 20)[voiceOffset];
    beaVal = voiceCopy & 0xFF;
    g_SndCurrentVoice = beaVal;

    sh4 = *pBd7 * 16;
    seg = (long)g_SndCurrentTone + sh4;
    x = (short)bend;
    if (x >= 0) {
        u_char *e = g_SndCurrentToneTable;
        long prodA = x * e[(seg * 32) + 0xD];
        long qA = prodA / 127;
        note = *(u_short *)((u_char *)((u_char *)g_SndVoiceState + 12) + voiceOffset) + qA;
        pitch = prodA - qA * 127;
    } else {
        u_char *e = g_SndCurrentToneTable;
        long prodB = x * e[(seg * 32) + 0xC];
        long qB = prodB / 127;
        note = *(u_short *)((u_char *)((u_char *)g_SndVoiceState + 12) + voiceOffset) + qB - 1;
        pitch = qB + 127;
    }

    *(volatile short *)(((u_char *)g_SndVoiceRegs + 4) + (dfIndex << 1)) = SpuVmCalculateTonePitch(note, pitch);
    g_SndVoiceFlags[voiceCopy & 0xFF] |= 4;
}

// cc: unknown
void SpuVmRebuildVoiceTable(void) {
    long i;
    short *packedVoicePtr;
    short *voicePtr;
    long bit;
    long voice;
    u_long *mask;
    long periodIndex;
    long tableIndex;
    u_char stackPad[8];

    i = 0;
    packedVoicePtr = &g_SndCurrentVoiceRegOffset;
    voicePtr = packedVoicePtr - 1;
    bit = 1;
    voice = g_SndCurrentVoice;
    mask = g_SndVoiceSilenceHistory;

    *packedVoicePtr = voice * 8;
    g_SndCurrentToneIndex = (g_SndCurrentProgActual * 16) + g_SndCurrentTone;
    *(u_short *)((u_char *)g_SndVoiceRegs + 0x19E + (voice * 0x34)) = 0x7FFF;

    do {
        i++;
        *mask &= ~(bit << *voicePtr);
        mask++;
    } while (i < 16);

    {
        u_long periodRaw;
        long voiceOffset;

        periodRaw = g_SndCurrentVag;
        periodIndex = periodRaw % 2;
        if (periodIndex > 0) {
            periodIndex = periodRaw << 16;
        {
        periodIndex = periodIndex >> 16;
        periodIndex = (periodIndex - 1) / 2;
        periodIndex <<= 4;
        voiceOffset = g_SndCurrentProgTable;
        periodIndex += voiceOffset;
        {
            voiceOffset = g_SndCurrentVoiceRegOffset;
        }
        periodIndex = *(u_short *)(periodIndex + 0xC);
        voiceOffset <<= 1;
        *(u_short *)((u_char *)g_SndVoiceRegs + 6 + voiceOffset) = periodIndex;
        }
    } else {
        periodIndex = periodRaw << 16;
        {
            periodIndex = periodIndex >> 16;
            periodIndex = (periodIndex - 1) / 2;
            periodIndex <<= 4;
            voiceOffset = g_SndCurrentProgTable;
            periodIndex += voiceOffset;
            voiceOffset = g_SndCurrentVoiceRegOffset;
            periodIndex = *(u_short *)(periodIndex + 0xE);
            voiceOffset <<= 1;
            *(u_short *)((u_char *)g_SndVoiceRegs + 6 + voiceOffset) = periodIndex;
        }
    }
    }

    {
        long voiceIndex;
        long flags;
        register short *voiceOffsetPtr asm("$5");
        u_long tableBase;

        voiceIndex = g_SndCurrentVoice;
        flags = g_SndVoiceFlags[voiceIndex];
        flags |= 8;
        g_SndVoiceFlags[voiceIndex] = flags;
        asm volatile("" : : "r"(flags));
        voiceOffsetPtr = &g_SndCurrentVoiceRegOffset;
        periodIndex = g_SndCurrentProgActual;
        tableIndex = g_SndCurrentTone;
        tableBase = g_SndCurrentToneTable;
        periodIndex <<= 4;
        periodIndex += tableIndex;
        periodIndex <<= 5;
        periodIndex += tableBase;
        tableIndex = *voiceOffsetPtr;
        periodIndex = *(u_short *)(periodIndex + 0x10);
        tableIndex <<= 1;
        *(u_short *)((u_char *)g_SndVoiceRegs + 8 + tableIndex) = periodIndex;
        asm volatile("" : : : "memory");

        periodIndex = g_SndCurrentProgActual;
        tableIndex = g_SndCurrentTone;
        periodIndex <<= 4;
        periodIndex += tableIndex;
        periodIndex <<= 5;
        periodIndex += tableBase;
        tableIndex = *voiceOffsetPtr;
        periodIndex = *(u_short *)(periodIndex + 0x12);
        tableBase = (u_short)g_SndDamper;
        tableIndex <<= 1;
        periodIndex += tableBase;
        *(u_short *)((u_char *)g_SndVoiceRegs + 0xA + tableIndex) = periodIndex;
    }
    g_SndVoiceFlags[g_SndCurrentVoice] |= 0x30;

    (void)stackPad;
}

// cc: unknown
void SpuVmScaleVabVolume(long vabId, long val) {
    u_long a1v, a2v, a3v;
    u_short vidx;
    long g, t, sixteen, center, hi;
    u_char *base;
    u_long kx;
    short *fp;
    long tA, F0;

    tA = ((u_char *)g_SndCurrentVabHeader)[0x18] * 16383;
    a2v = g_SndCurrentVolume * tA / 16129;
    a3v = a2v * g_SndCurrentMasterVolume * g_SndCurrentToneVolume / 16129;

    F0 = g_SndCurrentVoice;
    vidx = F0 * 8;

    g = (u_short)g_SndCurrentSeqSep;
    center = (u8)g;
    {
        long idx4 = center * 4;
        t = g << 16;
        sixteen = t >> 16;
        hi = (u_long)t / 16777216;
        base = *(u_char **)((u_char *)g_SndSeqTable + idx4) + hi * 172;
    }

    a2v = a3v & 0x7FFFFFFF;
    if (sixteen != 0x21) {
        a2v = a3v * *(u_short *)(base + 116) / 127;
        a3v = a3v * *(u_short *)(base + 118) / 127;
    }

    kx = g_SndCurrentTonePan;
    if (kx < 64) {
        a1v = a3v * kx / 63;
    } else {
        a2v = a2v * (127 - kx) / 63;
        a1v = a3v;
    }

    kx = g_SndCurrentMasterPan;
    if (kx < 64) {
        a1v = a1v * kx / 63;
    } else {
        a2v = a2v * (127 - kx) / 63;
    }

    kx = g_SndCurrentPan;
    if (kx < 64) {
        a1v = a1v * kx / 63;
    } else {
        a2v = a2v * (127 - kx) / 63;
    }

    if (g_SndMonoMode == 1) {
        if (a2v < a1v) {
            a2v = a1v;
        } else {
            a1v = a2v;
        }
    }

    a2v = a2v * a2v / 16383;
    a1v = a1v * a1v / 16383;

    *(u_short *)((u_char *)g_SndVoiceRegs + vidx * 2 + 4) = val;
    *(u_short *)((u_char *)g_SndVoiceRegs + vidx * 2) = a2v;
    *(u_short *)((u_char *)g_SndVoiceRegs + vidx * 2 + 2) = a1v;

    fp = &g_SndCurrentVoice;
    g_SndVoiceFlags[*fp] |= 7;
    *(u_short *)((u_char *)g_SndVoiceState + *fp * 0x34 + 4) = val;
    *((u_char *)g_SndVoiceState + *fp * 0x34 + 0x1B) = 1;

    {
        long f = *fp;
        if (f < 16) {
            a2v = 1 << f;
            a1v = 0;
        } else {
            a2v = 0;
            a1v = 1 << (f - 16);
        }
    }

    if (g_SndCurrentToneMode & 4) {
        g_SndReverbOnLow = a2v | g_SndReverbOnLow;
        g_SndReverbOnHigh = a1v | g_SndReverbOnHigh;
    } else {
        g_SndReverbOnLow &= ~a2v;
        g_SndReverbOnHigh &= ~a1v;
    }

    g_SndKeyOnLow = a2v | g_SndKeyOnLow;
    g_SndKeyOnHigh = a1v | g_SndKeyOnHigh;
    g_SndKeyOffLow &= ~g_SndKeyOnLow;
    g_SndKeyOffHigh &= ~g_SndKeyOnHigh;

    (void)vabId;
}

// cc: cc1-psx-26
void SpuVmSeKeyOff(s16 vabId, s16 prog, u16 note) {
    SpuVmKeyOff(0x21, vabId, prog, note);
}

// cc: cc1-psx-26
void SpuVmSeKeyOn(s16 vabId, s16 prog, u16 note, s32 arg3, u16 voll, u16 volr) {
    u16 var_v1;
    u16 var_a1;

    if (voll == volr) {
        var_v1 = 0x40;
        var_a1 = voll;
    } else if (volr < voll) {
        var_a1 = voll;
        var_v1 = (volr * 0x40) / voll;
    } else {
        var_a1 = volr;
        var_v1 = 0x7F - ((voll * 0x40) / volr);
    }
    SpuVmKeyOn(0x21, vabId, prog, note, var_a1, var_v1);
}

// cc: cc1-psx-26
void SpuVmSeqKeyOff(s16 arg0) {
    u8 voice;
    u16 bitsUpper;
    u16 bitsLower;
    u16 temp2;

    for (voice = 0; voice < spuVmMaxVoice; voice++) {
        if (_svm_voice[voice].unke == arg0) {
            _svm_cur.field_0x1a = voice;
            temp2 = get_field_0x1a();
            if (temp2 < 0x10) {
                bitsLower = 1 << temp2;
                bitsUpper = 0;
            } else {
                bitsLower = 0;
                bitsUpper = 1 << (temp2 - 0x10);
            }

            _svm_voice[temp2].unk1b = 0;
            _svm_voice[temp2].unk04 = 0;
            _svm_voice[temp2].unk0 = 0;

            _svm_okof1 |= bitsLower;
            _svm_okof2 |= bitsUpper;

            _svm_okon1 &= ~_svm_okof1;
            _svm_okon2 &= ~_svm_okof2;
        }
    }
}

// cc: cc1-psx-26
s32 SpuVmSetProgPan(s16 vabId, s16 prog, u8 pan) {
    if (SpuVmVSetUp(vabId, prog)) {
        return -1;
    }
    _svm_pg[prog].mpan = pan;
    return _svm_pg[prog].mpan;
}

// cc: cc1-psx-26
s32 SpuVmSetProgVol(s16 vabId, s16 prog, u8 arg2) {
    if (SpuVmVSetUp(vabId, prog)) {
        return -1;
    }
    _svm_pg[prog].mvol = arg2;
    return _svm_pg[prog].mvol;
}

// cc: cc1-psx-26
s32 SpuVmSetSeqVol(s16 seq_sep_no, u16 voll, u16 volr, s16 arg3) {
    struct SeqStruct* score =
        &_ss_score[seq_sep_no & 0xFF][(seq_sep_no >> 8) & 0xFF];
    s16 voice;
    int voll_mul;
    int volr_mul;
    u8 pad[4];
    int temp;
    s16 pos;

    _svm_cur.field_16_vag_idx = seq_sep_no;
    score->unk74 = voll;
    score->unk76 = volr;
    temp = seq_sep_no;
    if (score->unk74 >= 0x80) {
        score->unk74 = 0x7F;
    }
    if (score->unk76 >= 0x80) {
        score->unk76 = 0x7F;
    }
    voll_mul = voll * 0x81;
    volr_mul = volr * 0x81;

    if (arg3 == 1) {
        for (voice = 0; voice < spuVmMaxVoice; voice++) {
            if ((u16)_svm_voice[voice].unke == (u16)temp) {
                pos = voice * 8;
                _svm_sreg_buf[pos + 0] = voll_mul;
                _svm_sreg_buf[pos + 1] = volr_mul;
                _svm_sreg_dirty[voice] |= 3;
            }
        }
    }
    return _svm_cur.field_16_vag_idx;
}

// cc: cc1-psx-26
s32 SpuVmSetVol(s16 seq_sep_no, s16 vabId, s16 prog, u16 arg3, u16 arg4) {
    struct SeqStruct* score =
        &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    s32 var_s2;
    u8 voice;
    s32 new_var;
    u32 voll, volr;
    u32 voll_t, volr_t;
    s32 mvol_scaled;
    u8 temp;
    s16 new_var2;

    var_s2 = 0;
    SpuVmVSetUp(vabId, prog);
    _svm_cur.field_16_vag_idx = seq_sep_no;
    for (voice = 0; voice < spuVmMaxVoice; voice++) {
        new_var2 = prog;
        if ((_svm_voice[voice].unke == seq_sep_no) &&
            (_svm_voice[voice].prog == new_var2) &&
            (_svm_voice[voice].vabId == vabId)) {
            if (score->vol[score->channel] != arg3 &&
                score->vol[score->channel] == 0) {
                score->vol[score->channel] = 1;
            }
            new_var = (_svm_voice[voice].unk8 * arg3) / 0x7F;
            mvol_scaled = _svm_vh->mvol * 0x3FFF;
            voll_t = ((new_var * mvol_scaled) / 0x7F) / 0x7F;
            voll_t =
                ((voll_t * _svm_pg[new_var2].mvol *
                  _svm_tn[_svm_voice[voice].tone + (new_var2 * 0x10)].vol) /
                 0x7F) /
                0x7F;
            volr_t = voll_t;

            voll_t = (voll_t * score->unk74) / 0x7F;
            volr_t = (volr_t * score->unk76) / 0x7F;

            temp = _svm_tn[_svm_voice[voice].tone].pan;
            if (temp < 0x40) {
                voll = voll_t;
                volr = (volr_t * temp) / 0x3F;
            } else {
                voll = (voll_t * (0x7F - temp)) / 0x3F;
                volr = volr_t;
            }
            temp = _svm_pg[_svm_voice[voice].unk10].mpan;
            if (temp < 0x40) {
                volr = (volr * temp) / 0x3F;
            } else {
                voll = (voll * (0x7F - temp)) / 0x3F;
            }
            do {
                do {
                    temp = arg4;
                } while (0);
            } while (0);
            if (temp < 0x40) {
                volr = (volr * temp) / 0x3F;
            } else {
                voll = (voll * (0x7F - temp)) / 0x3F;
            }
            if (_svm_stereo_mono == 1) {
                if (voll < volr) {
                    voll = volr;
                } else {
                    volr = voll;
                }
            }
            voll = (voll * voll) / 0x3FFF;
            volr = (volr * volr) / 0x3FFF;
            _svm_sreg_buf[voice * 8 + 0] = voll;
            _svm_sreg_buf[voice * 8 + 1] = volr;
            _svm_sreg_dirty[voice] |= 3;
            var_s2++;
        }
    }
    return var_s2;
}

// cc: cc1-psx-26
u32 SpuVmVSetUp(s16 vabId, s16 prog) {
    if (vabId < 0 || vabId >= 0x10 || _svm_vab_used[vabId] != 1 ||
        prog >= kMaxPrograms) {
        return -1;
    }

    _svm_vh = _svm_vab_vh[vabId];
    _svm_pg = _svm_vab_pg[vabId];
    _svm_tn = _svm_vab_tn[vabId];
    _svm_cur.field_1_vabId = vabId;
    _svm_cur.field_6_program = prog;
    _svm_cur.field_7_fake_program = _svm_pg[prog].reserved1;
    return 0;
}

// cc: cc1-psx-26
void SsEnd(void) {
    if (_snd_seq_tick_env.unk4 == 0) {
        _snd_seq_tick_env.unk17 = 0;
        EnterCriticalSection();
        if (_snd_seq_tick_env.unk16 != 0) {
            VSyncCallback(NULL);
            _snd_seq_tick_env.unk16 = 0;
        } else if (_snd_seq_tick_env.unk18 == 0) {
            InterruptCallback(0, _snd_seq_tick_env.unk12);
            _snd_seq_tick_env.unk12 = 0;
        } else {
            InterruptCallback(6, NULL);
        }
        ExitCriticalSection();
        _snd_seq_tick_env.unk18 = 0xFF;
    }
}

// cc: cc1-psx-26
void SsInitHot(void) {
    ResetCallback();
    SpuInit();
    _SsInit();
}

// cc: unknown
void SsPackAdsr(u_short *in, u_short *out0, u_short *out1) {
    u_long mask = 0xFFFF8000;
    long has8000 = ((short *)in)[6];
    register long has4000 asm("$3") = ((short *)in)[8];
    u_long pred;
    u_long word1High;
    long hasWord0High;
    register u_long word1 asm("$8");
    u_long word0High;
    u_long word0;
    register u_long tmp asm("$2");

    pred = has8000 != 0;
    pred = -pred;
    word1High = pred & mask;
    hasWord0High = ((short *)in)[5];
    word1 = word1High;
    pred = hasWord0High != 0;
    pred = -pred;
    word0High = pred & mask;

    if (has4000 != 0) {
        word1 = word1High | 0x4000;
    }

    word0 = word0High | ((in[0] << 8) & 0x7F00);
    tmp = (in[1] << 4) & 0xF0;
    word0 = word0 | tmp;
    has4000 = in[2] & 0xF;
    word0 = word0 | has4000;

    tmp = in[3];
    has4000 = in[4];
    *out0 = word0;

    tmp = (tmp << 6) & 0x1FC0;
    tmp = word1 | tmp;
    has4000 = has4000 & 0x1F;
    word1 = tmp | has4000;
    *out1 = word1;
}

// cc: MASPSX
unsigned short SsPitchFromNote(int cen_note_high, int cen_note_low, int note_high, int note_low)
{
    int fine;
    short note;
    short frac;
    short oct;
    short scale;
    short octave;
    int q;
    int t;
    u32 pitch;
    int shift;

    fine = (short)((u32)(note_low & 0xFF) + (u32)cen_note_low);
    q = fine / 128;
    t = (u32)cen_note_high + (u32)q - (u32)(note_high & 0xFF);
    note = t;
    frac = fine - q * 128;
    if (frac < 0) {
        frac = frac + 0x80;
        t = (u32)t - 1U;
        note = t + frac / 128;
    }
    oct = note / 12;
    octave = oct - 2;
    scale = note % 12;
    if (scale < 0) {
        scale = scale + 12;
        octave = oct - 3;
    }
    pitch = ((s32)((u32)SsSemitonePitchTable[scale] * _svm_ptable[frac])) >> 16;
    if (octave >= 0) {
        pitch = 0x3FFF;
    } else {
        shift = -octave;
        pitch += 1U << (shift - 1);
        pitch = pitch >> shift;
    }
    return pitch;
}

// cc: cc1-psx-26
void SsQuit(void) { SpuQuit(); }

// cc: unknown
void SsSepCloseWrapper(short seq) {
    SsSeqClose(seq);
}

// cc: unknown
long SsSepGetVol(long seq, long sep, short *voll, short *volr) {
    return SpuVmGetSeqVol((short)(seq | (sep << 8)), voll, volr);
}

// cc: gcc-2.8.1-psx
void SsSepPause(s16 id, s16 sequence) { _SsSndSetPauseMode(id, sequence); }

// cc: gcc-2.8.1-psx
void SsSepReplay(s16 id, s16 sequence) { _SsSndSetReplayMode(id, sequence); }

// cc: unknown
void SsSeqAdvanceChannelDelta(long seq, long channel) {
    long raw0;
    long raw1;
    long table_offset;
    long chan_index;
    long chan;
    SeqStruct *state;
    long remaining;
    long period;
    register long period_copy asm("$6");
    long delay;
    register long store_value asm("$2");
    long count;
    volatile long pad[4];

    raw0 = seq << 16;
    table_offset = raw0 >> 14;
    raw1 = channel << 16;
    chan_index = raw1 >> 16;
    chan = ((((chan_index * 3) * 4) - chan_index) * 4) - chan_index;
    state = (SeqStruct *)((chan * 4) + (long)*(u_char **)((u_char *)g_SndSeqTable + table_offset));

    period = state->tick_period;
    delay = state->delta_value;
    remaining = delay - period;
    period_copy = period;

    if (remaining > 0) {
        count = state->tick_countdown;
        store_value = count;
        if (count > 0) {
            store_value--;
            state->tick_countdown = store_value;
        } else if (count == 0) {
            state->tick_countdown = period_copy;
            store_value = state->delta_value - 1;
        state->delta_value = store_value;
                return;
        } else {
            state->delta_value = remaining;
        }
    } else if (delay <= period) {
        long saved0;
        long saved1;
        long total;
        long loop_delay;

        total = delay;
        saved0 = raw0;
        saved1 = raw1;
        for (;;) {
        do {
            SsSeqDispatchMidiEvent(saved0 >> 16, saved1 >> 16);
            loop_delay = state->delta_value;
        } while (loop_delay == 0);

        count = state->tick_period;
        total += loop_delay;
        if (total < count) {
            store_value = total - count;
            continue;
        }
        store_value = total - count;
        break;
        }
        state->delta_value = store_value;
    }
}

// cc: unknown
void SsSeqAdvanceChannelTick(long seq, long sep) {
    SsSeqAdvanceChannelDelta((short)seq, (short)sep);
}

// cc: unknown
void SsSeqApplyControlChange(long seq, long sep, u_char value) {
    long seq_raw;
    long sep_raw;
    long seq_shift;
    long sep_s;
    SeqStruct *state;
    long seq_offset;
    long sep_offset;
    SeqStruct *base;

    seq_raw = seq;
    sep_raw = sep;
    asm("" : "=r"(seq_raw), "=r"(sep_raw) : "0"(seq_raw), "1"(sep_raw));
    sep_s = sep;
    seq_shift = seq << 16;
    seq_offset = seq_shift >> 14;
    sep_s = (short)sep_s;
    sep_offset = (((((sep_s * 2) + sep_s) * 4) - sep_s) * 4) - sep_s;
    base = *(SeqStruct **)((u_char *)g_SndSeqTable + seq_offset);
    sep_offset = sep_offset * 4;
    state = (SeqStruct *)(sep_offset + (long)base);

    switch (0) { default:
    if (state->loop_marked == 1) {
        if (state->loop_count_set == 0) {
            state->loop_count = value;
            state->loop_count_set = 1;
            break;
        }
    }

    if (state->nrpn_msb != 0x1E) {
        if (state->nrpn_msb != 0x14) {
            state->nrpn_lsb = value;
            state->nrpn_pending++;
        }
    }

    }
    if (state->nrpn_msb == 0x28) {
        long seq_cb;
        long sep_cb;
        void (*callback)(long, long, u_char);
        long raw_shift = seq_raw << 16;

        seq_cb = seq_raw << 16;
        seq_cb = raw_shift >> 16;
        callback = g_SndMarkCallbacks[seq_cb][(short)sep_raw];
        if (callback != 0) {
            callback(seq_cb, (short)sep_raw, value);
        }
    }

    state->delta_value = SsSeqReadDeltaTime((short)seq_raw, (short)sep_raw);
}

// cc: unknown
void SsSeqApplyNrpn(
    short p0,
    short p1,
    short p2,
    VagAtr tone_attr,
    SndAdsr adsr,
    short mode,
    u_char val) {
    SsUtGetVagAtr(p0, p1, p2, &tone_attr);

    switch (mode) {
    case 0:
        tone_attr.prior = val;
        SsUtSetVagAtr(p0, p1, p2, &tone_attr);
        break;
    case 1:
        tone_attr.mode = val;
        SsUtSetVagAtr(p0, p1, p2, &tone_attr);
        if (val == 0) {
            SsUtReverbOff();
            break;
        }
        if (val == 1) {
            break;
        }
        if (val == 2) {
            break;
        }
        if (val == 3) {
            break;
        }
        if (val == 4) {
            SsUtReverbOn();
            break;
        }
        break;
    case 2:
        tone_attr.min = val;
        SsUtSetVagAtr(p0, p1, p2, &tone_attr);
        break;
    case 3:
        tone_attr.max = val;
        SsUtSetVagAtr(p0, p1, p2, &tone_attr);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        SsUnpackAdsr(tone_attr.adsr1, tone_attr.adsr2, (u_short *)&adsr);
        switch (mode) {
        case 4:
            adsr.sustain_direction = 0;
            adsr.attack_mode = val;
            break;
        case 5:
            adsr.sustain_direction = 1;
            adsr.attack_mode = val;
            break;
        case 6:
            adsr.attack_rate = val;
            break;
        case 7:
            adsr.decay_rate = val;
            break;
        case 8:
            adsr.sustain_rate = 0;
            adsr.sustain_level = val;
            break;
        case 9:
            adsr.sustain_rate = 1;
            adsr.sustain_level = val;
            break;
        case 10:
            adsr.release_mode = 0;
            adsr.sustain_mode = val;
            break;
        case 11:
            adsr.release_mode = 1;
            adsr.sustain_mode = val;
            break;
        case 12:
            if (val != 0 && val < 64) {
                adsr.release_rate = 0;
            } else if ((u_char)(val - 64) < 64) {
                adsr.release_rate = 1;
            }
            break;
        case 13:
            tone_attr.vibT = val;
            break;
        case 14:
            tone_attr.porW = val;
            break;
        }
        SsPackAdsr((u_short *)&adsr, &tone_attr.adsr1, &tone_attr.adsr2);
        SsUtSetVagAtr(p0, p1, p2, &tone_attr);
        break;
    case 15:
        SsUtSetReverbType(val);
        break;
    case 16: {
        long a0r = (u16)val;
        long a1r = (u8)a0r;
        SsUtSetReverbDepth(a0r, a1r);
        break;
    }
    case 17:
        SsUtSetReverbFeedback(val);
        break;
    case 18:
    case 19:
        SsUtSetReverbDelay(val);
        break;
    case 20:
    case 21:
    case 22:
        break;
    }
}

// cc: unknown
void SsSeqApplyProgramChange(long seq, long sep) {
    SeqStruct *state = &g_SndSeqTable[(short)seq][(short)sep];
    u_char *read_pos = state->read_pos;

    state->read_pos++;
    SpuVmApplyPitchBendByTone(((short)sep << 8) | (short)seq, state->vab_id, *((u_char *)((long)state->channel + (long)state + 0x2C)), *read_pos);
    state->delta_value = SsSeqReadDeltaTime((short)seq, (short)sep);
}

// cc: cc1-psx-26
void SsSeqCalledTbyT(void) {
    int i;
    int j;
    if (_snd_ev_flag != 1) {
        _snd_ev_flag = 1;

        SpuVmFlush();

        /* For each SEP block */
        for (i = 0; i < _snd_seq_s_max; i++) {
            /* Is it on? */
            if ((1 << i) & _snd_openflag) {
                /* Go through each SEQ track */
                for (j = 0; j < _snd_seq_t_max; j++) {
                    if (_ss_score[i][j].unk90 & 1) {
                        _SsSndPlay(i, j);

                        if (_ss_score[i][j].unk90 & 0x10) {
                            _SsSndCrescendo(i, j);
                        }

                        if (_ss_score[i][j].unk90 & 0x20) {
                            _SsSndDecrescendo(i, j);
                        }

                        if (_ss_score[i][j].unk90 & 0x40) {
                            _SsSndTempo(i, j);
                        }

                        if (_ss_score[i][j].unk90 & 0x80) {
                            _SsSndTempo(i, j);
                        }
                    }

                    if (_ss_score[i][j].unk90 & 2) {
                        _SsSndPause(i, j);
                    }

                    if (_ss_score[i][j].unk90 & 8) {
                        _SsSndReplay(i, j);
                    }

                    if (_ss_score[i][j].unk90 & 4) {
                        _SsSndStop(i, j);
                        _ss_score[i][j].unk90 = 0;
                    }
                }
            }
        }
        _snd_ev_flag = 0;
    }
}

// cc: cc1-psx-26
void SsSeqClose(short seq_access_num) { _SsClose(seq_access_num); }

// cc: unknown
void SsSeqCloseWrapper(short seq) {
    SsSeqClose(seq);
}

// cc: unknown
void SsSeqDispatchControlChange(short seq, short sep, long controller) {
    u_long control;
    short value;
    short channel;
    u_char *readPos;
    SeqStruct *state;

    control = (u8)controller;
    state = &g_SndSeqTable[seq][sep];
    readPos = state->read_pos;
    channel = state->channel;
    state->read_pos++;
    value = *readPos;

    switch (control) {
    case 0:
        state->vab_id = value;
        state->delta_value = SsSeqReadDeltaTime(seq, sep);
        return;
    case 6:
        ContDataEntry(seq, sep, value);
        return;
    case 7:
        SsSeqIndexChannel((sep << 8) | seq, state->vab_id,
                      state->programs[channel], value,
                      state->panpot[channel]);
        state->vol[channel] = value;
        state->delta_value = SsSeqReadDeltaTime(seq, sep);
        return;
    case 10:
        SsSeqIndexChannel((sep << 8) | seq, state->vab_id,
                      state->programs[channel], state->vol[channel],
                      value);
        state->panpot[channel] = value;
        state->delta_value = SsSeqReadDeltaTime(seq, sep);
        return;
    case 11:
        SsUtSetProgVol(state->vab_id, state->programs[channel], value);
        SsSeqIndexChannel((sep << 8) | seq, state->vab_id,
                      state->programs[channel], state->vol[channel],
                      state->panpot[channel]);
        state->delta_value = SsSeqReadDeltaTime(seq, sep);
        return;
    case 64:
        if (value < 64U) {
            SpuVmDamperOff();
        } else {
            SpuVmDamperOn();
        }
        state->delta_value = SsSeqReadDeltaTime(seq, sep);
        return;
    case 65:
        SsSeqSetPortamento(seq, sep, value);
        return;
    case 91:
        SsUtSetReverbDepth(value, value);
        state->delta_value = SsSeqReadDeltaTime(seq, sep);
        return;
    case 98:
        SsSeqApplyControlChange(seq, sep, value);
        return;
    case 99:
        SsSeqSetChannelMode(seq, sep, value);
        return;
    case 100:
        SsSeqSetChannelParam13(seq, sep, value);
        return;
    case 101:
        SsSeqSetChannelParam14(seq, sep, value);
        return;
    case 121:
        SsSeqResetChannelNote(seq, sep);
        return;
    default:
        state->delta_value = SsSeqReadDeltaTime(seq, sep);
        return;
    }
}

// cc: unknown
void SsSeqDispatchMidiEvent(long seq_arg, long sep_arg) {
    short seq = seq_arg;
    short sep = sep_arg;
    SeqStruct *state = &g_SndSeqTable[seq][sep];
    u_char *p;
    long status;
    long lo;
    long d1;

    p = state->read_pos;
    state->read_pos = p + 1;
    status = *p;
    if (status & 0x80) {
        lo = status & 0xF;
        state->channel = lo;
        switch (status & 0xF0) {
        case 0x90:
            state->running_status = 0x90;
            status = *state->read_pos++;
            d1 = *state->read_pos++;
            state->delta_value = SsSeqReadDeltaTime(seq, sep);
            SsSeqSetChannelPitchBend(seq, sep, status, d1);
            break;
        case 0xB0:
            state->running_status = 0xB0;
            status = *state->read_pos++;
            SsSeqDispatchControlChange(seq, sep, status);
            break;
        case 0xC0:
            state->running_status = 0xC0;
            status = *state->read_pos++;
            SsSeqSetNoteParam2C(seq, sep, status);
            break;
        case 0xE0:
            state->running_status = 0xE0;
            state->read_pos++;
            SsSeqApplyProgramChange(seq, sep);
            break;
        case 0xF0:
            state->running_status = 0xFF;
            state->channel = lo;
            status = *state->read_pos++;
            SsSeqSetChannelProgram(seq, sep, status);
            break;
        }
    } else {
        switch (state->running_status) {
        case 0x90:
            state->read_pos = p + 2;
            d1 = p[1];
            state->delta_value = SsSeqReadDeltaTime(seq, sep);
            SsSeqSetChannelPitchBend(seq, sep, status, d1);
            break;
        case 0xB0:
            SsSeqDispatchControlChange(seq, sep, status);
            break;
        case 0xC0:
            SsSeqSetNoteParam2C(seq, sep, status);
            break;
        case 0xE0:
            SsSeqApplyProgramChange(seq, sep);
            break;
        case 0xFF:
            SsSeqSetChannelProgram(seq, sep, status);
            break;
        }
    }
}

// cc: unknown
long SsSeqIndexChannel(short seq_sep, short vab_id, short program, u_short volume, u_short pan) {
    SeqStruct *score =
        &g_SndSeqTable[seq_sep & 0xFF][(seq_sep & 0xFF00) >> 8];
    long voices_updated;
    u_char voice;
    long base_volume;
    u_long left;
    u_long right;
    u_long left_scaled;
    u_long right_scaled;
    long master_volume;
    u_char current_pan;
    short current_program;

    voices_updated = 0;
    SpuVmVSetUp((short)vab_id, (short)program);
    g_SndCurrentSeqSep = seq_sep;
    for (voice = 0; voice < g_SndVoiceCount; voice++) {
        current_program = program;
        if ((g_SndVoiceState[voice].seq_sep == seq_sep) &&
            (g_SndVoiceState[voice].program == current_program) &&
            (g_SndVoiceState[voice].vab_id == vab_id)) {
            if (score->vol[score->channel] != volume &&
                score->vol[score->channel] == 0) {
                score->vol[score->channel] = 1;
            }
            base_volume = (g_SndVoiceState[voice].base_volume * volume) / 0x7F;
            master_volume = g_SndCurrentVabHeader->mvol * 0x3FFF;
            left_scaled = ((base_volume * master_volume) / 0x7F) / 0x7F;
            left_scaled =
                ((left_scaled * g_SndCurrentProgTable[current_program].mvol *
                  g_SndCurrentToneTable[g_SndVoiceState[voice].tone +
                              (current_program * 0x10)]
                      .vol) /
                 0x7F) /
                0x7F;
            right_scaled = left_scaled;

            left_scaled = (left_scaled * score->left_volume) / 0x7F;
            right_scaled = (right_scaled * score->right_volume) / 0x7F;

            current_pan = g_SndCurrentToneTable[g_SndVoiceState[voice].tone].pan;
            if (current_pan < 0x40) {
                left = left_scaled;
                right = (right_scaled * current_pan) / 0x3F;
            } else {
                left = (left_scaled * (0x7F - current_pan)) / 0x3F;
                right = right_scaled;
            }
            current_pan = g_SndCurrentProgTable[g_SndVoiceState[voice].program_index].mpan;
            if (current_pan < 0x40) {
                right = (right * current_pan) / 0x3F;
            } else {
                left = (left * (0x7F - current_pan)) / 0x3F;
            }
            do {
                do {
                    current_pan = pan;
                } while (0);
            } while (0);
            if (current_pan < 0x40) {
                right = (right * current_pan) / 0x3F;
            } else {
                left = (left * (0x7F - current_pan)) / 0x3F;
            }
            if (g_SndMonoMode == 1) {
                if (left < right) {
                    left = right;
                } else {
                    right = left;
                }
            }
            left = (left * left) / 0x3FFF;
            right = (right * right) / 0x3FFF;
            ((u_short *)g_SndVoiceRegs)[voice * 8] = left;
            ((u_short *)g_SndVoiceRegs)[voice * 8 + 1] = right;
            g_SndVoiceFlags[voice] |= 3;
            voices_updated++;
        }
    }
    return voices_updated;
}

// cc: cc1-psx-26
s16 SsSeqOpen(u32 addr, s16 vab_id) {
    s16 seq_sep_no;
    u32 bit_pos;
    u8 found;

    if (_snd_openflag == 0xFFFFFFFF) {
        printf("Can't Open Sequence data any more\n\n");
        return -1;
    }
    bit_pos = 0;
    found = 0;
    while (!found) {
        if (!((1 << bit_pos) & _snd_openflag)) {
            seq_sep_no = bit_pos;
            found = 1;
        }
        bit_pos++;
    }
    _snd_openflag |= 1 << seq_sep_no;
    if (_SsInitSoundSeq(seq_sep_no, vab_id, addr) == -1) {
        return -1;
    }
    return seq_sep_no;
}

// cc: unknown
long SsSeqParseHeader(long slot, long vabId, u_char *seqBytes) {
    SeqStruct *s;
    u_char *p;
    long i;
    long hi, lo, b0, b1, b2;
    long v24;
    long q;
    long ret;
    u_long D;
    register long prod asm("$6");
    register long vabReg asm("$4");
    register long slotReg;

    slotReg = slot;
    vabReg = slot;
    __asm__("" : "=r"(vabReg) : "0"(vabReg));
    s = (SeqStruct *)g_SndSeqTable[(short)vabReg];

    s->vab_id = vabId;
    s->tempo_multiplier = 0;
    s->rpn_param = 0;
    s->play_mode = 0;
    s->rpn_pending = 0;
    s->nrpn_lsb = 0;
    s->nrpn_msb = 0;
    s->nrpn_pending = 0;
    s->channel = 0;
    s->base_delta_value = 0;
    s->elapsed_ticks = 0;
    s->base_tempo = 0;
    s->tick_period_initial = 0;
    s->plays_started = 0;
    s->playing = 0;
    s->delta_value = 0;
    s->loop_marked = 0;
    s->loop_count = 0;
    s->loop_count_set = 0;
    s->running_status = 0;
    s->padA8 = 0x7f;
    s->padAA = 0;
    for (i = 0; i < 16; i++) {
        s->programs[i] = i;
        s->panpot[i] = 0x40;
        s->vol[i] = 0x7f;
    }
    s->tick_countdown = 1;
    s->read_pos = seqBytes;

    if (!(seqBytes[0] != 'S' && seqBytes[0] != 'p')) {
    s->read_pos = seqBytes + 8;
    if (seqBytes[7] == 1) {
    } else {
    printf(g_MsgSeqNotSeqData);
    return -1;
    }
    } else {
    printf(g_MsgSeqOldFormat);
    return 0;
    }


    p = s->read_pos; s->read_pos = p + 1; hi = *p;
    p = s->read_pos; s->read_pos = p + 1; lo = *p;
    s->tempo_multiplier = lo | (hi << 8);

    p = s->read_pos;
    s->read_pos = p + 1; b0 = p[0];
    s->read_pos = p + 2; b1 = p[1];
    s->read_pos = p + 3; b2 = p[2];
    v24 = (b0 << 16) | (b1 << 8) | b2;

    q = 60000000 / v24;
    s->base_tempo = v24;
    if ((long)((u_long)v24 >> 1) < 60000000 % v24)
        s->base_tempo = q + 1;
    else
        s->base_tempo = q;

    s->tempo = s->base_tempo;
    s->read_pos = s->read_pos + 2;
    ret = SsSeqReadDeltaTime((short)slotReg, 0);

    s->next_sep_pos = s->read_pos;
    D = g_SndTickResolution;
    s->base_delta_value = ret;
    s->delta_value = ret;
    s->loop_pos = s->read_pos;

    prod = s->tempo_multiplier * s->base_tempo;
    if ((u_long)(prod * 10) < D * 60) {
        long qi = (D * 600) / (u_long)prod;
        s->tick_countdown = qi;
        s->tick_period = qi;
    } else {
        long qe;
        __asm__ volatile("" ::: "memory");
        qe = (u_long)(s->tempo_multiplier * s->base_tempo * 10) / (D * 60);
        s->tick_countdown = -1;
        s->tick_period = qe;
        if (D * 30 < (u_long)(s->tempo_multiplier * s->base_tempo * 10) % (D * 60))
            s->tick_period = qe + 1;
    }
    s->tick_period_initial = s->tick_period;
    return 0;
}

// cc: gcc-2.8.1-psx
void SsSeqPause(s16 id) { _SsSndSetPauseMode(id, 0); }

// cc: unknown
long SsSeqReadDeltaTime(long seq, long channel) {
    SeqStruct *state;
    u_char *stream;
    long value;
    long byte;
    long ret;

    state = &g_SndSeqTable[(short)seq][(short)channel];

    stream = state->read_pos;
    state->read_pos = stream + 1;
    value = stream[0];

    if (value == 0) {
        return 0;
    }

    if (value & 0x80) {
        value &= 0x7F;
        do {
            stream = state->read_pos;
            state->read_pos = stream + 1;
            byte = stream[0];
            value = (value << 7) + (byte & 0x7F);
        } while (byte & 0x80);
    }

    ret = value * 10;
    state->elapsed_ticks += ret;
    return ret;
}

// cc: gcc-2.8.1-psx
void SsSeqReplay(s16 id) { _SsSndSetReplayMode(id, 0); }

// cc: unknown
void SsSeqResetChannelNote(long seq, long sep) {
    SeqStruct *state = &g_SndSeqTable[(short)seq][(short)sep];

    SsUtReverbOff();
    SpuVmDamperOff();

    state->programs[state->channel] = state->channel;
    state->rpn_param = 0;
    state->play_mode = 0;
    state->vol[state->channel] = 0x7F;
    state->panpot[state->channel] = 0x40;
    state->delta_value = SsSeqReadDeltaTime((short)seq, (short)sep);
}

// cc: unknown
void SsSeqRestartPlayback(short seq, short sep) {
    SeqStruct *state;

    state = &g_SndSeqTable[seq][sep];
    state->play_count = 1;
    state->plays_started = 0;

    g_SndSeqTable[seq][sep].flags &= ~0x100;
    g_SndSeqTable[seq][sep].flags &= ~0x8;
    g_SndSeqTable[seq][sep].flags &= ~0x2;
    g_SndSeqTable[seq][sep].flags &= ~0x4;
    g_SndSeqTable[seq][sep].flags &= ~0x200;

    state->read_pos = state->next_sep_pos;
    state->playing = 1;
    g_SndSeqTable[seq][sep].flags |= 1;
}

// cc: unknown
void SsSeqResume(long seq, long sep) {
    long raw;
    SeqStruct **table;
    SeqStruct **slot;
    long offset;
    SeqStruct *base;
    long one;
    long index;

    raw = seq << 16;
    table = g_SndSeqTable;
    slot = (SeqStruct **)((raw >> 14) + (long)table);
    index = (short)sep;
    offset = index * 0xAC;
    base = *slot;
    one = 1;
    ((SeqStruct *)(offset + (long)base))->playing = one;
    base = *slot;
    offset += (long)base;
    ((SeqStruct *)offset)->flags = ((SeqStruct *)offset)->flags & -9;
}

// cc: unknown
void SsSeqSetChannelMode(long seq, long sep, u_char mode) {
    long seq_raw;
    long sep_raw;
    register long seq_s asm("$4");
    register long sep_s asm("$5");
    SeqStruct *state;
    register long seq_address asm("$3");
    long sep_offset;
    long mode8;

    seq_raw = seq;
    sep_raw = sep;
    seq_s = seq;
    sep_s = sep;
    asm("" : "=r"(seq_raw), "=r"(sep_raw) : "0"(seq_raw), "1"(sep_raw));
    seq_s = (short)seq_s;
    seq_address = seq_s * 4;
    sep_s = (short)sep_s;
    sep_offset = (((((sep_s * 2) + sep_s) * 4) - sep_s) * 4) - sep_s;
    seq_address = *(long *)((u_char *)g_SndSeqTable + seq_address);
    sep_offset = sep_offset * 4;
    state = (SeqStruct *)(sep_offset + seq_address);
    mode8 = (u_char)mode;

    switch (mode8) {
    case 0x14:
    state->nrpn_msb = mode;
    state->loop_marked = 1;
    state->delta_value = SsSeqReadDeltaTime(seq_s, sep_s);
    state->loop_pos = state->read_pos;
    return;

    case 0x1E:
    state->nrpn_msb = mode;
    if (state->loop_count == 0) {
        state->loop_count_set = 0;
        break;
    }
    if (state->loop_count < 0x7F) {
        state->loop_count--;
        state->delta_value = SsSeqReadDeltaTime(seq_s, sep_s);
        if (state->loop_count != 0) {
            state->read_pos = state->loop_pos;
        } else {
            state->loop_count_set = 0;
        }
        return;
    }
    SsSeqReadDeltaTime(seq_s, sep_s);
    state->delta_value = 0;
    state->read_pos = state->loop_pos;
    return;

    default:
        seq_s = (short)seq_raw;
        sep_s = (short)sep_raw;
        state->nrpn_msb = mode;
        state->nrpn_pending++;
        break;
    }
    state->delta_value = SsSeqReadDeltaTime(seq_s, sep_s);

    return;
}

// cc: unknown
void SsSeqSetChannelParam13(long seq, long sep, u_char value) {
    SeqStruct *state = &g_SndSeqTable[(short)seq][(short)sep];

    state->rpn_param = value;
    state->rpn_pending++;
    state->delta_value = SsSeqReadDeltaTime((short)seq, (short)sep);
}

// cc: unknown
void SsSeqSetChannelParam14(long seq, long sep, u_char value) {
    SeqStruct *state = &g_SndSeqTable[(short)seq][(short)sep];

    state->play_mode = value;
    state->rpn_pending++;
    state->delta_value = SsSeqReadDeltaTime((short)seq, (short)sep);
}

// cc: unknown
void SsSeqSetChannelPitchBend(long seq, long sep, long pitch, long amount) {
    long seq_raw = seq;
    long pitchRaw = pitch;
    long seq_offset = (seq_raw << 16) >> 14;
    long sep_s = (sep << 16) >> 16;
    long offset = (((((sep_s * 2) + sep_s) * 4) - sep_s) * 4) - sep_s;
    SeqStruct *state = (SeqStruct *)((u_char *)*(SeqStruct **)((u_char *)g_SndSeqTable + seq_offset) + (offset * 4));
    u_char channel = state->channel;
    SeqStruct *channel_state = (SeqStruct *)((u_char *)state + channel);
    u_char pan = channel_state->panpot[0];
    long bend = amount & 0xFF;

    if (((state->padAA >> channel) & 1) == 0 && state->left_volume != 0) {
        if ((u_char)amount != 0) {
            SpuVmSeKeyOn((short)(seq_raw | (sep << 8)), state->vab_id, channel_state->programs[0], (u_char)pitchRaw, bend, pan);
            state->padA8 = bend;
        } else {
            SpuVmSeKeyOff((short)(seq_raw | (sep << 8)), state->vab_id, channel_state->programs[0], (u_char)pitchRaw);
        }
    }
}

// cc: unknown
void SsSeqSetChannelProgram(short seq, short channel, u_char program) {
    SeqStruct *pSeq = &g_SndSeqTable[seq][channel];

    if (program != 0x2f) {
        if (program == 0x51) {
            u_char *p;
            long value;

            p = pSeq->read_pos;
            pSeq->read_pos = p + 1;
            value = p[0] << 16;
            pSeq->read_pos = p + 2;
            value |= p[1] << 8;
            pSeq->read_pos = p + 3;
            value |= p[2];

            pSeq->tempo = 60000000 / value;

            if ((u_long)(pSeq->tempo_multiplier * pSeq->tempo * 10) < (u_long)(g_SndTickResolution * 60)) {
                short q = (u_long)(g_SndTickResolution * 600) / (u_long)(pSeq->tempo_multiplier * pSeq->tempo);
                pSeq->tick_countdown = q;
                pSeq->tick_period = q;
            } else {
                pSeq->tick_countdown = -1;
                pSeq->tick_period =
                    (u_long)(pSeq->tempo_multiplier * pSeq->tempo * 10) / (u_long)(g_SndTickResolution * 60);
                if ((u_long)(g_SndTickResolution * 30) <
                    (u_long)(pSeq->tempo_multiplier * pSeq->tempo * 10) % (u_long)(g_SndTickResolution * 60)) {
                    pSeq->tick_period++;
                }
            }

            pSeq->delta_value = SsSeqReadDeltaTime(seq, channel);
        }
    } else {
        long c = pSeq->plays_started + 1;
        pSeq->plays_started = c;

        if (pSeq->play_count == 0) {
            pSeq->elapsed_ticks = 0;
            pSeq->loop_marked = 0;
            pSeq->delta_value = 0;
            pSeq->read_pos = pSeq->next_sep_pos;
        } else if ((short)c < pSeq->play_count) {
            pSeq->elapsed_ticks = 0;
            pSeq->loop_marked = 0;
            pSeq->delta_value = 0;
            pSeq->read_pos = pSeq->next_sep_pos;
            pSeq->loop_pos = pSeq->next_sep_pos;
        } else {
            g_SndSeqTable[seq][channel].flags &= ~1;
            g_SndSeqTable[seq][channel].flags &= ~8;
            g_SndSeqTable[seq][channel].flags &= ~2;
            g_SndSeqTable[seq][channel].flags |= 0x200;
            g_SndSeqTable[seq][channel].flags |= 4;
            pSeq->playing = 0;
            pSeq->loop_pos = pSeq->next_sep_pos;
            if (pSeq->restart_seq != 0xff) {
                pSeq->playing = 0;
                SsSeqRestartPlayback(pSeq->restart_seq, pSeq->restart_sep);
                SpuVmSeqKeyOff((channel << 8) | seq);
            }
            SpuVmSeqKeyOff((channel << 8) | seq);
            pSeq->delta_value = pSeq->tick_period;
        }
    }
}

// cc: unknown
void SsSeqSetNoteParam2C(long seq, long sep, u_char value) {
    SeqStruct *state = &g_SndSeqTable[(short)seq][(short)sep];

    state->programs[state->channel] = value;
    state->delta_value = SsSeqReadDeltaTime((short)seq, (short)sep);
}

// cc: unknown
void SsSeqSetPortamento(short seq, short sep, u_char value) {
    SeqStruct *state;
    u_char channel;
    ProgAtr progAtr;
    VagAtr vagAtr;
    long tone;

    state = &g_SndSeqTable[seq][sep];
    channel = state->channel;
    SsUtGetProgAtr(state->vab_id, state->programs[channel], &progAtr);
    for (tone = 0; tone < progAtr.tones; tone++) {
        SsUtGetVagAtr(state->vab_id, state->programs[channel], (short)tone, &vagAtr);
        if (value < 0x40) {
            vagAtr.mode = 2;
        } else if (value >= 0x40 && value < 0x80) {
            vagAtr.mode = 0;
        }
        SsUtSetVagAtr(state->vab_id, state->programs[channel], (short)tone, &vagAtr);
    }

    state->delta_value = SsSeqReadDeltaTime(seq, sep);
}

// cc: gcc-2.7.2-psx
void SsSetAutoKeyOffMode(short mode) {
    _svm_auto_kof_mode = mode;
}

// cc: gcc-2.7.2-psx
void SsSetLoop(s16 access_num, s16 seq_num, s16 l_count) {
    struct SeqStruct* score = &_ss_score[access_num][seq_num];

    score->unk46 = l_count;
    score->unk48 = 0;
}

// cc: cc1-psx-26
char SsSetReservedVoice(char voices) {
    if ((voices >= 0x19) || (voices == 0)) {
        return -1;
    }
    spuVmMaxVoice = voices;
    return spuVmMaxVoice;
}

// cc: unknown
void SsSetSpuInputAttr(u_char source, u_char field, u_char value) {
    SpuCommonAttr attr;

    if (source == 0) {
        if (field == 0) {
            attr.mask = 0x200;
            attr.cd.mix = value;
        }
        if (field == 1) {
            attr.mask = 0x100;
            attr.cd.reverb = value;
        }
    }

    if (source == 1) {
        if (field == 0) {
            attr.mask = 0x2000;
            attr.ext.mix = value;
        }
        if (field == 1) {
            attr.mask = 0x1000;
            attr.ext.reverb = value;
        }
    }

    SpuSetCommonAttr(&attr);
}

// cc: cc1-psx-26
void SsSetStereo(void) { _svm_stereo_mono = 0; }

// cc: unknown
u_char SsSetVoiceCount(u_char voices) {
    if (voices >= 25 || voices == 0) {
        return -1;
    }

    g_SndVoiceCount = voices;
    return g_SndVoiceCount;
}

// cc: unknown
void SsSoundTickCallback(void) {
    if (g_SndPrevVSyncCallback != 0) {
        g_SndPrevVSyncCallback();
    }

    g_SndTickCallback();
}

// cc: unknown
void SsSoundTickVSyncCallback(void) {
    if (g_SndTickVSyncToggle == 0) {
        g_SndTickVSyncToggle = 1;
    } else {
        g_SndTickVSyncToggle = 0;
        g_SndTickCallback();
    }
}

// cc: cc1-psx-26
void SsStart2(void) { _SsStart(0); }

// cc: unknown
void SsStartSoundTick(long mode) {
    long size;
    long channel;
    register u_char *flag asm("$5");
    long state;
    long wait;

    wait = 0x3E8;
    while (--wait >= 0) {
    }

    channel = 0xF2000002;
    flag = &g_SndTickUsesVSync;
    *flag = 0;
    state = g_SndTickMode;
    g_SndTickIrq = 6;
    g_SndTickHalfRate = 0;
    g_SndPrevVSyncCallback = 0;

    switch (state) {
    case 0:
    g_SndTickIrq = 0xFF;
    return;

    case 5:
    g_SndTickIrq = 0;
    if (mode == 0) {
        *flag = 1;
        break;
    }
    channel = 0xF2000003;
    size = 1;
    break;

    case 3:
    size = 0x89D0;
    break;

    case 2:
    size = 0x44E8;
    break;

    default:
    {
        long *active;
        long dividend;
        register long quotient asm("$2");

        active = &g_SndNoTickFlag;
        asm("" : "=r"(active) : "0"(active));
        if (*active != 0) {
            return;
        }
        state = active[-1];
        if (state < 0x46) {
            dividend = 0x204CC0;
            quotient = dividend / state;
            asm("" : "=r"(active), "=r"(quotient) : "0"(active), "1"(quotient));
            ((u_char *)active)[0xD] = ((u_char *)active)[0xD] + 1;
        } else {
            dividend = 0x409980;
            quotient = dividend / state;
        }
        size = quotient;
    }

    }
    if (g_SndTickUsesVSync != 0) {
        EnterCriticalSection();
        VSyncCallback(g_SndTickCallback);
    } else {

    EnterCriticalSection();
    ResetRCnt(channel);
    SetRCnt(channel, size & 0xFFFF, 0x1000);

    {
        long mode;
        Callback callback;

        mode = g_SndTickIrq;
        if (mode == 0) {
            g_SndPrevVSyncCallback = (Callback)KernelCallbackSlot2(0, 0);
            mode = g_SndTickIrq;
            callback = SsSoundTickCallback;
        } else {
            callback = SsSoundTickVSyncCallback;
            if (g_SndTickHalfRate == 0) {
                callback = g_SndTickCallback;
            }
        }
        KernelCallbackSlot2(mode, callback);
    }

    }
    ExitCriticalSection();

    return;
}

// cc: unknown
void SsStartSoundTickMode0(void) {
    SsStartSoundTick(0);
}

// cc: unknown
void SsStartSoundTickMode1(void) {
    SsStartSoundTick(1);
}

// cc: unknown
void SsStopSoundTick(void) {
    if (g_SndNoTickFlag == 0) {
        g_SndTickHalfRate = 0;
        EnterCriticalSection();

        if (g_SndTickUsesVSync != 0) {
            VSyncCallback(0);
            g_SndTickUsesVSync = 0;
        } else if (g_SndTickIrq == 0) {
            KernelCallbackSlot2(0, g_SndPrevVSyncCallback);
            g_SndPrevVSyncCallback = 0;
        } else {
            KernelCallbackSlot2(6, 0);
        }

        ExitCriticalSection();
        g_SndTickIrq = 0xFF;
    }
}

// cc: unknown
void SsUnpackAdsr(u_long adsr1, u_long adsr2, u_short *out) {
    out[5] = adsr1 & 0x8000;
    out[6] = adsr2 & 0x8000;
    out[8] = adsr2 & 0x4000;
    out[7] = adsr2 & 0x20;
    out[0] = ((adsr1 & 0xFFFF) >> 8) & 0x7F;
    out[1] = ((adsr1 & 0xFFFF) >> 4) & 0xF;
    out[2] = adsr1 & 0xF;
    out[3] = (adsr2 >> 6) & 0x7F;
    out[4] = adsr2 & 0x1F;
}

// cc: cc1-psx-26
s16 SsUtAutoPan(s16 voice, s16 start_pan, s16 end_pan, s16 delta_time) {
    if (voice >= 0 && voice < NUM_SPU_CHANNELS) {
        SeAutoPan(voice, start_pan, end_pan, delta_time);
        return 0;
    }
    return -1;
}

// cc: cc1-psx-26
s16 SsUtAutoVol(s16 voice, s16 start_vol, s16 end_vol, s16 delta_time) {
    if (voice >= 0 && voice < NUM_SPU_CHANNELS) {
        SeAutoVol(voice, start_vol, end_vol, delta_time);
        return 0;
    }
    return -1;
}

// cc: cc1-psx-26
s16 SsUtChangeADSR(
    s16 voice, s16 vabId, s16 prog, s16 old_note, u16 adsr1, u16 adsr2) {
    if (voice >= 0 && voice < NUM_SPU_CHANNELS) {
        if ((_svm_voice[voice].vabId == vabId) &&
            (_svm_voice[voice].prog == prog) &&
            (_svm_voice[voice].note == old_note)) {
            _svm_sreg_buf[voice * 8 + 4] = adsr1;
            _svm_sreg_buf[voice * 8 + 5] = adsr2;
            _svm_sreg_dirty[voice] |= 0x30;
            return 0;
        }
    }
    return -1;
}

// cc: unknown
void SsUtFlush()
{
    SpuVmFlush();
}

// cc: cc1-psx-26
short SsUtGetProgAtr(short vabId, short prog, ProgAtr* pProgAttr) {
    if (_svm_vab_used[vabId] == 1) {
        SpuVmVSetUp(vabId, prog);
        pProgAttr->tones = _svm_pg[prog].tones;
        pProgAttr->mvol = _svm_pg[prog].mvol;
        pProgAttr->prior = _svm_pg[prog].prior;
        pProgAttr->mode = _svm_pg[prog].mode;
        pProgAttr->mpan = _svm_pg[prog].mpan;
        pProgAttr->attr = _svm_pg[prog].attr;
        return 0;
    }
    return -1;
}

// cc: unknown
long SsUtGetProgPan(long vab_id, long program) {
    long vabIdShort;
    long index;

    vabIdShort = (short)vab_id;
    index = (short)program;
    if (SpuVmVSetUp(vabIdShort, index) == 0) {
        return ((u_char *)g_SndCurrentProgTable)[(index << 4) + 0x4];
    }
    return -1;
}

// cc: unknown
long SsUtGetProgVol(long vab_id, long program) {
    long vabIdShort;
    long index;

    vabIdShort = (short)vab_id;
    index = (short)program;
    if (SpuVmVSetUp(vabIdShort, index) == 0) {
        return ((u_char *)g_SndCurrentProgTable)[(index << 4) + 0x1];
    }
    return -1;
}

// cc: cc1-psx-26
s16 SsUtGetReverbType(void) { return _svm_rattr.mode; }

// cc: PsyQ 4.0
u32 SsUtGetVBaddrInSB(s16 vabid) {
    if ((u16)vabid >= 0x11) {
        return -1;
    }
    if (_svm_vab_used[vabid] != 1) {
        return -1;
    }
    return _svm_vab_start[vabid];
}

// cc: cc1-psx-26
short SsUtGetVagAtr(short vabId, short prog, short toneNum, VagAtr* vagatrptr) {
    s16 temp_v1;
    if (_svm_vab_used[vabId] == 1) {
        SpuVmVSetUp(vabId, prog);
        temp_v1 = toneNum + _svm_cur.field_7_fake_program * 0x10;
        vagatrptr->prior = _svm_tn[temp_v1].prior;
        vagatrptr->mode = _svm_tn[temp_v1].mode;
        vagatrptr->vol = _svm_tn[temp_v1].vol;
        vagatrptr->pan = _svm_tn[temp_v1].pan;
        vagatrptr->center = _svm_tn[temp_v1].center;
        vagatrptr->shift = _svm_tn[temp_v1].shift;
        vagatrptr->max = _svm_tn[temp_v1].max;
        vagatrptr->min = _svm_tn[temp_v1].min;
        vagatrptr->vibW = _svm_tn[temp_v1].vibW;
        vagatrptr->vibT = _svm_tn[temp_v1].vibT;
        vagatrptr->porW = _svm_tn[temp_v1].porW;
        vagatrptr->porT = _svm_tn[temp_v1].porT;
        vagatrptr->pbmin = _svm_tn[temp_v1].pbmin;
        vagatrptr->pbmax = _svm_tn[temp_v1].pbmax;
        vagatrptr->adsr1 = _svm_tn[temp_v1].adsr1;
        vagatrptr->adsr2 = _svm_tn[temp_v1].adsr2;
        vagatrptr->prog = _svm_tn[temp_v1].prog;
        vagatrptr->vag = _svm_tn[temp_v1].vag;
        return 0;
    }

    return -1;
}

// cc: cc1-psx-26
s16 SsUtPitchBend(s16 voice, s16 vabId, s16 prog, s16 note, s16 pbend) {
    SpuVmVSetUp(vabId, prog);
    _svm_cur.field_16_vag_idx = 0x21;
    return -((SpuVmPBVoice(voice, 0x21, vabId, prog, pbend) << 0x10) == 0);
}

// cc: unknown
long SsUtSetProgPan(long vab_id, long program, long pan) {
    long value;
    long vabIdShort;
    long index;

    value = pan;
    vabIdShort = (short)vab_id;
    index = (short)program;
    if (SpuVmVSetUp(vabIdShort, index) == 0) {
        ((u_char *)g_SndCurrentProgTable)[(index << 4) + 0x4] = value;
        return ((u_char *)g_SndCurrentProgTable)[(index << 4) + 0x4];
    }
    return -1;
}

// cc: unknown
long SsUtSetProgVol(long vab_id, long program, long volume) {
    long value;
    long vabIdShort;
    long index;

    value = volume;
    vabIdShort = (short)vab_id;
    index = (short)program;
    if (SpuVmVSetUp(vabIdShort, index) == 0) {
        ((u_char *)g_SndCurrentProgTable)[(index << 4) + 0x1] = value;
        return ((u_char *)g_SndCurrentProgTable)[(index << 4) + 0x1];
    }
    return -1;
}

// cc: cc1-psx-26
void SsUtSetReverbDelay(short delay) {
    _svm_rattr.mask = SPU_REV_DELAYTIME;
    _svm_rattr.delay = delay;
    SpuSetReverbModeParam(&_svm_rattr);
}

// cc: cc1-psx-26
void SsUtSetReverbFeedback(s16 feedback) {
    _svm_rattr.mask = SPU_REV_FEEDBACK;
    _svm_rattr.feedback = feedback;
    SpuSetReverbModeParam(&_svm_rattr);
}

// cc: cc1-psx-26
short SsUtSetVagAtr(short vabId, short prog, short toneNum, VagAtr* pVagAttr) {
    s16 toneIndex;
    if (_svm_vab_used[vabId] == 1) {
        SpuVmVSetUp(vabId, prog);
        toneIndex = toneNum + _svm_cur.field_7_fake_program * 0x10;
        _svm_tn[toneIndex].prior = pVagAttr->prior;
        _svm_tn[toneIndex].mode = pVagAttr->mode;
        _svm_tn[toneIndex].vol = pVagAttr->vol;
        _svm_tn[toneIndex].pan = pVagAttr->pan;
        _svm_tn[toneIndex].center = pVagAttr->center;
        _svm_tn[toneIndex].shift = pVagAttr->shift;
        _svm_tn[toneIndex].max = pVagAttr->max;
        _svm_tn[toneIndex].min = pVagAttr->min;
        _svm_tn[toneIndex].vibW = pVagAttr->vibW;
        _svm_tn[toneIndex].vibT = pVagAttr->vibT;
        _svm_tn[toneIndex].porW = pVagAttr->porW;
        _svm_tn[toneIndex].porT = pVagAttr->porT;
        _svm_tn[toneIndex].pbmin = pVagAttr->pbmin;
        _svm_tn[toneIndex].pbmax = pVagAttr->pbmax;
        _svm_tn[toneIndex].adsr1 = pVagAttr->adsr1;
        _svm_tn[toneIndex].adsr2 = pVagAttr->adsr2;
        _svm_tn[toneIndex].prog = pVagAttr->prog;
        _svm_tn[toneIndex].vag = pVagAttr->vag;
        return 0;
    }
    return -1;
}

// cc: cc1-psx-26
void SsUtVibrateOff(void) {}

// cc: cc1-psx-26
void SsUtVibrateOn(void) {}

// cc: cc1-psx-26
s16 SsVabFakeBody(s16 vabid) {
    if (vabid >= 0 && vabid <= 0x10 && _svm_vab_used[vabid] == 2) {
        _spu_setInTransfer(0);
        _svm_vab_used[vabid] = 1;
        return vabid;
    }
    return -1;
}

// cc: cc1-psx-26
s16 SsVabFakeHead(u8* addr, s16 vabid, u32 sbaddr) {
    return SsVabOpenHeadWithMode(addr, vabid, 1, sbaddr);
}

// cc: cc1-psx-26
s16 SsVabOpen(u8* addr, VabHdr* vab_header) {
    s16 vab_id;

    vab_id = SsVabOpenHead(addr, -1);
    if (vab_id != -1) {
        vab_id = SsVabTransBody(_svm_brr_start_addr[vab_id], vab_id);
    }
    return vab_id;
}

// cc: cc1-psx-26
s16 SsVabOpenHead(u8* arg1, s16 vabid) {
    return SsVabOpenHeadWithMode(arg1, vabid, 0, 0);
}

// cc: cc1-psx-26
s16 SsVabOpenHeadSticky(u8* addr, s16 vabid, u32 sbaddr) {
    return SsVabOpenHeadWithMode(addr, vabid, 1, sbaddr);
}

// cc: cc1-psx-26
s16 SsVabOpenHeadWithMode(u8* addr, s16 vabid, s16 arg2, u32 sbaddr) {
    int vagLens[256];
    s32 i;
    s32 var_s0;
    s16 vabId_2;
    u16 temp_v1;
    u16* ptr_vag_off_table;
    u32 magic;
    u32 spuAllocMem;
    u8 num_vags;
    ProgAtr* pProgTable;
    u8* var_a2;
    VabHdr* vab_hdr_2;
    vabId_2 = 0x10;
    if (_spu_getInTransfer() == 1) {
        return -1;
    }
    _spu_setInTransfer(1);
    if (vabid >= 0x10) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (vabid == -1) {
        for (i = 0; i < 16; i++) {
            if (_svm_vab_used[i] == 0) {
                _svm_vab_used[i] = 1;
                vabId_2 = i;
                _svm_vab_count++;
                break;
            }
        }
    } else {
        var_a2 = _svm_vab_used;
        if (var_a2[vabid] == 0) {
            _svm_vab_used[vabid] = 1;
            vabId_2 = vabid;
            _svm_vab_count++;
        }
    }
    if (vabId_2 >= 0x10) {
        _spu_setInTransfer(0);
        return -1;
    }
    var_a2 = addr;
    _svm_vab_vh[vabId_2] = var_a2;

    var_a2 = var_a2 + 0x20;
    vab_hdr_2 = addr;
    magic = vab_hdr_2->form;
    if ((magic >> 8) != ('V' << 0x10 | 'A' << 0x8 | 'B')) {
        _svm_vab_used[vabId_2] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count -= 1;
        return -1;
    }
    if ((magic & 0xFF) == 'p') {
        if (vab_hdr_2->ver >= 5) {
            kMaxPrograms = 0x80;
        } else {
            kMaxPrograms = 0x40;
        }
    } else {
        kMaxPrograms = 0x40;
    }
    if (vab_hdr_2->ps <= kMaxPrograms) {
        _svm_vab_pg[vabId_2] = var_a2;
        pProgTable = var_a2;
        var_a2 = var_a2 + (kMaxPrograms * 0x10);
        var_s0 = 0;
        for (i = 0; i < kMaxPrograms; i++) {
            pProgTable[i].reserved1 = var_s0;
            if (pProgTable[i].tones != 0) {
                var_s0++;
            }
        }
        var_s0 = 0;
        _svm_vab_tn[vabId_2] = var_a2;
        ptr_vag_off_table = var_a2 + (vab_hdr_2->ps << 9);
        num_vags = vab_hdr_2->vs;
        for (i = 0; i < 256; i++) {
            if (num_vags >= i) {
                temp_v1 = *ptr_vag_off_table;
                if (vab_hdr_2->ver >= 5) {
                    vagLens[i] = temp_v1 * 8;
                } else {
                    vagLens[i] = temp_v1 * 4;
                }
                var_s0 += vagLens[i];
            }
            ptr_vag_off_table++;
        }

        _svm_brr_start_addr[vabId_2] = ptr_vag_off_table;
        spuAllocMem = sbaddr;
        if (arg2 == 0) {
            spuAllocMem = SpuMalloc(var_s0);
            if (spuAllocMem == -1) {
                _svm_vab_used[vabId_2] = 0;
                _spu_setInTransfer(0);
                _svm_vab_count -= 1;
                return -1;
            }
        }
        if ((spuAllocMem + var_s0) > 0x80000U) {
        end:
            _svm_vab_used[vabId_2] = 0;

            _spu_setInTransfer(0);
            _svm_vab_count -= 1;
            return -1;
        }
        _svm_vab_start[vabId_2] = spuAllocMem;
        var_s0 = 0;
        for (i = 0; i <= num_vags; i++) {
            var_s0 += vagLens[i];
            if (!(i & 1)) {
                pProgTable[i / 2].reserved2 = (spuAllocMem + var_s0) >> 3;
            } else {
                pProgTable[i / 2].reserved3 = (spuAllocMem + var_s0) >> 3;
            }
        }

        _svm_vab_total[vabId_2] = var_s0;
        _svm_vab_used[vabId_2] = 2;
    } else {
        goto end;
    }
    return vabId_2;
}

// cc: cc1-psx-26
short SsVabTransBodyPartly(
    unsigned char* addr, unsigned long bufsize, short vabid) {
    u32 new_bufsize;

    if (vabid < 0 || vabid > 0x10 || _svm_vab_used[vabid] != 2) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (D_80032F08 == 0) {
        D_80032F0C = vabid;
        D_80032F08 = _svm_vab_total[vabid];
        SpuSetTransferMode(0);
        SpuSetTransferStartAddr(_svm_vab_start[vabid]);
    }
    if (D_80032F0C != vabid) {
        _spu_setInTransfer(0);
        return -1;
    }

    new_bufsize = (D_80032F08 < bufsize) ? D_80032F08 : bufsize;

    _spu_setInTransfer(1);
    SpuWritePartly(addr, new_bufsize);

    D_80032F08 -= new_bufsize;
    if (D_80032F08 != 0) {
        return -2;
    }
    D_80032F0C = -1;
    D_80032F08 = 0;
    _svm_vab_used[vabid] = 1;
    return vabid;
}

// cc: cc1-psx-26
s16 SsVabTransCompleted(s16 immediateFlag) {
    return SpuIsTransferCompleted(immediateFlag);
}

// cc: cc1-psx-26
void SsVoKeyOff(s32 vab_pro, s32 pitch) {
    SpuVmSeKeyOff((vab_pro << 8) >> 0x10, vab_pro, (pitch >> 8), pitch);
}

// cc: cc1-psx-26
s32 SsVoKeyOn(s32 vab_pro, s32 pitch, u16 volL, u16 volR) {
    SpuVmSeKeyOn(
        vab_pro >> 8, vab_pro & 0xFF, pitch >> 8, pitch & 0xFF, volL, volR);
}

// cc: cc1-psx-26
void _SsClose(s16 seq_sep_num) {
    s32 seq_num;
    SpuVmSetSeqVol(seq_sep_num, 0, 0, 1);
    SpuVmSeqKeyOff(seq_sep_num);
    _snd_openflag &= ~(1 << seq_sep_num);
    for (seq_num = 0; seq_num < _snd_seq_t_max; seq_num++) {
        _ss_score[seq_sep_num][seq_num].unk90 = 0;
        _ss_score[seq_sep_num][seq_num].unk3C = 0xFF;
        _ss_score[seq_sep_num][seq_num].unk0 = 0;
        _ss_score[seq_sep_num][seq_num].unk3E = 0;
        _ss_score[seq_sep_num][seq_num].unk40 = 0;
        _ss_score[seq_sep_num][seq_num].unk94 = 0;
        _ss_score[seq_sep_num][seq_num].unk98 = 0;
        _ss_score[seq_sep_num][seq_num].unk42 = 0;
        _ss_score[seq_sep_num][seq_num].unkA4 = 0;
        _ss_score[seq_sep_num][seq_num].unkA0 = 0;
        _ss_score[seq_sep_num][seq_num].unk9C = 0;
        _ss_score[seq_sep_num][seq_num].unk44 = 0;
        _ss_score[seq_sep_num][seq_num].unk74 = 0x7f;
        _ss_score[seq_sep_num][seq_num].unk76 = 0x7f;
    }
}

// cc: gcc-2.8.1-psx
void _SsContBankChange(s16 id, s16 seq) {
    struct SeqStruct *s = &_ss_score[id][seq];
    u8 bank = *s->seq_ptr;
    s->seq_ptr++;
    s->vab_id = bank;
    s->delta_value = _SsReadDeltaValue(id, seq);
}

// cc: gcc-2.8.1-psx
void _SsContDamper(s16 id, s16 seq, u8 value) {
    struct SeqStruct *s = &_ss_score[id][seq];
    if (value < 64)
        _SsVmDamperOff();
    else
        _SsVmDamperOn();
    s->delta_value = _SsReadDeltaValue(id, seq);
}

// cc: gcc-2.7.2-psx
void _SsContDataEntry(short seq_no, short sep_no, unsigned char data)
{
    struct SeqStruct* score;
    ProgAtr progAtr;
    VagAtr vagAtr;
    u8 channel;
    u8 r;
    s32 i;
    s16 tune;

    score = &_ss_score[seq_no][sep_no];
    channel = score->channel;
    SsUtGetProgAtr(score->unk4c, score->programs[channel], &progAtr);
    if (score->unk27 == 1 && score->unk10 == 0) {
        score->unk28 = data;
        score->unk27 = 0;
        score->unk10 = 1;
        score->delta_value = _SsReadDeltaValue(seq_no, sep_no);
    } else if (score->unk29 == 2) {
        if (score->unk14 == 0) {
            for (i = 0; i < progAtr.tones; i++) {
                SsUtGetVagAtr(score->unk4c, score->programs[channel], i, &vagAtr);
                switch (score->unk13) {
                case 0:
                    r = data & 0x7F;
                    vagAtr.pbmax = r;
                    vagAtr.pbmin = r;
                    break;
                case 1:
                    if (data < 0x40) {
                        tune = (data * 100 / 8192) * 8192;
                    }
                    r = data - 0x41;
                    if (r < 0x3F) {
                        tune = (data * 100 / 8192) * 8192;
                    } else {
                        tune = 0;
                    }
                    vagAtr.shift += tune;
                    break;
                case 2:
                    if (data < 0x40) {
                        tune = data * 6400;
                    }
                    if (data >= 0x40 && data < 0x80) {
                        tune = data * 6400;
                    } else {
                        tune = 0;
                    }
                    vagAtr.center += tune;
                    break;
                }
                SsUtSetVagAtr(score->unk4c, score->programs[channel], i, &vagAtr);
            }
        }
        score->delta_value = _SsReadDeltaValue(seq_no, sep_no);
        score->unk29 = 0;
    } else if (score->unk2a == 2) {
        if (score->unk16 == 16) {
            for (i = 0; i < progAtr.tones; i++) {
                SsFCALL.ccentry[score->unk15](score->unk4c, score->programs[channel], i, vagAtr, score->unk15, data);
            }
        } else {
            SsFCALL.ccentry[score->unk15](score->unk4c, score->programs[channel], score->unk16, vagAtr, score->unk15, data);
        }
        score->delta_value = _SsReadDeltaValue(seq_no, sep_no);
        score->unk2a = 0;
    } else {
        score->delta_value = _SsReadDeltaValue(seq_no, sep_no);
    }
}

// cc: gcc-2.8.1-psx
void _SsContExpression(s16 id, s16 seq, u8 value) {
    struct SeqStruct *s = &_ss_score[id][seq];
    int channel = s->channel_idx;
    _SsVmSetProgVol(s->vab_id, s->programs[channel], value);
    _SsVmSetVol(id | (seq << 8), s->vab_id, s->programs[channel],
                s->vol[channel], s->panpot[channel]);
    s->delta_value = _SsReadDeltaValue(id, seq);
}

// cc: gcc-2.8.1-psx
void _SsContExternal(s16 id, s16 seq, u8 value) {
    struct SeqStruct *s = &_ss_score[id][seq];
    SsUtSetReverbDepth(value, value);
    s->delta_value = _SsReadDeltaValue(id, seq);
}

// cc: gcc-2.8.1-psx
void _SsContMainVol(s16 id, s16 seq, u8 value) {
    struct SeqStruct *s = &_ss_score[id][seq];
    int channel = s->channel_idx;
    _SsVmSetVol(id | (seq << 8), s->vab_id, s->programs[channel],
                value, s->panpot[channel]);
    s->vol[channel] = value;
    s->delta_value = _SsReadDeltaValue(id, seq);
}

// cc: cc1-psx-26
void _SsContModulation(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    u8 channel = score->channel;
    ProgAtr progAtr;
    VagAtr vagAtr;
    s32 toneNum;

    SsUtGetProgAtr(score->unk4c, score->programs[channel], &progAtr);
    for (toneNum = 0; toneNum < progAtr.tones; toneNum++) {
        SsUtGetVagAtr(score->unk4c, score->programs[channel], toneNum, &vagAtr);
        vagAtr.vibW = arg2;
        SsUtSetVagAtr(score->unk4c, score->programs[channel], toneNum, &vagAtr);
    }
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsContNrpn1(s16 arg0, s16 arg1, s16 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    SndSsMarkCallbackProc temp_v0;

    if ((score->unk27 == 1) && (score->unk10 == 0)) {
        score->unk28 = arg2;
        score->unk10 = 1;
    } else {
        if (score->unk16 != 0x1E) {
            if (score->unk16 != 0x14) {
                score->unk15 = arg2;
                score->unk2a++;
            }
        }
    }
    if (score->unk16 == 0x28) {
        temp_v0 = _SsMarkCallback[arg0][arg1];
        if (temp_v0 != NULL) {
            temp_v0(arg0, arg1, arg2 & 0xFF);
        }
    }
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsContNrpn2(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];

    switch (arg2) {
    case NRPN_LOOP_START:
        score->unk16 = arg2;
        score->unk27 = 1;
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        score->loop_pos = score->read_pos;
        break;

    case NRPN_LOOP_END:
        score->unk16 = arg2;
        if (score->unk28 == 0) {
            score->unk10 = 0;
            score->delta_value = _SsReadDeltaValue(arg0, arg1);
        } else if (score->unk28 < 0x7FU) {
            score->unk28--;
            score->delta_value = _SsReadDeltaValue(arg0, arg1);
            if (score->unk28 != 0) {
                score->read_pos = score->loop_pos;
            } else {
                score->unk10 = 0;
            }
        } else {
            _SsReadDeltaValue(arg0, arg1);
            score->delta_value = 0;
            score->read_pos = score->loop_pos;
        }
        break;

    default:
        score->unk16 = arg2;
        score->unk2a += 1;
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    }
}

// cc: gcc-2.7.2-psx
void _SsContPanpot(s16 access_num, s16 seq_num, u8 data) {
    struct SeqStruct* score = &_ss_score[access_num][seq_num];
    u8 ch = score->channel;

    _SsVmSetVol(access_num | (seq_num << 8), score->unk4c, score->programs[ch],
                score->vol[ch], data);
    score->panpot[ch] = data;
    score->delta_value = _SsReadDeltaValue(access_num, seq_num);
}

// cc: cc1-psx-26
void _SsContPortaTime(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    u8 channel = score->channel;
    ProgAtr progAtr;
    VagAtr vagAtr;
    s32 toneNum;

    SsUtGetProgAtr(score->unk4c, score->programs[channel], &progAtr);
    for (toneNum = 0; toneNum < progAtr.tones; toneNum++) {
        SsUtGetVagAtr(score->unk4c, score->programs[channel], toneNum, &vagAtr);
        vagAtr.porT = arg2;
        SsUtSetVagAtr(score->unk4c, score->programs[channel], toneNum, &vagAtr);
    }
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsContPortamento(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    u8 channel = score->channel;
    ProgAtr progAtr;
    VagAtr vagAtr;
    s32 toneNum;

    SsUtGetProgAtr(score->unk4c, score->programs[channel], &progAtr);
    for (toneNum = 0; toneNum < progAtr.tones; toneNum++) {
        SsUtGetVagAtr(score->unk4c, score->programs[channel], toneNum, &vagAtr);
        if (arg2 >= 0 && arg2 < 0x40) {
            vagAtr.mode = 2;
        } else if (arg2 >= 0x40 && arg2 < 0x80) {
            vagAtr.mode = 0;
        }
        SsUtSetVagAtr(score->unk4c, score->programs[channel], toneNum, &vagAtr);
    }

    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsContResetAll(s16 arg0, s16 arg1) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];

    SsUtReverbOff();
    SpuVmDamperOff();
    score->programs[score->channel] = score->channel;
    score->unk13 = 0;
    score->unk14 = 0;
    score->vol[score->channel] = 0x7f;
    score->panpot[score->channel] = 0x40;
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsContRpn1(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];

    score->unk13 = arg2;
    score->unk29 += 1;
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsContRpn2(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];

    score->unk14 = arg2;
    score->unk29 += 1;
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsGetMetaEvent(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];

    switch (arg2) {
    case 0x51:
        score->unk8c = (*score->read_pos++) << 0x10 |
                       (*score->read_pos++) << 8 | *score->read_pos++;
        score->unk8c = 60000000 / score->unk8c;
        if ((score->unk4a * score->unk8c * 10) < VBLANK_MINUS * 60) {
            score->unk70 = score->unk6E =
                (VBLANK_MINUS * 600) / (score->unk4a * score->unk8c);
        } else {
            score->unk6E = -1;
            score->unk70 =
                (score->unk4a * score->unk8c * 10) / (VBLANK_MINUS * 60);
            if ((VBLANK_MINUS * 30) <
                (score->unk4a * score->unk8c * 10) % (VBLANK_MINUS * 60)) {
                score->unk70++;
            }
        }
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        return;
    case 0x2F:
        score->unk48++;
        if (score->unk46 == 0) {
            score->unk80 = 0;
            score->unk27 = 0;
            score->delta_value = 0;
            score->read_pos = score->next_sep_pos;
            return;
        }
        if (score->unk48 < score->unk46) {
            score->unk80 = 0;
            score->unk27 = 0;
            score->delta_value = 0;
            score->read_pos = score->next_sep_pos;
            score->loop_pos = score->next_sep_pos;
            return;
        }
        _ss_score[arg0][arg1].unk90 &= ~1;
        _ss_score[arg0][arg1].unk90 &= ~8;
        _ss_score[arg0][arg1].unk90 &= ~2;
        _ss_score[arg0][arg1].unk90 |= 0x200;
        _ss_score[arg0][arg1].unk90 |= 4;
        score->unk2b = 0;
        score->loop_pos = score->next_sep_pos;
        if (score->unk3C != 0xFF) {
            score->unk2b = 0;
            _SsSndNextSep(score->unk3C, score->unk0);
            SpuVmSeqKeyOff((arg1 << 8) | arg0);
        }
        SpuVmSeqKeyOff((arg1 << 8) | arg0);
        score->delta_value = score->unk70;
        return;
    }
}

// cc: cc1-psx-26
void _SsInit(void) {
    u16* var_a2;
    int i, j;

    var_a2 = (u16*)0x1F801C00;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 8; j++) {
#ifdef PLATFORM_PSYZ
            write_16(0x1F801C00 + (i * 8 + j) * 2, D_80032EC0[j], __FILE__,
                     __LINE__);
#else
            *var_a2++ = D_80032EC0[j];
#endif
        }
    }

    var_a2 = (u16*)0x1F801D80;
    for (i = 0; i < 16; i++) {
#ifdef PLATFORM_PSYZ
        write_16(0x1F801D80 + i * 2, D_80032ED0[i], __FILE__, __LINE__);
#else
        *var_a2++ = D_80032ED0[i];
#endif
    }

    SpuVmInit(24);

    for (j = 0; j < 32; j++) {
        for (i = 0; i < 16; i++) {
            _SsMarkCallback[j][i] = 0;
        }
    }

    VBLANK_MINUS = 60;
    _snd_openflag = 0;
    _snd_ev_flag = 0;
}

// cc: cc1-psx-26
s16 _SsInitSoundSeq(s16 arg0, s16 vab_id, u8* addr) {
    struct SeqStruct* score = &_ss_score[arg0][0];
    s32 channel;

    score->unk4c = vab_id;
    score->unk4a = 0;
    score->unk13 = 0;
    score->unk14 = 0;
    score->unk29 = 0;
    score->unk15 = 0;
    score->unk16 = 0;
    score->unk2a = 0;
    score->channel = 0;
    score->unk7c = 0;
    score->unk80 = 0;
    score->unk84 = 0;
    score->unk72 = 0U;
    score->unk48 = 0;
    score->unk2b = 0;
    score->delta_value = 0;
    score->unk27 = 0;
    score->unk28 = 0;
    score->unk10 = 0;
    score->unk11 = 0;
    score->padA6 = 0x7F;
    score->padaa = 0;
    for (channel = 0; channel < 16; channel++) {
        score->programs[channel] = channel;
        score->panpot[channel] = 0x40;
        score->vol[channel] = 0x7f;
    }
    score->unk6E = 1;
    score->read_pos = addr;
    if ((*score->read_pos == 'S') || (*score->read_pos == 'p')) {
        score->read_pos += 8;
        if (addr[7] != 1) {
            printf("This is not SEQ Data.\n");
            return -1;
        }
    } else {
        printf("This is an old SEQ Data Format.\n");
        return 0;
    }
    score->unk4a = (*score->read_pos++) << 8 | *score->read_pos++;
    score->unk84 = (*score->read_pos++) << 0x10 | (*score->read_pos++) << 8 |
                   *score->read_pos++;
    if ((score->unk84 / 2) < (60000000 % score->unk84)) {
        score->unk84 = (60000000 / score->unk84) + 1;
    } else {
        score->unk84 = 60000000 / score->unk84;
    }
    score->unk8c = score->unk84;
    score->read_pos += 2;
    score->delta_value = score->unk7c = _SsReadDeltaValue(arg0, 0);
    score->next_sep_pos = score->read_pos;
    score->loop_pos = score->read_pos;

    if ((score->unk4a * score->unk84 * 10) < (VBLANK_MINUS * 60)) {
        score->unk70 = score->unk6E =
            (VBLANK_MINUS * 600) / (score->unk4a * score->unk84);
    } else {
        score->unk6E = -1;
        score->unk70 = (score->unk4a * score->unk84 * 10) / (VBLANK_MINUS * 60);
        if ((VBLANK_MINUS * 30) <
            (score->unk4a * score->unk84 * 10) % (VBLANK_MINUS * 60)) {
            score->unk70++;
        }
    }
    score->unk72 = score->unk70;
    return 0;
}

// cc: unknown
void _SsInitTables(void) {
    short *ptr;
    long i;
    long j;

    ptr = (short *)0x1F801C00;
    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 8; j++) {
            *ptr++ = g_SndVoiceRegDefaults[j];
        }
    }

    ptr = (short *)0x1F801D80;
    for (i = 0; i < 0x10; i++) {
        *ptr++ = g_SndSpuCtrlDefaults[i];
    }

    SpuVmInit(0x18);

    for (j = 0; j < 0x20; j++) {
        for (i = 0; i < 0x10; i++) {
            g_SndMarkCallbacks[j][i] = 0;
        }
    }

    g_SndTickResolution = 0x3C;
    g_SndSeqOpenMask = 0;
    g_SndUpdateLock = 0;
}

// cc: cc1-psx-26
s32 _SsReadDeltaValue(s16 arg0, s16 arg1) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    s32 temp_v0;
    u8 temp_v1_2;
    u32 var_a0;

    var_a0 = *score->read_pos++;
    if (var_a0 == 0) {
        return 0;
    }

    // variable length quantity decoding (midi)
    if (var_a0 & 0x80) {
        var_a0 &= 0x7F;
        do {
            temp_v1_2 = *score->read_pos++;
            var_a0 = (var_a0 << 7) + (temp_v1_2 & 0x7F);
        } while (temp_v1_2 & 0x80);
    }

    temp_v0 = var_a0 * 10;
    score->unk80 += temp_v0;
    return temp_v0;
}

// cc: cc1-psx-26
static inline void _SsSeqCalledTbyT_1per2(void) {
    if (get20() == 0) {
        _snd_seq_tick_env.unk20 = 1;
    } else {
        _snd_seq_tick_env.unk20 = 0;
        _snd_seq_tick_env.unk8();
    }
}

// cc: cc1-psx-26
void _SsSetControlChange(s16 arg0, s16 arg1, u8 control) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    s16 channel = score->channel;
    s16 val = *score->read_pos++;

    switch (control) {
    case 0x0:
        score->unk4c = val;
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    case 0x6:
        _SsContDataEntry(arg0, arg1, val);
        break;
    case 0x7:
        SpuVmSetVol((arg1 << 8) | arg0, score->unk4c, score->programs[channel],
                    val, score->panpot[channel]);
        score->vol[channel] = val;
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    case 0xA:
        SpuVmSetVol((arg1 << 8) | arg0, score->unk4c, score->programs[channel],
                    score->vol[channel], val);
        score->panpot[channel] = val;
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    case 0xB:
        SpuVmSetProgVol(score->unk4c, score->programs[channel], val);
        SpuVmSetVol((arg1 << 8) | arg0, score->unk4c, score->programs[channel],
                    score->vol[channel], score->panpot[channel]);
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    case 0x40:
        if (val >= 0 && val < 0x40) {
            SpuVmDamperOff();
        } else {
            SpuVmDamperOn();
        }
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    case 0x41:
        _SsContPortamento(arg0, arg1, val);
        break;
    case 0x5B:
        SsUtSetReverbDepth(val, val);
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    case 0x62:
        _SsContNrpn1(arg0, arg1, val);
        break;
    case 0x63:
        _SsContNrpn2(arg0, arg1, val);
        break;
    case 0x64:
        _SsContRpn1(arg0, arg1, val);
        break;
    case 0x65:
        _SsContRpn2(arg0, arg1, val);
        break;
    case 0x79:
        _SsContResetAll(arg0, arg1);
        break;
    default:
        score->delta_value = _SsReadDeltaValue(arg0, arg1);
        break;
    }
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr0(s16 a, s16 b, s16 c, VagAtr attr, s16 d, unsigned int value) {
    SsUtGetVagAtr(a, b, c, &attr);
    attr.prior = value;
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr1(s16 vab_id, s16 program, s16 tone, VagAtr attr, s16 function, u8 value) {
    SsUtGetVagAtr(vab_id, program, tone, &attr);
    attr.mode = value;
    SsUtSetVagAtr(vab_id, program, tone, &attr);
    if (value == 0)
        SsUtReverbOff();
    else if (value == 4)
        SsUtReverbOn();
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr10(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope;
    SsUtGetVagAtr(a, b, c, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, &envelope);
    envelope.release_mode = 0;
    envelope.release_rate = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr11(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope; /* The original leaves other fields uninitialized. */
    SsUtGetVagAtr(a, b, c, &attr);
    envelope.release_mode = 1;
    envelope.release_rate = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr12(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope; /* The original leaves the other fields uninitialized. */
    SsUtGetVagAtr(a, b, c, &attr);
    if ((u8)(value - 1) < 63)
        envelope.sustain_direction = 0;
    else if ((u8)(value - 64) < 64)
        envelope.sustain_direction = 1;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr13(s16 a, s16 b, s16 c, VagAtr attr, s16 d, unsigned int value) {
    Envelope envelope; /* The original passes this uninitialized to the builder. */
    SsUtGetVagAtr(a, b, c, &attr);
    attr.vibT = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr14(s16 a, s16 b, s16 c, VagAtr attr, s16 d, unsigned int value) {
    Envelope envelope; /* The original passes this uninitialized to the builder. */
    SsUtGetVagAtr(a, b, c, &attr);
    attr.porW = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr15(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    SsUtSetReverbType(value);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr16(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    SsUtSetReverbDepth(value, value);
}

// cc: gcc-2.7.2-psx
void _SsSetNrpnVabAttr17(short vabId, short prog, short tone, VagAtr vagAtr, short fn, u8 data) {
    SsUtSetReverbFeedback(data);
}

// cc: gcc-2.7.2-psx
void _SsSetNrpnVabAttr18(short vabId, short prog, short tone, VagAtr vagAtr, short fn, u8 data) {
    SsUtSetReverbDelay(data);
}

// cc: gcc-2.7.2-psx
void _SsSetNrpnVabAttr19(short vabId, short prog, short tone, VagAtr vagAtr, short fn, u8 data) {
    SsUtSetReverbDelay(data);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr2(s16 a, s16 b, s16 c, VagAtr attr, s16 d, unsigned int value) {
    SsUtGetVagAtr(a, b, c, &attr);
    attr.min = value;
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr3(s16 a, s16 b, s16 c, VagAtr attr, s16 d, unsigned int value) {
    SsUtGetVagAtr(a, b, c, &attr);
    attr.max = value;
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr4(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope;
    SsUtGetVagAtr(a, b, c, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, &envelope);
    envelope.attack_mode = 0;
    envelope.attack_rate = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr5(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope;
    SsUtGetVagAtr(a, b, c, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, &envelope);
    envelope.attack_mode = 1;
    envelope.attack_rate = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr6(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope;
    SsUtGetVagAtr(a, b, c, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, &envelope);
    envelope.decay_rate = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr7(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope;
    SsUtGetVagAtr(a, b, c, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, &envelope);
    envelope.sustain_level = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr8(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope;
    SsUtGetVagAtr(a, b, c, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, &envelope);
    envelope.sustain_mode = 0;
    envelope.sustain_rate = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: gcc-2.8.1-psx
void _SsSetNrpnVabAttr9(s16 a, s16 b, s16 c, VagAtr attr, s16 d, u8 value) {
    Envelope envelope;
    SsUtGetVagAtr(a, b, c, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, &envelope);
    envelope.sustain_mode = 1;
    envelope.sustain_rate = value;
    _SsUtBuildADSR(&envelope, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(a, b, c, &attr);
}

// cc: cc1-psx-26
void _SsSetPitchBend(s16 arg0, s16 arg1) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    u8 channel = score->channel;
    u8* temp_v1;

    temp_v1 = score->read_pos++;
    SpuVmPitchBend(
        (arg1 << 8) | arg0, score->unk4c, score->programs[channel], *temp_v1);
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsSetProgramChange(s16 arg0, s16 arg1, u8 arg2) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    score->programs[score->channel] = arg2;
    score->delta_value = _SsReadDeltaValue(arg0, arg1);
}

// cc: cc1-psx-26
void _SsSndNextSep(s16 arg0, s16 arg1) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    score->unk46 = 1;
    score->unk48 = 0;
    _ss_score[arg0][arg1].unk90 &= ~0x100;
    _ss_score[arg0][arg1].unk90 &= ~0x8;
    _ss_score[arg0][arg1].unk90 &= ~0x2;
    _ss_score[arg0][arg1].unk90 &= ~0x4;
    _ss_score[arg0][arg1].unk90 &= ~0x200;
    score->unk2b = 1;
    score->read_pos = score->next_sep_pos;
    _ss_score[arg0][arg1].unk90 |= 1;
}

// cc: cc1-psx-26
void _SsSndPause(s16 arg0, s16 arg1) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    SpuVmSeqKeyOff(arg1 << 8 | arg0, arg1 << 8);
    score->unk2b = 0;
    _ss_score[arg0][arg1].unk90 &= ~2;
}

// cc: cc1-psx-26
void _SsSndPlay(s16 arg0, s16 arg1) { _SsSeqPlay(arg0, arg1); }

// cc: cc1-psx-26
void _SsSndReplay(s16 arg0, s16 arg1) {
    _ss_score[arg0][arg1].unk2b = 1;
    _ss_score[arg0][arg1].unk90 &= ~8;
}

// cc: gcc-2.8.1-psx
void _SsSndSetPauseMode(s16 id, s16 sequence) {
    struct SeqStruct *score = &_ss_score[id][sequence];

    _SsVmGetSeqVol(id | (sequence << 8), &score->unk5C, &score->unk5E);
    _ss_score[id][sequence].flags &= ~1;
    _ss_score[id][sequence].flags &= ~8;
    _ss_score[id][sequence].flags |= 2;
}

// cc: gcc-2.8.1-psx
void _SsSndSetReplayMode(s16 id, s16 sequence) {
    struct SeqStruct *score = &_ss_score[id][sequence];

    if ((score->flags & 0x204) == 0) {
        if ((score->flags & 0x100) == 0) {
            score->flags &= ~2;
            _ss_score[id][sequence].flags |= 8;
            _ss_score[id][sequence].flags |= 1;
        }
    }
}

// cc: cc1-psx-26
void _SsSndSetVabAttr(s16 vabId, s16 progNum, s16 toneNum, VagAtr vagAtr,
                      struct Unk adsrBuffer, short idx, unsigned char attr) {
    SsUtGetVagAtr(vabId, progNum, toneNum, &vagAtr);
    switch (idx) {
    case DE_PRIORITY:
        vagAtr.prior = attr;
        SsUtSetVagAtr(vabId, progNum, toneNum, &vagAtr);
        break;
    case DE_MODE:
        vagAtr.mode = attr;
        SsUtSetVagAtr(vabId, progNum, toneNum, &vagAtr);

        if (attr == 0) {
            SsUtReverbOff();
        } else if (attr == 1) {
        } else if (attr == 2) {
        } else if (attr == 3) {
        } else if (attr == 4) {
            SsUtReverbOn();
        }
        break;
    case DE_LIMITL:
        vagAtr.min = attr;
        SsUtSetVagAtr(vabId, progNum, toneNum, &vagAtr);
        break;
    case DE_LIMITH:
        vagAtr.max = attr;
        SsUtSetVagAtr(vabId, progNum, toneNum, &vagAtr);
        break;
    case DE_ADSR_AR_L:
    case DE_ADSR_AR_E:
    case DE_ADSR_DR:
    case DE_ADSR_SL:
    case DE_ADSR_SR_L:
    case DE_ADSR_SR_E:
    case DE_ADSR_RR_L:
    case DE_ADSR_RR_E:
    case DE_ADSR_SR:
    case DE_VIB_TIME:
    case DE_PORTA_DEPTH:
        _SsUtResolveADSR(vagAtr.adsr1, vagAtr.adsr2, &adsrBuffer);
        switch (idx) {
        case DE_ADSR_AR_L:
            adsrBuffer.unkA = 0;
            adsrBuffer.unk0 = attr;
            break;
        case DE_ADSR_AR_E:
            adsrBuffer.unkA = 1;
            adsrBuffer.unk0 = attr;
            break;
        case DE_ADSR_DR:
            adsrBuffer.unk2 = attr;
            break;
        case DE_ADSR_SL:
            adsrBuffer.unk4 = attr;
            break;
        case DE_ADSR_SR_L:
            adsrBuffer.unkC = 0;
            adsrBuffer.unk6 = attr;
            break;
        case DE_ADSR_SR_E:
            adsrBuffer.unkC = 1;
            adsrBuffer.unk6 = attr;
            break;
        case DE_ADSR_RR_L:
            adsrBuffer.unkE = 0;
            adsrBuffer.unk8 = attr;
            break;
        case DE_ADSR_RR_E:
            adsrBuffer.unkE = 1;
            adsrBuffer.unk8 = attr;
            break;
        case DE_ADSR_SR:
            if (attr > 0 && attr < 0x40) {
                adsrBuffer.unk10 = 0;
            } else if (attr >= 0x40 && attr < 0x80) {
                adsrBuffer.unk10 = 1;
            }
            break;
        case DE_VIB_TIME:
            vagAtr.vibT = attr;
            break;
        case DE_PORTA_DEPTH:
            vagAtr.porW = attr;
            break;
        }

        _SsUtBuildADSR(&adsrBuffer, &vagAtr.adsr1, &vagAtr.adsr2);
        SsUtSetVagAtr(vabId, progNum, toneNum, &vagAtr);
        break;
    case DE_REV_TYPE:
        SsUtSetReverbType(attr);
        break;
    case DE_REV_DEPTH:
        SsUtSetReverbDepth(attr, attr);
        break;
    case DE_ECHO_FB:
        SsUtSetReverbFeedback(attr);
        break;
    case DE_ECHO_DELAY:
    case DE_DELAY:
        SsUtSetReverbDelay(attr);
        break;
    case 20:
    case 21:
    case 22:
        break;
    }
}

// cc: cc1-psx-26
void _SsSndStop(s16 arg0, s16 arg1) {
    struct SeqStruct* score = &_ss_score[arg0][arg1];
    int i;

    _ss_score[arg0][arg1].unk90 &= ~1;
    _ss_score[arg0][arg1].unk90 &= ~2;
    _ss_score[arg0][arg1].unk90 &= ~8;
    _ss_score[arg0][arg1].unk90 |= 4;
    SpuVmSeqKeyOff(arg1 << 8 | arg0);
    score->unk2b = 0;
    score->unk80 = 0;
    score->unk27 = 0;
    score->unk13 = 0;
    score->unk14 = 0;
    score->unk29 = 0;
    score->unk15 = 0;
    score->unk16 = 0;
    score->unk2a = 0;
    score->channel = 0;
    score->unk48 = 0;
    score->unk27 = 0;
    score->unk28 = 0;
    score->unk10 = 0;
    score->unk11 = 0;
    score->delta_value = score->unk7c;
    score->unk8c = score->unk84;
    score->unk70 = score->unk72;
    score->read_pos = score->next_sep_pos;
    score->loop_pos = score->next_sep_pos;
    for (i = 0; i < 16; i++) {
        score->programs[i] = i;
        score->panpot[i] = 0x40;
        score->vol[i] = 127;
    }

    score->unk78 = 0x7F;
    score->unk7A = 0x7F;
}

// cc: cc1-psx-26
void _SsSndTempo(s16 arg0, s16 arg1) {
    struct SeqStruct* pSeq = &_ss_score[arg0][arg1];

    pSeq->unkA0--;

    if (pSeq->unk44 > 0) {
        if ((pSeq->unkA0 % pSeq->unk44) == 0) {
            if (pSeq->unk8c > pSeq->unkA4) {
                pSeq->unk8c--;
            } else if (pSeq->unk8c < pSeq->unkA4) {
                pSeq->unk8c++;
            }

            pSeq->unk70 =
                (pSeq->unk4a * pSeq->unk8c * 10) / (VBLANK_MINUS * 60);
            if (pSeq->unk70 <= 0) {
                pSeq->unk70 = 1;
            }
            if ((pSeq->unkA0 == 0) || (pSeq->unk8c == pSeq->unkA4)) {
                _ss_score[arg0][arg1].unk90 &= ~0x40;
                _ss_score[arg0][arg1].unk90 &= ~0x80;
            }
        }
    } else {
        if (pSeq->unk8c > pSeq->unkA4) {
            pSeq->unk8c += pSeq->unk44;
            if (pSeq->unk8c < pSeq->unkA4) {
                pSeq->unk8c = pSeq->unkA4;
            }
        } else if (pSeq->unk8c < pSeq->unkA4) {
            pSeq->unk8c -= pSeq->unk44;
            if (pSeq->unk8c > pSeq->unkA4) {
                pSeq->unk8c = pSeq->unkA4;
            }
        }

        pSeq->unk70 = (pSeq->unk4a * pSeq->unk8c * 10) / (VBLANK_MINUS * 60);
        if (pSeq->unk70 <= 0) {
            pSeq->unk70 = 1;
        }
        if ((pSeq->unkA0 == 0) || (pSeq->unk8c == pSeq->unkA4)) {
            _ss_score[arg0][arg1].unk90 &= ~0x40;
            _ss_score[arg0][arg1].unk90 &= ~0x80;
        }
    }
}

// cc: cc1-psx-26
static inline void _SsTrapIntrVSync(void) {
    if (_snd_seq_tick_env.unk12 != NULL) {
        _snd_seq_tick_env.unk12();
    }
    _snd_seq_tick_env.unk8();
}

// cc: cc1-psx-26
void _SsUtBuildADSR(struct Unk* arg0, s16* arg1, s16* arg2) {
    u16 temp_t1;
    u16 var_v0;
    s16 temp4;
    s16 temp5;
    if (arg0->unkC != 0) {
        temp_t1 = 0x8000;
    } else {
        temp_t1 = 0;
    }

    if (arg0->unkA != 0) {
        var_v0 = 0x8000;
    } else {
        var_v0 = 0;
    }

    if (arg0->unk10 != 0) {
        temp_t1 = temp_t1 | 0x4000;
    }
    temp4 = var_v0 | ((arg0->unk0 << 8) & 0x7F00) | ((arg0->unk2 << 4) & 0xF0) |
            (arg0->unk4 & 0xF);
    temp5 = temp_t1 | ((arg0->unk6 << 6) & 0x1FC0) | (arg0->unk8 & 0x1F);
    temp_t1 = temp5;
    *arg1 = temp4;
    *arg2 = temp_t1;
}

// cc: cc1-psx-26
void _SsUtResolveADSR(u16 arg0, u16 arg1, struct Unk* arg2) {
    arg2->unkA = arg0 & 0x8000;
    arg2->unkC = arg1 & 0x8000;
    arg2->unk10 = arg1 & 0x4000;
    arg2->unkE = arg1 & 0x20;
    arg2->unk0 = (arg0 >> 8) & 0x7F;
    arg2->unk2 = (arg0 >> 4) & 0xF;
    arg2->unk4 = arg0 & 0xF;
    arg2->unk6 = (arg1 >> 6) & 0x7F;
    arg2->unk8 = arg1 & 0x1F;
}

// cc: MASPSX
s32 _SsVabOpenHeadWithMode(void *addr, s16 vabid, VabTransFunc func, s32 mode) {
    s16 vab_id = 0x10;
    u8 *p;
    VabHdr *vab_h;
    ProgAtr *prog_atr;
    s32 i;
    u32 tot_size;
    u16 *vag_off;
    u32 vag_size[256];
    u32 spu_alloc;
    u8 num_vags;

    if (_spu_getInTransfer() == 1) {
        return -1;
    }
    _spu_setInTransfer(1);
    if (vabid < 0x10) {
        if (vabid == -1) {
            i = 0;
        loop:
            if (_svm_vab_used[i] != 0) {
                i++;
                if (i < 0x10) {
                    goto loop;
                }
            } else {
                _svm_vab_used[i] = 1;
                vab_id = i;
                _svm_vab_count++;
            }
        } else {
            if (_svm_vab_used[vabid] == 0) {
                _svm_vab_used[vabid] = 1;
                vab_id = vabid;
                _svm_vab_count++;
            }
        }
    } else {
        _spu_setInTransfer(0);
        return -1;
    }
    if (vab_id >= 0x10) {
        _spu_setInTransfer(0);
        return -1;
    }
    p = addr;
    _svm_vab_vh[vab_id] = p;
    p += 0x20;
    vab_h = (VabHdr *)addr;
    if ((vab_h->form >> 8) != 0x564142) {
        _svm_vab_used[vab_id] = 0;
        _spu_setInTransfer(0);
        { s32 ret = -1; _svm_vab_count--; return ret; }
    }
    if ((vab_h->form & 0xFF) == 0x70) {
        if (vab_h->ver >= 5) {
            kMaxPrograms = 0x80;
        } else {
            kMaxPrograms = 0x40;
        }
    } else {
        kMaxPrograms = 0x40;
    }
    if (vab_h->ps > kMaxPrograms) {
        _svm_vab_used[vab_id] = 0;
        _spu_setInTransfer(0);
        { s32 ret = -1; _svm_vab_count--; return ret; }
    }
    _svm_vab_pg[vab_id] = (ProgAtrBuffer *)p;
    prog_atr = (ProgAtr *)p;
    p += kMaxPrograms * sizeof(ProgAtr);
    i = 0;
tot_size = 0;
    if ((s32)tot_size < kMaxPrograms) {
        s32 limit = kMaxPrograms;
        ProgAtr *cur = prog_atr;
        do {
            cur->toneBlockIndex = tot_size;
            if (cur->attributes.tones != 0) {
                tot_size++;
            }
            i++;
            cur++;
        } while (i < limit);
    }
    tot_size = 0;
_svm_vab_tn[vab_id] = (VagAtrBuffer *)p;
    p += vab_h->ps << 9;
    vag_off = (u16 *)p;
    num_vags = vab_h->vs;
    for (i = 0; i < 256; i++) {
        if (num_vags >= i) {
            u32 v = *vag_off;
            if (vab_h->ver >= 5) {
                vag_size[i] = v << 3;
            } else {
                vag_size[i] = v << 2;
            }
            tot_size += vag_size[i];
        }
        vag_off++;
    }
    spu_alloc = (*func)(tot_size, mode, vab_id);
    if (spu_alloc == 0xFFFFFFFFU) {
        return -1;
    }
    if ((spu_alloc + tot_size) > 0x80000U) {
        _svm_vab_used[vab_id] = 0;
        _spu_setInTransfer(0);
        { s32 ret = -1; _svm_vab_count--; return ret; }
    }
    _svm_vab_start[vab_id] = spu_alloc;
    tot_size = 0;
{
        s32 nv = num_vags;
        s32 zero = 0;
        s32 cond = (nv < zero);
i = 0;
        if (!cond) {
            s32 limit = nv;
            do {
                tot_size += vag_size[i];
                if (!(i & 1)) {
                    prog_atr[i / 2].sampleAddresses[0] = (spu_alloc + tot_size) >> 3;
                } else {
                    prog_atr[i / 2].sampleAddresses[1] = (spu_alloc + tot_size) >> 3;
                }
                i++;
            } while (i <= limit);
        }
    }
    _svm_vab_total[vab_id] = tot_size;
    _svm_vab_used[vab_id] = 2;
    return vab_id;
}

// cc: gcc-2.8.1-psx
void _SsVmDamperOff(void) { _svm_damper = 0; }

// cc: gcc-2.8.1-psx
s16 _SsVmGetProgPan(s16 vab, s16 program) {
    if (_SsVmVSetUp(vab, program)) return -1;
    return _svm_pg[program].mpan;
}

// cc: gcc-2.8.1-psx
s16 _SsVmGetProgVol(s16 vab, s16 program) {
    if (_SsVmVSetUp(vab, program)) return -1;
    return _svm_pg[program].mvol;
}

// cc: gcc-2.7.2-psx
void _SsVmInit(u8 numVoices) {
    u16 i;
    u16 reg;
    u32 n;

    _spu_setInTransfer(0);
    _svm_damper = 0;
    SpuInitMalloc(32, D_8009B588);
    for (i = 0; i < 24 * 8; i++) {
        _svm_sreg_buf[i] = 0;
    }
    for (i = 0; i < 24; i++) {
        _svm_sreg_dirty[i] = 0;
    }
    _svm_vab_count = 0;
    for (i = 0; i < 16; i++) {
        _svm_vab_used[i] = 0;
    }

    n = numVoices;
    if (n >= 24) {
        spuVmMaxVoice = 24;
    } else {
        spuVmMaxVoice = n;
    }

    for (i = 0; i < spuVmMaxVoice; i++) {
        reg = i * 8;
        _svm_voice[i].unk2 = 0x18;
        _svm_voice[i].unke = -1;
        _svm_voice[i].unk0 = 0xFF;
        _svm_voice[i].unk1b = 0;
        _svm_voice[i].unk04 = 0;
        _svm_voice[i].unk6 = 0;
        _svm_voice[i].unk10 = 0;
        _svm_voice[i].prog = 0;
        _svm_voice[i].tone = 0xFF;
        _svm_voice[i].unk8 = 0;
        _svm_voice[i].unka = 0x40;
        _svm_voice[i].auto_vol = 0;
        _svm_voice[i].unk1e = 0;
        _svm_voice[i].unk20 = 0;
        _svm_voice[i].unk22 = 0;
        _svm_voice[i].auto_pan = 0;
        _svm_voice[i].unk2a = 0;
        _svm_voice[i].unk2c = 0;
        _svm_voice[i].unk2e = 0;
        _svm_voice[i].start_pan = 0;
        _svm_voice[i].start_vol = 0;
        _svm_sreg[reg + 3] = 0x200;
        _svm_sreg[reg + 2] = 0x1000;
        _svm_sreg[reg + 4] = 0x80FF;
        _svm_sreg[reg + 0] = 0;
        _svm_sreg[reg + 1] = 0;
        _svm_sreg[reg + 5] = 0x4000;
        _svm_cur.field_0x1a = i;
        _SsVmKeyOffNow(1);
    }
    _svm_rattr.depth.left = 0x3FFF;
    _svm_rattr.depth.right = 0x3FFF;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
    _svm_okof1 = 0;
    _svm_orev1 = 0;
    _svm_orev2 = 0;
    _svm_rattr.mask = 0;
    _svm_rattr.mode = 0;
    _svm_auto_kof_mode = 0;
    _svm_stereo_mono = 0;
    kMaxPrograms = 128;
    _SsVmFlush();
}

// cc: gcc-2.7.2-psx
void _SsVmKeyOnNow(unsigned short vagCount, unsigned short pitch) {
    volatile int pad;
    unsigned chL;
    unsigned chR;
    unsigned vol;
    short keyon1, keyon2;
    struct SeqStruct* ss;
    unsigned short voice;
    int volMul;

    volMul = _svm_vh->mvol * 16383;
    vol = (_svm_cur.volume * volMul) / 16129;
    chR = ((vol * _svm_cur.mvol) * _svm_cur.tone_vol) / 16129;
    voice = _svm_cur.voice * 8;
    vol = chR;
#ifndef __psyz
    ss = &_ss_score[_svm_cur.seq_sep_no & 0xFF]
                   [(_svm_cur.seq_sep_no >> 8) & 0xFF];
#endif
    if (_svm_cur.seq_sep_no != 0x21) {
#ifdef __psyz

        ss = &_ss_score[_svm_cur.seq_sep_no & 0xFF]
                       [(_svm_cur.seq_sep_no >> 8) & 0xFF];
#endif
        vol = (chR * ss->unk74) / 127;
        chR = (chR * ss->unk76) / 127;
    }
    if (_svm_cur.tone_pan < 64) {
        chR = (chR * _svm_cur.tone_pan) / 63;
        chL = vol;
    } else {
        chL = (vol * (127 - _svm_cur.tone_pan)) / 63;
    }
    if (_svm_cur.mpan < 64) {
        chR = (chR * _svm_cur.mpan) / 63;
    } else {
        chL = (chL * (127 - _svm_cur.mpan)) / 63;
    }
    if (_svm_cur.pan < 64) {
        chR = (chR * _svm_cur.pan) / 63;
    } else {
        chL = (chL * (127 - _svm_cur.pan)) / 63;
    }
    if (_svm_stereo_mono == 1) {
        if (chL < chR) {
            chL = chR;
        } else {
            chR = chL;
        }
    }
    chL = (chL * chL) / 16383;
    chR = (chR * chR) / 16383;
    ((short*)_svm_sreg_buf)[voice + 2] = pitch;
    ((short*)_svm_sreg_buf)[voice + 0] = chL;
    ((short*)_svm_sreg_buf)[voice + 1] = chR;
    _svm_sreg_dirty[_svm_cur.voice] |= 7;
    _svm_voice[_svm_cur.voice].unk04 = pitch;
    _svm_voice[_svm_cur.voice].unk1b = 1;
    if (_svm_cur.voice < 16) {
        keyon1 = 1 << _svm_cur.voice;
        keyon2 = 0;
    } else {
        keyon1 = 0;
        keyon2 = 1 << (_svm_cur.voice - 16);
    }
    if (_svm_cur.tone_mode & 4) {
        _svm_orev1 |= keyon1;
        _svm_orev2 |= keyon2;
    } else {
        _svm_orev1 &= ~keyon1;
        _svm_orev2 &= ~keyon2;
    }
    _svm_okon1 |= keyon1;
    _svm_okon2 |= keyon2;
    _svm_okof1 &= ~_svm_okon1;
    _svm_okof2 &= ~_svm_okon2;
}

// cc: cc1-psx-26
static inline u8 _SsVmSelectToneAndVag(u8* toneIdx, u8* vagIdx) {
    u8 i;
    u8 vagCount;
    VagAtr* vagAttr;

    vagCount = 0;
    for (i = 0; i < _svm_cur.field_0_sep_sep_no_tonecount; i++) {
        vagAttr = &_svm_tn[(_svm_cur.field_7_fake_program * 0x10) + i];
        if (vagAttr->min > _svm_cur.field_2_note ||
            _svm_cur.field_2_note > vagAttr->max) {
            continue;
        }
        vagIdx[vagCount] = vagAttr->vag;
        toneIdx[vagCount++] = i;
    }
    return vagCount;
}

// cc: gcc-2.7.2-psx
void _SsVmSeqKeyOff(s16 seq_sep_num) {
    u8 i;

    for (i = 0; i < spuVmMaxVoice; i++) {
        if (_svm_voice[i].seq_sep_no == seq_sep_num) {
            _svm_cur.voice = i;
            _SsVmKeyOffNow(0);
        }
    }
}

// cc: gcc-2.8.1-psx
s16 _SsVmSetProgPan(s16 vab, s16 program, s16 value) {
    if (_SsVmVSetUp(vab, program)) return -1;
    _svm_pg[program].mpan = value;
    return _svm_pg[program].mpan;
}

// cc: gcc-2.8.1-psx
s16 _SsVmSetProgVol(s16 vab, s16 program, s16 value) {
    if (_SsVmVSetUp(vab, program)) return -1;
    _svm_pg[program].mvol = value;
    return _svm_pg[program].mvol;
}

// cc: gcc-2.7.2-psx
short _SsVmSetSeqVol(short seq_sep_no, u16 voll, u16 volr, short arg3) {
    struct SeqStruct* score;
    int vol;
    int vol_scaled;
    int tone;
    unsigned voll_t, volr_t;
    u8 pan;
    short i;

    score = &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    _svm_cur.seq_sep_no = seq_sep_no;
    if (voll == 0) {
        voll = 1;
    }
    if (volr == 0) {
        volr = 1;
    }
    score->unk74 = voll;
    score->unk76 = volr;
    if (score->unk74 > 127) {
        score->unk74 = 127;
    }
    if (score->unk76 > 127) {
        score->unk76 = 127;
    }
    if (arg3 == 1) {
        for (i = 0; i < spuVmMaxVoice; i++) {
            if ((u16)_svm_voice[i].seq_sep_no == (u16)seq_sep_no) {
                vol =
                    _svm_voice[i].voll1 * score->vol[score->channel] / 127;
                vol_scaled = vol * 0x3FFF;
                voll_t = _svm_vh->mvol * vol_scaled / 0x3F01;
                tone = _svm_voice[i].fake_program * 16 + _svm_voice[i].tone;
                volr_t = voll_t * _svm_pg[_svm_voice[i].prog].mvol *
                         _svm_tn[tone].vol / 0x3F01;
                voll_t = volr_t * score->unk74 / 127;
                volr_t = volr_t * score->unk76 / 127;
                pan = _svm_tn[tone].pan;
                if (pan < 64) {
                    voll = voll_t;
                    volr = (volr_t * pan) / 63;
                } else {
                    volr = volr_t;
                    voll = (voll_t * (127 - pan)) / 63;
                }
                pan = _svm_pg[_svm_voice[i].prog].mpan;
                if (pan < 64) {
                    volr = (volr * pan) / 63;
                } else {
                    voll = (voll * (127 - pan)) / 63;
                }
                pan = _svm_voice[i].pan;
                if (pan < 64) {
                    volr = (volr * pan) / 63;
                } else {
                    voll = (voll * (127 - pan)) / 63;
                }
                if (_svm_stereo_mono == 1) {
                    if (voll < volr) {
                        voll = volr;
                    } else {
                        volr = voll;
                    }
                }
                voll = (voll * voll) / 0x3FFF;
                volr = (volr * volr) / 0x3FFF;
                ((short*)_svm_sreg_buf)[i * 8 + 0] = voll;
                ((short*)_svm_sreg_buf)[i * 8 + 1] = volr;
                _svm_sreg_dirty[i] |= 3;
            }
        }
    }
    return _svm_cur.seq_sep_no;
}

// cc: gcc-2.7.2-psx
int _SsVmSetVol(short seq_sep_no, short vabId, short prog, u16 vol, u16 pan) {
    struct SeqStruct* score;
    int count;
    short i;
    int v;
    int vol_scaled;
    int tone;
    unsigned voll_t, volr_t;
    unsigned voll, volr;
    u8 p;

    count = 0;
    score = &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    _SsVmVSetUp(vabId, prog);
    _svm_cur.field_16_vag_idx = seq_sep_no;
    if (pan == 0) {
        pan = 1;
    }
    if (vol == 0) {
        vol = 1;
    }
    for (i = 0; i < spuVmMaxVoice; i++) {
        if (_svm_voice[i].unke == seq_sep_no && _svm_voice[i].prog == prog &&
            _svm_voice[i].vabId == vabId) {
            if (score->vol[score->channel] != vol &&
                score->vol[score->channel] == 0) {
                score->vol[score->channel] = 1;
            }
            v = _svm_voice[i].unk8 * vol / 127;
            vol_scaled = _svm_vh->mvol * 0x3FFF;
            voll_t = v * vol_scaled / 0x3F01;
            tone = _svm_voice[i].unk10 * 16 + _svm_voice[i].tone;
            volr_t = voll_t * _svm_pg[prog].mvol * _svm_tn[tone].vol / 0x3F01;
            voll_t = volr_t * score->unk74 / 127;
            volr_t = volr_t * score->unk76 / 127;
            p = _svm_tn[tone].pan;
            if (p < 64) {
                voll = voll_t;
                volr = (volr_t * p) / 63;
            } else {
                volr = volr_t;
                voll = (voll_t * (127 - p)) / 63;
            }
            do {
                do {
                    p = _svm_pg[_svm_voice[i].prog].mpan;
                } while (0);
            } while (0);
            if (p < 64) {
                volr = (volr * p) / 63;
            } else {
                voll = (voll * (127 - p)) / 63;
            }
            do {
                do {
                    p = pan;
                } while (0);
            } while (0);
            if (p < 64) {
                volr = (volr * p) / 63;
            } else {
                voll = (voll * (127 - p)) / 63;
            }
            if (_svm_stereo_mono == 1) {
                if (voll < volr) {
                    voll = volr;
                } else {
                    volr = voll;
                }
            }
            voll = (voll * voll) / 0x3FFF;
            volr = (volr * volr) / 0x3FFF;
            _svm_sreg_buf[i * 8 + 0] = voll;
            _svm_sreg_buf[i * 8 + 1] = volr;
            count++;
            _svm_sreg_dirty[i] |= 3;
        }
    }
    return count;
}

// cc: gcc-2.7.2-psx
int _SsVmVSetUp(short vabId, short prog) {
    if (vabId < 0 || vabId >= NUM_VAB) {
        return -1;
    }
    if (_svm_vab_used[vabId] != 1) {
        return -1;
    }
    if (prog < kMaxPrograms) {
        _svm_vh = _svm_vab_vh[vabId];
        _svm_pg = _svm_vab_pg[vabId];
        _svm_tn = _svm_vab_tn[vabId];
        _svm_cur.vabId = vabId;
        _svm_cur.prog = prog;
        _svm_cur.fake_program = _svm_pg[prog].reserved1;
        return 0;
    }
    return -1;
}

// cc: MASPSX
s32 _spu_getInTransfer(void) {
    return _spu_inTransfer != 1;
}

// cc: MASPSX
u32 _spu_note2pitch(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 sum;
    s32 diff;
    s32 q;
    s32 shift;
    s32 rem;
    s32 rem2;
    s32 neg_shift;
    u32 res;

    arg3 += arg1;
    sum = arg3 & 0xFFFF;
    diff = (s16)((arg2 + (sum >> 7)) - arg0);
    arg3 = ({
        /* ASM_BARRIER: Keep the masked sum in $v1 for both the octave shift and fine mask. */
        register s32 s __asm__("$3") = sum;
        __asm__("" : "+r"(s));
        s & 0x7F;
    });
    q = diff / 12;
    shift = q - 2;
    /* ASM_BARRIER: Compute initial shift before the remainder check. */
    __asm__("" : "+r"(shift));
    rem = diff - (q * 12);
    if ((s16)rem < 0) {
        rem2 = rem + 12;
        shift = q - 3;
    } else {
        rem2 = rem;
    }
    /* ASM_BARRIER: Keep the unadjusted remainder live in $a0 so the positive path copies into $v1 in the delay slot. */
    __asm__("" : "+r"(rem2) : "r"(rem));
    res = (SvmSemitoneTable[(s16)rem2] * SvmPitchFineTable[(u16)arg3]) >> 16;
    if ((s16)shift >= 0) {
        res = 0x3FFF;
    } else {
        neg_shift = -(s16)shift;
        res += 1 << (neg_shift - 1);
        res >>= neg_shift;
    }
    return (u16)res;
}

// cc: MASPSX
u32 _spu_pitch2note(s32 first,s32 second,u32 pitch) {
 s32 top=0;
 s32 i;
 s32 note;
 /* ASM_BARRIER: Preserve the fine-search result and accumulated caller word. */
 register s32 fine __asm__("$9");
 s32 value;
 u16 *table;
 u32 result;
 if((u16)pitch>=0x4000)pitch=0x3FFF;
 i=0;value=(u16)pitch;
 do {if((value>>i)&1)top=i;i++;}while(i<14);
 pitch=(u16)pitch<<(15-top);
 i=11;value=(u16)pitch;
 table=&SvmSemitoneTable[11];
 for(;i>=0;i--,table--) {
  if((u32)value>=*table){note=i;break;}
 }
 value=((u32)(u16)pitch<<15)/SvmSemitoneTable[(u16)note];
{
  u16 *fine_table;
  i=127;
  fine_table=&SvmPitchFineTable[127];
  value=(u16)value;
  for(;i>=0;i--,fine_table--) {
   if((u32)value>=*fine_table){fine=i;break;}
  }
 }
 {
  u32 total=(fine+1);
  u32 part;
  fine=second+total;
  part=(top-12);
  total=note+(first+part*12U);
  {
   first=(u16)fine;
   part=((u32)first)>>7;
   note=total+part;
   result=((u16)note)*0x100U;
   /* ASM_BARRIER: Finish the note bits before masking the independent fine bits. */
   __asm__("" : "+r"(result), "+r"(first));
   first&=0x7E;
   return result|first;
  }
 }
}

// cc: MASPSX
void _spu_setInTransfer(s32 mode) {
    if (mode == 1) {
        _spu_inTransfer = 0;
    } else {
        _spu_inTransfer = 1;
    }
}

// cc: unknown
void func_8006F90C(long seq, long sep, long value) {
    register long seq_arg asm("$7");
    register long sep_arg asm("$8");
    long seq_raw;
    long sep_raw;
    register long value_raw asm("$23");
    SeqStruct *state;
    long channelStateRaw;
    SeqStruct *channelCopy;
    long i;
    VagAtr *vag;
    long seq_shift;
    register long seq_offset asm("$4");
    long sep_s;
    long sep_offset;
    long channel_offset;
    long tone_count;
    SeqStruct *base;
    ProgAtr *prog;
    ProgAtr progAttr;
    VagAtr vagAttr;
    volatile long framePad[2];

    seq_arg = seq;
    sep_arg = sep;
    asm("" : "=r"(seq_arg), "=r"(sep_arg) : "0"(seq_arg), "1"(sep_arg));
    value_raw = value;
    prog = &progAttr;
    asm("" : "=r"(value_raw), "=r"(prog) : "0"(value_raw), "1"(prog));
    seq_shift = seq_arg << 16;
    seq_offset = seq_shift >> 14;
    sep_s = sep_arg << 16;
    sep_s >>= 16;
    sep_offset = sep_s * 2;
    sep_offset += sep_s;
    sep_offset <<= 2;
    sep_offset -= sep_s;
    sep_offset <<= 2;
    sep_offset -= sep_s;
    sep_offset <<= 2;
    base = *(SeqStruct **)((u_char *)g_SndSeqTable + seq_offset);
    state = (SeqStruct *)(sep_offset + (long)base);
    seq_raw = seq_arg;
    channel_offset = state->channel;
    channelStateRaw = (long)state + channel_offset;
    sep_raw = sep_arg;
    SsUtGetProgAtr(state->vab_id, ((SeqStruct *)channelStateRaw)->programs[0], prog);

    tone_count = progAttr.tones;
    i = 0;
    if (tone_count > 0) {
        channelCopy = (SeqStruct *)channelStateRaw;
        vag = &vagAttr;
        do {
            channelStateRaw = i << 16;
            channelStateRaw >>= 16;
            SsUtGetVagAtr(state->vab_id, channelCopy->programs[0], channelStateRaw, vag);
            vagAttr.vibW = value_raw;
            SsUtSetVagAtr(state->vab_id, channelCopy->programs[0], channelStateRaw, vag);
            i++;
        } while (i < progAttr.tones);
    }

    state->delta_value = SsSeqReadDeltaTime((short)seq_raw, (short)sep_raw);
}

// cc: unknown
void func_8006FA44(long seq, long sep, long value) {
    register long seq_arg asm("$7");
    register long sep_arg asm("$8");
    long seq_raw;
    long sep_raw;
    register long value_raw asm("$23");
    SeqStruct *state;
    long channelStateRaw;
    SeqStruct *channelCopy;
    long i;
    VagAtr *vag;
    long seq_shift;
    register long seq_offset asm("$4");
    long sep_s;
    long sep_offset;
    long channel_offset;
    long tone_count;
    SeqStruct *base;
    ProgAtr *prog;
    ProgAtr progAttr;
    VagAtr vagAttr;
    volatile long framePad[2];

    seq_arg = seq;
    sep_arg = sep;
    asm("" : "=r"(seq_arg), "=r"(sep_arg) : "0"(seq_arg), "1"(sep_arg));
    value_raw = value;
    prog = &progAttr;
    asm("" : "=r"(value_raw), "=r"(prog) : "0"(value_raw), "1"(prog));
    seq_shift = seq_arg << 16;
    seq_offset = seq_shift >> 14;
    sep_s = sep_arg << 16;
    sep_s >>= 16;
    sep_offset = sep_s * 2;
    sep_offset += sep_s;
    sep_offset <<= 2;
    sep_offset -= sep_s;
    sep_offset <<= 2;
    sep_offset -= sep_s;
    sep_offset <<= 2;
    base = *(SeqStruct **)((u_char *)g_SndSeqTable + seq_offset);
    state = (SeqStruct *)(sep_offset + (long)base);
    seq_raw = seq_arg;
    channel_offset = state->channel;
    channelStateRaw = (long)state + channel_offset;
    sep_raw = sep_arg;
    SsUtGetProgAtr(state->vab_id, ((SeqStruct *)channelStateRaw)->programs[0], prog);

    tone_count = progAttr.tones;
    i = 0;
    if (tone_count > 0) {
        channelCopy = (SeqStruct *)channelStateRaw;
        vag = &vagAttr;
        do {
            channelStateRaw = i << 16;
            channelStateRaw >>= 16;
            SsUtGetVagAtr(state->vab_id, channelCopy->programs[0], channelStateRaw, vag);
            vagAttr.porT = value_raw;
            SsUtSetVagAtr(state->vab_id, channelCopy->programs[0], channelStateRaw, vag);
            i++;
        } while (i < progAttr.tones);
    }

    state->delta_value = SsSeqReadDeltaTime((short)seq_raw, (short)sep_raw);
}

// cc: unknown
static inline u_char func_80076350_select_tones(
    u_char *tone_indices, u_char *vag_indices) {
    u_char tone;
    u_char count;
    VagAtr *attr;

    count = 0;
    for (tone = 0; tone < g_SndCurrentAttr.tones; tone++) {
        attr =
            &g_SndCurrentToneTable[(g_SndCurrentAttr.program_index * 0x10) + tone];
        if (attr->min > g_SndCurrentAttr.note ||
            g_SndCurrentAttr.note > attr->max) {
            continue;
        }
        vag_indices[count] = attr->vag;
        tone_indices[count++] = tone;
    }
    return count;
}

// cc: unknown
void func_80076B30(short vabId, short prog, u_short note, long fine, u_short voll, u_short volr) {
    u_short volume;
    u_short pan;

    if (voll == volr) {
        pan = 0x40;
        volume = voll;
    } else if (volr < voll) {
        volume = voll;
        pan = (volr * 0x40) / voll;
    } else {
        volume = volr;
        pan = 0x7F - ((voll * 0x40) / volr);
    }

    SpuVmSeKeyOn(0x21, vabId, prog, note, volume, pan);
}

// cc: unknown
void func_80076C1C(long voice, long volLeft, long volRight) {
    SpuVmSeKeyOff(0x21, (short)voice, (short)volLeft, (u_short)volRight);
}

// cc: unknown
void func_80076C50(void) {
}

// cc: cc1-psx-26
static inline s32 get20() { return _snd_seq_tick_env.unk20; }

// cc: cc1-psx-26
static inline u16 get_field_0x1a() { return _svm_cur.field_0x1a; }

// cc: unknown
static inline u_short get_selected_voice(void) {
    return g_SndCurrentAttr.voice;
}

// cc: cc1-psx-26
u16 note2pitch() {
    s16 new_var;
    s16 octave;
    s16 pos;

    u16 var_a2;
    u16 var_v1;

    new_var = (_svm_cur.field_2_note + 60) - _svm_cur.field_10_centre;
    octave = new_var / 12;
    pos = new_var % 12;

    var_a2 = _svm_cur.field_11_shift / 8;
    if (var_a2 > 15) {
        var_a2 = 15;
    }
    var_v1 = D_80032F14[pos * 16 + var_a2];
    octave -= 5;
    if (octave > 0) {
        var_v1 <<= octave;
    } else if (octave < 0) {
        var_v1 >>= -octave;
    }
    return var_v1;
}

// cc: cc1-psx-26
s32 note2pitch2(u16 arg0, u16 arg1) {
    s16 octave;
    s16 var_a2;
    s16 var_a3;
    short new_var;
    u16 var_v1;
    s32 pos;
    s32 tone;

    tone = _svm_cur.field_C_vag_idx + (_svm_cur.field_7_fake_program * 0x10);
    var_a3 = (arg1 + _svm_tn[tone].shift) / 8;
    var_a2 = 0;
    if (var_a3 >= 16) {
        var_a2 = 1;
        var_a3 -= 16;
    }
    new_var = arg0 + 60 - _svm_tn[tone].center + var_a2;
    octave = new_var / 12;
    pos = (new_var % 12) * 16;
    var_v1 = D_80032F14[pos + var_a3];

    octave -= 5;
    if (octave > 0) {
        var_v1 <<= octave;
    } else if (octave < 0) {
        var_v1 >>= -octave;
    }
    return var_v1;
}

// cc: MASPSX
static inline s32 read_tempo(ChannelStreamB0 *c) {
    s32 b0, b1, b2;

    b0 = *(c->c0++);
    b1 = *(c->c0++);
    b2 = *(c->c0++);
    return b2 | ((b0 << 16) | (b1 << 8));
}

// cc: unknown
unsigned short snd_vm_note_pitch()
{
    short n, oct;
    unsigned short fine;
    unsigned short p;
    n = snd_vm_cur.note - snd_vm_cur.center + 0x3C;
    fine = snd_vm_cur.shift / 8;
    oct = n / 12;
    if (fine >= 0x10)
        fine = 0xF;
    p = snd_pitch_table[(short)(n % 12) * 0x10 + fine];
    oct = oct - 5;
    if (oct > 0)
        p = p << oct;
    else if (oct < 0)
        p = p >> -oct;
    return p;
}

// cc: unknown
void snd_vm_set_voice_regs()
{
    int tone, vag;

    snd_vm_cur.regofs = (short)snd_vm_cur.voice * 8;
    tone = snd_vm_cur.base * 0x10 + snd_vm_cur.tone;
    vag = snd_vm_cur.vag;
    snd_vm_cur.toneix = tone;
    if ((vag & 1) > 0)
        snd_spu_regs[snd_vm_cur.regofs + 3] = snd_cur_prog_tbl[(vag - 1) / 2].vagend_a;
    else
        snd_spu_regs[snd_vm_cur.regofs + 3] = snd_cur_prog_tbl[(vag - 1) / 2].vagend_b;
    snd_spu_regs[snd_vm_cur.regofs + 4] = snd_cur_tone_tbl[tone].adsr1;
    snd_spu_regs[snd_vm_cur.regofs + 5] = snd_cur_tone_tbl[tone].adsr2 + snd_adsr2_bias;
}

// cc: unknown
void ssinit(void) {
    KernelCallbackSlot3();
    SpuInit();
    _SsInitTables();
}

// cc: gcc-2.8.1-psx
void vmNoiseOff(u8 voice) {
    _svm_voice[voice].field1d = 0;
    _svm_voice[voice].field0 = 0;
    _svm_voice[voice].field4 = 0;
}

// cc: cc1-psx-26
void vmNoiseOn(u8 arg0) {
    struct SeqStruct* score =
        &_ss_score[_svm_cur.field_16_vag_idx & 0xFF]
                  [(_svm_cur.field_16_vag_idx & 0xFF00) >> 8];
    s16 voice;
    u16 bitsUpper;
    u16 bitsLower;
    u32 voll_t, volr_t;
    u32 voll, volr;
    u16 cnd;
    u32 temp;

    cnd = D_80032F10[0x1AA / 2];

    voll_t = score->unk74 * 0x81;
    volr_t = score->unk76 * 0x81;

    voll_t = (voll_t * _svm_cur.field_A_mvol) / 0x7F;
    volr_t = (volr_t * _svm_cur.field_A_mvol) / 0x7F;

    voll_t = (voll_t * _svm_cur.field_D_vol) / 0x7F;
    volr_t = (volr_t * _svm_cur.field_D_vol) / 0x7F;

    temp = _svm_cur.field_E_pan;
    if (temp < 0x40) {
        voll = voll_t;
        volr = (volr_t * temp) / 0x3F;
    } else {
        voll = (voll_t * (0x7F - temp)) / 0x3F;
        volr = volr_t;
    }
    temp = _svm_cur.field_B_mpan;
    if (temp < 0x40) {
        volr = (volr * temp) / 0x3F;
    } else {
        voll = (voll * (0x7F - temp)) / 0x3F;
    }
    temp = _svm_cur.field_0x5;
    if (temp < 0x40) {
        volr = (temp * volr) / 0x3F;
    } else {
        voll = (voll * (0x7F - temp)) / 0x3F;
    }

    if (_svm_stereo_mono == 1) {
        if (voll < volr) {
            voll = volr;
        } else {
            volr = voll;
        }
    }

    cnd &= ~0x3F00;
    cnd |= ((_svm_cur.field_2_note - _svm_cur.field_10_centre) & 0x3F) << 8;
    D_80032F10[0x1AA / 2] = cnd;

    _svm_sreg_buf[arg0 * 8 + 0] = voll;
    _svm_sreg_buf[arg0 * 8 + 1] = volr;
    _svm_sreg_dirty[arg0] |= 3;
    if (arg0 < 0x10) {
        bitsLower = 1 << arg0;
        bitsUpper = 0;
    } else {
        bitsLower = 0;
        bitsUpper = 1 << (arg0 - 0x10);
    }
    _svm_voice[arg0].unk04 = 0xA;
    for (voice = 0; voice < spuVmMaxVoice; voice++) {
        _svm_voice[voice].unk1b &= 1;
    }
    _svm_voice[arg0].unk1b = 2;

    _svm_okon1 |= bitsLower;
    _svm_okon2 |= bitsUpper;

    _svm_okof1 &= ~_svm_okon1;
    _svm_okof2 &= ~_svm_okon2;

    if (_svm_cur.field_14_seq_sep_no & 4) {
        _svm_orev1 |= bitsLower;
        _svm_orev2 |= bitsUpper;
    } else {
        _svm_orev1 &= ~bitsLower;
        _svm_orev2 &= ~bitsUpper;
    }

    D_80032F10[0x194 / 2] = bitsLower;
    D_80032F10[0x196 / 2] = bitsUpper;
}

// cc: cc1-psx-26
void vmNoiseOn2(u8 voice, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    u16 i;
    u16 bitsUpper;
    u16 bitsLower;

    _svm_sreg_buf[voice * 8 + 0] = arg1;
    _svm_sreg_buf[voice * 8 + 1] = arg2;
    _svm_sreg_dirty[voice] |= 3;

    if (voice < 0x10) {
        bitsLower = 1 << voice;
        bitsUpper = 0;
    } else {
        bitsLower = 0;
        bitsUpper = 1 << (voice - 0x10);
    }

    _svm_voice[voice].unk04 = 0xA;
    for (i = 0; i < spuVmMaxVoice; i++) {
        _svm_voice[i].unk1b &= 1;
    }
    _svm_voice[voice].unk1b = 2;
    _svm_voice[voice].unk2 = 0;

    _svm_okon1 |= bitsLower;
    _svm_okon2 |= bitsUpper;

    _svm_okof1 &= ~_svm_okon1;
    _svm_okof2 &= ~_svm_okon2;
    D_80032F10[0x194 / 2] = bitsLower;
    D_80032F10[0x196 / 2] = bitsUpper;
}

// cc: PsyQ 4.0
static inline void vmSetStartAddr(u16 addr) {
    _svm_sreg_buf[_svm_cur.voiceOffset + 3] = addr;
    _svm_sreg_dirty[_svm_cur.voice] |= 8;
}
