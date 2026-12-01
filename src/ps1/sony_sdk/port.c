/* port: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-3.6
static int Bcd(int value)
{
    return value / 10 * 16 + value % 10;
}

// cc: psyq-3.6
s32 CdGetToc(void *arg0)
{
    CdlLOC *loc = (CdlLOC *)arg0;
    int k;

    PORT_TRACE(CdGetToc);
    LoadToc();
    for (k = 1; k <= sTracks; k++) {
        CdIntToPos(k == 1 ? sTrackStart[k] : sTrackStart[k] + 150, &loc[k]);
    }
    return sTracks;
}

// cc: psyq-3.6
static int Clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

// cc: psyq-3.6
static MATRIX *Columns(MATRIX *in, MATRIX *out)
{
    s16 col[3][3];
    int j, i;

    for (j = 0; j < 3; j++) {
        PortGteWrite(0, (u16)in->m[0][j] | (u32)(u16)in->m[1][j] << 16);
        PortGteWrite(1, (u32)(s32)in->m[2][j]);
        PortGteCommand(0x4A486012u); /* MVMVA sf=1 RT V0 none */
        for (i = 0; i < 3; i++) {
            col[j][i] = (s16)PortGteRead(9 + i);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out->m[i][j] = col[j][i];
        }
    }
    /* Retail stores m[2][2] with swc2 $11: the pad after it takes IR3's sign. */
    ((s16 *)out)[9] = (s16)(PortGteRead(11) >> 16);
    return out;
}

// cc: psyq-3.6
static int Command(u_char com, u_char *param, u_char *result, int queue)
{
    switch (com) {
    case CdlPlay:
        LoadToc();
        if (param && param[0] && FromBcd(param[0]) <= sTracks) {
            sPosition = sTrackStart[FromBcd(param[0])] + 150;
        }
        sAudioFrame = (u32)sPosition * 588;
        sPlaying = 1;
        break;
    case CdlGetlocP:
        if (result) {
            int sector = sPlaying ? (int)(sAudioFrame / 588) : sPosition;

            result[0] = (u8)Bcd(TrackOf(sector));
            result[1] = 1;
        }
        break;
    case CdlSetloc:
        if (param) {
            sPosition = CdPosToInt((CdlLOC *)param);
        }
        break;
    case CdlSeekL:
    case CdlSeekP:
        if (param) {
            sPosition = CdPosToInt((CdlLOC *)param);
        }
        sPlaying = 0; /* the drive plays or seeks, not both */
        break;
    case CdlReadN:
    case CdlReadS:
        if (param) {
            sPosition = CdPosToInt((CdlLOC *)param);
        }
        sPlaying = 0;
        sStreaming = 1;
        sStreamStarting = 1;
        sSectorHalves = 0;
        break;
    case CdlSetmode:
        if (param) {
            sMode = param[0];
        }
        break;
    case CdlPause:
    case CdlStop:
    case CdlReset:
        if (sPlaying) {
            sPosition = (int)(sAudioFrame / 588); /* a bare CdlPlay resumes here */
        }
        sPlaying = 0;
        sStreaming = 0;
        sSectorReady = 0;
        break;
    }
    if (queue && sPendingCount < PENDING_MAX) {
        sPending[sPendingCount++] = com;
    }
    return 1;
}

// cc: psyq-3.6
static float Cos(float x)
{
    const float pi = 3.14159265358979f;
    float x2, term, sum;
    int i;

    while (x > pi) {
        x -= 2 * pi;
    }
    while (x < -pi) {
        x += 2 * pi;
    }
    x2 = x * x;
    term = 1;
    sum = 1;
    for (i = 1; i < 12; i++) {
        term *= -x2 / ((2 * i - 1) * (2 * i));
        sum += term;
    }
    return sum;
}

