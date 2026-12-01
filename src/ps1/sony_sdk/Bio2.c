/* Bio2: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PSYQ_4
void SsSepSetDecrescendo(short sep_access_num, short seq_num, short vol, long v_time)
{
    _SsSndSetDecres(sep_access_num, seq_num, vol, v_time);
}

// cc: PSYQ_4
void SsSepSetVol(short sep_access_num, short seq_num, short voll, short volr)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];

    if (score->flags != 1)
    {
        score->voll = voll;
        score->volr = volr;
    }
    else
    {
        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll, volr, 1);
    }
}

// cc: PSYQ_4
void SsSeqGetVol(short access_num, short seq_num, short* voll, short* volr)
{
    _SsVmGetSeqVol(access_num | (seq_num << 8), voll, volr);
}

// cc: PSYQ_4
void SsSeqSetDecrescendo(short seq_access_num, short vol, long v_time)
{
    _SsSndSetDecres(seq_access_num, 0, vol, v_time);
}

// cc: PSYQ_4
void SsSeqSetVol(short seq_access_num, short voll, short volr)
{
    struct SeqStruct* score = _ss_score[seq_access_num];

    if (score->flags != 1)
    {
        score->voll = voll;
        score->volr = volr;
    }
    else
    {
        _SsVmSetSeqVol(seq_access_num, voll, volr, 1);
    }
}

// cc: PSYQ_4
void SsUtAllKeyOff(short mode)
{
    SpuVoiceAttr attr;
    short i;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA |
            SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
    attr.pitch = 0x1000;
    attr.addr = 0x1000;
    attr.adsr1 = 0x80FF;
    // volume is assigned before adsr2: the stack stores to sp+0x18/0x1A must precede the one to sp+0x4C
    attr.volume.left = 0;
    attr.volume.right = 0;
    attr.adsr2 = 0x4000;

    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        _svm_voice[i].unk2 = 0x18;
        _svm_voice[i].unk6 = 0;
        _svm_voice[i].unke = 0xFF;
        _svm_voice[i].unk10 = 0;
        _svm_voice[i].prog = 0;
        _svm_voice[i].tone = 0xFF;
        attr.voice = 1 << i;
        sub_8007F478(&attr);
        _svm_cur.voice = i;
        _SsVmKeyOffNow(1);
    }
}

// cc: PSYQ_4
short SsUtGetDetVVol(short voice, short* voll, short* volr)
{
    if (voice >= 0 && voice < NUM_VOICES)
    {
        SpuGetVoiceVolume(voice, voll, volr);
        return 0;
    }
    return -1;
}

// cc: PSYQ_4
short SsUtGetVVol(short voice, short* voll, short* volr)
{
    short l;   // left volume as read from the SPU
    short r;   // right volume as read from the SPU

    if (voice >= 0 && voice < NUM_VOICES)
    {
        SpuGetVoiceVolume(voice, &l, &r);
        *voll = l / 129;
        *volr = r / 129;
        return 0;
    }
    return -1;
}

// cc: PSYQ_4
short SsUtKeyOff(short voice, short vabId, short prog, short tone, short note)
{
    if (_snd_ev_flag != 1)
    {
        _snd_ev_flag = 1;
        if (voice >= 0 && voice < NUM_VOICES)
        {
            if (_svm_voice[voice].vabId == vabId &&
                _svm_voice[voice].prog == prog &&
                _svm_voice[voice].tone == tone &&
                _svm_voice[voice].note == note &&
                _svm_voice[voice].unk0 == 0xFF)
                {
                sub_80083638(voice);
            }
            else
            {
                _svm_cur.voice = voice;
                _SsVmKeyOffNow(0);
            }
            _svm_voice[voice].auto_pan = 0;
            _svm_voice[voice].auto_vol = 0;
            _snd_ev_flag = 0;
            return 0;
        }
        _snd_ev_flag = 0;
    }
    return -1;
}

// cc: PSYQ_4
short SsUtKeyOffV(short voice)
{
    if (_snd_ev_flag == 1)
    {
        return -1;
    }
    _snd_ev_flag = 1;
    if (voice >= 0 && voice < NUM_VOICES)
    {
        _svm_cur.voice = voice;
        _SsVmKeyOffNow(0);
        _snd_ev_flag = 0;
        return 0;
    }
    _snd_ev_flag = 0;
    return -1;
}

// cc: PSYQ_4
short SsUtKeyOn(short vabId, short prog, short tone, short note, short fine,
        short voll, short volr)
{
    short voice;
    int tn;

    if (_snd_ev_flag == 1)
    {
        return -1;
    }
    _snd_ev_flag = 1;

    if (_SsVmVSetUp(vabId, prog))
    {
        _snd_ev_flag = 0;
        return -1;
    }
    _svm_cur.seq_sep_no = 0x21;
    _svm_cur.note = note;
    _svm_cur.fine = fine;
    _svm_cur.tone = tone;
    if (voll == volr)
    {
        _svm_cur.pan = 0x40;
        _svm_cur.volume = voll;
    }
    else if (volr < voll)
    {
        _svm_cur.volume = voll;
        _svm_cur.pan = (volr * 0x40) / voll;
    }
    else
    {
        _svm_cur.volume = volr;
        _svm_cur.pan = 0x7F - ((voll * 0x40) / volr);
    }
    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.prog_tones = _svm_pg[prog].tones;

    tn = _svm_cur.tone + (_svm_cur.field_7_fake_program * 16);
    _svm_cur.tone_prior = _svm_tn[tn].prior;
    _svm_cur.tone_vag_idx = _svm_tn[tn].vag;
    _svm_cur.tone_vol = _svm_tn[tn].vol;
    _svm_cur.tone_pan = _svm_tn[tn].pan;
    _svm_cur.tone_center = _svm_tn[tn].center;
    _svm_cur.tone_shift = _svm_tn[tn].shift;
    _svm_cur.tone_mode = _svm_tn[tn].mode;
    _svm_cur.tone_min = _svm_tn[tn].min;
    _svm_cur.tone_max = _svm_tn[tn].max;
    if (_svm_cur.tone_vag_idx == 0)
    {
        _snd_ev_flag = 0;
        return -1;
    }

    voice = _SsVmAlloc(_svm_cur.tone_vag_idx);
    if (voice == _SsVmMaxVoice)
    {
        _snd_ev_flag = 0;
        return -1;
    }

    _svm_cur.voice = voice;
    _svm_voice[voice].unke = 0x21;
    _svm_voice[voice].vabId = vabId;
    _svm_voice[voice].unk10 = _svm_cur.field_7_fake_program;
    _svm_voice[voice].prog = prog;
    _svm_voice[voice].unk0 = _svm_cur.tone_vag_idx;
    _svm_voice[voice].tone = _svm_cur.tone;
    _svm_voice[voice].note = note;
    _svm_voice[voice].unk1b = 1;
    _svm_voice[voice].unk2 = 0;

    _SsVmDoAllocate();
    if (_svm_cur.tone_vag_idx == 0xFF)
    {
        vmNoiseOn(voice);
    }
    else
    {
        _SsVmKeyOnNow(1, note2pitch2(note, fine));
    }
    _snd_ev_flag = 0;
    return voice;
}

// cc: PSYQ_4
short SsUtKeyOnV(short voice, short vabId, short prog, short tone, short note,
         short fine, short voll, short volr)
{
    int tn;

    if (_snd_ev_flag == 1)
    {
        return -1;
    }
    _snd_ev_flag = 1;
    if (voice < 0 || voice >= NUM_VOICES)
    {
        _snd_ev_flag = 0;
        return -1;
    }
    if (_SsVmVSetUp(vabId, prog))
    {
        _snd_ev_flag = 0;
        return -1;
    }
    _svm_cur.seq_sep_no = 0x21;
    _svm_cur.note = note;
    _svm_cur.fine = fine;
    _svm_cur.tone = tone;
    if (voll == volr)
    {
        _svm_cur.pan = 0x40;
        _svm_cur.volume = voll;
    }
    else if (volr < voll)
    {
        _svm_cur.volume = voll;
        _svm_cur.pan = (volr << 6) / voll;
    }
    else
    {
        _svm_cur.volume = volr;
        _svm_cur.pan = 127 - (voll << 6) / volr;
    }
    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.prog_tones = _svm_pg[prog].tones;
    tn = _svm_cur.tone + (_svm_cur.field_7_fake_program * 16);
    _svm_cur.tone_prior = _svm_tn[tn].prior;
    _svm_cur.tone_vag_idx = _svm_tn[tn].vag;
    _svm_cur.tone_vol = _svm_tn[tn].vol;
    _svm_cur.tone_pan = _svm_tn[tn].pan;
    _svm_cur.tone_center = _svm_tn[tn].center;
    _svm_cur.tone_shift = _svm_tn[tn].shift;
    _svm_cur.tone_mode = _svm_tn[tn].mode;
    _svm_cur.tone_min = _svm_tn[tn].min;
    _svm_cur.tone_max = _svm_tn[tn].max;
    if (_svm_cur.tone_vag_idx == 0)
    {
        _snd_ev_flag = 0;
        return -1;
    }
    _svm_cur.voice = voice;
    _svm_voice[voice].unke = 0x21;
    _svm_voice[voice].vabId = vabId;
    _svm_voice[voice].unk10 = _svm_cur.field_7_fake_program;
    _svm_voice[voice].prog = prog;
    _svm_voice[voice].unk0 = _svm_cur.tone_vag_idx;
    _svm_voice[voice].tone = _svm_cur.tone;
    _svm_voice[voice].note = note;
    _svm_voice[voice].unk1b = 1;
    _svm_voice[voice].unk2 = 0;
    _SsVmDoAllocate();
    if (_svm_cur.tone_vag_idx == 0xFF)
    {
        vmNoiseOn(voice);
    }
    else
    {
        _SsVmKeyOnNow(1, note2pitch2(note, fine));
    }
    _snd_ev_flag = 0;
    return voice;
}

// cc: PSYQ_4
short SsUtSetDetVVol(short voice, short voll, short volr)
{
    if (voice >= 0 && voice < NUM_VOICES)
    {
        _svm_sreg_buf[voice * 8 + 1] = volr;
        _svm_sreg_buf[voice * 8] = voll;
        _svm_sreg_dirty[voice] |= 3;
        return 0;
    }
    return -1;
}

// cc: PSYQ_4
short SsUtSetVVol(short voice, short voll, short volr)
{
    short l;   // scaled left volume
    short r;   // scaled right volume

    if (voice >= 0 && voice < NUM_VOICES)
    {
        l = voll * 0x81;
        r = volr * 0x81;
        _svm_sreg_buf[voice * 8 + 1] = r;
        _svm_sreg_buf[voice * 8] = l;
        _svm_sreg_dirty[voice] |= 3;
        return 0;
    }
    return -1;
}

// cc: PSYQ_4
unsigned long _SpuSetAnyVoice(long on_off, unsigned long voice_bit, int lo_reg, int hi_reg)
{
    unsigned long ret;

    if (_spu_env & 1)
    {
        ret = ((SPUR_RQ(hi_reg) & 0xFF) << 16) | SPUR_RQ(lo_reg);
    }
    else
    {
        ret = ((SPUR_RAW(hi_reg) & 0xFF) << 16) | SPUR_RAW(lo_reg);
    }

    switch (on_off)
    {
    case 1:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) |= voice_bit;
            SPUR_RQ(hi_reg) |= (voice_bit >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, SPUR_RAW(lo_reg) | voice_bit);
            SPUW_RAW(hi_reg, SPUR_RAW(hi_reg) | ((voice_bit >> 16) & 0xFF));
        }
        ret |= voice_bit & 0xFFFFFF;
        break;
    case 0:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) &= ~voice_bit;
            SPUR_RQ(hi_reg) &= ~((voice_bit >> 16) & 0xFF);
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, SPUR_RAW(lo_reg) & ~voice_bit);
            SPUW_RAW(hi_reg, SPUR_RAW(hi_reg) & ~((voice_bit >> 16) & 0xFF));
        }
        ret &= ~(voice_bit & 0xFFFFFF);
        break;
    case 8:
        if (_spu_env & 1)
        {
            SPUR_RQ(lo_reg) = voice_bit;
            SPUR_RQ(hi_reg) = (voice_bit >> 16) & 0xFF;
            _spu_RQmask |= 1 << ((lo_reg - 0xC6) >> 1);
        }
        else
        {
            SPUW_RAW(lo_reg, voice_bit);
            SPUW_RAW(hi_reg, (voice_bit >> 16) & 0xFF);
        }
        ret = voice_bit & 0xFFFFFF;
        break;
    }
    return ret & 0xFFFFFF;
}

// cc: PSYQ_4
int _SsGetSeqData(short seq, short sep)
{
    unsigned char status;
    unsigned char data;
    unsigned char vel;
    unsigned char meta;
    int ret;
    struct SeqStruct* sc = &_ss_score[seq][sep];
    unsigned char* p = sc->read_ptr;

    sc->read_ptr = p + 1;
    status = *p;
    ret = 0;
    if ((_ss_score[seq][sep].flags & 0x401) == 0x401)
    {
        if (sc->read_ptr == sc->seq_end + 1)
        {
            _SsSeqGetEof(seq, sep, sc->seq_end[1]);
            return -1;
        }
    }

    if (status & 0x80)
    {
        sc->channel = status & 0xF;
        switch (status & 0xF0)
        {
        case 0x90:
            sc->running_status = 0x90;
            data = *sc->read_ptr++;
            vel = *sc->read_ptr++;
            sc->delta_time = _SsReadDeltaValue(seq, sep);
            SsFCALL.noteon(seq, sep, data, vel);
            break;
        case 0xB0:
            sc->running_status = 0xB0;
            SsFCALL.control(seq, sep, *sc->read_ptr++);
            break;
        case 0xC0:
            sc->running_status = 0xC0;
            SsFCALL.programchange(seq, sep, *sc->read_ptr++);
            break;
        case 0xE0:
            sc->running_status = 0xE0;
            sc->read_ptr++;
            SsFCALL.pitchbend(seq, sep);
            break;
        case 0xF0:
            sc->running_status = 0xFF;
            meta = *sc->read_ptr++;
            if (meta == 0x2F)
            {
                ret = 1;
                _SsSeqGetEof(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, meta);
            }
            break;
        }
    }
    else
    {
        switch (sc->running_status)
        {
        case 0x90:
            vel = *sc->read_ptr++;
            sc->delta_time = _SsReadDeltaValue(seq, sep);
            SsFCALL.noteon(seq, sep, status, vel);
            break;
        case 0xB0:
            SsFCALL.control(seq, sep, status);
            break;
        case 0xC0:
            SsFCALL.programchange(seq, sep, status);
            break;
        case 0xE0:
            SsFCALL.pitchbend(seq, sep);
            break;
        case 0xFF:
            if (status == 0x2F)
            {
                ret = 1;
                _SsSeqGetEof(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, status);
            }
            break;
        }
    }
    return ret;
}

// cc: PSYQ_4
void _SsNoteOn(short sep_no, short seq_no, unsigned char note, unsigned char vol)
{
    struct SeqStruct* score = &_ss_score[sep_no][seq_no];
    unsigned short velocity = vol; /* separate zero-extended copy of vol */
    unsigned char ch = score->unk17; /* current MIDI channel */
    unsigned char pan = score->panpot[ch];

    if (vol != 0)
    {
        /* halfword channel-mute mask in the low half of +0x80 */
        if (((*(short*)&score->unk80 >> ch) & 1) == 0)
        {
            _SsVmKeyOn(sep_no | (seq_no << 8), score->unk26, score->programs[ch], note, velocity, pan);
        }
    }
    else
    {
        _SsVmKeyOff(sep_no | (seq_no << 8), score->unk26, score->programs[ch], note);
    }
}

