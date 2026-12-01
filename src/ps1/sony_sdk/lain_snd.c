/* lain_snd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
int SpuClearReverbWorkArea(int mode)
{
    (void)mode;
    LSpu_Lock();
    LSpu_ReverbClear();
    LSpu_Unlock();
    return SPU_SUCCESS;
}

// cc: ASPSX
unsigned int SpuFlush(unsigned int ev)
{
    (void)ev;
    return 0;
}

// cc: ASPSX
void SpuFree(unsigned int addr)
{
    int i;
    LSpu_Lock();
    for (i = 0; i < s_nblk; i++) {
        if (s_blk[i].addr == addr) {
            for (; i < s_nblk - 1; i++)
                s_blk[i] = s_blk[i + 1];
            s_nblk--;
            break;
        }
    }
    LSpu_Unlock();
}

// cc: ASPSX
void SpuGetAllKeysStatus(char *status)
{
    int i;
    LSpu_Lock();
    for (i = 0; i < LSPU_NUM_VOICES; i++)
        status[i] = (char)key_status(i);
    LSpu_Unlock();
}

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
void SpuGetCommonCDVolume(short *l, short *r) { *l = g_lspu.cd_vol_l; *r = g_lspu.cd_vol_r; }

// cc: ASPSX
void SpuGetCommonMasterVolume(short *l, short *r) { *l = (short)(g_lspu.mvol_l & 0x7FFF); *r = (short)(g_lspu.mvol_r & 0x7FFF); }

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
int SpuGetKeyStatus(unsigned int voice_bit)
{
    int i, r = SPU_ERROR;
    LSpu_Lock();
    for (i = 0; i < LSPU_NUM_VOICES; i++) {
        if (voice_bit & (1u << i)) {
            r = key_status(i);
            break;
        }
    }
    LSpu_Unlock();
    return r;
}

// cc: ASPSX
int SpuGetMute(void)
{
    return g_lspu.mute ? SPU_ON : SPU_OFF;
}

// cc: ASPSX
int SpuGetNoiseClock(void) { return s_noise_clock; }

// cc: ASPSX
unsigned int SpuGetNoiseVoice(void) { return s_noise_voices; }

// cc: ASPSX
unsigned int SpuGetPitchLFOVoice(void) { return s_lfo_voices; }

// cc: ASPSX
int SpuGetReverb(void)
{
    return g_lspu.reverb_on ? SPU_ON : SPU_OFF;
}

// cc: ASPSX
void SpuGetReverbModeDelayTime(int *delay) { *delay = g_lspu.reverb_delay; }

// cc: ASPSX
void SpuGetReverbModeDepth(short *l, short *r) { *l = g_lspu.reverb_depth_l; *r = g_lspu.reverb_depth_r; }

// cc: ASPSX
void SpuGetReverbModeFeedback(int *feedback) { *feedback = g_lspu.reverb_feedback; }

// cc: ASPSX
void SpuGetReverbModeParam(SpuReverbAttr *attr)
{
    attr->mode = g_lspu.reverb_mode;
    attr->depth.left = g_lspu.reverb_depth_l;
    attr->depth.right = g_lspu.reverb_depth_r;
    attr->delay = g_lspu.reverb_delay;
    attr->feedback = g_lspu.reverb_feedback;
}

// cc: ASPSX
unsigned int SpuGetReverbVoice(void)
{
    return g_lspu.reverb_voices;
}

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
void SpuGetVoiceAttr(SpuVoiceAttr *arg)
{
    int i;
    LSpu_Lock();
    for (i = 0; i < LSPU_NUM_VOICES; i++) {
        if (arg->voice & (1u << i)) {
            get_voice(i, arg);
            break;
        }
    }
    LSpu_Unlock();
}

// cc: ASPSX
void SpuGetVoiceDR(int vNum, unsigned short *DR) { *DR = (g_lspu.v[vNum].adsr1 >> 4) & 0x0F; }

// cc: ASPSX
void SpuGetVoiceEnvelope(int vNum, short *envx)
{
    *envx = (short)g_lspu.v[vNum].env_level;
}

// cc: ASPSX
void SpuGetVoiceEnvelopeAttr(int vNum, int *keyStat, short *envx)
{
    LSpu_Lock();
    *keyStat = key_status(vNum);
    *envx = (short)g_lspu.v[vNum].env_level;
    LSpu_Unlock();
}

// cc: ASPSX
void SpuGetVoiceLoopStartAddr(int vNum, unsigned int *lsa) { *lsa = g_lspu.v[vNum].repeat; }

// cc: ASPSX
void SpuGetVoiceNote(int vNum, unsigned short *note) { *note = s_note[vNum]; }

// cc: ASPSX
void SpuGetVoicePitch(int vNum, unsigned short *pitch) { *pitch = g_lspu.v[vNum].pitch; }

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
void SpuGetVoiceVolume(int vNum, short *volL, short *volR)
{
    *volL = (short)(g_lspu.v[vNum].vol_l & 0x7FFF);
    *volR = (short)(g_lspu.v[vNum].vol_r & 0x7FFF);
}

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
int SpuInitMalloc(int num, char *top)
{
    (void)top;
    LSpu_Lock();
    LSpu_MallocInit(num);
    LSpu_Unlock();
    return s_maxblk;
}

// cc: ASPSX
int SpuIsReverbWorkAreaReserved(int on_off)
{
    (void)on_off;
    return g_lspu.reverb_reserved ? SPU_ON : SPU_OFF;
}

// cc: ASPSX
int SpuIsTransferCompleted(int flag)
{
    (void)flag;
    return 1;
}

// cc: ASPSX
void SpuLSetVoiceAttr(int num, SpuLVoiceAttr *argList)
{
    int i;
    for (i = 0; i < num; i++)
        SpuNSetVoiceAttr(argList[i].voiceNum, &argList[i].attr);
}

// cc: ASPSX
int SpuMalloc(int size)
{
    uint32_t need, pos, limit;
    int i, r = -1;

    if (size <= 0)
        return -1;
    need = ((uint32_t)size + 15u) & ~15u;

    LSpu_Lock();
    limit = malloc_limit();
    pos = LSPU_MALLOC_BASE;
    for (i = 0; i <= s_nblk; i++) {
        uint32_t end = i < s_nblk ? s_blk[i].addr : limit;
        if (end >= pos && end - pos >= need) {
            r = malloc_insert(pos, need);
            break;
        }
        if (i < s_nblk)
            pos = s_blk[i].addr + s_blk[i].size;
    }
    LSpu_Unlock();
    return r;
}

// cc: ASPSX
int SpuMallocWithStartAddr(unsigned int addr, int size)
{
    uint32_t need, a = addr & ~15u;
    int i, r = -1;

    if (size <= 0 || a < LSPU_MALLOC_BASE)
        return -1;
    need = ((uint32_t)size + 15u) & ~15u;

    LSpu_Lock();
    if (a + need <= malloc_limit()) {
        for (i = 0; i < s_nblk; i++) {
            if (a < s_blk[i].addr + s_blk[i].size && s_blk[i].addr < a + need)
                break;
        }
        if (i == s_nblk)
            r = malloc_insert(a, need);
    }
    LSpu_Unlock();
    return r;
}

// cc: ASPSX
void SpuNGetVoiceAttr(int vNum, SpuVoiceAttr *arg)
{
    if (vNum < 0 || vNum >= LSPU_NUM_VOICES)
        return;
    LSpu_Lock();
    get_voice(vNum, arg);
    LSpu_Unlock();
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
void SpuQuit(void)
{
    LSpu_CloseOutput();
    LSpu_Lock();
    LSpu_KeyOff(0xFFFFFF);
    LSpu_Unlock();
    s_initialised = 0;
}

// cc: ASPSX
int SpuRGetAllKeysStatus(int min_, int max_, char *status)
{
    int i;
    if (min_ < 0) min_ = 0;
    if (max_ >= LSPU_NUM_VOICES) max_ = LSPU_NUM_VOICES - 1;
    LSpu_Lock();
    for (i = min_; i <= max_; i++)
        status[i - min_] = (char)key_status(i);
    LSpu_Unlock();
    return SPU_SUCCESS;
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
unsigned int SpuRead(unsigned char *addr, unsigned int size)
{
    return do_write(addr, size, 0);
}

// cc: ASPSX
int SpuReadDecodedData(SpuDecodedData *d_data, int flag)
{
    int half;
    LSpu_Lock();
    if (flag == SPU_CDONLY)
        memcpy(d_data, &g_lspu.ram[0x000], 0x800);
    else if (flag == SPU_VOICEONLY)
        memcpy((uint8_t *)d_data + 0x800, &g_lspu.ram[0x800], 0x800);
    else
        memcpy(d_data, &g_lspu.ram[0x000], 0x1000);
    half = g_lspu.capture_pos >= LSPU_CAPTURE_LEN / 2 ? SPU_DECODED_SECONDHALF : SPU_DECODED_FIRSTHALF;
    LSpu_Unlock();

    if (g_lspu_transfer_cb)
        g_lspu_transfer_cb();
    return half;
}

// cc: ASPSX
int SpuReserveReverbWorkArea(int on_off)
{
    if (on_off == SPU_ON || on_off == SPU_OFF)
        g_lspu.reverb_reserved = on_off == SPU_ON;
    return g_lspu.reverb_reserved ? SPU_ON : SPU_OFF;
}

// cc: ASPSX
void SpuSetCommonAttr(SpuCommonAttr *attr)
{
    unsigned m = attr->mask;
    if (m == 0)
        m = 0xFFFFFFFFu;
    LSpu_Lock();
    if (m & SPU_COMMON_MVOLL)
        g_lspu.mvol_l = encode_vol(attr->mvol.left, attr->mvolmode.left, m & SPU_COMMON_MVOLMODEL);
    if (m & SPU_COMMON_MVOLR)
        g_lspu.mvol_r = encode_vol(attr->mvol.right, attr->mvolmode.right, m & SPU_COMMON_MVOLMODER);
    if (m & SPU_COMMON_CDVOLL)
        g_lspu.cd_vol_l = attr->cd.volume.left;
    if (m & SPU_COMMON_CDVOLR)
        g_lspu.cd_vol_r = attr->cd.volume.right;
    if (m & SPU_COMMON_CDREV)
        g_lspu.cd_reverb = attr->cd.reverb != 0;
    if (m & SPU_COMMON_CDMIX)
        g_lspu.cd_mix = attr->cd.mix != 0;
    LSpu_Unlock();
}

// cc: ASPSX
void SpuSetCommonCDMix(int cd_mix) { LSpu_Lock(); g_lspu.cd_mix = cd_mix == SPU_ON; LSpu_Unlock(); }

// cc: ASPSX
void SpuSetCommonCDReverb(int cd_reverb) { LSpu_Lock(); g_lspu.cd_reverb = cd_reverb == SPU_ON; LSpu_Unlock(); }

// cc: ASPSX
void SpuSetCommonCDVolume(short cd_left, short cd_right) { LSpu_Lock(); g_lspu.cd_vol_l = cd_left; g_lspu.cd_vol_r = cd_right; LSpu_Unlock(); }

// cc: ASPSX
void SpuSetCommonMasterVolume(short mvol_left, short mvol_right)
{
    LSpu_Lock();
    g_lspu.mvol_l = (uint16_t)mvol_left & 0x7FFF;
    g_lspu.mvol_r = (uint16_t)mvol_right & 0x7FFF;
    LSpu_Unlock();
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
int SpuSetIRQ(int on_off)
{
    LSpu_Lock();
    switch (on_off) {
    case SPU_OFF:
        g_lspu.irq_enabled = 0;
        g_lspu.irq_fired = 0;
        break;
    case SPU_ON:
        if (!g_lspu.irq_enabled)
            g_lspu.irq_fired = 0;
        g_lspu.irq_enabled = 1;
        break;
    case SPU_RESET:
        g_lspu.irq_fired = 0;
        g_lspu.irq_enabled = 1;
        break;
    default:
        break;
    }
    LSpu_Unlock();
    return on_off;
}

// cc: ASPSX
unsigned int SpuSetIRQAddr(unsigned int addr)
{
    if (addr > LSPU_RAM_SIZE - 8)
        return 0;
    LSpu_Lock();
    g_lspu.irq_addr = addr & 0x7FFF8;
    LSpu_Unlock();
    return addr;
}

// cc: ASPSX
SpuIRQCallbackProc SpuSetIRQCallback(SpuIRQCallbackProc func)
{
    SpuIRQCallbackProc old = g_lspu_irq_cb;
    g_lspu_irq_cb = func;
    return old;
}

// cc: ASPSX
void SpuSetKey(int on_off, unsigned int voice_bit)
{
    LSpu_Lock();
    if (on_off == SPU_ON || on_off == SPU_ON_ENV_OFF)
        LSpu_KeyOn(voice_bit & 0xFFFFFF);
    else
        LSpu_KeyOff(voice_bit & 0xFFFFFF);
    LSpu_Unlock();
}

// cc: ASPSX
void SpuSetKeyOnWithAttr(SpuVoiceAttr *attr)
{
    LSpu_Lock();
    SpuSetVoiceAttr(attr);
    LSpu_KeyOn(attr->voice & 0xFFFFFF);
    LSpu_Unlock();
}

// cc: ASPSX
int SpuSetMute(int on_off)
{
    LSpu_Lock();
    g_lspu.mute = on_off == SPU_ON;
    LSpu_Unlock();
    return on_off;
}

// cc: ASPSX
int SpuSetNoiseClock(int n_clock) { s_noise_clock = n_clock & 0x3F; return s_noise_clock; }

// cc: ASPSX
unsigned int SpuSetNoiseVoice(int on_off, unsigned int voice_bit)
{
    if (on_off == SPU_ON) s_noise_voices |= voice_bit;
    else if (on_off == SPU_OFF) s_noise_voices &= ~voice_bit;
    else if (on_off == SPU_BIT) s_noise_voices = voice_bit;
    return s_noise_voices;
}

// cc: ASPSX
unsigned int SpuSetPitchLFOVoice(int on_off, unsigned int voice_bit)
{
    if (on_off == SPU_ON) s_lfo_voices |= voice_bit;
    else if (on_off == SPU_OFF) s_lfo_voices &= ~voice_bit;
    else if (on_off == SPU_BIT) s_lfo_voices = voice_bit;
    return s_lfo_voices;
}

// cc: ASPSX
int SpuSetReverb(int on_off)
{
    LSpu_Lock();
    if (on_off == SPU_ON || on_off == SPU_OFF)
        g_lspu.reverb_on = on_off == SPU_ON;
    LSpu_Unlock();
    return g_lspu.reverb_on ? SPU_ON : SPU_OFF;
}

// cc: ASPSX
int SpuSetReverbDepth(SpuReverbAttr *attr)
{
    unsigned m = attr->mask;
    if (m == 0)
        m = SPU_REV_DEPTHL | SPU_REV_DEPTHR;
    LSpu_Lock();
    if (m & SPU_REV_DEPTHL) g_lspu.reverb_depth_l = attr->depth.left;
    if (m & SPU_REV_DEPTHR) g_lspu.reverb_depth_r = attr->depth.right;
    LSpu_Unlock();
    return SPU_SUCCESS;
}

// cc: ASPSX
void SpuSetReverbModeDelayTime(int delay)
{
    LSpu_Lock();
    g_lspu.reverb_delay = delay;
    LSpu_ReverbConfigure();
    LSpu_Unlock();
}

// cc: ASPSX
void SpuSetReverbModeDepth(short depth_left, short depth_right)
{
    LSpu_Lock();
    g_lspu.reverb_depth_l = depth_left;
    g_lspu.reverb_depth_r = depth_right;
    LSpu_Unlock();
}

// cc: ASPSX
void SpuSetReverbModeFeedback(int feedback)
{
    LSpu_Lock();
    g_lspu.reverb_feedback = feedback;
    LSpu_ReverbConfigure();
    LSpu_Unlock();
}

// cc: ASPSX
int SpuSetReverbModeParam(SpuReverbAttr *attr)
{
    unsigned m = attr->mask;
    if (m == 0)
        m = 0xFFFFFFFFu;
    LSpu_Lock();
    if (m & SPU_REV_MODE) {
        int mode = attr->mode & ~SPU_REV_MODE_CLEAR_WA;
        if (mode < 0 || mode >= SPU_REV_MODE_MAX) {
            LSpu_Unlock();
            return SPU_ERROR;
        }
        if (mode != g_lspu.reverb_mode || (attr->mode & SPU_REV_MODE_CLEAR_WA))
            LSpu_ReverbClear();
        g_lspu.reverb_mode = mode;
        /* a mode change silences the wet output until depth is set again */
        if (!(m & (SPU_REV_DEPTHL | SPU_REV_DEPTHR)))
            g_lspu.reverb_depth_l = g_lspu.reverb_depth_r = 0;
    }
    if (m & SPU_REV_DEPTHL) g_lspu.reverb_depth_l = attr->depth.left;
    if (m & SPU_REV_DEPTHR) g_lspu.reverb_depth_r = attr->depth.right;
    if (m & SPU_REV_DELAYTIME) g_lspu.reverb_delay = attr->delay;
    if (m & SPU_REV_FEEDBACK) g_lspu.reverb_feedback = attr->feedback;
    LSpu_ReverbConfigure();
    LSpu_Unlock();
    return SPU_SUCCESS;
}

