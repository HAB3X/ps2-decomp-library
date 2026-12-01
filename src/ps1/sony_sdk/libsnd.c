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

// cc: cc1-psx-26
void SpuVmDamperOff(void) { _svm_damper = 0; }

// cc: cc1-psx-26
void SpuVmDamperOn(void) { _svm_damper = 2; }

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

// cc: cc1-psx-26
void SsQuit(void) { SpuQuit(); }

// cc: gcc-2.8.1-psx
void SsSepPause(s16 id, s16 sequence) { _SsSndSetPauseMode(id, sequence); }

// cc: gcc-2.8.1-psx
void SsSepReplay(s16 id, s16 sequence) { _SsSndSetReplayMode(id, sequence); }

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

// cc: gcc-2.8.1-psx
void SsSeqPause(s16 id) { _SsSndSetPauseMode(id, 0); }

// cc: gcc-2.8.1-psx
void SsSeqReplay(s16 id) { _SsSndSetReplayMode(id, 0); }

// cc: PsyQ 4.0
void SsSetAutoKeyOffMode(s16 mode) { _svm_auto_kof_mode = mode; }

// cc: cc1-psx-26
void SsSetMono(void) { _svm_stereo_mono = 1; }

// cc: cc1-psx-26
char SsSetReservedVoice(char voices) {
    if ((voices >= 0x19) || (voices == 0)) {
        return -1;
    }
    spuVmMaxVoice = voices;
    return spuVmMaxVoice;
}

// cc: cc1-psx-26
void SsSetStereo(void) { _svm_stereo_mono = 0; }

// cc: cc1-psx-26
void SsStart2(void) { _SsStart(0); }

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