// cc: PSYQ_4
void _SsSeqGetEof(short seq, short sep, unsigned char dummy)
{
    struct SeqStruct* sc = &_ss_score[seq][sep];

    sc->repeat_cur++;
    if (sc->repeat_count == 0)
    {
        sc->unk88 = 0;
        sc->unk1C = 0;
        sc->delta_time = 0;
        if (_ss_score[seq][sep].flags & 0x400)
        {
            sc->read_ptr = sc->loop_start;
        }
        else
        {
            sc->read_ptr = sc->seq_start;
        }
    }
    else if (sc->repeat_cur < sc->repeat_count)
    {
        sc->unk88 = 0;
        sc->unk1C = 0;
        sc->delta_time = 0;
        if (_ss_score[seq][sep].flags & 0x400)
        {
            sc->read_ptr = sc->loop_start;
            sc->next_ptr = sc->loop_start;
        }
        else
        {
            sc->read_ptr = sc->seq_start;
            sc->next_ptr = sc->seq_start;
        }
    }
    else
    {
        _ss_score[seq][sep].flags &= ~1;
        _ss_score[seq][sep].flags &= ~8;
        _ss_score[seq][sep].flags &= ~2;
        _ss_score[seq][sep].flags |= 0x200;
        _ss_score[seq][sep].flags |= 4;
        sc->play_mode = 0;
        if (_ss_score[seq][sep].flags & 0x400)
        {
            sc->next_ptr = sc->loop_start;
        }
        else
        {
            sc->next_ptr = sc->seq_start;
        }
        if (sc->next_seq != 0xFF)
        {
            sc->play_mode = 0;
            _SsSndNextSep(sc->next_seq, sc->next_sep);
            _SsVmSeqKeyOff(seq | (sep << 8));
        }
        _SsVmSeqKeyOff(seq | (sep << 8));
        sc->delta_time = sc->tick_len;
    }
}