// cc: psyq-3.6
static int DecodeBlock(int *out)
{
    float coef[64], row[64];
    int k, n, q, val, x, y, u, v;

    for (k = 0; k < 64; k++) {
        coef[k] = 0;
    }
    do {
        if (sIn >= sInEnd) {
            return 0;
        }
        n = *sIn++;
    } while (n == 0xFE00);
    q = (n >> 10) & 0x3F;
    val = SignExtend10(n) * (q ? kQuant[0] : 2);
    k = 0;
    for (;;) {
        coef[q ? kZagZig[k] : k] = (float)Clamp(val, -0x400, 0x3FF);
        if (sIn >= sInEnd) {
            break;
        }
        n = *sIn++;
        k += ((n >> 10) & 0x3F) + 1;
        if (k > 63) {
            break;
        }
        val = (SignExtend10(n) * kQuant[kZagZig[k]] * q + 4) / 8;
    }
    /* Separable IDCT: rows, then columns. */
    for (v = 0; v < 8; v++) {
        for (x = 0; x < 8; x++) {
            float sum = 0;

            for (u = 0; u < 8; u++) {
                sum += coef[v * 8 + u] * sBasis[x][u];
            }
            row[v * 8 + x] = sum / 2;
        }
    }
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            float sum = 0;

            for (v = 0; v < 8; v++) {
                sum += row[v * 8 + x] * sBasis[y][v];
            }
            sum /= 2;
            out[y * 8 + x] = Clamp((int)(sum < 0 ? sum - 0.5f : sum + 0.5f), -128, 127);
        }
    }
    return 1;
}

// cc: psyq-3.6
static int DecodeMacroblock(u32 *out)
{
    int cr[64], cb[64], y[4][64], i, px, py;
    u16 *out16 = (u16 *)out;
    u8 *out8 = (u8 *)out;

    if (!DecodeBlock(cr) || !DecodeBlock(cb)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (!DecodeBlock(y[i])) {
            return 0;
        }
    }
    for (py = 0; py < 16; py++) {
        for (px = 0; px < 16; px++) {
            int c = (py / 2) * 8 + px / 2;
            int l = y[(py / 8) * 2 + px / 8][(py % 8) * 8 + px % 8];
            float r = 1.402f * cr[c], g = -0.3437f * cb[c] - 0.7143f * cr[c], b = 1.772f * cb[c];
            int R = Clamp(l + (int)r, -128, 127) + 128;
            int G = Clamp(l + (int)g, -128, 127) + 128;
            int B = Clamp(l + (int)b, -128, 127) + 128;

            if (sMode & MODE_24BIT) {
                u8 *p = out8 + (py * 16 + px) * 3;

                p[0] = (u8)R;
                p[1] = (u8)G;
                p[2] = (u8)B;
            } else {
                out16[py * 16 + px] = (u16)(R >> 3 | (G >> 3) << 5 | (B >> 3) << 10 | (sMode & MODE_STP ? 0x8000 : 0));
            }
        }
    }
    return sMode & MODE_24BIT ? 192 : 128;
}

// cc: psyq-3.6
static void Done(u32 cls, int ok)
{
    PortEventDeliver(cls, ok ? EV_IOE : EV_TIMEOUT);
}

// cc: psyq-3.6
static int FindFile(int slot, const char *name)
{
    u8 f[SECTOR];
    int b;

    for (b = 1; b < BLOCKS; b++) {
        if (HostCardRead(slot, (u32)b, f) == 0 && f[0] == FRAME_FIRST && NameEquals((const char *)f + 10, name)) {
            return b;
        }
    }
    return -1;
}

// cc: psyq-3.6
static int Formatted(int slot)
{
    u8 f[SECTOR];

    return HostCardRead(slot, 0, f) == 0 && f[0] == 'M' && f[1] == 'C';
}

// cc: psyq-3.6
static int FromBcd(int value)
{
    return value / 16 * 10 + value % 16;
}

// cc: psyq-3.6
s32 GetGp(void)
{
    PORT_STUB(GetGp);
    return 0;
}

// cc: psyq-3.6
static int LoadSector(void)
{
    if (HostCdReadRaw(sPosition, sSector) != 0) {
        sStreaming = 0;
        return 0;
    }
    sPosition++;
    sSectorOffset = sMode & CdlModeSize1 ? 12 : 24;
    return 1;
}

// cc: psyq-3.6
static void LoadToc(void)
{
    if (sTracks >= 0) {
        return;
    }
    for (sTracks = 0; sTracks < 99; sTracks++) {
        sTrackStart[sTracks + 1] = HostCdTrackStart(sTracks + 1);
        if (sTrackStart[sTracks + 1] < 0) {
            break;
        }
    }
}

// cc: psyq-3.6
static void LoadVertex(int slot, SVECTOR *v)
{
    const u32 *w = (const u32 *)v;

    PortGteWrite(slot * 2, w[0]);
    PortGteWrite(slot * 2 + 1, w[1]);
}

