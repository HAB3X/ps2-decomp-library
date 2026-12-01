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

// cc: unknown
void NormalColor(SVECTOR *v0, CVECTOR *v1) {
    lwc2(0, v0, 0);
    lwc2(1, v0, 4);
    cop2(NCS);
    swc2(22, v1, 0);
}

// cc: unknown
void NormalColor3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3, CVECTOR *v4, CVECTOR *v5) {
    load_v0_v1_v2(v0, v1, v2);
    cop2(NCT);
    store_rgb_fifo(v3, v4, v5);
}

// cc: unknown
void NormalColorCol(SVECTOR *v0, CVECTOR *v1, CVECTOR *v2) {
    lwc2(0, v0, 0);
    lwc2(1, v0, 4);
    lwc2(6, v1, 0);
    cop2(NCCS);
    swc2(22, v2, 0);
}

// cc: unknown
void NormalColorCol3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3, CVECTOR *v4, CVECTOR *v5,
                     CVECTOR *v6) {
    load_v0_v1_v2(v0, v1, v2);
    lwc2(6, v3, 0);
    cop2(NCCT);
    store_rgb_fifo(v4, v5, v6);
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

// cc: unknown
void ReadGeomOffset(long *ofx, long *ofy) {
    int x = (int)cfc2(24) >> 16;
    int y = (int)cfc2(25) >> 16;

    *ofx = x;
    *ofy = y;
}

// cc: unknown
long RotAverage4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1,
                 long *sxy2, long *sxy3, long *p, long *flag) {
    *flag = (long)project_quad(v0, v1, v2, v3, sxy0, sxy1, sxy2, sxy3, p);
    cop2(AVSZ4);
    return (long)mfc2(7);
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

// cc: unknown
void UnDeliverEvent(unsigned long class, unsigned long spec) {
    s32 i;

    for (i = 0; i < XEM_EVENT_COUNT; i++) {
        if (xem_events[i].open && xem_events[i].class == class && (xem_events[i].spec & spec)) {
            xem_events[i].ready = 0;
        }
    }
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

// cc: unknown
static unsigned int cfc2(int reg) { return xem_gte_read_control(reg); }

// cc: psyq-3.6
int close(int fd)
{
    PORT_TRACE(close);
    return fd;
}

// cc: unknown
static void cop2(unsigned int command) { xem_gte_execute(command); }

// cc: unknown
static void ctc2(int reg, unsigned int value) { xem_gte_write_control(reg, value); }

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

// cc: unknown
static int divide(int n, int d) {
    if (d == 0) {
        return n < 0 ? 1 : -1;
    }
    if (d == -1 && n == (int)0x80000000) {
        return n;
    }
    return n / d;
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

// cc: unknown
int get_tim_addr(u_long *tim, TIM_IMAGE *image) {
    s32 clut_words = 0;

    if (*tim++ != 0x10) {
        return -1;
    }
    image->mode = *tim++;
    if (image->mode & 8) {
        image->crect = (RECT *)(tim + 1);
        image->caddr = tim + 3;
        clut_words = *tim >> 2;
        tim += clut_words;
    } else {
        image->crect = NULL;
        image->caddr = NULL;
    }
    image->prect = (RECT *)(tim + 1);
    image->paddr = tim + 3;
    return clut_words + (*tim >> 2) + 2;
}

// cc: unknown
MATRIX *gpu_build_rotation_matrix(SVECTOR *angles, MATRIX *m) {
    unsigned int xy = WORD(angles, 0);
    unsigned int x = xy & 0xFFF;
    unsigned int y = xy >> 16 & 0xFFF;
    unsigned int z = HALF(angles, 4) & 0xFFF;
    unsigned int ypair = WORD(rcossin_tbl, y * 4);
    unsigned int zpair = WORD(rcossin_tbl, z * 4);
    unsigned int xpair = WORD(rcossin_tbl, x * 4);
    int sx = sign16(xpair), cx = (int)xpair >> 16;
    int sy = sign16(ypair), cy = (int)ypair >> 16;
    int sz = sign16(zpair), cz = (int)zpair >> 16;
    int a = mul12(cz, -sy);
    int b = mul12(sz, -sy);

    SHALF(m, 0) = (short)mul12(cz, cy);
    SHALF(m, 6) = (short)(mul12(sz, cx) - mul12(a, sx));
    SHALF(m, 12) = (short)(mul12(a, cx) + mul12(sz, sx));
    SHALF(m, 2) = (short)(-mul(sz, cy) >> 12);
    SHALF(m, 8) = (short)(mul12(cz, cx) + mul12(b, sx));
    SHALF(m, 14) = (short)(mul12(cz, sx) - mul12(b, cx));
    SHALF(m, 4) = (short)sy;
    SHALF(m, 10) = (short)(-mul(cy, sx) >> 12);
    SHALF(m, 16) = (short)mul12(cy, cx);
    return m;
}

// cc: unknown
int gpu_get_cos(int angle) { return rcossin_tbl[angle & 0xFFF][1]; }

// cc: unknown
int gpu_get_sin(int angle) { return rcossin_tbl[angle & 0xFFF][0]; }

// cc: unknown
void libapi_register_pad_send_buffers(unsigned char *data0, long size0, unsigned char *data1, long size1) {
    xem_pad_send_buffers[0] = data0;
    xem_pad_send_buffers[1] = data1;
}

// cc: unknown
static s32 libcd_control(u8 com, u8 *param, u8 *result, s32 async) {
    CdlCB saved = libcd_sync_callback;
    s32 tries;

    for (tries = 4; tries > 0; tries--) {
        libcd_sync_callback = NULL;
        if (com != CdlNop && (libcd_last_status & 0x10)) {
            CD_cw(CdlNop, NULL, NULL, 0);
        }
        if (param == NULL || libcd_command_needs_setloc_table[com] == 0 ||
            CD_cw(CdlSetloc, param, async ? NULL : result, 0) == 0) {
            libcd_sync_callback = saved;
            if (CD_cw(com, param, async ? NULL : result, async) == 0) {
                return 1;
            }
        }
    }
    libcd_sync_callback = saved;
    return 0;
}

// cc: unknown
static void libcd_copy_result(u8 *to, u8 *from) {
    s32 i;

    if (to != NULL) {
        for (i = 0; i < 8; i++) {
            to[i] = from[i];
        }
    }
}

// cc: unknown
static void libcd_dispatch(void) {
    s32 kind;

    while ((kind = getintr()) != 0) {
        if ((kind & 4) && libcd_ready_callback != NULL) {
            libcd_ready_callback(libcd_ready_status, libcd_ready_result);
        }
        if ((kind & 2) && libcd_sync_callback != NULL) {
            libcd_sync_callback(libcd_sync_status, libcd_sync_result);
        }
    }
}

// cc: unknown
static void libcd_dma_interrupt(void) {
    s32 in_interrupt = xem_in_interrupt;

    xem_interrupt(XEM_IRQ_DMA, 3);
    xem_in_interrupt = in_interrupt;
}

// cc: unknown
static void libcd_start_timeout(char *name) {
    libcd_timeout_deadline = libetc_vsync_count + 960;
    libcd_timeout_poll_count = 0;
    libcd_timeout_name = name;
}

// cc: unknown
static s32 libcd_timed_out(void) {
    if (libetc_vsync_count > libcd_timeout_deadline) {
        CD_flush();
        return 1;
    }
    return 0;
}

// cc: unknown
static s32 libcd_wait(void) {
    if (xem_in_interrupt) {
        if (!xem_host_cd_poll_now()) {
            return 0;
        }
        libcd_dispatch();
        return 1;
    }
    xem_wait(XEM_YIELD_POLL);
    return 1;
}

// cc: unknown
void libgpu_dump_disp_env(DISPENV *env) {
}

// cc: unknown
void libgpu_dump_draw_env(DRAWENV *env) {
}

// cc: unknown
void libgpu_dump_tpage(u_short tpage) {
}

// cc: unknown
void libgpu_fill_bytes(void *p, int value, int count) {
    u8 *bytes = p;

    while (count-- > 0) {
        *bytes++ = value;
    }
}

// cc: unknown
void libgte_apply_color_matrix(VECTOR *v0, VECTOR *v1) {
    load_ir_vector(v0);
    cop2(MVMVA_LCM_IR_BK);
    swc2(9, v1, 0);
    swc2(10, v1, 4);
    swc2(11, v1, 8);
}

// cc: unknown
void libgte_apply_light_matrix(SVECTOR *v0, VECTOR *v1) {
    lwc2(0, v0, 0);
    lwc2(1, v0, 4);
    cop2(MVMVA_LLM_V0);
    swc2(9, v1, 0);
    swc2(10, v1, 4);
    swc2(11, v1, 8);
}

// cc: unknown
long libgte_average_stored_z3(void) {
    cop2(AVSZ3);
    return (long)mfc2(7);
}

// cc: unknown
long libgte_average_stored_z4(void) {
    cop2(AVSZ4);
    return (long)mfc2(7);
}

// cc: unknown
long libgte_average_z3(long sz0, long sz1, long sz2) {
    mtc2(17, (unsigned int)sz0);
    mtc2(18, (unsigned int)sz1);
    mtc2(19, (unsigned int)sz2);
    cop2(AVSZ3);
    return (long)mfc2(7);
}

// cc: unknown
long libgte_average_z4(long sz0, long sz1, long sz2, long sz3) {
    mtc2(16, (unsigned int)sz0);
    mtc2(17, (unsigned int)sz1);
    mtc2(18, (unsigned int)sz2);
    mtc2(19, (unsigned int)sz3);
    cop2(AVSZ4);
    return (long)mfc2(7);
}

// cc: unknown
void libgte_color_by_light_vector(VECTOR *v0, CVECTOR *v1, CVECTOR *v2) {
    load_ir_vector(v0);
    lwc2(6, v1, 0);
    cop2(CC);
    swc2(22, v2, 0);
}

// cc: unknown
void libgte_color_depth_cue(VECTOR *v0, CVECTOR *v1, long p, CVECTOR *v2) {
    load_ir_vector(v0);
    lwc2(6, v1, 0);
    mtc2(8, (unsigned int)p);
    cop2(CDP);
    swc2(22, v2, 0);
}

// cc: unknown
long libgte_count_leading_zeros(long a) {
    mtc2(30, (unsigned int)a);
    return (long)mfc2(31);
}

// cc: unknown
void libgte_depth_cue_color(CVECTOR *v0, long p, CVECTOR *v1) {
    lwc2(6, v0, 0);
    mtc2(8, (unsigned int)p);
    cop2(DPCS);
    swc2(22, v1, 0);
}

// cc: unknown
void libgte_depth_cue_color3(CVECTOR *v0, CVECTOR *v1, CVECTOR *v2, long p, CVECTOR *v3,
                             CVECTOR *v4, CVECTOR *v5) {
    lwc2(20, v0, 0);
    lwc2(21, v1, 0);
    lwc2(22, v2, 0);
    lwc2(6, v2, 0);
    mtc2(8, (unsigned int)p);
    cop2(DPCT);
    store_rgb_fifo(v3, v4, v5);
}

// cc: unknown
void libgte_depth_cue_light_color(VECTOR *v0, CVECTOR *v1, long p, CVECTOR *v2) {
    load_ir_vector(v0);
    lwc2(6, v1, 0);
    mtc2(8, (unsigned int)p);
    cop2(DCPL);
    swc2(22, v2, 0);
}

// cc: unknown
void libgte_interpolate_far_color(VECTOR *v0, long p, CVECTOR *v1) {
    load_ir_vector(v0);
    mtc2(8, (unsigned int)p);
    cop2(INTPL);
    swc2(22, v1, 0);
}

// cc: unknown
long libgte_inverse_square_root(long a, long *mantissa, long *shift) {
    int zeros;
    int even;
    int value;

    mtc2(30, (unsigned int)a);
    zeros = (int)mfc2(31);
    if (zeros == 32 || zeros == 0) {
        return -1;
    }
    even = zeros & ~1;
    value = even - 24 >= 0 ? sllv((int)a, even - 24) : srav((int)a, 24 - even);
    *shift = (31 - even) >> 1;
    *mantissa = table_half(libgte_inverse_square_root_table, value - 0x40);
    return 1;
}

// cc: unknown
void libgte_load_rgb_fifo(CVECTOR *c0, CVECTOR *c1, CVECTOR *c2) {
    lwc2(20, c0, 0);
    lwc2(21, c1, 0);
    lwc2(22, c2, 0);
}

// cc: unknown
void libgte_load_v0(SVECTOR *v0) {
    lwc2(0, v0, 0);
    lwc2(1, v0, 4);
}

// cc: unknown
void libgte_load_v0_v1_v2(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
    libgte_load_v0(v0);
    libgte_load_v1(v1);
    libgte_load_v2(v2);
}

// cc: unknown
void libgte_load_v1(SVECTOR *v1) {
    lwc2(2, v1, 0);
    lwc2(3, v1, 4);
}

// cc: unknown
void libgte_load_v2(SVECTOR *v2) {
    lwc2(4, v2, 0);
    lwc2(5, v2, 4);
}

// cc: unknown
MATRIX *libgte_multiply_matrix_in_place(MATRIX *m0, MATRIX *m1) {
    unsigned int words[5];

    multiply_columns(m0, m1, words);
    store_product(m0, words);
    return m0;
}

// cc: unknown
void libgte_normal_color_depth_cue(SVECTOR *v0, CVECTOR *v1, long p, CVECTOR *v2) {
    lwc2(0, v0, 0);
    lwc2(1, v0, 4);
    lwc2(6, v1, 0);
    mtc2(8, (unsigned int)p);
    cop2(NCDS);
    swc2(22, v2, 0);
}

// cc: unknown
void libgte_normal_color_depth_cue3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3, long p,
                                    CVECTOR *v4, CVECTOR *v5, CVECTOR *v6) {
    load_v0_v1_v2(v0, v1, v2);
    lwc2(6, v3, 0);
    mtc2(8, (unsigned int)p);
    cop2(NCDT);
    store_rgb_fifo(v4, v5, v6);
}

// cc: unknown
void libgte_orthonormalize_matrix(MATRIX *m, MATRIX *out) {
    int a0 = SHALF(m, 0), a1 = SHALF(m, 2), a2 = SHALF(m, 4);
    int b0 = SHALF(m, 6), b1 = SHALF(m, 8), b2 = SHALF(m, 10);
    unsigned int d0 = cfc2(0), d1 = cfc2(2), d2 = cfc2(4);
    int c[3];
    int v[3];

    ctc2(0, (unsigned int)a0);
    ctc2(2, (unsigned int)a1);
    ctc2(4, (unsigned int)a2);
    mtc2(11, (unsigned int)b2);
    mtc2(9, (unsigned int)b0);
    mtc2(10, (unsigned int)b1);
    cop2(OP12);
    c[0] = (int)mfc2(25);
    c[1] = (int)mfc2(26);
    c[2] = (int)mfc2(27);
    ctc2(0, (unsigned int)b0);
    ctc2(2, (unsigned int)b1);
    ctc2(4, (unsigned int)b2);
    cop2(OP12);
    mtc2(0, (unsigned int)b0);
    mtc2(1, (unsigned int)b1);
    mtc2(2, (unsigned int)b2);
    v[0] = (int)mfc2(25);
    v[1] = (int)mfc2(26);
    v[2] = (int)mfc2(27);
    ctc2(0, d0);
    ctc2(2, d1);
    ctc2(4, d2);
    normalize_vector(v);
    HALF(out, 0) = (unsigned short)v[0];
    HALF(out, 2) = (unsigned short)v[1];
    HALF(out, 4) = (unsigned short)v[2];
    v[0] = (int)mfc2(0);
    v[1] = (int)mfc2(1);
    v[2] = (int)mfc2(2);
    normalize_vector(v);
    HALF(out, 6) = (unsigned short)v[0];
    HALF(out, 8) = (unsigned short)v[1];
    HALF(out, 10) = (unsigned short)v[2];
    normalize_vector(c);
    HALF(out, 12) = (unsigned short)c[0];
    HALF(out, 14) = (unsigned short)c[1];
    HALF(out, 16) = (unsigned short)c[2];
}

// cc: unknown
long libgte_project_front_quad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0,
                               long *sxy1, long *sxy2, long *sxy3, long *p, long *otz, long *flag) {
    unsigned int f;
    int clip;

    load_v0_v1_v2(v0, v1, v2);
    cop2(RTPT);
    f = cfc2(31);
    *flag = (long)f;
    cop2(NCLIP);
    clip = (int)mfc2(24);
    if (clip <= 0) {
        return clip;
    }
    swc2(12, sxy0, 0);
    swc2(13, sxy1, 0);
    swc2(14, sxy2, 0);
    lwc2(0, v3, 0);
    lwc2(1, v3, 4);
    cop2(RTPS);
    swc2(14, sxy3, 0);
    f |= cfc2(31);
    swc2(8, p, 0);
    *flag = (long)f;
    cop2(AVSZ4);
    *otz = (long)mfc2(7);
    return clip;
}

// cc: unknown
void libgte_rotate_svector(SVECTOR *v0, VECTOR *v1) {
    lwc2(0, v0, 0);
    lwc2(1, v0, 4);
    cop2(MVMVA_RT_V0);
    swc2(9, v1, 0);
    swc2(10, v1, 4);
    swc2(11, v1, 8);
}

// cc: unknown
void libgte_rotate_vector(VECTOR *v0, VECTOR *v1) { rotate_long_vector(v0, v1); }

// cc: unknown
void libgte_set_ir0(long ir0) { mtc2(8, (unsigned int)ir0); }

// cc: unknown
void libgte_set_ir1_ir2_ir3(long ir1, long ir2, long ir3) {
    mtc2(9, (unsigned int)ir1);
    mtc2(10, (unsigned int)ir2);
    mtc2(11, (unsigned int)ir3);
}

// cc: unknown
void libgte_set_lzcs(long lzcs) { mtc2(30, (unsigned int)lzcs); }

// cc: unknown
void libgte_set_mac1_mac2_mac3(long mac1, long mac2, long mac3) {
    mtc2(25, (unsigned int)mac1);
    mtc2(26, (unsigned int)mac2);
    mtc2(27, (unsigned int)mac3);
}

// cc: unknown
void libgte_set_rotation_diagonal(long d1, long d2, long d3) {
    ctc2(0, (unsigned int)d1);
    ctc2(2, (unsigned int)d2);
    ctc2(4, (unsigned int)d3);
}

// cc: unknown
void libgte_set_sxy0_sxy1_sxy2(long sxy0, long sxy1, long sxy2) {
    mtc2(12, (unsigned int)sxy0);
    mtc2(13, (unsigned int)sxy1);
    mtc2(14, (unsigned int)sxy2);
}

// cc: unknown
void libgte_set_sz0_sz1_sz2_sz3(long sz0, long sz1, long sz2, long sz3) {
    mtc2(16, (unsigned int)sz0);
    mtc2(17, (unsigned int)sz1);
    mtc2(18, (unsigned int)sz2);
    mtc2(19, (unsigned int)sz3);
}

// cc: unknown
void libgte_set_sz1_sz2_sz3(long sz1, long sz2, long sz3) {
    mtc2(17, (unsigned int)sz1);
    mtc2(18, (unsigned int)sz2);
    mtc2(19, (unsigned int)sz3);
}

// cc: unknown
SVECTOR *libgte_square_svector0(SVECTOR *v0, SVECTOR *v1) { return square_svector(v0, v1, SQR0); }

// cc: unknown
VECTOR *libgte_square_svector0_to_vector(SVECTOR *v0, VECTOR *v1) {
    return square_svector_to_vector(v0, v1, SQR0);
}

// cc: unknown
SVECTOR *libgte_square_svector12(SVECTOR *v0, SVECTOR *v1) { return square_svector(v0, v1, SQR12); }

// cc: unknown
VECTOR *libgte_square_svector12_to_vector(SVECTOR *v0, VECTOR *v1) {
    return square_svector_to_vector(v0, v1, SQR12);
}

// cc: unknown
VECTOR *libgte_square_vector12(VECTOR *v0, VECTOR *v1) {
    load_ir_vector(v0);
    cop2(SQR12);
    swc2(25, v1, 0);
    swc2(26, v1, 4);
    swc2(27, v1, 8);
    return v1;
}

// cc: unknown
void libgte_transpose_matrix(MATRIX *m, MATRIX *out) {
    unsigned int a = WORD(m, 0);
    unsigned int b = WORD(m, 4);
    unsigned int c;
    unsigned int d;
    unsigned short e;

    WORD(out, 4) = a;
    WORD(out, 0) = b;
    HALF(out, 0) = (unsigned short)a;
    c = WORD(m, 8);
    d = WORD(m, 12);
    WORD(out, 12) = c;
    WORD(out, 8) = d;
    HALF(out, 12) = (unsigned short)b;
    HALF(out, 8) = (unsigned short)c;
    e = HALF(m, 16);
    HALF(out, 4) = (unsigned short)d;
    HALF(out, 16) = e;
}

// cc: unknown
long libgte_weighted_sum_2_bytes(unsigned char *v0, unsigned char *v1, long p0, long p1,
                                 unsigned char *v2) {
    return weighted_sum_bytes(v0, v1, p0, p1, v2, 2);
}

// cc: unknown
long libgte_weighted_sum_3_bytes(unsigned char *v0, unsigned char *v1, long p0, long p1,
                                 unsigned char *v2) {
    return weighted_sum_bytes(v0, v1, p0, p1, v2, 3);
}

// cc: unknown
long libgte_weighted_sum_svector0(SVECTOR *v0, SVECTOR *v1, long p0, long p1, SVECTOR *v2) {
    return weighted_sum_svector(v0, v1, p0, p1, v2, GPF0, GPL0);
}

// cc: unknown
long libgte_weighted_sum_vector0(VECTOR *v0, VECTOR *v1, long p0, long p1, VECTOR *v2) {
    return weighted_sum_vector(v0, v1, p0, p1, v2, GPF0, GPL0);
}

// cc: unknown
long libgte_weighted_sum_vector12(VECTOR *v0, VECTOR *v1, long p0, long p1, VECTOR *v2) {
    return weighted_sum_vector(v0, v1, p0, p1, v2, GPF12, GPL12);
}

// cc: unknown
static void load_ir_vector(VECTOR *v) {
    lwc2(9, v, 0);
    lwc2(10, v, 4);
    lwc2(11, v, 8);
}

// cc: unknown
static void load_square_svector(SVECTOR *v0, unsigned int sqr) {
    mtc2(9, (unsigned int)SHALF(v0, 0));
    mtc2(10, (unsigned int)SHALF(v0, 2));
    lwc2(11, v0, 4);
    cop2(sqr);
}

// cc: unknown
static void load_svector_ir(SVECTOR *v) {
    unsigned int xy = WORD(v, 0);
    unsigned int z = WORD(v, 4) & 0xFFFF;

    mtc2(9, xy & 0xFFFF);
    mtc2(10, (unsigned int)((int)xy >> 16));
    mtc2(11, z);
}

// cc: unknown
static void load_v0_v1_v2(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
    lwc2(0, v0, 0);
    lwc2(1, v0, 4);
    lwc2(2, v1, 0);
    lwc2(3, v1, 4);
    lwc2(4, v2, 0);
    lwc2(5, v2, 4);
}

// cc: unknown
static void lwc2(int reg, void *p, int offset) { mtc2(reg, WORD(p, offset)); }

// cc: unknown
static unsigned int mfc2(int reg) { return xem_gte_read_data(reg); }

// cc: unknown
static void mtc2(int reg, unsigned int value) { xem_gte_write_data(reg, value); }

// cc: unknown
static int mul(int a, int b) { return (int)((unsigned int)a * (unsigned int)b); }

// cc: unknown
static int mul12(int a, int b) { return mul(a, b) >> 12; }

// cc: unknown
static void multiply_columns(MATRIX *m0, MATRIX *m1, unsigned int *words) {
    unsigned int c0[3];
    unsigned int c1[3];

    set_rotation(m0);
    mtc2(0, HALF(m1, 0) | (WORD(m1, 4) & 0xFFFF0000u));
    mtc2(1, WORD(m1, 12));
    cop2(MVMVA_RT_V0);
    c0[0] = mfc2(9);
    c0[1] = mfc2(10);
    c0[2] = mfc2(11);
    mtc2(0, HALF(m1, 2) | WORD(m1, 8) << 16);
    mtc2(1, (unsigned int)SHALF(m1, 14));
    cop2(MVMVA_RT_V0);
    c1[0] = mfc2(9);
    c1[1] = mfc2(10);
    c1[2] = mfc2(11);
    mtc2(0, HALF(m1, 4) | (WORD(m1, 8) & 0xFFFF0000u));
    mtc2(1, WORD(m1, 16));
    cop2(MVMVA_RT_V0);
    words[0] = (c0[0] & 0xFFFF) | c1[0] << 16;
    words[3] = (c0[2] & 0xFFFF) | c1[2] << 16;
    words[1] = (mfc2(9) & 0xFFFF) | c0[1] << 16;
    words[2] = (c1[1] & 0xFFFF) | mfc2(10) << 16;
    words[4] = mfc2(11);
}

// cc: psyq-3.6
struct DIRENTRY *nextfile(struct DIRENTRY *entry)
{
    PORT_TRACE(nextfile);
    return sScanBlock < BLOCKS ? Scan(sScanBlock, entry) : 0;
}

// cc: unknown
static int normalize_vector(int *v) {
    int length;
    int zeros;
    int shift;
    int mantissa;

    mtc2(9, (unsigned int)v[0]);
    mtc2(10, (unsigned int)v[1]);
    mtc2(11, (unsigned int)v[2]);
    cop2(SQR0);
    /* The original sums with trapping adds: a squared length past 31 bits
     * raises an overflow exception there, and wraps here. */
    length = (int)(mfc2(25) + mfc2(26) + mfc2(27));
    mtc2(30, (unsigned int)length);
    zeros = (int)mfc2(31) & ~1;
    shift = (31 - zeros) >> 1;
    mantissa = zeros - 24 >= 0 ? sllv(length, zeros - 24) : srav(length, 24 - zeros);
    mtc2(8, (unsigned int)table_half(libgte_inverse_square_root_table, mantissa - 0x40));
    mtc2(9, (unsigned int)v[0]);
    mtc2(10, (unsigned int)v[1]);
    mtc2(11, (unsigned int)v[2]);
    cop2(GPF0);
    v[0] = srav((int)mfc2(25), shift);
    v[1] = srav((int)mfc2(26), shift);
    v[2] = srav((int)mfc2(27), shift);
    return length;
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

// cc: unknown
static void outer_product(VECTOR *v0, VECTOR *v1, VECTOR *v2, unsigned int op) {
    unsigned int d0 = cfc2(0), d1 = cfc2(2), d2 = cfc2(4);

    ctc2(0, WORD(v0, 0));
    ctc2(2, WORD(v0, 4));
    ctc2(4, WORD(v0, 8));
    lwc2(11, v1, 8);
    lwc2(9, v1, 0);
    lwc2(10, v1, 4);
    cop2(op);
    swc2(25, v2, 0);
    swc2(26, v2, 4);
    swc2(27, v2, 8);
    ctc2(0, d0);
    ctc2(2, d1);
    ctc2(4, d2);
}

// cc: unknown
static unsigned int project_quad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0,
                                 long *sxy1, long *sxy2, long *sxy3, long *p) {
    unsigned int f;

    load_v0_v1_v2(v0, v1, v2);
    cop2(RTPT);
    swc2(12, sxy0, 0);
    swc2(13, sxy1, 0);
    swc2(14, sxy2, 0);
    f = cfc2(31);
    lwc2(0, v3, 0);
    lwc2(1, v3, 4);
    cop2(RTPS);
    swc2(14, sxy3, 0);
    f |= cfc2(31);
    swc2(8, p, 0);
    return f;
}

// cc: unknown
static void rotate_long_vector(void *v0, void *v1) {
    int high[3];
    int low[3];
    int product[3];
    int i;

    for (i = 0; i < 3; i++) {
        split_component((int)WORD(v0, i * 4), &high[i], &low[i]);
    }
    for (i = 0; i < 3; i++) {
        mtc2(9 + i, (unsigned int)high[i]);
    }
    cop2(MVMVA_RT_IR_SF0);
    for (i = 0; i < 3; i++) {
        product[i] = (int)mfc2(25 + i);
    }
    for (i = 0; i < 3; i++) {
        mtc2(9 + i, (unsigned int)low[i]);
    }
    cop2(MVMVA_RT_IR);
    for (i = 0; i < 3; i++) {
        WORD(v1, i * 4) = mfc2(25 + i) + ((unsigned int)product[i] << 3);
    }
}

// cc: unknown
static MATRIX *rotate_rows(MATRIX *m, int s, int c, int a, int b) {
    int ra[3];
    int rb[3];
    int i;

    for (i = 0; i < 3; i++) {
        ra[i] = SHALF(m, a + i * 2);
        rb[i] = SHALF(m, b + i * 2);
    }
    for (i = 0; i < 3; i++) {
        SHALF(m, a + i * 2) =
            (short)((int)((unsigned int)mul(c, ra[i]) - (unsigned int)mul(s, rb[i])) >> 12);
    }
    for (i = 0; i < 3; i++) {
        SHALF(m, b + i * 2) =
            (short)((int)((unsigned int)mul(s, ra[i]) + (unsigned int)mul(c, rb[i])) >> 12);
    }
    return m;
}

// cc: unknown
static MATRIX *scale_matrix(MATRIX *m, VECTOR *v, const int *scale) {
    int factor[3];
    unsigned int word;
    int i;

    factor[0] = (int)WORD(v, 0);
    factor[1] = (int)WORD(v, 4);
    factor[2] = (int)WORD(v, 8);
    for (i = 0; i < 4; i++) {
        word = WORD(m, i * 4);
        WORD(m, i * 4) = ((unsigned int)(mul(sign16(word), factor[scale[i * 2]]) >> 12) & 0xFFFF) |
                         (unsigned int)(mul((int)word >> 16, factor[scale[i * 2 + 1]]) >> 12) << 16;
    }
    WORD(m, 16) = (unsigned int)(mul(sign16(WORD(m, 16)), factor[scale[8]]) >> 12);
    return m;
}

// cc: unknown
static void set_rotation(MATRIX *m) {
    ctc2(0, WORD(m, 0));
    ctc2(1, WORD(m, 4));
    ctc2(2, WORD(m, 8));
    ctc2(3, WORD(m, 12));
    ctc2(4, WORD(m, 16));
}

// cc: unknown
static int sign16(unsigned int value) { return (int)((value & 0xFFFF) ^ 0x8000) - 0x8000; }

// cc: unknown
static void sin_cos(int angle, int *sine, int *cosine) {
    unsigned int pair = sin_cos_pair(angle);

    *sine = angle < 0 ? -sign16(pair) : sign16(pair);
    *cosine = (int)pair >> 16;
}

// cc: unknown
static unsigned int sin_cos_pair(int angle) {
    unsigned int index = (angle < 0 ? 0u - (unsigned int)angle : (unsigned int)angle) & 0xFFF;

    return WORD(rcossin_tbl, index * 4);
}

// cc: unknown
static int sllv(int value, int shift) { return (int)((unsigned int)value << (shift & 31)); }

// cc: unknown
static void split_component(int c, int *high, int *low) {
    unsigned int magnitude;

    if (c >= 0) {
        *high = c >> 15;
        *low = c & 0x7FFF;
    } else {
        magnitude = 0u - (unsigned int)c;
        *high = -((int)magnitude >> 15);
        *low = -((int)magnitude & 0x7FFF);
    }
}

// cc: unknown
static SVECTOR *square_svector(SVECTOR *v0, SVECTOR *v1, unsigned int sqr) {
    unsigned int x;
    unsigned int y;

    load_square_svector(v0, sqr);
    x = mfc2(9);
    y = mfc2(10);
    swc2(11, v1, 4);
    HALF(v1, 0) = (unsigned short)x;
    HALF(v1, 2) = (unsigned short)y;
    return v1;
}

// cc: unknown
static VECTOR *square_svector_to_vector(SVECTOR *v0, VECTOR *v1, unsigned int sqr) {
    load_square_svector(v0, sqr);
    swc2(9, v1, 0);
    swc2(10, v1, 4);
    swc2(11, v1, 8);
    return v1;
}

// cc: unknown
static int srav(int value, int shift) { return value >> (shift & 31); }

// cc: unknown
static u8 *st_data(u32 index) {
    return (u8 *)&libcd_stream_ring_address[libcd_stream_ring_size] + index * ST_DATA_BYTES;
}

// cc: unknown
static void st_drop_frame(void) {
    libcd_stream_frame_number = 0;
    libcd_stream_sector_offset = 0;
    init_ring_status(libcd_stream_frame_start_index,
                     libcd_stream_ring_write_index - libcd_stream_frame_start_index);
    libcd_stream_ring_write_index = libcd_stream_frame_start_index;
    libcd_stream_current_slot->state = 0;
}

// cc: unknown
static void store_product(void *out, unsigned int *words) {
    WORD(out, 0) = words[0];
    WORD(out, 12) = words[3];
    WORD(out, 4) = words[1];
    WORD(out, 8) = words[2];
    WORD(out, 16) = words[4];
}

// cc: unknown
static void store_rgb_fifo(CVECTOR *c0, CVECTOR *c1, CVECTOR *c2) {
    swc2(20, c0, 0);
    swc2(21, c1, 0);
    swc2(22, c2, 0);
}

// cc: unknown
static void swc2(int reg, void *p, int offset) {
    WORD(p, offset) = mfc2(reg);
    if (reg >= 12 && reg <= 15) {
        /* Presentation (xem/gte.h): where a screen point went. */
        xem_present_store_at((char *)p + offset, WORD(p, offset), xem_present_sxy_source(reg));
    }
}

// cc: unknown
static int table_half(short *table, int index) { return SHALF(table, index * 2); }

// cc: unknown
static long weighted_sum_bytes(unsigned char *v0, unsigned char *v1, long p0, long p1,
                               unsigned char *v2, int count) {
    unsigned int result;
    int i;

    mtc2(8, (unsigned int)p0);
    for (i = 0; i < count; i++) {
        mtc2(9 + i, BYTE(v0, i));
    }
    cop2(GPF0);
    result = mfc2(31);
    mtc2(8, (unsigned int)p1);
    for (i = 0; i < count; i++) {
        mtc2(9 + i, BYTE(v1, i));
    }
    cop2(GPL0);
    for (i = 0; i < count; i++) {
        BYTE(v2, i) = (unsigned char)srav((int)mfc2(25 + i), 12);
    }
    return (long)result;
}

// cc: unknown
static long weighted_sum_svector(SVECTOR *v0, SVECTOR *v1, long p0, long p1, SVECTOR *v2,
                                 unsigned int gpf, unsigned int gpl) {
    unsigned int result;
    unsigned int xy;

    mtc2(8, (unsigned int)p0);
    load_svector_ir(v0);
    cop2(gpf);
    result = mfc2(31);
    mtc2(8, (unsigned int)p1);
    load_svector_ir(v1);
    cop2(gpl);
    xy = (mfc2(9) & 0xFFFF) | mfc2(10) << 16;
    WORD(v2, 0) = xy;
    WORD(v2, 4) = mfc2(11);
    return (long)result;
}

// cc: unknown
static long weighted_sum_vector(VECTOR *v0, VECTOR *v1, long p0, long p1, VECTOR *v2,
                                unsigned int gpf, unsigned int gpl) {
    unsigned int result;

    mtc2(8, (unsigned int)p0);
    lwc2(9, v0, 0);
    lwc2(10, v0, 4);
    lwc2(11, v0, 8);
    cop2(gpf);
    result = mfc2(31);
    mtc2(8, (unsigned int)p1);
    lwc2(9, v1, 0);
    lwc2(10, v1, 4);
    lwc2(11, v1, 8);
    cop2(gpl);
    swc2(9, v2, 0);
    swc2(10, v2, 4);
    swc2(11, v2, 8);
    return (long)result;
}

// cc: unknown
void xem_card_interrupt(unsigned int spec) {
    DeliverEvent(XEM_CARD_SW_CLASS, spec);
    DeliverEvent(XEM_CARD_HW_CLASS, spec);
}

// cc: unknown
void xem_cd_transfer(void *madr, s32 words, s32 interrupt) {
    xem_host_cd_get_sector(madr, words);
    if (!interrupt) {
        return;
    }
    if (libcd_interrupt_depth > 0) {
        libcd_dma_done = 1;
    } else {
        libcd_dma_interrupt();
    }
}

// cc: unknown
static void xem_dispatch(u32 irq, u32 detail) {
    s32 nested = xem_in_interrupt;

    xem_in_interrupt = 1;
    switch (irq) {
    case XEM_IRQ_VBLANK:
        libetc_vsync_count++;
        xem_pad_vblank();
        if (xem_interrupt_callbacks[XEM_IRQ_VBLANK] != NULL) {
            xem_interrupt_callbacks[XEM_IRQ_VBLANK]();
        }
        if (xem_vsync_callback != NULL) {
            xem_vsync_callback();
        }
        break;
    case XEM_IRQ_DMA:
        if (detail == 4 && xem_dma_callbacks[4] == (void (*)(void))XEM_LIBSPU_TRANSFER_WAIT_ENTRY) {
            /* libspu's own entry, which the port implements. */
            xem_spu_transfer_done();
        } else if (detail < 7 && xem_dma_callbacks[detail] != NULL) {
            xem_dma_callbacks[detail]();
        }
        break;
    case XEM_IRQ_PAD:
        /* The memory card shares the controller port's interrupt. */
        xem_card_interrupt(detail);
        if (xem_interrupt_callbacks[irq] != NULL) {
            xem_interrupt_callbacks[irq]();
        }
        break;
    case XEM_IRQ_RCNT0:
    case XEM_IRQ_RCNT1:
    case XEM_IRQ_RCNT2:
        /* The BIOS delivers root counter interrupts as events. */
        xem_event_deliver(0xF2000000 | (irq - XEM_IRQ_RCNT0), 0x2);
        if (xem_interrupt_callbacks[irq] != NULL) {
            xem_interrupt_callbacks[irq]();
        }
        break;
    default:
        if (irq < 11 && xem_interrupt_callbacks[irq] != NULL) {
            xem_interrupt_callbacks[irq]();
        }
        break;
    }
    xem_in_interrupt = nested;
}

// cc: unknown
static XemEvent *xem_event(long event) {
    u32 index = (u32)event & 0xFFFF;

    if (((u32)event & 0xFFFF0000) != 0xF1000000 || index >= XEM_EVENT_COUNT || !xem_events[index].open) {
        return NULL;
    }
    return &xem_events[index];
}

// cc: unknown
void xem_event_deliver(u32 class, u32 spec) {
    s32 i;

    for (i = 0; i < XEM_EVENT_COUNT; i++) {
        XemEvent *e = &xem_events[i];

        if (!e->open || !e->enabled || e->class != class || !(e->spec & spec)) {
            continue;
        }
        if (e->mode == 0x2000) {
            e->ready = 1;
        } else if (e->handler != NULL) {
            e->handler();
        }
    }
}

// cc: unknown
static s16 xem_gpu_clamp(s16 value, s16 limit) {
    if (value < 0) {
        return 0;
    }
    return value > limit ? limit : value;
}

// cc: unknown
static void xem_gpu_copy_words(u_long *dst, u_long *src, s32 count) {
    while (count-- > 0) {
        *dst++ = *src++;
    }
}

// cc: unknown
static u_long xem_gpu_corner(u_long command, s32 x, s32 y) {
    s16 cx = x;
    s16 cy = y;

    if (cx < 0) {
        cx = 0;
    } else if (cx > libgpu_graph_type.vram_width - 1) {
        cx = libgpu_graph_type.vram_width - 1;
    }
    if (cy < 0) {
        cy = 0;
    } else if (cy > libgpu_graph_type.vram_height - 1) {
        cy = libgpu_graph_type.vram_height - 1;
    }
    if (libgpu_graph_type.graph_type == 1 || libgpu_graph_type.graph_type == 2) {
        return command | (cy & 0xFFF) << 12 | (cx & 0xFFF);
    }
    return command | (cy & 0x3FF) << 10 | (cx & 0x3FF);
}

// cc: unknown
static s32 xem_gpu_dma_busy(void) {
    return (xem_host_gpu_dma_control() & XEM_GPU_DMA_BUSY) != 0;
}

// cc: unknown
static s32 xem_gpu_dma_reaches(void *p) {
    u8 here;

    return (u32)(unsigned long)p - (u32)(unsigned long)&here >= 0x100000;
}

// cc: unknown
static void xem_gpu_draw_env(DR_ENV *dr_env, DRAWENV *env, s32 fill_aligned) {
    RECT area;
    s32 words = 7;

    dr_env->code[0] = get_cs(env->clip.x, env->clip.y);
    dr_env->code[1] = get_ce(env->clip.x + env->clip.w - 1, env->clip.y + env->clip.h - 1);
    dr_env->code[2] = get_ofs(env->ofs[0], env->ofs[1]);
    dr_env->code[3] = get_mode(env->dfe, env->dtd, env->tpage);
    dr_env->code[4] = get_tw(&env->tw);
    dr_env->code[5] = 0xE6000000;
    if (env->isbg) {
        area = env->clip;
        area.w = xem_gpu_clamp(area.w, libgpu_graph_type.vram_width - 1);
        area.h = xem_gpu_clamp(area.h, libgpu_graph_type.vram_height - 1);
        if (fill_aligned && !(area.x & 0x3F) && !(area.w & 0x3F)) {
            dr_env->code[6] = 0x02000000 | env->b0 << 16 | env->g0 << 8 | env->r0;
        } else {
            area.x -= env->ofs[0];
            area.y -= env->ofs[1];
            dr_env->code[6] = 0x60000000 | env->b0 << 16 | env->g0 << 8 | env->r0;
        }
        dr_env->code[7] = *(u_long *)&area.x;
        dr_env->code[8] = *(u_long *)&area.w;
        words += 3;
    }
    ((P_TAG *)dr_env)->len = words - 1;
}

// cc: unknown
static void xem_gpu_hand_projections(void) {
    xem_host_gpu_projections((u32)xem_gte_ring, (u32)xem_present_stores, (u32)xem_present_reveals);
}

// cc: unknown
static void xem_gpu_ot_link(u_long *ot, void *packet, u32 words) {
    u_long previous = *ot;

    *ot = (u32)packet & 0xFFFFFF;
    *(u_long *)packet = previous | words << 24;
}

// cc: unknown
static s32 xem_gpu_queue_empty(void) {
    return libgpu_queue_write_index == libgpu_queue_read_index;
}

// cc: unknown
static s32 xem_gpu_transfer_words(RECT *rect, s32 *blocks) {
    s32 doubled;

    rect->w = xem_gpu_clamp(rect->w, libgpu_graph_type.vram_width);
    rect->h = xem_gpu_clamp(rect->h, libgpu_graph_type.vram_height);
    doubled = rect->w * rect->h + 1;
    *blocks = doubled >> 5;
    return doubled / 2;
}

// cc: unknown
static void xem_gpu_wait_ready(void) {
    while (!(xem_host_gpu_status() & XEM_GPU_READY)) {
        xem_wait(XEM_YIELD_DRAWSYNC);
    }
}

// cc: unknown
static u32 xem_hblank_counter(void) {
    return xem_host_rcnt_read(1);
}

// cc: unknown
s32 xem_in_critical_section(void) {
    return xem_critical;
}

// cc: unknown
void xem_interrupt(u32 irq, u32 detail) {
    if (!(xem_interrupt_mask & (1 << irq))) {
        xem_pending_interrupts |= 1 << irq;
        if (irq == XEM_IRQ_DMA) {
            xem_pending_dma_channels |= 1 << detail;
        }
        return;
    }
    xem_dispatch(irq, detail);
}

// cc: unknown
void xem_libapi_power_on(void) {
    s32 i;

    for (i = 0; i < XEM_EVENT_COUNT; i++) {
        xem_events[i].open = 0;
        xem_events[i].enabled = 0;
        xem_events[i].ready = 0;
    }
    xem_critical = 0;
    xem_pad_power_on();
}

// cc: unknown
void xem_libcd_power_on(void) {
    libcd_interrupt_depth = 0;
    libcd_dma_done = 0;
}

// cc: unknown
void xem_libetc_power_on(void) {
    s32 i;

    xem_vsync_callback = NULL;
    for (i = 0; i < 11; i++) {
        xem_interrupt_callbacks[i] = NULL;
    }
    for (i = 0; i < 7; i++) {
        xem_dma_callbacks[i] = NULL;
    }
    xem_interrupt_mask = 0xFFFFFFFF;
    xem_pending_interrupts = 0;
    xem_pending_dma_channels = 0;
    xem_in_interrupt = 0;
}

// cc: unknown
void xem_pad_power_on(void) {
    s32 port;

    for (port = 0; port < 2; port++) {
        xem_pad_buffers[port] = NULL;
        xem_pad_lengths[port] = 0;
        xem_pad_send_buffers[port] = NULL;
    }
    xem_pad_started = 0;
}

// cc: unknown
void xem_pad_vblank(void) {
    s32 port;

    if (!xem_pad_started) {
        return;
    }
    for (port = 0; port < 2; port++) {
        if (xem_pad_buffers[port] != NULL) {
            xem_host_pad_read(port, xem_pad_buffers[port], xem_pad_lengths[port]);
        }
    }
}

// cc: unknown
static void xem_run_pending(void) {
    u32 irq, channel;

    for (irq = 0; irq < 11; irq++) {
        if (!(xem_pending_interrupts & xem_interrupt_mask & (1 << irq))) {
            continue;
        }
        xem_pending_interrupts &= ~(1 << irq);
        if (irq == XEM_IRQ_DMA) {
            for (channel = 0; channel < 7; channel++) {
                if (xem_pending_dma_channels & (1 << channel)) {
                    xem_pending_dma_channels &= ~(1 << channel);
                    xem_dispatch(irq, channel);
                }
            }
        } else {
            xem_dispatch(irq, 0);
        }
    }
}

// cc: unknown
static void xem_spu_control_bit(u16 bit, long on) {
    if (on) {
        R(SPU_CONTROL) |= bit;
    } else {
        R(SPU_CONTROL) &= ~bit;
    }
}

// cc: unknown
static u16 xem_spu_main_volume(s16 volume, s16 mode, s32 use_mode) {
    u16 sweep = 0;
    s32 v;

    if (use_mode && (u16)mode < 8 && mode != 0) {
        sweep = 0x8000 + (mode - 1) * 0x1000;
    }
    if (sweep == 0) {
        return volume & 0x7FFF;
    }
    v = volume;
    if (v >= 0x80) {
        v = 0x7F;
    } else if (v < 0) {
        v = 0;
    }
    return (v & 0x7FFF) | sweep;
}

// cc: unknown
static s32 xem_spu_reads(u32 offset, u16 mask, u16 value) {
    xem_host_spu_sync();
    return (R(offset) & mask) == value;
}

// cc: unknown
void xem_spu_transfer_done(void) {
    if (!libspu_transfer_is_read) {
        _spu_Fw1ts();
    }
    R(SPU_CONTROL) &= ~SPU_CONTROL_TRANSFER;
    if (libspu_transfer_callback != NULL) {
        libspu_transfer_callback();
    } else {
        DeliverEvent(SPU_TRANSFER_EVENT_CLASS, SPU_TRANSFER_EVENT_SPEC);
    }
}

// cc: unknown
static void xem_vsync_wait(s32 target) {
    while (libetc_vsync_count < target) {
        xem_wait(XEM_YIELD_VSYNC);
    }
}