// cc: ASPSX
int SpuSetReverbModeType(int mode)
{
    SpuReverbAttr a;
    memset(&a, 0, sizeof(a));
    a.mask = SPU_REV_MODE;
    a.mode = mode;
    return SpuSetReverbModeParam(&a);
}

// cc: ASPSX
unsigned int SpuSetReverbVoice(int on_off, unsigned int voice_bit)
{
    LSpu_Lock();
    if (on_off == SPU_ON) g_lspu.reverb_voices |= voice_bit & 0xFFFFFF;
    else if (on_off == SPU_OFF) g_lspu.reverb_voices &= ~voice_bit;
    else if (on_off == SPU_BIT) g_lspu.reverb_voices = voice_bit & 0xFFFFFF;
    LSpu_Unlock();
    return g_lspu.reverb_voices;
}

// cc: ASPSX
SpuTransferCallbackProc SpuSetTransferCallback(SpuTransferCallbackProc func)
{
    SpuTransferCallbackProc old = g_lspu_transfer_cb;
    g_lspu_transfer_cb = func;
    return old;
}

// cc: ASPSX
int SpuSetTransferMode(int mode)
{
    s_transfer_mode = mode == SPU_TRANSFER_BY_DMA ? SPU_TRANSFER_BY_DMA : SPU_TRANSFER_BY_IO;
    return s_transfer_mode;
}