// cc: psyq-3.6
static int Matches(const char *pattern, const char *name)
{
    for (; *pattern && *pattern != '*'; pattern++, name++) {
        if (!*name || (*pattern != '?' && *pattern != *name)) {
            return 0;
        }
    }
    return *pattern == '*' || !*name;
}

// cc: psyq-3.6
static int NameEquals(const char *a, const char *b)
{
    int i;

    for (i = 0; i < 20 && a[i] == b[i]; i++) {
        if (!a[i]) {
            return 1;
        }
    }
    return i == 20;
}

// cc: psyq-3.6
static void Normalise(s32 v[3])
{
    s32 sum, zeros, shift, scaled;
    int i;

    for (i = 0; i < 3; i++) {
        PortGteWrite(9 + i, (u32)v[i]);
    }
    PortGteCommand(0x4AA00428u); /* SQR sf=0 */
    sum = (s32)(PortGteRead(25) + PortGteRead(26) + PortGteRead(27));
    PortGteWrite(30, (u32)sum);
    zeros = (s32)(PortGteRead(31) & ~1u);
    shift = (31 - zeros) >> 1;
    scaled = zeros >= 24 ? (s32)((u32)sum << (zeros - 24)) : sum >> (24 - zeros);
    PortGteWrite(8, (u32)(s32)D_8009DBD4[scaled - 0x40]);
    for (i = 0; i < 3; i++) {
        PortGteWrite(9 + i, (u32)v[i]);
    }
    PortGteCommand(0x4B90003Du); /* GPF sf=0 */
    for (i = 0; i < 3; i++) {
        v[i] = (s32)PortGteRead(25 + i) >> (shift & 31);
    }
}

// cc: psyq-3.6
static u16 NotePitch(int note, int fine, int center, int shift)
{
    s32 d = (note - center) * 128 + fine - shift;
    s32 octave = d >= 0 ? d / 1536 : -((-d + 1535) / 1536);
    s32 rest = d - octave * 1536;
    u32 ratio = kSemitone[rest / 128];
    u32 pitch;

    ratio += (u32)((u64)ratio * (rest % 128) * 451 / 1000000); /* 2^(x/1536) ~ 1 + 0.000451x */
    pitch = octave >= 0 ? (0x1000u * ratio >> 16) << octave : (0x1000u * ratio >> 16) >> -octave;
    return (u16)(pitch > 0x3FFF ? 0x3FFF : pitch);
}

// cc: psyq-3.6
static int ParsePath(const char *path, const char **name)
{
    if (path[0] != 'b' || path[1] != 'u' || (path[2] != '0' && path[2] != '1') || path[3] != '0' || path[4] != ':') {
        return -1;
    }
    *name = path + 5;
    return path[2] - '0';
}

// cc: psyq-3.6
void PopMatrix(void)
{
    u32 *entry;
    int i;

    if (D_8009DD6C <= 0) {
        HostLog("libgte: PopMatrix underflow");
        return;
    }
    D_8009DD6C -= 0x20;
    entry = D_8009DD70 + D_8009DD6C / 4;
    for (i = 0; i < 8; i++) {
        PortGteWriteControl(i, entry[i]);
    }
}

// cc: psyq-3.6
void PortAudioTick(void)
{
    if (sAudioFrames < PORT_SPU_FRAME) {
        Run(PORT_SPU_FRAME - sAudioFrames);
    }
    HostAudioQueue(sAudio, sAudioFrames);
    sAudioFrames = 0;
}

// cc: psyq-3.6
void PortCdAudioMix(s16 *out, int frames)
{
    static s16 buf[2 * 735];
    int done = 0;

    while (sPlaying && done < frames) {
        int chunk = frames - done > 735 ? 735 : frames - done, n, i;

        n = HostCdAudioRead(sAudioFrame, buf, (u32)chunk);
        if (n <= 0) {
            sPlaying = 0; /* past the last track */
            break;
        }
        for (i = 0; i < n; i++) {
            s32 l = buf[i * 2], r = buf[i * 2 + 1];
            s32 left = (l * sAtv[0] + r * sAtv[3]) / 0x80 * sCdVolL / 0x7FFF;
            s32 right = (r * sAtv[2] + l * sAtv[1]) / 0x80 * sCdVolR / 0x7FFF;
            s16 *o = &out[(done + i) * 2];

            o[0] = Saturate(o[0] + left);
            o[1] = Saturate(o[1] + right);
        }
        sAudioFrame += (u32)n;
        done += n;
    }
}