// cc: PSYQ_4
void _SsSeqPlay(short seq, short sep)
{
    struct SeqStruct* sc = &_ss_score[seq][sep];
    long acc;

    if (sc->delta_time - sc->tick_len > 0)
    {
        if (sc->tick_count > 0)
        {
            sc->tick_count--;
        }
        else if (sc->tick_count == 0)
        {
            sc->tick_count = sc->tick_len;
            sc->delta_time = sc->delta_time - 1;
        }
        else
        {
            sc->delta_time = sc->delta_time - sc->tick_len;
        }
    }
    else
    {
        if (sc->tick_len < sc->delta_time)
            return;
        acc = sc->delta_time;
        do
        {
            do
            {
                _SsGetSeqData(seq, sep);
            } while (sc->delta_time == 0);
            acc += sc->delta_time;
        } while (acc < sc->tick_len);
        sc->delta_time = acc - sc->tick_len;
    }
}

// cc: PSYQ_4
void _SsSndCrescendo(short sep_access_num, short seq_num)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];
    unsigned short voll;   // current left volume
    unsigned short volr;   // current right volume
    short step;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[sep_access_num][seq_num].flags &= ~0x10;
    }
    else
    {
        step = score->unk4C;
        if (step > 0)
        {
            if (score->v_time_r % step != 0)
                goto end;
            score->vol_r--;
            if (score->vol_r >= 0)
            {
                _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (voll + 1 <= voll + score->vol_r)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll + 1, volr + 1, 1);
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0x7F, 0x7F, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x10;
            }
        }
        else
        {
            if (step >= 0)
                goto end;
            score->vol_r += step;
            if (score->vol_r >= 0)
            {
                _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (voll - score->unk4C >= 0x7F && volr - score->unk4C >= 0x7F)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0x7F, 0x7F, 1);
                    _ss_score[sep_access_num][seq_num].flags &= ~0x10;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll - score->unk4C, volr - score->unk4C, 1);
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0x7F, 0x7F, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x10;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[sep_access_num][seq_num].flags &= ~0x10;
        }
    }