// cc: cc1-psx-26
short SsUtChangePitch(short voice, short vabId, short prog, short old_note,
                      short old_fine, short new_note, short new_fine) {
    if (voice >= 0 && voice < NUM_SPU_CHANNELS) {
        if ((_svm_voice[voice].vabId == vabId) &&
            (_svm_voice[voice].prog == prog) &&
            (_svm_voice[voice].note == old_note)) {
            SpuVmVSetUp(_svm_voice[voice].vabId, _svm_voice[voice].prog);
            _svm_cur.field_16_vag_idx = 0x21;
            _svm_cur.field_0x1a = voice;
            _svm_cur.field_C_vag_idx = _svm_voice[voice].tone;
            _svm_sreg_buf[voice * 8 + 2] = note2pitch2(new_note, new_fine);
            _svm_sreg_dirty[voice] |= 4;
            return 0;
        }
    }
    return -1;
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
s16 SsVabTransBody(u8* addr, s16 vabid) {
    s32 temp_s0;

    if (vabid >= 0 && vabid <= 0x10) {
        if (_svm_vab_used[vabid] == 2) {
            temp_s0 = _svm_vab_start[vabid];
            SpuSetTransferMode(0);
            SpuSetTransferStartAddr(temp_s0);
            SpuWrite(addr, _svm_vab_total[vabid]);
            _svm_vab_used[vabid] = 1;
            return vabid;
        }
    }
    _spu_setInTransfer(0);
    return -1;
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
static void _SsStart(s32 arg0) {
    u16 rcnt_target;
    u32 rcnt_spec;

    s32 wait = 1000;
    while (--wait >= 0) {
    }

    _snd_seq_tick_env.unk16 = 0;
    _snd_seq_tick_env.unk18 = 6;
    _snd_seq_tick_env.unk17 = 0;
    _snd_seq_tick_env.unk12 = 0;
    rcnt_spec = 0xF2000002;
    switch (_snd_seq_tick_env.unk0) {
    case 0:
        _snd_seq_tick_env.unk18 = 0xFF;
        return;

    case 5:
        _snd_seq_tick_env.unk18 = 0;
        if (arg0 == 0) {
            _snd_seq_tick_env.unk16 = 1;
        } else {
            rcnt_spec = 0xF2000003;
            rcnt_target = 1;
        }
        break;

    case 3:
        rcnt_target = 0x89D0;
        break;

    case 2:
        rcnt_target = 0x44E8;
        break;

    default:
        if (_snd_seq_tick_env.unk4 == 0) {
            if (_snd_seq_tick_env.unk0 < 0x46) {
                rcnt_target = 0x204CC0 / _snd_seq_tick_env.unk0;
                _snd_seq_tick_env.unk17++;
            } else {
                rcnt_target = 0x409980 / _snd_seq_tick_env.unk0;
            }
        } else {
            return;
        }
        break;
    }

    if (_snd_seq_tick_env.unk16 != 0) {
        EnterCriticalSection();
        VSyncCallback(_snd_seq_tick_env.unk8);
    } else {
        EnterCriticalSection();
        ResetRCnt(rcnt_spec);
        SetRCnt(rcnt_spec, rcnt_target, 0x1000);
        if (_snd_seq_tick_env.unk18 == 0) {
            _snd_seq_tick_env.unk12 =
                InterruptCallback(_snd_seq_tick_env.unk18, NULL);
            InterruptCallback(_snd_seq_tick_env.unk18, _SsTrapIntrVSync);
        } else if (_snd_seq_tick_env.unk17 == 0) {
            InterruptCallback(_snd_seq_tick_env.unk18, _snd_seq_tick_env.unk8);
        } else {
            InterruptCallback(_snd_seq_tick_env.unk18, _SsSeqCalledTbyT_1per2);
        }
    }
    ExitCriticalSection();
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

// cc: gcc-2.8.1-psx
void _SsVmDamperOff(void) { _svm_damper = 0; }

// cc: gcc-2.8.1-psx
void _SsVmDamperOn(void) { _svm_damper = 2; }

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

// cc: PsyQ 4.0
s16 _SsVmGetSeqLVol(s32 seq_sep_no) {
    struct SeqStruct *score =
        &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    _svm_cur.seq_sep_no = seq_sep_no;
    return score->voll;
}

// cc: PsyQ 4.0
s16 _SsVmGetSeqRVol(s32 seq_sep_no) {
    struct SeqStruct *score =
        &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    _svm_cur.seq_sep_no = seq_sep_no;
    return score->volr;
}

// cc: PsyQ 4.0
s16 _SsVmGetSeqVol(s32 seq_sep_no, s16 *voll, s16 *volr) {
    struct SeqStruct *score =
        &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    _svm_cur.seq_sep_no = seq_sep_no;
    *voll = score->voll;
    *volr = score->volr;
    return _svm_cur.seq_sep_no;
}

// cc: PsyQ 4.0
void _SsVmInit(s32 voices) {
    SpuVoiceAttr attr;
    u16 i;

    _spu_setInTransfer(0);
    _svm_damper = 0;
    SpuInitMalloc(0x20, _ss_spu_vm_rec);

    i = 0;
    do {
        _svm_sreg_buf[i] = 0;
        i++;
    } while (i < 0xC0);
    i = 0;
    do {
        _svm_sreg_dirty[i] = 0;
        i++;
    } while (i < 0x18);
    _svm_vab_count = 0;
    i = 0;
    do {
        _svm_vab_used[i] = 0;
        i++;
    } while (i < 0x10);

    {
        u16 masked = (u8)voices;
        if (masked >= 0x18) {
            _SsVmMaxVoice = 0x18;
        } else {
            _SsVmMaxVoice = masked;
        }
    }

    attr.mask = 0x60093;
    i = 0;
    attr.pitch = 0x1000;
    attr.addr = 0x1000;
    attr.adsr1 = 0x80FF;
    attr.volume.left = 0;
    attr.volume.right = 0;
    attr.adsr2 = 0x4000;

    if (_SsVmMaxVoice != 0) {
        do {
            _svm_voice[i].unk2 = 0x18;
            _svm_voice[i].seq_sep_no = -1;
            _svm_voice[i].vag_idx = 0xFF;
            _svm_voice[i].playing = 0;
            _svm_voice[i].pitch = 0;
            _svm_voice[i].envx = 0;
            _svm_voice[i].fake_program = 0;
            _svm_voice[i].prog = 0;
            _svm_voice[i].tone = 0xFF;
            _svm_voice[i].volume = 0;
            _svm_voice[i].channel = 0;
            _svm_voice[i].pan = 0x40;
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
            attr.voice = 1 << i;
            SpuSetVoiceAttr(&attr);
            _svm_cur.voice = i;
            _SsVmKeyOffNow(1);
            i = i + 1;
        } while (i < _SsVmMaxVoice);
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
    _SsVmFlush();
}

// cc: PsyQ 4.0
void _SsVmKeyOnNow(s32 vagCount, u16 pitch) {
    struct SeqStruct *score;
    u16 pos;
    s16 bitsLower;
    s16 bitsUpper;
    u32 voll, volr;
    u32 voll_t, volr_t;
    s32 mvol_scaled;

    mvol_scaled = _svm_vh->mvol * 0x3FFF;
    voll_t = (_svm_cur.volume * mvol_scaled) / 16129;
    volr_t = ((voll_t * _svm_cur.mvol) * _svm_cur.tone_vol) / 16129;
    pos = _svm_cur.voice * 8;
    voll_t = volr_t;
    score = &_ss_score[_svm_cur.seq_sep_no & 0xFF]
                      [(_svm_cur.seq_sep_no & 0xFF00) >> 8];
    if (_svm_cur.seq_sep_no != 0x21) {
        voll_t = (voll_t * score->voll) / 127;
        volr_t = (volr_t * score->volr) / 127;
    }
    if (_svm_cur.tone_pan < 64) {
        voll = voll_t;
        volr = (volr_t * _svm_cur.tone_pan) / 63;
    } else {
        voll = (voll_t * (127 - _svm_cur.tone_pan)) / 63;
        volr = volr_t;
    }
    if (_svm_cur.mpan < 64) {
        volr = (volr * _svm_cur.mpan) / 63;
    } else {
        voll = (voll * (127 - _svm_cur.mpan)) / 63;
    }
    if (_svm_cur.pan < 64) {
        volr = (volr * _svm_cur.pan) / 63;
    } else {
        voll = (voll * (127 - _svm_cur.pan)) / 63;
    }
    if (_svm_stereo_mono == 1) {
        if (voll < volr) {
            voll = volr;
        } else {
            volr = voll;
        }
    }
    if (_svm_cur.seq_sep_no != 0x21) {
        voll = (voll * voll) / 0x3FFF;
        volr = (volr * volr) / 0x3FFF;
    }
    _svm_sreg_buf[pos + 2] = pitch;
    _svm_sreg_buf[pos + 0] = voll;
    _svm_sreg_buf[pos + 1] = volr;
    _svm_sreg_dirty[_svm_cur.voice] |= 7;
    _svm_voice[_svm_cur.voice].pitch = pitch;
    if (_svm_cur.voice < 16) {
        bitsLower = 1 << _svm_cur.voice;
        bitsUpper = 0;
    } else {
        bitsLower = 0;
        bitsUpper = 1 << (_svm_cur.voice - 16);
    }
    if (_svm_cur.tone_mode & 4) {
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

// cc: PsyQ 4.0
void _SsVmSeqKeyOff(s16 seq_sep_no) {
    s32 s0 = 0;
    s16 s1;
    if (_SsVmMaxVoice == 0) {
        return;
    }
    s1 = (s16)seq_sep_no;
    do {
        if (_svm_voice[(u8)s0].seq_sep_no == s1) {
            _svm_cur.voice = (u8)s0;
            _SsVmKeyOffNow(0);
        }
        s0++;
    } while ((u8)s0 < _SsVmMaxVoice);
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

// cc: PsyQ 4.0
s16 _SsVmSetSeqVol(s16 seq_sep_no, u16 voll, u16 volr, s16 arg3) {
    struct SeqStruct *score;
    s16 voice;
    u32 voll_t;
    u32 volr_t;
    u16 left;
    u16 right;
    u8 tone_pan;
    u8 prog_pan;
    u8 voice_pan;

    score = &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    score->voll = voll;
    score->volr = volr;
    if (score->voll >= 0x7F) {
        score->voll = 0x7F;
    }
    if (score->volr >= 0x7F) {
        score->volr = 0x7F;
    }

    for (voice = 0; voice < _SsVmMaxVoice; voice++) {
        if (_svm_voice[voice].seq_sep_no == seq_sep_no) {
            _SsVmVSetUp(
                _svm_voice[voice].vabId, _svm_voice[voice].fake_program);
            voll_t = _svm_vh->mvol * 0x3FFF *
                     (_svm_voice[voice].volume *
                      score->vol[_svm_voice[voice].channel] / 0x7F) /
                     0x3F01;
            volr_t = voll_t * _svm_pg[_svm_voice[voice].prog].mvol *
                     _svm_tn[_svm_voice[voice].fake_program * 16 +
                             _svm_voice[voice].tone]
                         .vol /
                     0x3F01;
            voll_t = voll_t * _svm_pg[_svm_voice[voice].prog].mvol *
                     _svm_tn[_svm_voice[voice].fake_program * 16 +
                             _svm_voice[voice].tone]
                         .vol /
                     0x3F01;
            voll_t = voll_t * score->voll / 0x7F;
            volr_t = volr_t * score->volr / 0x7F;

            tone_pan = _svm_tn[_svm_voice[voice].fake_program * 16 +
                               _svm_voice[voice].tone]
                           .pan;
            if (tone_pan < 0x40) {
                left = voll_t;
                right = volr_t * tone_pan / 0x3F;
            } else {
                left = voll_t * (0x7F - tone_pan) / 0x3F;
                right = volr_t;
            }
            prog_pan = _svm_pg[_svm_voice[voice].prog].mpan;
            if (prog_pan < 0x40) {
                right = right * prog_pan / 0x3F;
            } else {
                left = left * (0x7F - prog_pan) / 0x3F;
            }
            voice_pan = _svm_voice[voice].pan;
            if (voice_pan < 0x40) {
                right = right * voice_pan / 0x3F;
            } else {
                left = left * (0x7F - voice_pan) / 0x3F;
            }
            if (_svm_stereo_mono == 1) {
                if (right > left) {
                    left = right;
                } else {
                    right = left;
                }
            }
            left = left * left / 0x3FFF;
            right = right * right / 0x3FFF;
            _svm_sreg_buf[voice * 8] = left;
            _svm_sreg_buf[voice * 8 + 1] = right;
            _svm_sreg_dirty[voice] |= 3;
        }
    }
    return seq_sep_no;
}

// cc: PsyQ 4.0
s32 _SsVmVSetUp(s32 a0, s32 a1) {
    s16 vabId = a0;
    s16 prog = a1;
    if (vabId < 0 || vabId >= 0x10 || _svm_vab_used[vabId] != 1 ||
        prog >= kMaxPrograms) {
        return -1;
    }
    _svm_vh = _svm_vab_vh[vabId];
    _svm_pg = _svm_vab_pg[vabId];
    _svm_tn = _svm_vab_tn[vabId];
    _svm_cur.vabId = vabId;
    _svm_cur.prog = prog;
    _svm_cur.field_7_fake_program = _svm_pg[prog].reserved1;
    return 0;
}

// cc: cc1-psx-26
static inline s32 get20() { return _snd_seq_tick_env.unk20; }

// cc: cc1-psx-26
static inline u16 get_field_0x1a() { return _svm_cur.field_0x1a; }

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