// cc: psyq-3.6
void PortCdSetVolume(int left, int right)
{
    sCdVolL = left;
    sCdVolR = right;
}

// cc: psyq-3.6
void PortCdTick(void)
{
    int i, guard;

    /* Completions, oldest first; a callback may queue the next command. */
    for (guard = 0; sPendingCount && guard < 64; guard++) {
        u_char com = sPending[0];

        for (i = 1; i < sPendingCount; i++) {
            sPending[i - 1] = sPending[i];
        }
        sPendingCount--;
        if (com == CdlReadN || com == CdlReadS) {
            sStreamStarting = 0;
        }
        sResult[0] = 0x02; /* status: motor on */
        if (sSyncCallback) {
            sSyncCallback(CdlComplete, sResult);
        }
    }
    if (!sStreaming || sStreamStarting) {
        return;
    }
    /* 150 sectors a second at double speed is 2.5 a frame. */
    sSectorHalves += sMode & CdlModeSpeed ? 5 : 3;
    while (sSectorHalves >= 2 && sStreaming) {
        sSectorHalves -= 2;
        if (!LoadSector()) {
            break;
        }
        if (sReadyCallback) {
            sReadyCallback(CdlDataReady, sResult);
        } else {
            sSectorReady = 1;
        }
    }
}

// cc: psyq-3.6
void PortHsyncVBlank(void)
{
    sFieldStart += FIELD_LINES;
    if ((s32)(sHsync - sFieldStart) < 0) {
        sHsync = sFieldStart;
    }
}

// cc: psyq-3.6
s32 PortPadAnalog(s32 port, s8 *steer, u8 *throttle, u8 *brake)
{
    u32 analog = port == 0 || port == 1 ? sPadAnalog[port] : 0;

    *steer = (s8)analog;
    *throttle = analog >> 8;
    *brake = analog >> 16;
    return analog >> 24;
}

// cc: psyq-3.6
void PortPadTick(void)
{
    int port;

    for (port = 0; port < 2; port++) {
        u8 *buf = sPadBuffers[port];
        u32 read;

        if (!buf || sPadLengths[port] < 4) {
            continue;
        }
        read = HostPadRead(port);
        sPadAnalog[port] = HostPadAnalog(port);
        if (port == 0) {
            PortMenuTextUpdate(read >> 17 & 1);
        }
        if (!(read & 0x10000)) {
            buf[0] = 0xFF; /* nothing connected */
            continue;
        }
        buf[0] = 0x00;
        buf[1] = 0x41;
        buf[2] = ~read & 0xFF;
        buf[3] = ~read >> 8 & 0xFF;
    }
}

// cc: psyq-3.6
void PortPoll(void)
{
    if (++sPolls >= POLLS_PER_VBLANK) {
        PortVBlank();
    }
}

// cc: psyq-3.6
void PortStart(void)
{
    u32 end = (u32)__heap_base & 0x1FFFFFFF;

    /* HeapAlloc doesn't clear memory, so a heap at retail's address gives
     * each allocation the leftovers it has on the console (a car's flags
     * among them). Large port buffers belong above the console's 2 MB
     * (port_spu.h). */
    if (end > HEAP_START) {
        HostLog("port: the module's data ends past retail's heap: move large buffers above 2 MB");
        HostExit(6);
    }
    D_8009B9C8[0] = D_800A2FC0 - 8 - D_800A2FBC - HEAP_START;
    __heapbase[0] = HEAP_START | 0x80000000;
    InitHeap((void *)(__heapbase[0] + 4), D_8009B9C8[0]);
    main();
}

// cc: psyq-3.6
void PortVBlank(void)
{
    sPolls = 0;
    PortHsyncVBlank();
    if (HostFrame()) {
        HostExit(0);
    }
    sFrameCount++;
    PortPadTick();
    PortCdTick();
    PortAudioTick();
    PortEventsVBlank();
    if (sVSyncCallback) {
        /* wasm checks the type of an indirect call, and the game's one
         * VSync callback, AudioVSyncCallback, returns s32. */
        ((s32 (*)(void))sVSyncCallback)();
    }
}