end:
    _SsVmGetSeqVol(sep_access_num | (seq_num << 8), &score->unk5C, &score->unk5E);
}

// cc: PSYQ_4
void _SsSndDecrescendo(short sep_access_num, short seq_num)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];
    unsigned short voll;   // current left volume
    unsigned short volr;   // current right volume
    short step;

    score->v_time_r--;
    if (score->v_time_r < 0)
    {
        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
    }
    else
    {
        step = score->unk4C;
        if (step > 0)
        {
            if (score->v_time_r % step != 0)
                goto end;
            score->vol_r--;
            if (score->vol_r >= 0)
            {
                _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (!(voll - 1 < voll - score->vol_r && volr - 1 < volr - score->vol_r))
                {
                    if (voll == 0 || volr == 0)
                    {
                        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                    }
                    else
                    {
                        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll - 1, volr - 1, 1);
                    }
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0, 0, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x20;
            }
        }
        else
        {
            if (step >= 0)
                goto end;
            score->vol_r += step;
            if (score->vol_r >= 0)
            {
                _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
                if (voll + score->unk4C < 1 && volr + score->unk4C < 1)
                {
                    _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0, 0, 1);
                    _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                }
                if ((score->v_time_l - score->v_time_r) * -score->unk4C < score->vol_l)
                {
                    if (voll == 0 || volr == 0)
                    {
                        _ss_score[sep_access_num][seq_num].flags &= ~0x20;
                    }
                    else
                    {
                        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll + score->unk4C, volr + score->unk4C, 1);
                    }
                }
            }
            else
            {
                _SsVmSetSeqVol(sep_access_num | (seq_num << 8), 0, 0, 1);
                _ss_score[sep_access_num][seq_num].flags &= ~0x20;
            }
        }
        if (score->v_time_r == 0 || score->vol_r <= 0)
        {
            _ss_score[sep_access_num][seq_num].flags &= ~0x20;
        }
    }
