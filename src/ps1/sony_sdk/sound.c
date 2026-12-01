/* sound: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void CdAudioBeginPlay(int a0) {
    SoundState.action2670 = 1;
    SoundState.playActive26BC = 1;
    if (a0 == 1) SoundState.flag26A0 = a0;
    else SoundState.flag26A0 = 0;
    SoundState.step2678 = 0;
    SoundState.timer26A8 = 0;
    SoundState.reserved26B0 = 0;
    SoundState.request26B4 = 0;
    if (SoundState.state269C == 2) CdAudioSetVolume(SoundState.volume26CE);
    else CdAudioFade(SoundState.targetVol26C0.halves.value, 0);
    CdAudioSetVolumeRaw(0);
}

// cc: MASPSX
int CdAudioFilterPending(void) {
    if (SoundState.phase2674 != 0 || SoundState.step2678 != 0) return 1;
    return SoundState.flag2680;
}

// cc: MASPSX
void CdAudioFindStreamFile(void) {
    struct {
        u8 unused[8];
        u8 b[8];
        CdlFILE c;
    } L;
    SoundState.streamBanks[0].table = AUDIO_STREAM_TABLE_UNAVAILABLE;
    SoundState.streamBanks[1].table = AUDIO_STREAM_TABLE_UNAVAILABLE;
    if (CdControlB(1, 0, L.b) != 0) {
        u32 v = L.b[0];
        if ((v & 0x10) == 0) {
            if ((v & 1) == 0) {
                CdSearchFile(&L.c, R4StrPath);
                SoundState.streamBanks[0].sector = CdPosToInt(L.c.pos) & 0xFFFFFF;
                SoundState.streamBanks[0].table = (u8 *)CdAudioTrackTable;
            }
        }
    }
}

// cc: MASPSX
void CdAudioInit(void) {
    SoundState.cdMode2658 = 0xC8;
    CdControlB(0xE, &SoundState.cdMode2658, 0);
    SsSetSerialVol(0, 0x7F, 0x7F);
    CdReadyCallback(CdAudioReadyCallback);
    SoundState.sector2664 = -1;
    SoundState.action2670 = -1;
    SoundState.phase2674 = 0;
    SoundState.step2678 = 0;
    SoundState.state269C = -1;
    SoundState.timer26A8 = 0;
    SoundState.pausedState26B8 = 0;
    SoundState.playActive26BC = 0;
    SoundState.currentVol26C4 = 0;
    SoundState.fadeLength26C6 = 0;
    SoundState.fadeTick26C8 = 0;
    SoundState.fadeTarget26CA = 0;
    CdAudioSetVolume(0x7F);
    SoundState.seqTrack2868 = -1;
    CdPlaybackTrackIndex = 0;
}

// cc: MASPSX
void CdAudioReadyCallback(u8 a0) {
    char *b;
    char *q;
    s32 *s;
    if (a0 == 1) {
        b = (char *)&SoundState;
        s = (s32 *)(b + 0x8000);
        q = b + 0x28C8;
        CdGetSector((u8 *)((s[0x28C8 / 4] << 11) + q), 0x20);
        s[0x28CC / 4] = s[0x28C8 / 4];
        s[0x28C8 / 4] = (s[0x28C8 / 4] + 1) & 0xF;
    }
}

// cc: MASPSX
void CdAudioSelectTrack(int bank, int track) {
    AudioState *state = &SoundState;
    u32 sector;
    u8 *table;
    int filter;
    int offset, end;
    const s32 *timing;
    table = state->streamBanks[bank].table;
    if (table != AUDIO_STREAM_TABLE_UNAVAILABLE) {
        sector = ((AudioStreamEntry *)table)[track].position;
        filter = sector >> 28;
        sector &= 0x0FFFFFFF;
        sector += state->streamBanks[bank].sector;
        CdAudioSetTarget(sector, filter, 0);
        state->end2690 = (((AudioStreamEntry *)state->streamBanks[bank].table)[track].sectors - 2U) * 8;
        PsyqBzero(&state->tick26D0, 0x1C);
        { const s32 *base = RaceOverlayFilePath[0]; timing = base + track * 3; }
        state->reserved26EC = 0;
        state->base26F0 = 0;
        state->reserved26E0 = timing[0];
        state->rate26F4 = timing[1];
        end = state->end2690;
        offset = timing[2];
        state->timer26A8 = 0;
        state->end2690 = end + sector;
        state->offset26E8 = offset;
        state->targetVol26C0.word = StageUnlockMovieIds[track];
        CdAudioSetVolumeRaw(0);
    }
    PsyqSrand(FrameCounter);
}

// cc: MASPSX
void CdAudioSetFilter(int a0) {
    SoundState.filter266C = a0;
    SoundState.action2670 = 6;
    SoundState.step2678 = 0;
}

// cc: MASPSX
void CdAudioSetTarget(int a0, int a1, int a2) {
    SoundState.sector2664 = a0;
    SoundState.filter266C = a1;
    SoundState.phase2674 = 0;
    if (a2 == 0) SoundState.reserved2684 = a0;
    SoundState.action2670 = -1;
    SoundState.step2678 = 0;
    if (SoundState.state269C == 2) CdAudioSetVolume(SoundState.volume26CE);
}