// cc: psyq-3.6
void PushMatrix(void)
{
    u32 *entry = D_8009DD70 + D_8009DD6C / 4;
    int i;

    if (D_8009DD6C >= MATRIX_STACK * 0x20) {
        HostLog("libgte: PushMatrix overflow");
        return;
    }
    for (i = 0; i < 8; i++) {
        entry[i] = PortGteReadControl(i);
    }
    D_8009DD6C += 0x20;
}

// cc: psyq-3.6
static u16 Read16(const u8 *p)
{
    return (u16)(p[0] | p[1] << 8);
}

// cc: psyq-3.6
static u32 Read32(const u8 *p)
{
    return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24;
}

// cc: psyq-3.6
s32 RotTransPers3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2)
{
    LoadVertex(0, v0);
    LoadVertex(1, v1);
    LoadVertex(2, v2);
    PortGteCommand(PORT_GTE_RTPT);
    return 0;
}

// cc: psyq-3.6
s32 RotTransPers_nom(SVECTOR *v0)
{
    LoadVertex(0, v0);
    PortGteCommand(PORT_GTE_RTPS);
    return 0;
}

// cc: psyq-3.6
static void Run(int frames)
{
    int i;

    if (sAudioFrames + frames > AUDIO_FRAMES) {
        HostAudioQueue(sAudio, sAudioFrames);
        sAudioFrames = 0;
    }
    for (i = sAudioFrames * 2; i < (sAudioFrames + frames) * 2; i++) {
        sAudio[i] = 0;
    }
    PortCdAudioMix(sAudio + sAudioFrames * 2, frames);
    PortSpuMix(sAudio + sAudioFrames * 2, frames);
    sAudioFrames += frames;
}

// cc: psyq-3.6
static s16 Saturate(s32 v)
{
    return (s16)(v < -0x8000 ? -0x8000 : v > 0x7FFF ? 0x7FFF : v);
}

// cc: psyq-3.6
static struct DIRENTRY *Scan(int from, struct DIRENTRY *entry)
{
    u8 f[SECTOR];
    int b, i;

    for (b = from; b < BLOCKS; b++) {
        if (HostCardRead(sScanSlot, (u32)b, f) != 0) {
            return 0;
        }
        if (f[0] != FRAME_FIRST || !Matches(sPattern, (const char *)f + 10)) {
            continue;
        }
        for (i = 0; i < 20; i++) {
            entry->name[i] = (char)f[10 + i];
        }
        entry->name[19] = 0;
        entry->attr = FRAME_FIRST;
        entry->size = (long)Read32(f + 4);
        entry->next = 0;
        entry->head = b * BLOCK_SECTORS;
        sScanBlock = b + 1;
        return entry;
    }
    sScanBlock = BLOCKS;
    return 0;
}

// cc: psyq-3.6
s32 SetFogFar(s32 a, s32 h)
{
    PortGteWriteControl(27, (u32)((-a << 6) / h));
    PortGteWriteControl(28, 0x01400000);
    return 0;
}

// cc: psyq-3.6
static void SetLenCode(void *p, int len, int code)
{
    ((u8 *)p)[3] = len;
    ((u8 *)p)[7] = code;
}

// cc: psyq-3.6
static int SignExtend10(int v)
{
    return ((v & 0x3FF) ^ 0x200) - 0x200;
}

// cc: psyq-3.6
static void SinCos(int angle, s32 *s, s32 *c)
{
    u32 entry;

    if (angle >= 0) {
        entry = D_8009E070[angle & 0xFFF];
        *s = (s16)entry;
    } else {
        entry = D_8009E070[-angle & 0xFFF];
        *s = -(s16)entry;
    }
    *c = (s32)entry >> 16;
}

// cc: psyq-3.6
static int Slot(s32 channel)
{
    return (channel & 0x10) != 0;
}

// cc: psyq-3.6
void SpuSetIRQAddr(s32 addr)
{
    PORT_TRACE(SpuSetIRQAddr);
    sIrqAddr = (u32)addr;
    UpdateIrq();
}

// cc: psyq-3.6
void SsSetLoop(s32 arg0, s32 arg1, s32 arg2)
{
    PORT_STUB(SsSetLoop);
}

// cc: psyq-3.6
void SsSetMute(s32 arg0)
{
    PORT_STUB(SsSetMute);
}

// cc: psyq-3.6
void SwEnterCriticalSection(void)
{
    PORT_STUB(SwEnterCriticalSection);
}