end:
    _SsVmGetSeqVol(sep_access_num | (seq_num << 8), &score->unk5C, &score->unk5E);
}

// cc: PSYQ_4
void _SsSndSetDecres(short sep_access_num, short seq_num, short vol, long v_time)
{
    unsigned short voll;   // current left volume
    unsigned short volr;   // current right volume

    _SsVmGetSeqVol(sep_access_num | (seq_num << 8), (short*)&voll, (short*)&volr);
    if (voll < vol)
    {
        vol = voll;
    }
    else if (volr < vol)
    {
        vol = volr;
    }
    _SsSndSetVolData(sep_access_num, seq_num, vol, v_time);
    _ss_score[sep_access_num][seq_num].flags |= 0x20;
    _ss_score[sep_access_num][seq_num].flags &= ~0x10;
}

// cc: PSYQ_4
void _SsSndSetVol(short sep_access_num, short seq_num, short voll, short volr)
{
    struct SeqStruct* score = &_ss_score[sep_access_num][seq_num];

    if (score->flags != 1)
    {
        score->voll = voll;
        score->volr = volr;
    }
    else
    {
        _SsVmSetSeqVol(sep_access_num | (seq_num << 8), voll, volr, 1);
    }
}

// cc: PSYQ_4
char _SsVmAlloc(void)
{
    unsigned char count;
    unsigned short age;
    unsigned short envx;
    unsigned char i;
    unsigned char channel;
    unsigned char victim;
    unsigned short prior;

    channel = 99;
    envx = -1;
    count = 0;
    age = 0;
    prior = _svm_cur.tone_prior;
    victim = 99;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        if (_svm_voice[i].unk1b == 0 && _svm_voice[i].unk6 == 0)
        {
            channel = i;
            break;
        }
        if (_svm_voice[i].unk18 < prior)
        {
            prior = _svm_voice[i].unk18;
            victim = i;
            envx = _svm_voice[i].unk6;
            age = _svm_voice[i].unk2;
            count = 1;
        }
        else if (_svm_voice[i].unk18 == prior)
        {
            count++;
            if (_svm_voice[i].unk6 < envx)
            {
                age = _svm_voice[i].unk2;
                envx = _svm_voice[i].unk6;
                victim = i;
            }
            else if (_svm_voice[i].unk6 == envx)
            {
                if (age < _svm_voice[i].unk2)
                {
                    age = _svm_voice[i].unk2;
                    victim = i;
                }
            }
        }
    }
    if (channel == 99)
    {
        if (count == 0)
        {
            channel = _SsVmMaxVoice;
        }
        else
        {
            channel = victim;
        }
    }
    if (channel < _SsVmMaxVoice)
    {
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            _svm_voice[i].unk2++;
        }
        _svm_voice[channel].unk2 = 0;
        _svm_voice[channel].unk18 = _svm_cur.tone_prior;
        if (_svm_voice[channel].unk1b == 2)
        {
            SpuSetNoiseVoice(0, 0xFFFFFF);
        }
    }
    _svm_voice[channel].auto_pan = 0;
    return channel;
}

