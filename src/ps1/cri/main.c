/* main: PS1 CRI functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void sfx_all_off(void) {
    SfxVoiceMask = 0;
    audio_hold_voices(0);
    audio_voices_all_off();
}

// cc: MASPSX
void sfx_bank_close(sfx_machine_bank_info *arg0) {
    vab_map_sfx(arg0->id, 1);
    audio_bank_close((s16)arg0->id);
    mal_free(arg0->head, &MainHeap);
    arg0->head = NULL;
    arg0->id = -1;
}

// cc: MASPSX
void sfx_bank_load(file *arg0) {
    if (SfxBankCount < 6) {
        machine_load_sfx(arg0, &SfxBanks[SfxBankCount]);
        SfxBankCount++;
    }
}

// cc: MASPSX
void sfx_banks_close(void) {
    sfx_machine_bank_info *slot;
    s32 new_var;
    s8 *p;
    s32 i;

    for (;;) {
        s32 n = new_var = SfxBankCount;
        if (n == 0) {
            break;
        }
        n--;
        slot = &SfxBanks[n];
        SfxBankCount = n;
        vab_map_sfx(slot->id, 1);
        audio_bank_close(slot->id);
        mal_free(slot->head, &MainHeap);
        slot->head = NULL;
        slot->id = -1;
    }
    p = SfxTable[0];
    for (i = 0; i < 2001; i++) {
        p[0] = -1;
        p[1] = -1;
        p += 2;
    }
}

// cc: MASPSX
void sfx_change_pitch(PitchVoice *arg0, s32 arg1) {
    PitchInfo *info = arg0->info;

    audio_voice_pitch(arg0->voice, info->note, ((s32)(info->fine << 24)) >> 28, 0x3C, 0,
                    (s32)(arg1 << 9) >> 16, arg1 & 0x7F);
}

// cc: MASPSX
void sfx_delete_all(void) {
    _sfx_handler *next;
    _sfx_handler *v;

    v = SfxVoicePool.active;
    for (;;) {
        if (v == NULL) {
            return;
        }
        next = v->next;
        if (v->owner != NULL) {
            *v->owner = 0;
        }
        sfx_key_off(&v->slot);
        if (v->next != NULL) {
            v->next->prev = v->prev;
        }
        if (v->prev != NULL) {
            v->prev->next = v->next;
        } else {
            SfxVoicePool.active = v->next;
        }
        v->next = SfxVoicePool.free;
        SfxVoicePool.free = v;
        v = next;
    }
}

// cc: MASPSX
s32 sfx_distance_volume(VECTOR *v, s32 *range) {
    s32 d[3];
    s32 r;

    if (v->vx < 0) {
        v->vx = -v->vx;
    }
    v->vx -= range[0];
    if (v->vx < 0) {
        v->vx = 0;
    }
    d[0] = (v->vx << 12) / (range[3] - range[0]);
    if (v->vy < 0) {
        v->vy = -v->vy;
    }
    v->vy -= range[1];
    if (v->vy < 0) {
        v->vy = 0;
    }
    d[1] = (v->vy << 12) / (range[4] - range[1]);
    if (v->vz < 0) {
        v->vz = -v->vz;
    }
    v->vz -= range[2];
    if (v->vz < 0) {
        v->vz = 0;
    }
    d[2] = (v->vz << 12) / (range[5] - range[2]);
    r = 0x1000 - (int_sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) >> 6);
    if (r < 0) {
        r = 0;
    }
    if (r > 0x1000) {
        r = 0x1000;
    }
    return r;
}

// cc: MASPSX
void sfx_key_off(s32 *voice) {
    if (*voice != -1) {
        audio_voice_off(*voice);
        SfxVoiceMask &= ~SfxVoiceBits[*voice];
        audio_hold_voices(SfxVoiceMask);
        *voice = -1;
    }
}

// cc: MASPSX
s32 sfx_key_on(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 vol = heard_sfx() * 0x7F;
    s8 *sfx = SfxTable[arg1];
    s16 v;

    v = audio_note_on(sfx[0], (s32)(((u8 *)sfx)[1] << 24) >> 28, ((u8 *)sfx)[1] & 0xF, (s32)(arg2 << 9) >> 16,
                  arg2 & 0x7F, (arg3 * vol) / 409600, (arg4 * vol) / 409600);
    arg0[0] = v;
    ((PitchVoice *)arg0)->info = (PitchInfo *)sfx;
    if (v != -1) {
        SfxVoiceMask |= SfxVoiceBits[v];
        audio_hold_voices(SfxVoiceMask);
    }
    return v;
}

// cc: MASPSX
S16Pair sfx_pan(s32 x, s32 v) {
    S16Pair r;
    s32 lo = 0;
    s32 hi = 0x200;

    if (x < lo) {
        r.a = v;
    } else if (x > hi) {
        r.a = 0;
    } else {
        s32 d = 0x40000;
        r.a = ((d - x * x) * v) / d;
    }
    if (0x200 - lo < x) {
        r.b = v;
    } else if (x < 0x200 - hi) {
        r.b = 0;
    } else {
        r.b = ((hi * hi - (0x200 - x) * (0x200 - x)) * v) / (hi * hi - lo);
    }
    return r;
}

// cc: MASPSX
void sfx_pause_all(void) {
    _sfx_handler *voice;

    voice = SfxVoicePool.active;
    if (voice != NULL) {
        do {
            voice->flags |= 2;
            voice = voice->next;
        } while (voice != NULL);
    }
}

// cc: MASPSX
S16Pair sfx_position_volume(VECTOR *pos) {
    S16Pair sxy;
    S16Pair ret;
    S16Pair tmp;
    s32 vol;

    ViewProject(pos, (s32 *)&sxy);
    vol = ViewVolumeXY(pos, &MainCamera, (s32 *)&ret);
    if (heard_stereo() != 0) {
        vol *= 0x1450;
        vol /= 4096;
        if (vol > 0x1000) {
            vol = 0x1000;
        }
        tmp = PanVolume(sxy.a, vol);
        ret = tmp;
    } else {
        ret.a = vol;
        ret.b = vol;
    }
    return ret;
}

// cc: MASPSX
void sfx_reset(void) {
    sfx_table_clear();
    sfx_voices_init();
}

// cc: MASPSX
void sfx_resume_all(void) {
    _sfx_handler *voice;

    voice = SfxVoicePool.active;
    if (voice != NULL) {
        do {
            voice->flags |= 4;
            voice = voice->next;
        } while (voice != NULL);
    }
}

// cc: MASPSX
void sfx_set_pitch(_sfx_handler *voice, s32 arg1) {
    if (voice != NULL) {
        voice->pitch = arg1;
        voice->flags |= 1;
    }
}

// cc: MASPSX
void sfx_set_voice_volume(s16 *arg0, s32 arg1, s32 arg2) {
    s32 vol = heard_sfx() * 0x7F;

    audio_voice_volume(*arg0, (arg1 * vol) / 409600, (arg2 * vol) / 409600);
}

// cc: MASPSX
void sfx_table_clear(void) {
    s8 *p;
    s32 i;

    SfxBankCount = 0;
    p = SfxTable[0];
    for (i = 0; i < 2001; i++) {
        p[0] = -1;
        p[1] = -1;
        p += 2;
    }
}

// cc: MASPSX
void sfx_table_init(void) {
    s8 *p;
    s32 i;

    p = SfxTable[0];
    for (i = 0; i < 2001; i++) {
        p[0] = -1;
        p[1] = -1;
        p += 2;
    }
    SfxBankCount = 0;
    VabLoading = NULL;
    SfxBankLoading = NULL;
    SfxVoiceMask = 0;
    sfx_all_off();
}

// cc: MASPSX
void sfx_table_reset(void) {
    s8 *p;
    s32 i;

    p = SfxTable[0];
    for (i = 0; i < 2001; i++) {
        p[0] = -1;
        p[1] = -1;
        p += 2;
    }
}

// cc: MASPSX
void sfx_update_all(void) {
    _sfx_handler *next;
    _sfx_handler *voice;

    vab_transfer_poll();
    voice = SfxVoicePool.active;
    if (voice != NULL) {
        do {
            next = voice->next;
            if (sfx_update_voice(voice) != 1) {
                StopSfx(voice);
            }
            voice = next;
        } while (voice != NULL);
    }
}

// cc: MASPSX
s32 sfx_update_voice(_sfx_handler *voice) {
    S16Pair vol;
    S16Pair tmp;
    S16Pair tmp2;
    s32 f;
    SLONG_XYZ *pos = voice->pos;
    s32 *slot = &voice->slot;

    if (voice->voice != -1) {
        if (AudioVoiceStates[voice->slot] != 1) {
            return 0;
        }
        f = voice->flags & 0xE;
        voice->flags &= ~8;
        if (pos != NULL) {
            f |= 8;
            tmp = sfx_position_volume((VECTOR *)pos);
            vol = tmp;
        } else {
            u16 t = voice->volume;
            vol.b = t;
            vol.a = t;
        }
        if (f & 2) {
            if (f & 4) {
                voice->flags &= ~6;
            } else {
                vol.b = 0;
                vol.a = 0;
            }
        }
        voice->flags &= ~4;
        if (f != 0) {
            sfx_set_voice_volume((s16 *)slot, vol.a, vol.b);
        }
        if (voice->flags & 1) {
            sfx_change_pitch((PitchVoice *)slot, voice->pitch);
            voice->flags &= ~1;
        }
    } else {
        if (pos != NULL) {
            tmp2 = sfx_position_volume((VECTOR *)pos);
            vol = tmp2;
        } else {
            u16 t = voice->volume;
            vol.b = t;
            vol.a = t;
        }
        voice->voice = sfx_key_on(&voice->slot, voice->id, voice->pitch, vol.a, vol.b);
    }
    return voice->voice != -1;
}

// cc: MASPSX
_sfx_handler *sfx_voice_alloc(void) {
    _sfx_handler *v;
    _sfx_handler *r;

    v = SfxVoicePool.free;
    if (v == NULL) {
        return NULL;
    }
    SfxVoicePool.free = v->next;
    v->next = SfxVoicePool.active;
    v->prev = NULL;
    if (SfxVoicePool.active != NULL) {
        SfxVoicePool.active->prev = v;
    }
    r = v;
    r->owner = NULL;
    r->voice = -1;
    r->slot = -1;
    return r;
}

// cc: MASPSX
void sfx_voice_free(_sfx_handler *voice) {
    if (voice->next != NULL) {
        voice->next->prev = voice->prev;
    }
    if (voice->prev != NULL) {
        voice->prev->next = voice->next;
    } else {
        SfxVoicePool.active = voice->next;
    }
    voice->next = SfxVoicePool.free;
    SfxVoicePool.free = voice;
}

// cc: MASPSX
void sfx_voices_init(void) {
    _sfx_handler *v;
    s32 i;

    v = SfxVoicePool.voices;
    for (i = 22; i >= 0; i--) {
        v->next = v + 1;
        v++;
    }
    v->next = NULL;
    SfxVoicePool.active = NULL;
    SfxVoicePool.free = SfxVoicePool.voices;
    sfx_table_init();
}