// cc: psyq-3.6
void SwExitCriticalSection(void)
{
    PORT_STUB(SwExitCriticalSection);
}

// cc: psyq-3.6
static const u8 *Tone(const Vab *vab, int prog, int tone)
{
    int block = 0, i;

    if (prog < 0 || prog >= 128 || tone < 0 || tone >= vab->head[0x20 + prog * 16]) {
        return 0;
    }
    for (i = 0; i < prog; i++) {
        block += vab->head[0x20 + i * 16] != 0;
    }
    return vab->head + 0x820 + (block * 16 + tone) * 32;
}

// cc: psyq-3.6
static int TrackOf(int sector)
{
    int k;

    LoadToc();
    for (k = sTracks; k > 1 && sector < sTrackStart[k]; k--) {
    }
    return k;
}

// cc: psyq-3.6
static void UpdateIrq(void)
{
    PortSpuSetIrq(sIrqOn, sIrqAddr, sIrqCallback);
}

// cc: psyq-3.6
void VectorNormal(VECTOR *v0, VECTOR *v1, s32 unused)
{
    s32 v[3];

    v[0] = v0->vx;
    v[1] = v0->vy;
    v[2] = v0->vz;
    Normalise(v);
    v1->vx = v[0];
    v1->vy = v[1];
    v1->vz = v[2];
}

// cc: psyq-3.6
static s16 VoiceVolume(int voice, int vol)
{
    return (s16)(vol * sVoiceTones[voice].gain / (127 * 127) * 0x3FFF / 127);
}

// cc: psyq-3.6
static s16 Volume(unsigned short v)
{
    return (s16)(v & 0x7FFF);
}

// cc: psyq-3.6
static void Write16(u8 *p, u32 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
}