// cc: PSYQ_4
void _SsVmDoAllocate(void)
{
    int i;

    _svm_cur.voiceOffset = _svm_cur.voice * 8;
    _svm_cur.field_0x1E = _svm_cur.tone + (_svm_cur.field_7_fake_program << 4);
    _svm_voice[_svm_cur.voice].unk6 = 0x7FFF;
    for (i = 0; i < 16; i++)
    {
        _svm_envx_hist[i] &= ~(1 << _svm_cur.voice);
    }
    // sample start address: halfword at +12 (odd VAG index) or +14 (even) of 16-byte _svm_pg record (vag - 1) / 2
    if ((int)(_svm_cur.tone_vag_idx & 1) >= 1)
    {
        _svm_sreg_buf[_svm_cur.voiceOffset + 3] = *(unsigned short*)((char*)_svm_pg + ((_svm_cur.tone_vag_idx - 1) / 2) * 16 + 12);
        _svm_sreg_dirty[_svm_cur.voice] |= 8;
    }
    else
    {
        _svm_sreg_buf[_svm_cur.voiceOffset + 3] = *(unsigned short*)((char*)_svm_pg + ((_svm_cur.tone_vag_idx - 1) / 2) * 16 + 14);
        _svm_sreg_dirty[_svm_cur.voice] |= 8;
    }
    _svm_sreg_buf[_svm_cur.voiceOffset + 4] = *(unsigned short*)((char*)_svm_tn + (_svm_cur.field_7_fake_program * 16 + _svm_cur.tone) * 32 + 16);
    _svm_sreg_buf[_svm_cur.voiceOffset + 5] = *(unsigned short*)((char*)_svm_tn + (_svm_cur.field_7_fake_program * 16 + _svm_cur.tone) * 32 + 18) + _svm_damper;
    _svm_sreg_dirty[_svm_cur.voice] |= 0x30;
}

