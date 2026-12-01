/* lain_snd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
void SpuGetCommonAttr(SpuCommonAttr *attr)
{
    LSpu_Lock();
    attr->mvol.left = (short)(g_lspu.mvol_l & 0x7FFF);
    attr->mvol.right = (short)(g_lspu.mvol_r & 0x7FFF);
    attr->mvolmode.left = attr->mvolmode.right = 0;
    attr->mvolx.left = attr->mvol.left;
    attr->mvolx.right = attr->mvol.right;
    attr->cd.volume.left = g_lspu.cd_vol_l;
    attr->cd.volume.right = g_lspu.cd_vol_r;
    attr->cd.reverb = g_lspu.cd_reverb;
    attr->cd.mix = g_lspu.cd_mix;
    attr->ext.volume.left = attr->ext.volume.right = 0;
    attr->ext.reverb = attr->ext.mix = 0;
    LSpu_Unlock();
}

// cc: ASPSX
void SpuGetCommonCDMix(int *cd_mix) { *cd_mix = g_lspu.cd_mix ? SPU_ON : SPU_OFF; }

// cc: ASPSX
void SpuGetCommonCDReverb(int *cd_reverb) { *cd_reverb = g_lspu.cd_reverb ? SPU_ON : SPU_OFF; }

// cc: ASPSX
void SpuGetCommonMasterVolumeAttr(short *l, short *r, short *ml, short *mr) { SpuGetCommonMasterVolume(l, r); *ml = *mr = 0; }

// cc: ASPSX
void SpuGetCommonMasterVolumeX(short *l, short *r) { SpuGetCommonMasterVolume(l, r); }

// cc: ASPSX
int SpuGetIRQ(void)
{
    return g_lspu.irq_enabled ? SPU_ON : SPU_OFF;
}

// cc: ASPSX
unsigned int SpuGetIRQAddr(void)
{
    return g_lspu.irq_addr;
}

// cc: ASPSX
int SpuGetMute(void)
{
    return g_lspu.mute ? SPU_ON : SPU_OFF;
}

// cc: ASPSX
int SpuGetNoiseClock(void) { return s_noise_clock; }

// cc: ASPSX
unsigned int SpuGetPitchLFOVoice(void) { return s_lfo_voices; }

// cc: ASPSX
void SpuGetReverbModeDelayTime(int *delay) { *delay = g_lspu.reverb_delay; }

// cc: ASPSX
void SpuGetReverbModeDepth(short *l, short *r) { *l = g_lspu.reverb_depth_l; *r = g_lspu.reverb_depth_r; }

// cc: ASPSX
void SpuGetReverbModeFeedback(int *feedback) { *feedback = g_lspu.reverb_feedback; }

// cc: ASPSX
int SpuGetTransferMode(void)
{
    return s_transfer_mode;
}

// cc: ASPSX
unsigned int SpuGetTransferStartAddr(void)
{
    return g_lspu.transfer_addr;
}

// cc: ASPSX
void SpuGetVoiceADSR(int vNum, unsigned short *AR, unsigned short *DR,
                     unsigned short *SR, unsigned short *RR, unsigned short *SL)
{
    SpuVoiceAttr a;
    SpuNGetVoiceAttr(vNum, &a);
    *AR = a.ar; *DR = a.dr; *SR = a.sr; *RR = a.rr; *SL = a.sl;
}

// cc: ASPSX
void SpuGetVoiceADSRAttr(int vNum, unsigned short *AR, unsigned short *DR,
                         unsigned short *SR, unsigned short *RR, unsigned short *SL,
                         int *ARmode, int *SRmode, int *RRmode)
{
    SpuVoiceAttr a;
    SpuNGetVoiceAttr(vNum, &a);
    *AR = a.ar; *DR = a.dr; *SR = a.sr; *RR = a.rr; *SL = a.sl;
    *ARmode = a.a_mode; *SRmode = a.s_mode; *RRmode = a.r_mode;
}

// cc: ASPSX
void SpuGetVoiceAR(int vNum, unsigned short *AR) { *AR = (g_lspu.v[vNum].adsr1 >> 8) & 0x7F; }

// cc: ASPSX
void SpuGetVoiceARAttr(int vNum, unsigned short *AR, int *ARmode)
{
    SpuVoiceAttr a;
    SpuNGetVoiceAttr(vNum, &a);
    *AR = a.ar;
    *ARmode = a.a_mode;
}

// cc: ASPSX
void SpuGetVoiceDR(int vNum, unsigned short *DR) { *DR = (g_lspu.v[vNum].adsr1 >> 4) & 0x0F; }

// cc: ASPSX
void SpuGetVoiceLoopStartAddr(int vNum, unsigned int *lsa) { *lsa = g_lspu.v[vNum].repeat; }

// cc: ASPSX
void SpuGetVoiceNote(int vNum, unsigned short *note) { *note = s_note[vNum]; }

// cc: ASPSX
void SpuGetVoiceRR(int vNum, unsigned short *RR) { *RR = g_lspu.v[vNum].adsr2 & 0x1F; }

// cc: ASPSX
void SpuGetVoiceRRAttr(int vNum, unsigned short *RR, int *RRmode)
{
    SpuVoiceAttr a;
    SpuNGetVoiceAttr(vNum, &a);
    *RR = a.rr;
    *RRmode = a.r_mode;
}

// cc: ASPSX
void SpuGetVoiceSL(int vNum, unsigned short *SL) { *SL = g_lspu.v[vNum].adsr1 & 0x0F; }

// cc: ASPSX
void SpuGetVoiceSR(int vNum, unsigned short *SR) { *SR = (g_lspu.v[vNum].adsr2 >> 6) & 0x7F; }

// cc: ASPSX
void SpuGetVoiceSRAttr(int vNum, unsigned short *SR, int *SRmode)
{
    SpuVoiceAttr a;
    SpuNGetVoiceAttr(vNum, &a);
    *SR = a.sr;
    *SRmode = a.s_mode;
}

// cc: ASPSX
void SpuGetVoiceSampleNote(int vNum, unsigned short *sampleNote) { *sampleNote = s_sample_note[vNum]; }

// cc: ASPSX
void SpuGetVoiceStartAddr(int vNum, unsigned int *startAddr) { *startAddr = g_lspu.v[vNum].start; }

// cc: ASPSX
void SpuGetVoiceVolumeAttr(int vNum, short *volL, short *volR, short *volModeL, short *volModeR)
{
    SpuGetVoiceVolume(vNum, volL, volR);
    *volModeL = *volModeR = 0;
}

// cc: ASPSX
void SpuGetVoiceVolumeX(int vNum, short *volXL, short *volXR)
{
    SpuVoiceAttr a;
    SpuNGetVoiceAttr(vNum, &a);
    *volXL = a.volumex.left;
    *volXR = a.volumex.right;
}

// cc: ASPSX
void SpuInitHot(void)
{
    if (!s_initialised)
        SpuInit();
}

// cc: ASPSX
void SpuLSetVoiceAttr(int num, SpuLVoiceAttr *argList)
{
    int i;
    for (i = 0; i < num; i++)
        SpuNSetVoiceAttr(argList[i].voiceNum, &argList[i].attr);
}

// cc: ASPSX
void SpuNSetVoiceAttr(int vNum, SpuVoiceAttr *arg)
{
    if (vNum < 0 || vNum >= LSPU_NUM_VOICES)
        return;
    LSpu_Lock();
    set_voice(vNum, arg);
    LSpu_Unlock();
}

// cc: ASPSX
int SpuRSetVoiceAttr(int min_, int max_, SpuVoiceAttr *arg)
{
    int i;
    if (min_ < 0) min_ = 0;
    if (max_ >= LSPU_NUM_VOICES) max_ = LSPU_NUM_VOICES - 1;
    LSpu_Lock();
    for (i = min_; i <= max_; i++)
        if (arg->voice & (1u << i))
            set_voice(i, arg);
    LSpu_Unlock();
    return SPU_SUCCESS;
}

// cc: ASPSX
void SpuSetCommonMasterVolumeAttr(short mvol_left, short mvol_right, short mvolmode_left, short mvolmode_right)
{
    LSpu_Lock();
    g_lspu.mvol_l = encode_vol(mvol_left, mvolmode_left, 1);
    g_lspu.mvol_r = encode_vol(mvol_right, mvolmode_right, 1);
    LSpu_Unlock();
}

// cc: ASPSX
void SpuSetEnv(SpuEnv *env)
{
    (void)env;
}

// cc: ASPSX
void SpuSetVoiceADSR(int vNum, unsigned short AR, unsigned short DR,
                     unsigned short SR, unsigned short RR, unsigned short SL)
{
    SpuVoiceAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.voice = SPU_VOICECH(vNum);
    attr.mask = SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SR |
                SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    attr.ar = AR; attr.dr = DR; attr.sr = SR; attr.rr = RR; attr.sl = SL;
    SpuSetVoiceAttr(&attr);
}

// cc: ASPSX
void SpuSetVoiceARAttr(int vNum, unsigned short AR, int ARmode)
{
    SpuVoiceAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.voice = SPU_VOICECH(vNum);
    attr.mask = SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_AMODE;
    attr.ar = AR;
    attr.a_mode = ARmode;
    SpuSetVoiceAttr(&attr);
}

// cc: ASPSX
void SpuSetVoiceLoopStartAddr(int vNum, unsigned int lsa) { VOICE_SETTER(SPU_VOICE_LSAX, loop_addr, lsa); }

// cc: ASPSX
void SpuSetVoiceNote(int vNum, unsigned short note) { VOICE_SETTER(SPU_VOICE_NOTE, note, note); }

// cc: ASPSX
void SpuSetVoiceRRAttr(int vNum, unsigned short RR, int RRmode)
{
    SpuVoiceAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.voice = SPU_VOICECH(vNum);
    attr.mask = SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_RMODE;
    attr.rr = RR;
    attr.r_mode = RRmode;
    SpuSetVoiceAttr(&attr);
}

// cc: ASPSX
void SpuSetVoiceSRAttr(int vNum, unsigned short SR, int SRmode)
{
    SpuVoiceAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.voice = SPU_VOICECH(vNum);
    attr.mask = SPU_VOICE_ADSR_SR | SPU_VOICE_ADSR_SMODE;
    attr.sr = SR;
    attr.s_mode = SRmode;
    SpuSetVoiceAttr(&attr);
}

// cc: ASPSX
void SpuSetVoiceSampleNote(int vNum, unsigned short sampleNote) { VOICE_SETTER(SPU_VOICE_SAMPLE_NOTE, sample_note, sampleNote); }

// cc: ASPSX
void SsGetMVol(short *voll, short *volr)
{
    *voll = g_snd.mvol_l;
    *volr = g_snd.mvol_r;
}

// cc: ASPSX
void SsSeqSetNext(short acc1, short acc2)
{
    SndSeq *s;
    LSpu_Lock();
    s = get_seq(acc1);
    if (s)
        s->next = acc2;
    LSpu_Unlock();
}