// cc: psyq-3.6
static void Write32(u8 *p, u32 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

// cc: psyq-3.6
static int WriteFrame(int slot, int sector, u8 *frame)
{
    u8 x = 0;
    int i;

    for (i = 0; i < SECTOR - 1; i++) {
        x ^= frame[i];
    }
    frame[SECTOR - 1] = x;
    return HostCardWrite(slot, (u32)sector, frame);
}

// cc: psyq-3.6
static void WriteProgramFields(u8 *addr, u32 base)
{
    u8 *prog = addr + 0x20;
    int programs = addr[0] == 'p' && Read16(addr + 4) >= 5 ? 128 : 64;
    int vags = addr[0x16];
    const u8 *sizes = addr + 0x20 + programs * 16 + Read16(addr + 0x12) * 16 * 32;
    u32 end = 0;
    int i, block = 0;

    for (i = 0; i < programs; i++) {
        Write16(prog + i * 16 + 8, block);
        Write16(prog + i * 16 + 10, 0);
        block += prog[i * 16] != 0;
    }
    for (i = 0; i <= vags; i++) {
        end += (u32)Read16(sizes + i * 2) << (Read16(addr + 4) >= 5 ? 3 : 2);
        Write16(prog + i / 2 * 16 + (i & 1 ? 14 : 12), (base + end) >> 3);
    }
}

// cc: psyq-3.6
void _bu_init(void)
{
    PORT_STUB(_bu_init);
}

// cc: psyq-3.6
s32 _card_auto(s32 value)
{
    PORT_TRACE(_card_auto);
    return 1;
}

// cc: psyq-3.6
long _card_info(long channel)
{
    u8 f[SECTOR];

    PORT_TRACE(_card_info);
    Done(SW_CARD, HostCardRead(Slot(channel), 0, f) == 0);
    return 1;
}

// cc: psyq-3.6
long _card_load(long channel)
{
    u8 f[SECTOR];

    PORT_TRACE(_card_load);
    if (HostCardRead(Slot(channel), 0, f) != 0) {
        Done(SW_CARD, 0);
    } else {
        PortEventDeliver(SW_CARD, f[0] == 'M' && f[1] == 'C' ? EV_IOE : EV_ERROR);
    }
    return 1;
}

// cc: psyq-3.6
void _card_read(s32 channel, s32 sector, void *buffer)
{
    PORT_TRACE(_card_read);
    Done(HW_CARD, HostCardRead(Slot(channel), (u32)sector, buffer) == 0);
}

// cc: psyq-3.6
void _card_write(s32 channel, s32 sector, void *buffer)
{
    PORT_TRACE(_card_write);
    Done(HW_CARD, HostCardWrite(Slot(channel), (u32)sector, buffer) == 0);
}

// cc: psyq-3.6
void _new_card(void)
{
    PORT_TRACE(_new_card);
}

// cc: psyq-3.6
int close(int fd)
{
    PORT_TRACE(close);
    return fd;
}

// cc: psyq-3.6
s32 delete(char *path)
{
    const char *name;
    u8 f[SECTOR];
    int slot = ParsePath(path, &name), b;

    PORT_TRACE(delete);
    if (slot < 0 || (b = FindFile(slot, name)) < 0) {
        return 0;
    }
    while (b >= 1 && b < BLOCKS && HostCardRead(slot, (u32)b, f) == 0) {
        int next = f[8] == 0xFF ? -1 : f[8] + 1;

        f[0] = (u8)(FRAME_FREE | (f[0] & 0x0F)); /* 0xA1 to 0xA3: deleted */
        WriteFrame(slot, b, f);
        b = next;
    }
    return 1;
}

// cc: psyq-3.6
long format(char *path)
{
    const char *name;
    u8 f[SECTOR];
    int slot = ParsePath(path, &name), s, i;

    PORT_TRACE(format);
    if (slot < 0) {
        return 0;
    }
    for (s = 0; s < BLOCK_SECTORS; s++) {
        for (i = 0; i < SECTOR; i++) {
            f[i] = 0;
        }
        if (s == 0 || s == BLOCK_SECTORS - 1) {
            f[0] = 'M';
            f[1] = 'C';
        } else if (s < BLOCKS) {
            f[0] = FRAME_FREE;
            f[8] = f[9] = 0xFF;
        } else if (s < 36) {
            Write32(f, 0xFFFFFFFF);
            f[8] = f[9] = 0xFF;
        }
        if (WriteFrame(slot, s, f) != 0) {
            return 0;
        }
    }
    return 1;
}

// cc: psyq-3.6
void func_80080728(void)
{
    PORT_STUB(func_80080728);
}

// cc: psyq-3.6
void func_80080758(void)
{
    PORT_STUB(func_80080758);
}

// cc: psyq-3.6
void func_80082B50(void)
{
    PORT_STUB(func_80082B50);
}

// cc: psyq-3.6
void func_80082B70(void)
{
    PORT_STUB(func_80082B70);
}

// cc: psyq-3.6
struct DIRENTRY *nextfile(struct DIRENTRY *entry)
{
    PORT_TRACE(nextfile);
    return sScanBlock < BLOCKS ? Scan(sScanBlock, entry) : 0;
}

// cc: psyq-3.6
int open(const char *path, int flag)
{
    const char *name;
    u8 f[SECTOR];
    int slot = ParsePath(path, &name), blocks = (flag >> 16) ? (flag >> 16) : 1, first, b, i, run;

    PORT_TRACE(open);
    if (slot < 0 || !Formatted(slot)) {
        return -1;
    }
    if (!(flag & 0x200)) {
        return FindFile(slot, name) < 0 ? -1 : 3;
    }
    if (FindFile(slot, name) >= 0) {
        return -1;
    }
    for (first = 1; first + blocks <= BLOCKS; first++) {
        for (run = 0; run < blocks; run++) {
            if (HostCardRead(slot, (u32)(first + run), f) != 0 || (f[0] & 0xF0) != FRAME_FREE) {
                break;
            }
        }
        if (run == blocks) {
            break;
        }
    }
    if (first + blocks > BLOCKS) {
        return -1;
    }
    for (b = first; b < first + blocks; b++) {
        for (i = 0; i < SECTOR; i++) {
            f[i] = 0;
        }
        f[0] = b == first ? FRAME_FIRST : b == first + blocks - 1 ? FRAME_LAST : FRAME_MIDDLE;
        if (b == first) {
            Write32(f + 4, (u32)blocks * BLOCK_BYTES);
            for (i = 0; i < 20 && name[i]; i++) {
                f[10 + i] = (u8)name[i];
            }
        }
        f[8] = f[9] = 0xFF;
        if (b + 1 < first + blocks) {
            f[8] = (u8)b; /* the next block, counted from 0 for block 1 */
            f[9] = 0;
        }
        WriteFrame(slot, b, f);
    }
    return 3;
}