// cc: PSYQ_4
void _SsVmFlush(void)
{
    SpuVoiceAttr attr;
    int i;
    unsigned long all;

    _svm_envx_ptr = (_svm_envx_ptr + 1) & 0xF;
    _svm_envx_hist[_svm_envx_ptr] = 0;
    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        SpuGetVoiceEnvelope(i, &_svm_voice[i].unk6);
        if (_svm_voice[i].unk6 == 0)
        {
            _svm_envx_hist[_svm_envx_ptr] |= 1 << i;
        }
    }
    if (_svm_auto_kof_mode == 0)
    {
        all = -1;
        for (i = 0; i < 15; i++)
        {
            all &= _svm_envx_hist[i];
        }
        for (i = 0; i < _SsVmMaxVoice; i++)
        {
            if (all & (1 << i))
            {
                if (_svm_voice[i].unk1b == 2)
                {
                    SpuSetNoiseVoice(0, 0xFFFFFF);
                }
                _svm_voice[i].unk1b = 0;
            }
        }
    }
    _svm_okon1 &= ~_svm_okof1;
    _svm_okon2 &= ~_svm_okof2;
    for (i = 0; i < NUM_VOICES; i++)
    {
        if (_svm_voice[i].auto_vol)
        {
            _autovol(i);
        }
        if (_svm_voice[i].auto_pan)
        {
            _autopan(i);
        }
    }
    for (i = 0; i < NUM_VOICES; i++)
    {
        attr.mask = 0;
        attr.voice = 1 << i;
        if (_svm_sreg_dirty[i] & 1)
        {
            attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
            attr.volume.left = _svm_sreg_buf[i * 8 + 0];
            attr.volume.right = _svm_sreg_buf[i * 8 + 1];
        }
        if (_svm_sreg_dirty[i] & 4)
        {
            attr.mask |= SPU_VOICE_PITCH;
            attr.pitch = _svm_sreg_buf[i * 8 + 2];
        }
        if (_svm_sreg_dirty[i] & 8)
        {
            attr.mask |= SPU_VOICE_WDSA;
            attr.addr = (unsigned short)_svm_sreg_buf[i * 8 + 3] << 3;
        }
        if (_svm_sreg_dirty[i] & 0x10)
        {
            attr.mask |= SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
            attr.adsr1 = _svm_sreg_buf[i * 8 + 4];
            attr.adsr2 = _svm_sreg_buf[i * 8 + 5];
        }
        if (attr.mask)
        {
            sub_8007F478(&attr);
        }
        _svm_sreg_dirty[i] = 0;
    }
    SpuSetKey(0, ((_svm_okof2 & 0xFF) << 16) | _svm_okof1);
    SpuSetKey(1, ((_svm_okon2 & 0xFF) << 16) | _svm_okon1);
    SpuSetReverbVoice(8, ((_svm_orev2 & 0xFF) << 16) | _svm_orev1);
    _svm_okof1 = 0;
    _svm_okof2 = 0;
    _svm_okon1 = 0;
    _svm_okon2 = 0;
}

// cc: PSYQ_4
int _SsVmKeyOff(short seq_sep_no, short vabId, short prog, unsigned short note)
{
    unsigned char voice;
    int count;

    count = 0;
    for (voice = 0; voice < _SsVmMaxVoice; voice++)
    {
        if (_svm_voice[voice].note == note && _svm_voice[voice].prog == prog &&
            _svm_voice[voice].unke == seq_sep_no && _svm_voice[voice].vabId == vabId)
            {
            if (_svm_voice[voice].unk0 == 0xFF)
            {
                sub_80083638(voice);
            }
            else
            {
                _svm_cur.voice = voice;
                _SsVmKeyOffNow(0);
            }
            count++;
        }
    }
    return count;
}

// cc: PSYQ_4
void _SsVmKeyOffNow(int mode)
{
    int bitsUpper;
    int bitsLower;
    unsigned short voice;

    voice = _svm_cur.voice;
    if (voice < 16)
    {
        bitsLower = 1 << voice;
        bitsUpper = 0;
    }
    else
    {
        bitsLower = 0;
        bitsUpper = 1 << (voice - 16);
    }
    _svm_voice[voice].unk1b = 0;
    _svm_voice[voice].unk04 = 0;
    _svm_voice[voice].unk0 = 0;
    _svm_okof1 |= bitsLower;
    _svm_okof2 |= bitsUpper;
    _svm_okon1 &= ~_svm_okof1;
    _svm_okon2 &= ~_svm_okof2;
}