// cc: ASPSX
unsigned int SpuSetTransferStartAddr(unsigned int addr)
{
    if (addr > LSPU_RAM_SIZE - 8)
        return 0;
    LSpu_Lock();
    g_lspu.transfer_addr = addr & ~7u;
    LSpu_Unlock();
    return addr;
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
void SpuSetVoiceADSRAttr(int vNum, unsigned short AR, unsigned short DR,
                         unsigned short SR, unsigned short RR, unsigned short SL,
                         int ARmode, int SRmode, int RRmode)
{
    SpuVoiceAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.voice = SPU_VOICECH(vNum);
    attr.mask = SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SR |
                SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL |
                SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE;
    attr.ar = AR; attr.dr = DR; attr.sr = SR; attr.rr = RR; attr.sl = SL;
    attr.a_mode = ARmode; attr.s_mode = SRmode; attr.r_mode = RRmode;
    SpuSetVoiceAttr(&attr);
}

// cc: ASPSX
void SpuSetVoiceAR(int vNum, unsigned short AR) { VOICE_SETTER(SPU_VOICE_ADSR_AR, ar, AR); }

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
void SpuSetVoiceAttr(SpuVoiceAttr *arg)
{
    int i;
    LSpu_Lock();
    for (i = 0; i < LSPU_NUM_VOICES; i++)
        if (arg->voice & (1u << i))
            set_voice(i, arg);
    LSpu_Unlock();
}

// cc: ASPSX
void SpuSetVoiceDR(int vNum, unsigned short DR) { VOICE_SETTER(SPU_VOICE_ADSR_DR, dr, DR); }

// cc: ASPSX
void SpuSetVoiceLoopStartAddr(int vNum, unsigned int lsa) { VOICE_SETTER(SPU_VOICE_LSAX, loop_addr, lsa); }

// cc: ASPSX
void SpuSetVoiceNote(int vNum, unsigned short note) { VOICE_SETTER(SPU_VOICE_NOTE, note, note); }

// cc: ASPSX
void SpuSetVoicePitch(int vNum, unsigned short pitch) { VOICE_SETTER(SPU_VOICE_PITCH, pitch, pitch); }

// cc: ASPSX
void SpuSetVoiceRR(int vNum, unsigned short RR) { VOICE_SETTER(SPU_VOICE_ADSR_RR, rr, RR); }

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
void SpuSetVoiceSL(int vNum, unsigned short SL) { VOICE_SETTER(SPU_VOICE_ADSR_SL, sl, SL); }

// cc: ASPSX
void SpuSetVoiceSR(int vNum, unsigned short SR) { VOICE_SETTER(SPU_VOICE_ADSR_SR, sr, SR); }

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
void SpuSetVoiceStartAddr(int vNum, unsigned int startAddr) { VOICE_SETTER(SPU_VOICE_WDSA, addr, startAddr); }

// cc: ASPSX
void SpuSetVoiceVolume(int vNum, short volL, short volR)
{
    SpuVoiceAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.voice = SPU_VOICECH(vNum);
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    attr.volume.left = volL;
    attr.volume.right = volR;
    SpuSetVoiceAttr(&attr);
}

// cc: ASPSX
void SpuSetVoiceVolumeAttr(int vNum, short volL, short volR, short volModeL, short volModeR)
{
    SpuVoiceAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.voice = SPU_VOICECH(vNum);
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_VOLMODEL | SPU_VOICE_VOLMODER;
    attr.volume.left = volL;
    attr.volume.right = volR;
    attr.volmode.left = volModeL;
    attr.volmode.right = volModeR;
    SpuSetVoiceAttr(&attr);
}

// cc: ASPSX
void SpuStart(void)
{
    LSpu_OpenOutput();
}

// cc: ASPSX
unsigned int SpuWrite(unsigned char *addr, unsigned int size)
{
    return do_write(addr, size, 0);
}

// cc: ASPSX
unsigned int SpuWrite0(unsigned int size)
{
    return do_write(NULL, size, 0);
}

// cc: ASPSX
unsigned int SpuWritePartly(unsigned char *addr, unsigned int size)
{
    return do_write(addr, size, 1);
}

// cc: ASPSX
void SsEnd(void)
{
    LSpu_SetTickHook(NULL, 0);
    LSpu_Lock();
    g_snd.started = 0;
    LSpu_Unlock();
}

// cc: ASPSX
void SsGetMVol(short *voll, short *volr)
{
    *voll = g_snd.mvol_l;
    *volr = g_snd.mvol_r;
}

// cc: ASPSX
void SsInit(void)
{
    LSpu_SetTickHook(NULL, 0);
    SpuInit();
    LSpu_Lock();
    reset_state();
    g_snd.init = 1;
    LSpu_MallocInit(64);
    /* main volume full, CD input mixed at full volume */
    g_lspu.mvol_l = g_lspu.mvol_r = 0x3FFF;
    g_lspu.cd_vol_l = g_lspu.cd_vol_r = 0x3FFF;
    g_lspu.cd_mix = 1;
    g_lspu.reverb_reserved = 1;
    LSpu_Unlock();
}

// cc: ASPSX
void SsInitHot(void)
{
    SsInit();
}

// cc: ASPSX
short SsIsEos(short acc, short seq_num)
{
    SndSeq *s;
    (void)seq_num;
    s = get_seq(acc);
    return s && s->state == SEQ_PLAYING ? 1 : 0;
}

// cc: ASPSX
short SsPitchFromNote(short note, short fine, unsigned char center, unsigned char shift)
{
    return (short)Snd_Pitch(note, fine, center, shift);
}

// cc: ASPSX
void SsQuit(void)
{
    int i;
    SsEnd();
    LSpu_Lock();
    for (i = 0; i < g_snd.reserved; i++)
        Snd_KeyOffVoice(i);
    LSpu_Unlock();
    SpuQuit();
}

// cc: ASPSX
void SsSeqCalledTbyT(void)
{
    LSpu_Lock();
    Snd_SeqTick();
    LSpu_Unlock();
}

// cc: ASPSX
void SsSeqClose(short acc)
{
    SndSeq *s;
    LSpu_Lock();
    s = get_seq(acc);
    if (s) {
        seq_stop_internal(s, acc);
        s->used = 0;
    }
    LSpu_Unlock();
}

// cc: ASPSX
void SsSeqGetVol(short acc, short *voll, short *volr)
{
    SndSeq *s = get_seq(acc);
    *voll = s ? (short)s->voll : 0;
    *volr = s ? (short)s->volr : 0;
}

// cc: ASPSX
short SsSeqOpen(unsigned char *addr, short vab_id)
{
    int i;
    SndSeq *s;

    if (!addr || addr[0] != 'p' || addr[1] != 'Q' || addr[2] != 'E' || addr[3] != 'S')
        return -1;

    LSpu_Lock();
    for (i = 0; i < g_snd.seq_max && g_snd.seq[i].used; i++)
        ;
    if (i >= g_snd.seq_max) {
        LSpu_Unlock();
        return -1;
    }
    s = &g_snd.seq[i];
    memset(s, 0, sizeof(*s));
    s->used = 1;
    s->vab = vab_id;
    s->data = addr;
    s->resolution = (addr[8] << 8) | addr[9];
    if (s->resolution <= 0)
        s->resolution = 480;
    s->tempo0 = ((uint32_t)addr[10] << 16) | (addr[11] << 8) | addr[12];
    if (!s->tempo0)
        s->tempo0 = 500000;
    s->start = addr + 15;
    s->voll = s->volr = 127;
    s->next = -1;
    s->state = SEQ_STOPPED;
    seq_rewind(s);
    LSpu_Unlock();
    return (short)i;
}

// cc: ASPSX
void SsSeqPause(short acc)
{
    SndSeq *s;
    LSpu_Lock();
    s = get_seq(acc);
    if (s && s->state == SEQ_PLAYING) {
        all_notes_off(acc, -1);
        s->state = SEQ_PAUSED;
    }
    LSpu_Unlock();
}

// cc: ASPSX
void SsSeqPlay(short acc, char play_mode, short l_count)
{
    SndSeq *s;
    LSpu_Lock();
    s = get_seq(acc);
    if (s) {
        if (s->state == SEQ_STOPPED)
            start_play(s, l_count);
        else
            s->l_count = l_count;
        s->state = play_mode == SSPLAY_PLAY ? SEQ_PLAYING : SEQ_PAUSED;
    }
    LSpu_Unlock();
}

// cc: ASPSX
void SsSeqReplay(short acc)
{
    SndSeq *s;
    LSpu_Lock();
    s = get_seq(acc);
    if (s && s->state == SEQ_PAUSED)
        s->state = SEQ_PLAYING;
    LSpu_Unlock();
}

// cc: ASPSX
void SsSeqSetCrescendo(short acc, short vol, int v_time)
{
    set_fade(acc, vol, v_time);
}

// cc: ASPSX
void SsSeqSetDecrescendo(short acc, short vol, int v_time)
{
    set_fade(acc, -vol, v_time);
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

// cc: ASPSX
void SsSeqSetVol(short acc, short voll, short volr)
{
    SndSeq *s;
    LSpu_Lock();
    s = get_seq(acc);
    if (s) {
        s->voll = voll < 0 ? 0 : (voll > 127 ? 127 : voll);
        s->volr = volr < 0 ? 0 : (volr > 127 ? 127 : volr);
        s->fade_ticks = 0;
        update_owner_volume(acc, -1);
    }
    LSpu_Unlock();
}

// cc: ASPSX
void SsSeqStop(short acc)
{
    SndSeq *s;
    LSpu_Lock();
    s = get_seq(acc);
    if (s) {
        seq_stop_internal(s, acc);
        s->fade_ticks = 0;
    }
    LSpu_Unlock();
}

// cc: ASPSX
void SsSetMVol(short voll, short volr)
{
    if (voll < 0) voll = 0;
    if (voll > 127) voll = 127;
    if (volr < 0) volr = 0;
    if (volr > 127) volr = 127;
    LSpu_Lock();
    g_snd.mvol_l = voll;
    g_snd.mvol_r = volr;
    g_lspu.mvol_l = (uint16_t)(voll * 0x3FFF / 127);
    g_lspu.mvol_r = (uint16_t)(volr * 0x3FFF / 127);
    LSpu_Unlock();
}

// cc: ASPSX
char SsSetReservedVoice(char voices)
{
    LSpu_Lock();
    if (voices >= 1 && voices <= LSPU_NUM_VOICES)
        g_snd.reserved = voices;
    LSpu_Unlock();
    return (char)g_snd.reserved;
}

// cc: ASPSX
void SsSetSerialAttr(char s_num, char attr, char mode)
{
    if (s_num != SS_SERIAL_A)
        return;
    LSpu_Lock();
    if (attr == SS_MIX)
        g_lspu.cd_mix = mode == SS_SON;
    else if (attr == SS_REV)
        g_lspu.cd_reverb = mode == SS_SON;
    LSpu_Unlock();
}

// cc: ASPSX
void SsSetTableSize(char *table, short s_max, short t_max)
{
    (void)table;
    (void)t_max;
    LSpu_Lock();
    g_snd.seq_max = s_max > 0 && s_max < SS_MAX_SEQ ? s_max : SS_MAX_SEQ;
    LSpu_Unlock();
}

// cc: ASPSX
int SsSetTickMode(int tick_mode)
{
    LSpu_Lock();
    g_snd.tick_mode = tick_mode;
    g_snd.tick_hz = tick_hz_for(tick_mode);
    if (g_snd.started)
        LSpu_SetTickHook(auto_tick() ? Snd_SeqTick : NULL, g_snd.tick_hz);
    LSpu_Unlock();
    return tick_mode;
}

// cc: ASPSX
void SsStart(void)
{
    LSpu_Lock();
    g_snd.started = 1;
    LSpu_SetTickHook(auto_tick() ? Snd_SeqTick : NULL, g_snd.tick_hz);
    LSpu_Unlock();
}

// cc: ASPSX
void SsStart2(void)
{
    SsStart();
}

// cc: ASPSX
void SsUtAllKeyOff(short mode)
{
    int i;
    (void)mode;
    LSpu_Lock();
    for (i = 0; i < g_snd.reserved; i++)
        Snd_KeyOffVoice(i);
    LSpu_Unlock();
}

// cc: ASPSX
short SsUtChangePitch(short voice, short vab_id, short prog, short old_note, short old_fine,
                      short new_note, short new_fine)
{
    (void)vab_id; (void)prog; (void)old_note; (void)old_fine;
    if (voice < 0 || voice >= LSPU_NUM_VOICES)
        return -1;
    LSpu_Lock();
    g_snd.voice[voice].note = new_note;
    g_snd.voice[voice].fine = new_fine;
    Snd_UpdateVoicePitch(voice);
    LSpu_Unlock();
    return 0;
}

// cc: ASPSX
short SsUtGetReverbType(void)
{
    return (short)g_snd.rev_type;
}

// cc: ASPSX
short SsUtGetVVol(short voice, short *voll, short *volr)
{
    if (voice < 0 || voice >= LSPU_NUM_VOICES)
        return -1;
    *voll = (short)((g_lspu.v[voice].vol_l & 0x3FFF) * 127 / 0x3FFF);
    *volr = (short)((g_lspu.v[voice].vol_r & 0x3FFF) * 127 / 0x3FFF);
    return 0;
}

// cc: ASPSX
short SsUtKeyOff(short voice, short vab_id, short prog, short tone, short note)
{
    (void)vab_id; (void)prog; (void)tone; (void)note;
    if (voice < 0 || voice >= LSPU_NUM_VOICES)
        return -1;
    LSpu_Lock();
    Snd_KeyOffVoice(voice);
    LSpu_Unlock();
    return 0;
}

// cc: ASPSX
short SsUtKeyOffV(short voice)
{
    if (voice < 0 || voice >= LSPU_NUM_VOICES)
        return -1;
    LSpu_Lock();
    Snd_KeyOffVoice(voice);
    LSpu_Unlock();
    return 0;
}

// cc: ASPSX
short SsUtKeyOn(short vab_id, short prog, short tone, short note, short fine, short voll, short volr)
{
    int v;
    short r = -1;
    LSpu_Lock();
    if (ut_valid(vab_id, prog, tone)) {
        const VagAtr *t = Snd_Tone(&g_snd.vab[vab_id], prog, tone);
        v = Snd_AllocVoice(t->prior);
        if (v >= 0)
            r = ut_start(v, vab_id, prog, tone, note, fine, voll, volr);
    }
    LSpu_Unlock();
    return r;
}

// cc: ASPSX
short SsUtKeyOnV(short voice, short vab_id, short prog, short tone, short note, short fine,
                 short voll, short volr)
{
    short r = -1;
    if (voice < 0 || voice >= LSPU_NUM_VOICES)
        return -1;
    LSpu_Lock();
    if (ut_valid(vab_id, prog, tone))
        r = ut_start(voice, vab_id, prog, tone, note, fine, voll, volr);
    LSpu_Unlock();
    return r;
}

// cc: ASPSX
void SsUtReverbOff(void)
{
    SpuSetReverb(SPU_OFF);
}

// cc: ASPSX
void SsUtReverbOn(void)
{
    SpuSetReverb(SPU_ON);
}

// cc: ASPSX
void SsUtSetReverbDelay(short delay)
{
    SpuSetReverbModeDelayTime(delay);
}

// cc: ASPSX
void SsUtSetReverbDepth(short ldepth, short rdepth)
{
    SpuReverbAttr a;
    if (ldepth < 0) ldepth = 0;
    if (ldepth > 127) ldepth = 127;
    if (rdepth < 0) rdepth = 0;
    if (rdepth > 127) rdepth = 127;
    memset(&a, 0, sizeof(a));
    a.mask = SPU_REV_DEPTHL | SPU_REV_DEPTHR;
    a.depth.left = (short)(ldepth * 0x7FFF / 127);
    a.depth.right = (short)(rdepth * 0x7FFF / 127);
    SpuSetReverbDepth(&a);
}

// cc: ASPSX
void SsUtSetReverbFeedback(short feedback)
{
    SpuSetReverbModeFeedback(feedback);
}

// cc: ASPSX
short SsUtSetReverbType(short type)
{
    SpuReverbAttr a;
    if (type < 0 || type >= SPU_REV_MODE_MAX)
        return -1;
    memset(&a, 0, sizeof(a));
    a.mask = SPU_REV_MODE;
    a.mode = type;
    SpuSetReverbModeParam(&a);
    SpuReserveReverbWorkArea(SPU_ON);
    g_snd.rev_type = type;
    return type;
}

// cc: ASPSX
short SsUtSetVVol(short voice, short voll, short volr)
{
    if (voice < 0 || voice >= LSPU_NUM_VOICES)
        return -1;
    LSpu_Lock();
    g_lspu.v[voice].vol_l = (uint16_t)((voll & 0x7F) * 0x3FFF / 127);
    g_lspu.v[voice].vol_r = (uint16_t)((volr & 0x7F) * 0x3FFF / 127);
    LSpu_Unlock();
    return 0;
}

// cc: ASPSX
void SsVabClose(short vab_id)
{
    SndVab *vab;
    int i;
    if (vab_id < 0 || vab_id >= SS_MAX_VAB)
        return;
    LSpu_Lock();
    vab = &g_snd.vab[vab_id];
    if (vab->used) {
        for (i = 0; i < LSPU_NUM_VOICES; i++) {
            if (g_snd.voice[i].owner != SND_OWNER_NONE && g_snd.voice[i].vab == vab_id) {
                LSpu_KeyOff(1u << i);
                g_lspu.v[i].env_phase = LSPU_ENV_OFF;
                g_lspu.v[i].env_level = 0;
                g_snd.voice[i].owner = SND_OWNER_NONE;
            }
        }
        if (vab->spu_base >= 0)
            SpuFree((unsigned int)vab->spu_base);
        free(vab->hdr);
        memset(vab, 0, sizeof(*vab));
    }
    LSpu_Unlock();
}

// cc: ASPSX
short SsVabOpen(unsigned char *addr, short vab_id)
{
    const VabHdr *h = (const VabHdr *)addr;
    short id = SsVabOpenHead(addr, vab_id);
    if (id < 0)
        return id;
    return SsVabTransBody(addr + 0x20 + 0x800 + h->ps * 0x200 + 0x200, id);
}

// cc: ASPSX
short SsVabOpenHead(unsigned char *addr, short vab_id)
{
    const VabHdr *h = (const VabHdr *)addr;
    uint32_t size, total;
    int id, i, blk;
    SndVab *vab;
    const uint16_t *vt;

    if (!addr || (uint32_t)h->form != VAB_MAGIC)
        return -1;
    if (h->ps == 0 || h->ps > 128 || h->vs > 254)
        return -1;

    LSpu_Lock();
    if (vab_id >= 0 && vab_id < SS_MAX_VAB) {
        id = vab_id;
        if (g_snd.vab[id].used) {
            LSpu_Unlock();
            return -1;
        }
    } else {
        for (id = 0; id < SS_MAX_VAB && g_snd.vab[id].used; id++)
            ;
        if (id == SS_MAX_VAB) {
            LSpu_Unlock();
            return -1;
        }
    }

    vab = &g_snd.vab[id];
    memset(vab, 0, sizeof(*vab));
    size = 0x20 + 0x800 + h->ps * 0x200 + 0x200;
    vab->hdr = (uint8_t *)malloc(size);
    if (!vab->hdr) {
        LSpu_Unlock();
        return -1;
    }
    memcpy(vab->hdr, addr, size);
    vab->hdr_size = size;
    vab->ps = h->ps;
    vab->ts = h->ts;
    vab->vs = h->vs;
    vab->mvol = h->mvol;
    vab->pan = h->pan;

    /* programs with tones take the tone blocks in order */
    blk = 0;
    for (i = 0; i < 128; i++) {
        const ProgAtr *p = (const ProgAtr *)(vab->hdr + 0x20 + i * 16);
        if (p->tones > 0 && blk < vab->ps)
            vab->prog_block[i] = blk++;
        else
            vab->prog_block[i] = -1;
    }

    vt = (const uint16_t *)(vab->hdr + 0x820 + vab->ps * 0x200);
    total = 0;
    for (i = 1; i <= vab->vs; i++) {
        vab->vag_size[i] = (uint32_t)vt[i] << 3;
        total += vab->vag_size[i];
    }
    vab->body_size = total;
    vab->spu_base = total ? SpuMalloc((int)total) : -1;
    if (total && vab->spu_base < 0) {
        free(vab->hdr);
        memset(vab, 0, sizeof(*vab));
        LSpu_Unlock();
        return -1;
    }
    total = 0;
    for (i = 1; i <= vab->vs; i++) {
        vab->vag_addr[i] = (uint32_t)vab->spu_base + total;
        total += vab->vag_size[i];
    }
    vab->used = 1;
    LSpu_Unlock();
    return (short)id;
}

// cc: ASPSX
short SsVabTransBody(unsigned char *addr, short vab_id)
{
    SndVab *vab;
    if (vab_id < 0 || vab_id >= SS_MAX_VAB || !addr)
        return -1;
    LSpu_Lock();
    vab = &g_snd.vab[vab_id];
    if (!vab->used) {
        LSpu_Unlock();
        return -1;
    }
    if (vab->body_size)
        LSpu_RamWrite((uint32_t)vab->spu_base, addr, vab->body_size);
    vab->body_loaded = 1;
    LSpu_Unlock();
    LSpu_DispatchCallbacks();
    return vab_id;
}

// cc: ASPSX
short SsVabTransCompleted(short immediate_flag)
{
    (void)immediate_flag;
    return 1;
}