// cc: PSYQ_4
int _SsVmKeyOn(short seq_sep_no, short vabId, short prog, unsigned short note,
    unsigned short voll, unsigned short volr)
{
    struct SeqStruct* score = &_ss_score[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    unsigned char vagIdx[0x80];
    unsigned char toneIdx[0x80];
    unsigned char i;
    int bits;
    int tone;
    unsigned char vagCount;

    bits = 0;
    if (_SsVmVSetUp(vabId, prog))
        return -1;
    _svm_cur.seq_sep_no = seq_sep_no;
    _svm_cur.note = note;
    _svm_cur.fine = 0;
    if (seq_sep_no == 0x21)
    {
        _svm_cur.volume = voll;
    }
    else
    {
        _svm_cur.volume = (voll * score->vol[score->unk17]) / 0x7F; /* unk17: channel index */
    }
    _svm_cur.pan = volr;
    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.prog_tones = _svm_pg[prog].tones;
    if (_svm_cur.field_7_fake_program >= _svm_vh->ps)
        return -1;
    if (voll == 0)
    {
        bits = _SsVmKeyOff(seq_sep_no, vabId, prog, note);
    }
    else
    {
        vagCount = _SsVmSelectToneAndVag(toneIdx, vagIdx);
        for (i = 0; i < vagCount; i++)
        {
            _svm_cur.tone_vag_idx = vagIdx[i];
            _svm_cur.tone = toneIdx[i];
            tone = _svm_cur.tone + _svm_cur.field_7_fake_program * 16;
            _svm_cur.tone_prior = _svm_tn[tone].prior;
            _svm_cur.tone_vol = _svm_tn[tone].vol;
            _svm_cur.tone_pan = _svm_tn[tone].pan;
            _svm_cur.tone_center = _svm_tn[tone].center;
            _svm_cur.tone_shift = _svm_tn[tone].shift;
            _svm_cur.tone_mode = _svm_tn[tone].mode;
            _svm_cur.tone_min = _svm_tn[tone].min;
            _svm_cur.tone_max = _svm_tn[tone].max;
            _svm_cur.voice = _SsVmAlloc(0);
            if (_svm_cur.voice < _SsVmMaxVoice)
            {
                _svm_voice[_svm_cur.voice].unk1b = 1;
                _svm_voice[_svm_cur.voice].unk2 = 0;
                _svm_voice[_svm_cur.voice].unke = seq_sep_no;
                _svm_voice[_svm_cur.voice].vabId = _svm_cur.vabId;
                _svm_voice[_svm_cur.voice].unk10 = _svm_cur.field_7_fake_program;
                _svm_voice[_svm_cur.voice].prog = prog;
                if (seq_sep_no != 0x21)
                {
                    _svm_voice[_svm_cur.voice].unk8 = voll;
                    _svm_voice[_svm_cur.voice].unkc = score->unk17;
                }
                _svm_voice[_svm_cur.voice].unka = volr;
                _svm_voice[_svm_cur.voice].tone = _svm_cur.tone;
                _svm_voice[_svm_cur.voice].note = note;
                _svm_voice[_svm_cur.voice].unk18 = _svm_cur.tone_prior;
                _svm_voice[_svm_cur.voice].unk0 = _svm_cur.tone_vag_idx;
                _SsVmDoAllocate();
                if (_svm_cur.tone_vag_idx == 0xFF)
                {
                    vmNoiseOn(_svm_cur.voice);
                }
                else
                {
                    _SsVmKeyOnNow(vagCount, note2pitch());
                }
                bits |= 1 << _svm_cur.voice;
            }
            else
            {
                bits = -1;
            }
        }
    }
    return bits;
}

// cc: PSYQ_4
short _SsVmPBVoice(short voice, short seq_sep_no, short vabId, short prog, unsigned short pbend)
{
    short amount;
    unsigned short tone;
    unsigned short fine;
    unsigned short base;
    unsigned short note;

    amount = pbend - 0x40;
    if (_svm_voice[voice].unke == seq_sep_no && _svm_voice[voice].vabId == vabId &&
        _svm_voice[voice].prog == prog)
        {
        tone = _svm_voice[voice].tone + _svm_cur.field_7_fake_program * 16;
        base = _svm_voice[voice].note;
        if (amount > 0)
        {
            note = _svm_voice[voice].note + (amount * _svm_tn[tone].pbmax) / 0x3F;
            fine = ((amount * _svm_tn[tone].pbmax) % 0x3F) * 2;
        }
        else
        {
            note = base;
            if (amount < 0)
            {
                note = (base + (amount * _svm_tn[tone].pbmin) / 0x40) - 1;
                fine = (((amount * _svm_tn[tone].pbmin) % 0x40) * 2) + 0x7F;
            }
            else
            {
                fine = 0;
            }
        }
        _svm_cur.tone = _svm_voice[voice].tone;
        _svm_cur.voice = voice;
        _svm_sreg_buf[voice * 8 + 2] = note2pitch2(note, fine);
        _svm_sreg_dirty[voice] |= 4;
        return 1;
    }
    return 0;
}

// cc: PSYQ_4
int _SsVmPitchBend(short seq_sep_no, short vabId, short prog, short pbend)
{
    short voice;
    int count;

    _SsVmVSetUp(vabId, prog);
    _svm_cur.seq_sep_no = seq_sep_no;
    count = 0;
    for (voice = 0; voice < _SsVmMaxVoice; voice++)
    {
        count += _SsVmPBVoice(voice, seq_sep_no, vabId, prog, pbend);
    }
    return count;
}

// cc: PSYQ_4
void _SsVmSeKeyOff(short vabId, short prog, unsigned short note)
{
    _SsVmKeyOff(0x21, vabId, prog, note);
}

// cc: PSYQ_4
void _SsVmSeKeyOn(short vabId, short prog, unsigned short note, int pitch,
    unsigned short voll, unsigned short volr)
{
    unsigned short pan;
    unsigned short vol;

    if (voll == volr)
    {
        pan = 0x40;
        vol = voll;
    }
    else if (volr < voll)
    {
        vol = voll;
        pan = (volr * 0x40) / voll;
    }
    else
    {
        vol = volr;
        pan = 0x7F - (voll * 0x40) / volr;
    }
    _SsVmKeyOn(0x21, vabId, prog, note, vol, pan);
}
