/* libgpu: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void CatPrim(void *p0, void *p1) {
    *(u32 *)p0 = (*(u32 *)p0 & 0xff000000) | ((u32)p1 & 0xffffff);
}

// cc: unknown
void CheckPrim(char *name, Rect *rect) {
    switch (g_GraphDebug) {
    case 1: {
        long w = rect->w;
        long maxX = g_VramWidth;
        long x;
        long y;
        long h;
        long maxY;

        if (maxX < w) {
        } else {
        x = rect->x;
        if (maxX < w + x) {
        } else {
        y = rect->y;
        maxY = g_VramHeight;
        if (maxY < y) {
        } else {
        h = rect->h;
        if (maxY < y + h) {
        } else {
        if (w <= 0) {
        } else {
        if (x < 0) {
        } else {
        if (y < 0) {
        } else {
        if (h > 0) {
            return;
        }
        }
        }
        }
        }
        }
        }
        }
        GPU_printf(g_MsgGpuBadRect, name);
        GPU_printf(g_FmtGpuRect, rect->x, rect->y, rect->w, rect->h);
        return;
    }
    case 2:
        GPU_printf(g_FmtGpuPrimName, name);
        GPU_printf(g_FmtGpuRect, rect->x, rect->y, rect->w, rect->h);
        return;
    }
}

// cc: GCC 2.7.
extern void DrawPrim(void *p)
{
    int len = ((u_char *)p)[3];

    GEnv_drv->sync(0);
    GEnv_drv->send_gp0((u_long *)p + 1, len);
}

// cc: MASPSX
void DumpClut(u16 clut) {
    D_80063DDC(D_80056570, (clut & 0x3F) << 4, clut >> 6);
}

// cc: cc1-psx-26
void DumpDispEnv(DISPENV* env) {
    GPU_printf("disp   (%3d,%3d)-(%d,%d)\n", env->disp.x, env->disp.y,
               env->disp.w, (s32)env->disp.h);
    GPU_printf("screen (%3d,%3d)-(%d,%d)\n", env->screen.x, env->screen.y,
               env->screen.w, (s32)env->screen.h);
    GPU_printf("isinter %d\n", env->isinter);
    GPU_printf("isrgb24 %d\n", env->isrgb24);
}

// cc: cc1-psx-26
void DumpDrawEnv(DRAWENV* env) {
    GPU_printf("clip (%3d,%3d)-(%d,%d)\n", env->clip.x, env->clip.y,
               env->clip.w, env->clip.h);
    GPU_printf("ofs  (%3d,%3d)\n", env->ofs[0], env->ofs[1]);
    GPU_printf(
        "tw   (%d,%d)-(%d,%d)\n", env->tw.x, env->tw.y, env->tw.w, env->tw.h);
    GPU_printf("dtd   %d\n", env->dtd);
    GPU_printf("dfe   %d\n", env->dfe);
    if (GetGraphType()) {
        GPU_printf("tpage: (%d,%d,%d,%d)\n", (env->tpage >> 9) & 3,
                   (env->tpage >> 7) & 3, (env->tpage << 6) & 0x7C0,
                   (env->tpage * 8) & 0x300);
    } else {
        GPU_printf("tpage: (%d,%d,%d,%d)\n", (env->tpage >> 7) & 3,
                   (env->tpage >> 5) & 3, (env->tpage << 6) & 0x7C0,
                   (env->tpage * 0x10) & 0x100);
    }
}

// cc: MASPSX
void DumpTPage(u16 tp) {
    D_80063DDC_g(D_80056550, (tp >> 7) & 3, (tp >> 5) & 3, (tp << 6) & 0x7C0,
                 ((tp << 4) & 0x100) | ((tp >> 2) & 0x200));
}

// cc: MASPSX
s32 GPU_CheckVersion(s32 a) {
    *GPU_STATUS = 0x10000007;
    if ((*GPU_DATA & 0xFFFFFF) != 2) {
        *GPU_DATA = (*GPU_STATUS & 0x3FFF) | 0xE1001000;
        *GPU_DATA;
        return 0;
    }
    if (!(a & 8)) return 1;
    /* Ordinary final publication exposes the original branch-delay store. */
    *(u32 *)GPU_STATUS = 0x09000001;
    return 2;
}

// cc: MASPSX
void GPU_DmaDoneRequeue(void) {
    DMACallback(2,_exeque);
}

// cc: gcc-2.7.2-psx
void * GPU_memset(s8* ptr, int value, s32 num) {
    s32 i;
    for (i = num - 1; i != -1; i--) {
        *ptr++ = value;
    }
}

// cc: GCC 2.7.
extern void *GetDispEnv(void *env)
{
    _memcpy(env, GEnv.dispenv, 0x14);
    return env;
}

// cc: MASPSX
void GetDrawArea(u32 *p) {
    p[1] = func_80011BF8(3) | 0xE3000000;
    p[2] = func_80011BF8(4) | 0xE4000000;
}

// cc: GCC 2.7.
extern void *GetDrawEnv(void *env)
{
    _memcpy(env, GEnv.drawenv, 0x5c);
    return env;
}

// cc: MASPSX
void GetDrawEnv2(u8 *p) {
    u32 s = *D_80063D84_e;
    p[3] = 5;
    *(u32 *)(p + 4) = func_80011BF8(3) | 0xE3000000;
    *(u32 *)(p + 8) = func_80011BF8(4) | 0xE4000000;
    *(u32 *)(p + 0xC) = func_80011BF8(5) | 0xE5000000;
    *(u32 *)(p + 0x10) = 0xE1000000 | (s & 0x7FF) | ((s & 0x8000) >> 4);
    *(u32 *)(p + 0x14) = func_80011BF8(2) | 0xE2000000;
}

// cc: MASPSX
void GetDrawMode(u32 *p) {
    u32 v = *D_80063D84_g;
    p[1] = 0xE1000000 | (v & 0x7FF) | ((v & 0x8000) >> 4);
    p[2] = func_80011BF8(2) | 0xE2000000;
}

// cc: MASPSX
void GetDrawOffset(u32 *p) {
    p[1] = func_80011BF8(5) | 0xE5000000;
}

// cc: GCC 2.7.
extern int GetGraphDebug(void) { return GEnv.debug; }

// cc: cc1-psx-26
int GetGraphType(void) { return D_8002C26C; }

// cc: GCC 2.7.
extern int GetODE(void) { return (u_long)GEnv_drv->get_status() >> 31; }

// cc: unknown
s32 GetPrimAddr(u32 *prim) {
    return ((P_TAG *)prim)->addr | 0x80000000;
}

// cc: MASPSX
void GetTexWindow(u32 *p) {
    p[1] = func_80011BF8(2) | 0xE2000000;
}

// cc: unknown
long Gpu_AddQueue(void (*cb)(long, long), long arg, long size, long tag) {
    long i;
    long *src;
    long ret;

    Gpu_ArmTimeout();
    while ((((g_GpuQueueWriteIdx + 1) & 0x3f)) == g_GpuQueueReadIdx) {
        if (Gpu_CheckTimeout() != 0) {
            return -1;
        }
        Gpu_ExecuteQueue();
    }

    ret = SetIntrMask(0);
    *(volatile long *)g_DrawSyncCbPending = 1;
    g_AddQueueIntrMask = ret;

    switch (0) { default:
    if (g_GraphQueue != 0) {
        if (g_GpuQueueWriteIdx != g_GpuQueueReadIdx || (*g_GpuDmaChcr & 0x01000000) != 0 || g_DrawSyncCallback != 0) break;
    }

    do {
    } while ((*g_GpuGp1 & 0x04000000) == 0);

    cb(arg, tag);
    g_GpuLastCb.cb = cb;
    g_GpuLastCbArg = arg;
    g_GpuLastCbData = tag;
    SetIntrMask(g_AddQueueIntrMask);
    return 0;

    }
    DMACallback(2, (void *)Gpu_ExecuteQueue);

    if (size != 0) {
        volatile long *pbase = (volatile long *)((u_char *)g_GpuQueue + 12);
        i = 0;
        src = (long *)arg;
        while (i < size / 4) {
            *(volatile long *)((u_char *)pbase + g_GpuQueueWriteIdx * 96 + i * 4) = *src;
            src++;
            i++;
        }
        g_GpuQueue[g_GpuQueueWriteIdx].arg = (long)g_GpuQueue[g_GpuQueueWriteIdx].params;
    } else {
        g_GpuQueue[g_GpuQueueWriteIdx].arg = arg;
    }

    g_GpuQueue[g_GpuQueueWriteIdx].tag = tag;
    g_GpuQueue[g_GpuQueueWriteIdx].cb = cb;

    g_GpuQueueWriteIdx = (g_GpuQueueWriteIdx + 1) & 0x3f;
    SetIntrMask(g_AddQueueIntrMask);
    Gpu_ExecuteQueue();
    return (g_GpuQueueWriteIdx - g_GpuQueueReadIdx) & 0x3f;
}

// cc: unknown
void Gpu_ArmTimeout(void) { g_GpuTimeoutDeadline = VSync(-1) + 240; g_GpuTimeoutPolls = 0; }

// cc: maspsx
int Gpu_BuildDrawAreaBottomRightCmd(int x, int y) {
    return Gpu_BuildDrawAreaCmd(x, y, 0xE4000000);
}

// cc: maspsx
static inline int Gpu_BuildDrawAreaCmd(int x, int y, int opcode) {
    register int clamped_x asm("$2");
    int signed_coord;
    int packed_y;
    int value;
    int shifted;
    int limit;
    int exceeds_limit;

    shifted = x << 16;
    signed_coord = shifted >> 16;
    clamped_x = 0;
    if (signed_coord >= 0) {
        exceeds_limit = g_GpuMaxWidth - 1 < signed_coord;
        limit = (u16)g_GpuMaxWidth;
        if (exceeds_limit) {
            value = limit;
            clamped_x = value - 1;
        } else {
            clamped_x = x;
        }
    }

    x = clamped_x;
    shifted = y << 16;
    signed_coord = shifted >> 16;
    if (signed_coord >= 0) {
        exceeds_limit = g_GpuMaxHeight - 1 < signed_coord;
        limit = (u16)g_GpuMaxHeight;
        y = exceeds_limit ? limit - 1 : y;
    } else {
        y = 0;
    }
    packed_y = y & 0x3FF;

    packed_y <<= 10;
    clamped_x = x & 0x3FF;
    value = opcode;
    clamped_x |= value;
    clamped_x = packed_y | clamped_x;
    return clamped_x;
}

// cc: maspsx
int Gpu_BuildDrawAreaTopLeftCmd(int x, int y) {
    return Gpu_BuildDrawAreaCmd(x, y, 0xE3000000);
}

// cc: unknown
void Gpu_BuildDrawEnvCmds(u_long *packet, DrawEnvPacketSource *env) {
    DrawEnvPacketSource *src = env;
    u_long *out = packet;
    long count;
    long value;
    long coord;
    long limit;
    Rect clipped;

    out[1] = Gpu_BuildDrawAreaTopLeftCmd(src->clip.x, src->clip.y);
    out[2] = Gpu_BuildDrawAreaBottomRightCmd(
        (short)(src->clip.w + src->clip.x - 1),
        (short)(src->clip.y + src->clip.h - 1));
    out[3] = Gpu_BuildDrawOffsetCmd(src->ofs[0], src->ofs[1]);
    out[4] = _get_mode(src->dfe, src->dtd, src->tpage);
    out[5] = Gpu_BuildTexWindowCmd(&src->tw);
    out[6] = 0xE6000000;

    count = 7;
    if (src->isbg != 0) {
        value = *(u_short *)&src->clip.x;
        *(u_short *)&clipped.x = value;
        value = *(u_short *)&src->clip.y;
        *(u_short *)&clipped.y = value;
        value = *(u_short *)&src->clip.w;
        *(u_short *)&clipped.w = value;
        coord = *(u_short *)&src->clip.h;
        value <<= 16;
        *(u_short *)&clipped.h = coord;
        coord = value >> 16;

        if (coord >= 0) {
            volatile u_short *width = &g_VramWidth;

            value = *width;
            value = (short)value;
            limit = value - 1;
            value = limit < coord;
            if (value != 0) {
                coord = limit;
            }
            value = coord;
        } else {
            value = 0;
        }
        clipped.w = value;

        coord = clipped.h;
        if (coord >= 0) {
            volatile u_short *height = &g_VramHeight;

            value = *height;
            value = (short)value;
            limit = value - 1;
            value = limit < coord;
            if (value != 0) {
                coord = limit;
            }
            value = coord;
        } else {
            value = 0;
        }
        coord = (u_short)clipped.x;
        clipped.h = value;

        value = coord & 0x3F;
        if ((value != 0) || (((u_short)clipped.w & 0x3F) != 0)) {
            register long commandOffset asm("$6");
            register long positionOffset asm("$5");
            u_long blue;
            u_long green;
            u_long red;

            commandOffset = count * 4;
            count++;
            positionOffset = count * 4;
            count++;
            value = (u_short)src->ofs[0];
            asm("" : "=r"(value) : "0"(value));
            commandOffset += (long)out;
            asm("" : "=r"(commandOffset) : "0"(commandOffset));
            value = coord - value;
            clipped.x = value;
            value = (u_short)clipped.y;
            coord = (u_short)src->ofs[1];
            red = 0x60000000;
            value -= coord;
            clipped.y = value;
            blue = src->b0;
            green = src->g0;
            blue <<= 16;
            green <<= 8;
            green |= red;
            red = src->r0;
            blue |= green;
            blue |= red;
            *(u_long *)commandOffset = blue;
            value = *(u_long *)&clipped.x;
            positionOffset += (long)out;
            *(u_long *)positionOffset = value;
            out[count] = *(u_long *)&clipped.w;
            clipped.x += src->ofs[0];
            clipped.y += src->ofs[1];
            count++;
        } else {
            long commandOffset;
            long positionOffset;
            long sizeOffset;
            u_long blue;
            u_long green;
            register u_long red asm("$4");

            commandOffset = count << 2;
            count++;
            positionOffset = count << 2;
            count++;
            sizeOffset = count << 2;
            count++;
            commandOffset += (long)out;
            red = 0x02000000;
            blue = src->b0;
            green = src->g0;
            blue <<= 16;
            green <<= 8;
            green |= red;
            red = src->r0;
            blue |= green;
            blue |= red;
            *(u_long *)commandOffset = blue;
            value = *(u_long *)&clipped.x;
            positionOffset += (long)out;
            *(u_long *)positionOffset = value;
            value = *(u_long *)&clipped.w;
            sizeOffset += (long)out;
            *(u_long *)sizeOffset = value;
        }
    }

    value = count - 1;
    ((u_char *)out)[3] = value;
}

// cc: maspsx
int Gpu_BuildDrawModeCmd(int arg0, int arg1, int arg2) {
    int bits;
    int cmd;

    cmd = 0xE1000000;
    if (arg1 != 0) {
        cmd = 0xE1000200;
    }
    bits = arg2 & 0x9FF;
    if (arg0 != 0) {
        bits |= 0x400;
        return cmd | bits;
    }
    return bits | cmd;
}

// cc: maspsx
unsigned int Gpu_BuildDrawOffsetCmd(unsigned int arg0, unsigned int arg1) {
    arg1 &= 0x7FF;
    arg1 <<= 11;
    arg0 &= 0x7FF;
    arg0 |= 0xE5000000;
    return arg1 | arg0;
}

// cc: maspsx
u32 Gpu_BuildTexWindowCmd(GpuTextureWindowRectBytes *tw) {
    volatile int slots[4];
    int x;
    int y;
    int w;
    int h_raw;
    int h;
    u32 command;
    u32 result;

    if (tw == 0) {
        result = 0;
    } else {
        x = tw->xLow >> 3;
        slots[0] = x;
        w = ((-tw->w) & 0xFF) >> 3;
        slots[2] = w;
        y = tw->yLow >> 3;
        slots[1] = y;
        y <<= 15;
        h_raw = tw->h;
        h = ((-h_raw) & 0xFF) >> 3;
        slots[3] = h;

        command = (x << 10) | 0xE2000000;
        result = y | command | (h << 5) | w;
    }

    return result;
}

// cc: unknown
long Gpu_CheckTimeout(void) {
    long intrMask;
    long state;
    long result;
    long *dc;
    volatile u_long *gp1ForLog;
    long pending;
    long gpuTail;

    switch (0) { default:
    if (g_GpuTimeoutDeadline >= VSync(-1)) {
        state = g_GpuTimeoutPolls++;
        if (state <= 0xF0000) {
            break;
        }
    }

    gp1ForLog = g_GpuGp1;
    (void)*gp1ForLog;
    pending = g_GpuQueueWriteIdx;
    gpuTail = g_GpuQueueReadIdx;
    printf(g_MsgGpuTimeout, (pending - gpuTail) & 0x3F, *gp1ForLog, *g_GpuDmaChcr, *g_GpuDmaMadr);
    dc = (long *)&g_GpuLastCb;
    asm("" : "=r"(dc) : "0"(dc));
    printf(g_MsgGpuTimeoutCallback, *dc, g_GpuLastCbArg, g_GpuLastCbData);

    intrMask = SetIntrMask(0);
    g_GpuQueueReadIdx = 0;
    state = g_GpuQueueReadIdx;
    g_GpuResetIntrMask = intrMask;
    g_GpuQueueWriteIdx = state;

    *g_GpuDmaChcr = 0x401;
    *g_GpuDpcr |= 0x800;
    *g_GpuGp1 = 0x02000000;
    *g_GpuGp1 = 0x01000000;
    SetIntrMask(g_GpuResetIntrMask);
    result = -1;
    return result;

    }
    result = 0;

    return result;
}

// cc: unknown
long Gpu_ClearImage(short *env, u_long rgb) {
    {
        long x = env[2];
        long value;
        if (x >= 0) {
            volatile u_short *p = &g_VramWidth;
            long mm;
            value = *p;
            value = (short)value;
            mm = value - 1;
            value = mm < x;
            if (value != 0) {
                x = mm;
            }
            value = x;
        } else {
            value = 0;
        }
        env[2] = value;
    }

    {
        long x = env[3];
        if (x >= 0) {
            volatile u_short *p = &g_VramHeight;
            long mm;
            long c;
            c = *p;
            c = (short)c;
            mm = c - 1;
            c = mm < x;
            if (c != 0) {
                x = mm;
            }
        } else {
            x = 0;
        }
        env[3] = x;
    }

    if ((((u_short *)env)[0] & 0x3F) != 0 || (((u_short *)env)[2] & 0x3F) != 0) {
        u_long *p8 = &g_ClearImagePacket[8];
        u_long c3 = 0xE3000000;
        u_long c5 = 0xE5000000;
        g_ClearImagePacket[0] = ((u_long)p8 & 0xFFFFFF) | 0x07000000;
        g_ClearImagePacket[1] = c3;
        g_ClearImagePacket[2] = 0xE4FFFFFF;
        g_ClearImagePacket[3] = c5;
        g_ClearImagePacket[4] = 0xE6000000;
        g_ClearImagePacket[5] = (rgb & 0xFFFFFF) | 0x60000000;
        g_ClearImagePacket[6] = ((u_long *)env)[0];
        g_ClearImagePacket[7] = ((u_long *)env)[1];
        *p8 = 0x03FFFFFF;
        g_ClearImagePacket[9] = _param(3) | c3;
        g_ClearImagePacket[10] = _param(4) | 0xE4000000;
        g_ClearImagePacket[11] = _param(5) | c5;
    } else {
        g_ClearImagePacket[0] = 0x04FFFFFF;
        g_ClearImagePacket[1] = 0xE6000000;
        g_ClearImagePacket[2] = (rgb & 0xFFFFFF) | 0x02000000;
        g_ClearImagePacket[3] = ((u_long *)env)[0];
        g_ClearImagePacket[4] = ((u_long *)env)[1];
    }

    Gpu_StartDmaTransfer(&g_ClearImagePacket[0]);
    return 0;
}

// cc: unknown
long Gpu_ClearOTagDma(u_long *ot, long count) {
    long size;
    u_long mask;
    volatile u_long *status;
    long offset;

    size = count;
    status = g_GpuDpcr;
    *status |= 0x08000000;
    *g_OtcDmaChcr = 0;
    offset = (size * 4) - 4;
    ot = (u_long *)((u_char *)ot + offset);
    *g_OtcDmaMadr = (u_long)ot;
    *g_OtcDmaBcr = size;
    *g_OtcDmaChcr = 0x11000002;
    Gpu_ArmTimeout();

    if ((*g_OtcDmaChcr & 0x01000000) != 0) {
        mask = 0x01000000;
        while (1) {
            u_long statusValue;

            if (Gpu_CheckTimeout() != 0) {
                return -1;
            }
            statusValue = *g_OtcDmaChcr;
            statusValue &= mask;
            if (statusValue == 0) {
                break;
            }
        }
    }
    return size;
}

// cc: maspsx
int Gpu_DmaTimeoutCheck(void) {
    int now;
    int count;
    int old_count;
    int *counter;
    int mask;
    volatile u32 *ptr;
    volatile u32 *gp1;
    u32 head;

    now = VSync(-1);
    if (g_GpuDmaTimeoutDeadline >= now) {
        counter = &g_GpuDmaWaitLoopCounter;
        count = *counter;
        old_count = count;
        count = count + 1;
        *counter = count;
        if (old_count <= 0xF0000) {
            goto return_zero;
        }
    }

    gp1 = g_GpuGp1Ptr;
    (void)*gp1;
    head = g_GpuDmaQueueHead;

    printf(g_GpuTimeoutFormat,
           (head - g_GpuDmaQueueTail) & 0x3F,
           *gp1,
           *g_GpuDmaChcrPtr,
           *g_GpuDmaMadrPtr);

    mask = SetIntrMask(0);
    g_GpuDmaQueueTail = 0;
    g_GpuSavedIntrMaskDma = mask;
    g_GpuDmaQueueHead = g_GpuDmaQueueTail;

    *g_GpuDmaChcrPtr = 0x401;
    ptr = g_GpuDmaControlRegPtr;
    *ptr = *ptr | 0x800;
    *g_GpuGp1Ptr = 0x02000000;
    *g_GpuGp1Ptr = 0x01000000;
    SetIntrMask(g_GpuSavedIntrMaskDma);
    return -1;

return_zero:
    return 0;
}

// cc: maspsx
int Gpu_DmaVramTransfer(RECT *rect, unsigned int color) {
    unsigned short width, height;
    if (rect->w >= 0) {
        if (g_GpuMaxWidth - 1 < rect->w) width = g_GpuMaxWidth - 1;
        else width = rect->w;
    } else width = 0;
    rect->w = width;
    if (rect->h >= 0) {
        if (g_GpuMaxHeight - 1 < rect->h) height = g_GpuMaxHeight - 1;
        else height = rect->h;
    } else height = 0;
    rect->h = height;
    if ((rect->x & 63) || (rect->w & 63)) {
        g_GpuVramFillPacket[0] = ((unsigned int)g_GpuVramFillTailPacket & 0xFFFFFF) | 0x08000000;
        g_GpuVramFillPacket[1] = 0xE3000000;
        g_GpuVramFillPacket[2] = 0xE4FFFFFF;
        g_GpuVramFillPacket[3] = 0xE5000000;
        g_GpuVramFillPacket[4] = 0xE6000000;
        g_GpuVramFillPacket[5] = 0xE1000000 | (*g_GpuGp1Ptr & 0x7FF) | ((color >> 31) << 10);
        g_GpuVramFillPacket[6] = (color & 0xFFFFFF) | 0x60000000;
        g_GpuVramFillPacket[7] = ((GpuRectWords *)rect)->position;
        g_GpuVramFillPacket[8] = ((GpuRectWords *)rect)->size;
        g_GpuVramFillTailPacket[0] = 0x03FFFFFF;
        g_GpuVramFillTailPacket[1] = _param(3) | 0xE3000000;
        g_GpuVramFillTailPacket[2] = _param(4) | 0xE4000000;
        g_GpuVramFillTailPacket[3] = _param(5) | 0xE5000000;
    } else {
        g_GpuVramFillPacket[0] = 0x05FFFFFF;
        g_GpuVramFillPacket[1] = 0xE6000000;
        g_GpuVramFillPacket[2] = 0xE1000000 | (*g_GpuGp1Ptr & 0x7FF) | ((color >> 31) << 10);
        g_GpuVramFillPacket[3] = (color & 0xFFFFFF) | 0x02000000;
        g_GpuVramFillPacket[4] = ((GpuRectWords *)rect)->position;
        g_GpuVramFillPacket[5] = ((GpuRectWords *)rect)->size;
    }
    {
        Gpu_StartDmaTransfer((unsigned int)g_GpuVramFillPacket);
    }
    {
        int result = 0;
        asm volatile("" : "+r"(result));
        return result;
    }
}

// cc: maspsx
int Gpu_DrainDmaQueue(int mode) {
    int queued;
    if (mode == 0) {
        Gpu_ResetDmaWaitTimer();
        goto checkQueue;
    retryQueue:
        Gpu_SetDisplayBuffer();
        if (Gpu_DmaTimeoutCheck()) return -1;
    checkQueue:
        if (g_GpuDmaQueueHead != g_GpuDmaQueueTail) goto retryQueue;
        goto checkHardware;
    retryHardware:
        if (Gpu_DmaTimeoutCheck()) return -1;
    checkHardware:
        if (*g_GpuDmaChcrPtr & 0x01000000) goto retryHardware;
        if (!(readGpuStatus() & 0x04000000)) goto retryHardware;
        return 0;
    }
    queued = (g_GpuDmaQueueHead - g_GpuDmaQueueTail) & 63;
    if (queued) Gpu_SetDisplayBuffer();
    if ((*g_GpuDmaChcrPtr & 0x01000000) || !(readGpuStatus() & 0x04000000)) {
        return queued ? queued : 1;
    }
    return queued;
}

// cc: unknown
long Gpu_DrawSync(long mode) {
    long pending;

    if (mode == 0) {
        Gpu_ArmTimeout();
        switch (0) { default:
        break;

retry:
        Gpu_ExecuteQueue();
        if (Gpu_CheckTimeout() != 0) {
            return -1;
        }

        }
        if (!(g_GpuQueueWriteIdx == g_GpuQueueReadIdx)) {
        goto retry;

waitReady:
        if (Gpu_CheckTimeout() != 0) {
            return -1;
        }

        }
        if (!(*g_GpuDmaChcr & 0x01000000)) {

        if (*g_GpuGp1 & 0x04000000) {
            return 0;
        }
        }
        goto waitReady;
    }

    pending = (g_GpuQueueWriteIdx - g_GpuQueueReadIdx) & 0x3F;
    switch (0) { default:
    if (pending != 0) {
        Gpu_ExecuteQueue();
    }

    if (*g_GpuDmaChcr & 0x01000000) {
    } else {

    if (*g_GpuGp1 & 0x04000000) {
        break;
    }

    }
    if (pending == 0) {
        return 1;
    }
    return pending;

    }
    return pending;
}

// cc: unknown
long Gpu_ExecuteQueue(void) {
    if (*g_GpuDmaChcr & 0x01000000) {
        return 1;
    }

    g_ExecQueueIntrMask = SetIntrMask(0);

    if (g_GpuQueueWriteIdx != g_GpuQueueReadIdx) {
        while ((*g_GpuDmaChcr & 0x01000000) == 0) {
            if ((((g_GpuQueueReadIdx + 1) & 0x3f) == g_GpuQueueWriteIdx) &&
                (*(volatile long *)(u_char *)&g_DrawSyncCallback == 0)) {
                DMACallback(2, 0);
            }

            while ((*g_GpuGp1 & 0x04000000) == 0) {
                ;
            }

            g_GpuQueue[g_GpuQueueReadIdx].cb(g_GpuQueue[g_GpuQueueReadIdx].arg,
                                      g_GpuQueue[g_GpuQueueReadIdx].tag);
            g_GpuLastCb.cb = g_GpuQueue[g_GpuQueueReadIdx].cb;
            g_GpuLastCb.arg = g_GpuQueue[g_GpuQueueReadIdx].arg;
            g_GpuLastCb.tag = g_GpuQueue[g_GpuQueueReadIdx].tag;

            g_GpuQueueReadIdx = (g_GpuQueueReadIdx + 1) & 0x3f;
            if (g_GpuQueueWriteIdx == g_GpuQueueReadIdx) {
                break;
            }
        }
    }

    SetIntrMask(g_ExecQueueIntrMask);

    if ((g_GpuQueueWriteIdx == g_GpuQueueReadIdx) && ((*g_GpuDmaChcr & 0x01000000) == 0) &&
        (*(volatile long *)g_DrawSyncCbPending != 0) && (g_DrawSyncCallback != 0)) {
        *(volatile long *)g_DrawSyncCbPending = 0;
        ((void (*)(void))g_DrawSyncCallback)();
    }

    return (g_GpuQueueWriteIdx - g_GpuQueueReadIdx) & 0x3f;
}

// cc: maspsx
int Gpu_FlushDisplayBuffer(RECT *rect, unsigned int *data)
{
    int words, remainder, blocks;
    unsigned int commandStatus;
    unsigned int readStatus;
    unsigned int firstMask;
    int firstEnd;
    unsigned short width, height;
    Gpu_ResetDmaWaitTimer();
    if (rect->w >= 0) {
        if (g_GpuMaxWidth < rect->w) width = g_GpuMaxWidth;
        else width = rect->w;
    } else width = 0;
    rect->w = width;
    if (rect->h >= 0) {
        if (g_GpuMaxHeight < rect->h) height = g_GpuMaxHeight;
        else height = rect->h;
    } else height = 0;
    rect->h = height;
    words = (rect->w * rect->h + 1) / 2;
    if (words <= 0) return -1;
    remainder = words % 16;
    asm volatile("" : "+r"(rect));
    blocks = words / 16;
    commandStatus = *g_GpuDmaRegisterWindow.gp1;
    /* The initial test and retry loop materialize their masks separately. */
    asm volatile("" : "+r"(commandStatus));
    firstMask = 0x04000000;
    asm volatile("" : "+r"(firstMask) : "r"(commandStatus));
    commandStatus &= firstMask;
    if (!commandStatus) {
        do {
            if (Gpu_DmaTimeoutCheck()) return -1;
        } while (!(*g_GpuDmaRegisterWindow.gp1 & 0x04000000));
    }
    *g_GpuDmaRegisterWindow.gp1 = 0x04000000;
    *g_GpuGp0Ptr = 0x01000000;
    *g_GpuGp0Ptr = 0xC0000000;
    *g_GpuGp0Ptr = ((GpuRectWords *)rect)->position;
    *g_GpuGp0Ptr = ((GpuRectWords *)rect)->size;
    readStatus = *g_GpuDmaRegisterWindow.gp1;
    asm volatile("" : "+r"(readStatus));
    firstMask = 0x08000000;
    asm volatile("" : "+r"(firstMask) : "r"(readStatus));
    readStatus &= firstMask;
    if (!readStatus) {
        do {
            if (Gpu_DmaTimeoutCheck()) return -1;
        } while (!(*g_GpuDmaRegisterWindow.gp1 & 0x08000000));
    }
    --remainder;
    firstEnd = -1;
    /* Keep the retry loop's sentinel independent of the initial test. */
    asm volatile("" : "+r"(firstEnd) : "r"(remainder));
    if (remainder != firstEnd) {
        do {
            *data++ = *g_GpuGp0Ptr;
        } while (--remainder != -1);
    }
    if (blocks) {
        *g_GpuDmaRegisterWindow.gp1 = 0x04000003;
        *g_GpuDmaRegisterWindow.madr = (unsigned int)data;
        *g_GpuDmaRegisterWindow.bcr = (blocks << 16) | 16;
        *g_GpuDmaRegisterWindow.chcr = 0x01000200;
    }
    return 0;
}

// cc: maspsx
int Gpu_GetControlMirrorByte(int index) {
    return g_GpuControlRegMirror[index];
}

// cc: maspsx
int Gpu_InitDmaQueue(int mode) {
    int saved_mask;
    int channel;

    saved_mask = SetIntrMask(0);
    g_GpuDmaQueueTail = 0;
    g_GpuSavedIntrMaskDma = saved_mask;
    g_GpuDmaQueueHead = g_GpuDmaQueueTail;

    channel = mode & 7;
    switch (channel) {
    case 0:
    case 5:
        *g_GpuDmaChcrPtr = 0x401;
        *g_GpuDmaControlRegPtr |= 0x800;
        *g_GpuGp1Ptr = 0;
        GPU_memset(g_GpuControlRegMirror, 0, 0x100);
        GPU_memset((unsigned char *)g_GpuDmaQueue, 0, 0x1800);
        break;

    case 1:
    case 3:
        *g_GpuDmaChcrPtr = 0x401;
        *g_GpuDmaControlRegPtr |= 0x800;
        *g_GpuGp1Ptr = 0x02000000;
        *g_GpuGp1Ptr = 0x01000000;
        break;
    }

    SetIntrMask(g_GpuSavedIntrMaskDma);

    if ((mode & 7) == 0) {
        return Gpu_QueryStatus(mode);
    }

    return 0;
}

// cc: unknown
long Gpu_LoadImage(GpuRectPacked *rect, u_long *src) {
    GpuRectPacked *savedRect;
    u_long *current;
    long rem;
    long blocks;
    long mode;
    u_long readyMask;
    u_long dmaCommand;
    register long w asm("$4");
    register long transferValue asm("$2");
    long halfWords;
    register long quotient asm("$3");
    u_long status;
    u_long gpCommand;
    volatile u_long *dmaSizeReg;
    short h;
    short clippedW;
    short clippedH;
    volatile long framePadding[2];

    savedRect = rect;
    asm("" : "=r"(savedRect) : "0"(savedRect));
    current = src;
    Gpu_ArmTimeout();

    w = savedRect->w;
    mode = 0;
    clippedW = w;
    if (w >= 0) {
        volatile u_short *width = &g_VramWidth;

        if ((short)*width < w) {
            clippedW = *width;
        }
    } else {
        clippedW = 0;
    }
    savedRect->w = clippedW;

    h = savedRect->h;
    if (h >= 0) {
        volatile u_short *height = &g_VramHeight;

        if ((short)*height < h) {
            clippedH = *height;
        } else {
            clippedH = h;
        }
    } else {
        clippedH = 0;
    }
    transferValue = savedRect->w * clippedH;
    savedRect->h = clippedH;
    transferValue++;
    transferValue += (u_long)transferValue >> 31;
    halfWords = transferValue >> 1;
    if (halfWords <= 0) {
        return -1;
    }
    rem = transferValue >> 5;
    asm("" : "=r"(rem) : "0"(rem));
    quotient = rem;
    transferValue = quotient << 4;
    rem = halfWords - transferValue;
    blocks = quotient;

    if ((*g_GpuGp1 & 0x04000000) == 0) {
        readyMask = 0x04000000;
        do {
            if (Gpu_CheckTimeout() != 0) {
                return -1;
            }
            status = *g_GpuGp1;
            status &= readyMask;
        } while (status == 0);
    }

    *g_GpuGp1 = 0x04000000;
    *g_GpuGp0 = 0x01000000;
    *g_GpuGp0 = mode ? 0xB0000000 : 0xA0000000;
    *g_GpuGp0 = savedRect->xy;
    *g_GpuGp0 = *(u_long *)&savedRect->w;

    rem--;
    if (rem != -1) {
        do {
            *g_GpuGp0 = *current;
            current++;
            rem--;
        } while (rem != -1);
    }

    if (blocks != 0) {
        gpCommand = 0x04000000;
        transferValue = (u_long)g_GpuGp1;
        gpCommand |= 2;
        *(volatile u_long *)transferValue = gpCommand;
        transferValue = (u_long)g_GpuDmaMadr;
        dmaCommand = 0x01000000;
        *(volatile u_long *)transferValue = (u_long)current;
        transferValue = blocks << 16;
        dmaSizeReg = g_GpuDmaBcr;
        transferValue |= 0x10;
        *dmaSizeReg = transferValue;
        transferValue = (u_long)g_GpuDmaChcr;
        dmaCommand |= 0x201;
        *(volatile u_long *)transferValue = dmaCommand;
    }
    return 0;
}

// cc: unknown
long Gpu_LoadTexImageAndGetTPage(void *pixels, long mode, long x, long y, long w, long h, long abr) {
    Rect rect;
    long width;

    rect.x = y;
    rect.y = w;
    rect.h = abr;

    switch (mode) {
    case 0:
    width = h;
    if (width < 0) {
        width += 3;
    }
    rect.w = width >> 2;
    break;

    case 1:
    width = h;
    width += (u_long)h >> 31;
    rect.w = width >> 1;
    break;

    case 2:
    rect.w = h;
    break;
    }

    LoadImage(&rect, pixels);
    return GetTPage(mode, x, y, w) & 0xFFFF;
}

// cc: unknown
long Gpu_ProbeType(u_long probe) {
    volatile u_long *gp0;
    u_long status;

    *g_GpuGp1 = 0x10000007;
    gp0 = g_GpuGp0;
    status = *gp0 & 0xFFFFFF;

    if (status != 2) {
        *gp0 = (*g_GpuGp1 & 0x3FFF) | 0xE1001000;
        *g_GpuGp0;

        if ((*g_GpuGp1 & 0x1000) == 0) {
            return 0;
        }

        if ((probe & 8) == 0) {
            return 1;
        }

        *g_GpuGp1 = 0x20000504;
        return 2;
    }

    if ((probe & 8) == 0) {
        return 3;
    }

    *g_GpuGp1 = 0x9000001;
    return 4;
}

// cc: maspsx
int Gpu_QueryStatus(int arg0) {
    u32 status;

    *g_GpuGp1Ptr = 0x10000007;
    status = GPU_GP0_PORT & 0xFFFFFF;
    if (status != 2) {
        GPU_GP0_PORT = (*g_GpuGp1Ptr & 0x3FFF) | 0xE1001000;
        (void)GPU_GP0_PORT;
        return 0;
    }
    if ((arg0 & 8) == 0) {
        return 1;
    }
    *g_GpuGp1Ptr = 0x09000001;
    return 2;
}

// cc: unknown
long Gpu_Reset(u_long mode) {
    long intrMask;
    long state;

    intrMask = SetIntrMask(0);
    g_GpuQueueReadIdx = 0;
    state = g_GpuQueueReadIdx;
    g_GpuResetIntrMask = intrMask;
    g_GpuQueueWriteIdx = state;

    switch (mode % 8) {
    case 0:
        *g_GpuDmaChcr = 0x401;
        *g_GpuDpcr |= 0x800;
        *g_GpuGp1 = 0;
        MemFill(g_GpuGp1Mirror, 0, 0x100);
        MemFill((u_char *)g_GpuQueue, 0, 0x1800);
        break;
    case 1:
        *g_GpuDmaChcr = 0x401;
        *g_GpuDpcr |= 0x800;
        *g_GpuGp1 = 0x02000000;
        *g_GpuGp1 = 0x01000000;
        break;
    }

    SetIntrMask(g_GpuResetIntrMask);

    if ((mode % 8) == 0) {
        return Gpu_ProbeType(mode);
    }

    return 0;
}

// cc: maspsx
void Gpu_ResetDmaWaitTimer(void) {
    g_GpuDmaTimeoutDeadline = VSync(-1) + 0xF0;
    g_GpuDmaWaitLoopCounter = 0;
}

// cc: maspsx
void Gpu_RestoreDmaCallback(void) {
    DMACallback(2, (PsyqInterruptHandler)Gpu_SetDisplayBuffer);
}

// cc: maspsx
static inline void Gpu_SendDisplayRange(unsigned start, unsigned end,
                                       unsigned mask, unsigned shift, unsigned command) {
    register unsigned y asm("$3") = (end & mask) << shift;
    unsigned x = start & mask;
    register unsigned opcode = command;
    GpuCallbacks *ops = g_GpuCallbacks;
    x |= opcode;
    ops->callback10(y | x);
}

// cc: maspsx
int Gpu_SendOtChain(unsigned int *table, int count)
{
    unsigned int status;
    unsigned int firstMask;
    int busyBit;
    *g_GpuDmaControlRegPtr |= 0x08000000;
    *g_GpuOtDmaChcrPtr = 0;
    *g_GpuOtDmaMadrPtr = PSX_ADDRESS(&table[count - 1]);
    *g_GpuOtDmaBcrPtr = count;
    /* This store occupies the following call's delay slot in retail. */
    *(unsigned int *)g_GpuOtDmaChcrPtr = 0x11000002;
    Gpu_ResetDmaWaitTimer();
    status = *g_GpuOtDmaChcrPtr;
    /* Keep the first status test separate from the loop's invariant mask. */
    asm volatile("" : "+r"(status), "+r"(count));
    busyBit = 0x01000000;
    firstMask = busyBit;
    asm volatile("" : "+r"(firstMask) : "r"(status));
    if (status & firstMask) {
        asm volatile("" : : "r"(count));
        do {
            if (Gpu_DmaTimeoutCheck()) return -1;
        } while (*g_GpuOtDmaChcrPtr & 0x01000000);
    }
    return count;
}

// cc: maspsx
int Gpu_SetDisplayBuffer(void) {
    register u32 readyMask;
    register u32 busyMask;

    if (*g_GpuDmaChcrPtr & 0x01000000) return 1;
    g_GpuSavedIntrMaskDrain = SetIntrMask(0);
    if (g_GpuDmaQueueHead != g_GpuDmaQueueTail && !(*g_GpuDmaChcrPtr & 0x01000000)) {
        readyMask = 0x04000000;
        busyMask = 0x01000000;
        do {
            if (((g_GpuDmaQueueTail + 1) & 63) == g_GpuDmaQueueHead &&
                g_GpuSystemState.drawSyncCallback == 0) {
                DMACallback(2, 0);
            }
            {
                register volatile u32 *gp1 = (volatile u32 *)g_GpuDmaRegisterWindow.gp1;
                if (!(*gp1 & readyMask)) {
                    register u32 ready = 0x04000000;
                    do {} while (!(*gp1 & ready));
                }
            }
            {
                register u32 fnIndex asm("$5");
                register u32 argIndex;
                register u32 argOffset asm("$2");
                register u32 fnOffset;
                register u32 arg0;
                register u32 arg1Index;
                u32 arg1Offset;
                register u32 arg1;
                void (*function)(u32, u32);
                /* Keep the three separate reads of the interrupt-visible tail. */
                fnIndex = g_GpuDmaQueueTail;
                argIndex = g_GpuDmaQueueTail;
                argOffset = argIndex * sizeof(GpuQueueEntry);
                fnOffset = fnIndex * 3;
                {
                    GpuQueueEntryAddress at;
                    at.entry = g_GpuDmaQueue;
                    at.word += argOffset;
                    arg0 = at.entry->argument0;
                }
                asm volatile("" : "=r"(arg0), "=r"(fnOffset)
                             : "0"(arg0), "1"(fnOffset) : "memory");
                arg1Index = g_GpuDmaQueueTail;
                fnOffset <<= 5;
                arg1Offset = arg1Index * sizeof(GpuQueueEntry);
                {
                    GpuQueueEntryAddress at;
                    at.entry = g_GpuDmaQueue;
                    at.word += arg1Offset;
                    arg1 = at.entry->argument1;
                }
                {
                    GpuQueueEntryAddress at;
                    at.entry = g_GpuDmaQueue;
                    at.word += fnOffset;
                    function = at.entry->function;
                }
                function(arg0, arg1);
            }
            g_GpuDmaQueueTail = (g_GpuDmaQueueTail + 1) & 63;
        } while (g_GpuDmaQueueHead != g_GpuDmaQueueTail && !(*g_GpuDmaChcrPtr & busyMask));
    }
    SetIntrMask(g_GpuSavedIntrMaskDrain);
    if (g_GpuDmaQueueHead == g_GpuDmaQueueTail) {
        register u32 status = *(volatile u32 *)g_GpuDmaChcrPtr;
        u32 mask;
        mask = 0x01000000;
        if (!(status & mask)) {
            register u32 *pending = &g_GpuSystemState.syncCallbackPending;
                        if (*pending) {
                void (*callback)(void) = *(void (**)(void))(pending + 1);
                if (callback) {
                    register GpuDebugState *base = (GpuDebugState *)((char *)pending - 8);
                    asm volatile("" : "=r"(base) : "0"(base));
                    base->syncCallbackPending = 0;
                    asm volatile("" ::: "memory");
                    callback();
                }
            }
        }
    }
    return (g_GpuDmaQueueHead - g_GpuDmaQueueTail) & 63;
}

// cc: maspsx
void Gpu_SetDrawEnvBack(DR_ENV *packet, DRAWENV *env)
{
    RECT rect;
    unsigned int *words = (unsigned int *)packet;
    int n;
    words[1] = Gpu_BuildDrawAreaTopLeftCmd(env->clip.x, env->clip.y);
    words[2] = Gpu_BuildDrawAreaBottomRightCmd(
        (short)(env->clip.w + env->clip.x - 1), (short)(env->clip.y + env->clip.h - 1));
    words[3] = Gpu_BuildDrawOffsetCmd(env->ofs[0], env->ofs[1]);
    words[4] = Gpu_BuildDrawModeCmd(env->dfe, env->dtd, env->tpage);
    words[5] = Gpu_BuildTexWindowCmd((GpuTextureWindowRectBytes *)&env->tw);
    words[6] = 0xE6000000;
    n = 7;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        rect.w = rect.w < 0 ? 0 : rect.w > g_GpuSystemState.width - 1 ? g_GpuSystemState.width - 1 : rect.w;
        rect.h = rect.h < 0 ? 0 : rect.h > g_GpuSystemState.height - 1 ? g_GpuSystemState.height - 1 : rect.h;
        if ((rect.x & 63) || (rect.w & 63)) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            words[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            words[n++] = *(unsigned int *)&rect.x;
            words[n++] = *(unsigned int *)&rect.w;
        } else {
            words[n++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            words[n++] = *(unsigned int *)&rect.x;
            words[n++] = *(unsigned int *)&rect.w;
        }
    }
    ((unsigned char *)words)[3] = n - 1;
}

// cc: maspsx
void Gpu_StartDmaTransfer(unsigned int value) {
    *g_GpuGp1Ptr = 0x4000002;
    *g_GpuDmaMadrPtr = value;
    *g_GpuDmaBcrPtr = 0;
    *g_GpuDmaChcrPtr = 0x1000401;
}

// cc: unknown
long Gpu_StoreImage(GpuRectPacked *rect, u_long *dst) {
    short w;
    short h;
    short cw;
    short ch;
    long area;
    long blocks;
    long rem;

    Gpu_ArmTimeout();

    w = rect->w;
    if (w >= 0) {
        volatile u_short *p = &g_VramWidth;
        if ((short)*p < w) {
            cw = *p;
        } else {
            cw = w;
        }
    } else {
        cw = 0;
    }
    rect->w = cw;

    h = rect->h;
    if (h >= 0) {
        volatile u_short *q = &g_VramHeight;
        if ((short)*q < h) {
            ch = *q;
        } else {
            ch = h;
        }
    } else {
        ch = 0;
    }
    rect->h = ch;

    area = (rect->w * ch + 1) / 2;
    if (area <= 0) {
        return -1;
    }
    rem = area % 16;
    blocks = area / 16;

    if ((*g_GpuGp1 & 0x04000000) == 0) {
        do {
            if (Gpu_CheckTimeout() != 0) {
                return -1;
            }
        } while ((*g_GpuGp1 & 0x04000000) == 0);
    }

    *g_GpuGp1 = 0x04000000;
    *g_GpuGp0 = 0x01000000;
    *g_GpuGp0 = 0xC0000000;
    *g_GpuGp0 = rect->xy;
    *g_GpuGp0 = *(u_long *)&rect->w;

    if ((*g_GpuGp1 & 0x08000000) == 0) {
        do {
            if (Gpu_CheckTimeout() != 0) {
                return -1;
            }
        } while ((*g_GpuGp1 & 0x08000000) == 0);
    }

    rem--;
    if (rem != -1) {
        do {
            *dst = *g_GpuGp0;
            rem--;
            dst++;
        } while (rem != -1);
    }

    if (blocks != 0) {
        *g_GpuGp1 = 0x04000003;
        *g_GpuDmaMadr = (u_long)dst;
        *g_GpuDmaBcr = (blocks << 16) | 0x10;
        *g_GpuDmaChcr = 0x01000200;
    }
    return 0;
}

// cc: maspsx
void Gpu_SubmitPacket(GpuQueueFunction function, u32 *source, u32 argument) {
    Gpu_SwapDisplayBuffers(function, source, 0, argument);
}

// cc: maspsx
int Gpu_SwapDisplayBuffers(void (*function)(u32, u32), u32 *source, int size, u32 argument) {
    int i;
    GpuDebugState *state;

    Gpu_ResetDmaWaitTimer();
    while (((g_GpuDmaQueueHead + 1) & 63) == g_GpuDmaQueueTail) {
        if (Gpu_DmaTimeoutCheck()) return -1;
        Gpu_SetDisplayBuffer();
    }
    g_GpuSavedIntrMask = SetIntrMask(0);
    state = &g_GpuSystemState;
    state->syncCallbackPending = 1;
    if (state->queueState.queue) {
        register u32 status;
        register u32 mask;
        if (g_GpuDmaQueueHead != g_GpuDmaQueueTail) goto queued;
        status = *(volatile u32 *)g_GpuDmaChcrPtr;
        mask = 0x01000000;
        if (status & mask) goto queued;
        if (state->drawSyncCallback) goto queued;
    }
    {
        register volatile u32 *gp1 = (volatile u32 *)g_GpuDmaRegisterWindow.gp1;
        register u32 ready = 0x04000000;
        do {} while (!(*gp1 & ready));
        function(PSX_ADDRESS(source), argument);
        SetIntrMask(g_GpuSavedIntrMask);
        return 0;
    }

queued:
    DMACallback(2, (PsyqInterruptHandler)Gpu_SetDisplayBuffer);
    i = 0;
    if (size) {
        register u32 *base = g_GpuDmaQueue[0].packet;
        register u32 *cursor = source;
        for (; i < size / 4;) {
            register u32 offset = i * 4;
            register u32 value = *cursor++;
            register u32 head;
            u32 entry;
            head = g_GpuDmaQueueHead;
            i++;
            entry = head * sizeof(GpuQueueEntry);
            entry += PSX_ADDRESS(base);
            offset += entry;
            *(u32 *)offset = value;
            asm volatile("" ::: "memory");
        }
        g_GpuDmaQueue[g_GpuDmaQueueHead].argument0 = PSX_ADDRESS(g_GpuDmaQueue[g_GpuDmaQueueHead].packet);
    } else {
        g_GpuDmaQueue[g_GpuDmaQueueHead].argument0 = PSX_ADDRESS(source);
    }
    g_GpuDmaQueue[g_GpuDmaQueueHead].argument1 = argument;
    asm volatile("" ::: "memory");
    g_GpuDmaQueue[g_GpuDmaQueueHead].function = function;
    asm volatile("" ::: "memory");
    g_GpuDmaQueueHead = (g_GpuDmaQueueHead + 1) & 63;
    SetIntrMask(g_GpuSavedIntrMask);
    Gpu_SetDisplayBuffer();
    return (g_GpuDmaQueueHead - g_GpuDmaQueueTail) & 63;
}

// cc: maspsx
int Gpu_WaitDmaComplete(RECT *rect, unsigned int *data)
{
    int words, remainder, blocks;
    register int variant asm("$21");
    unsigned int status;
    unsigned int firstMask;
    int readyBit;
    int firstEnd;
    unsigned int command;
    unsigned int *port;
    unsigned short width, height;
    Gpu_ResetDmaWaitTimer();
    variant = 0;
    if (rect->w >= 0) {
        if (g_GpuMaxWidth < rect->w) width = g_GpuMaxWidth;
        else width = rect->w;
    } else width = 0;
    rect->w = width;
    if (rect->h >= 0) {
        if (g_GpuMaxHeight < rect->h) height = g_GpuMaxHeight;
        else height = rect->h;
    } else height = 0;
    rect->h = height;
    words = (rect->w * rect->h + 1) / 2;
    if (words <= 0) return -1;
    remainder = words % 16;
    /* Retail retains the variant branch and this rectangle's register lifetime. */
    asm volatile("" : "+r"(variant), "+r"(rect));
    blocks = words / 16;
    status = *g_GpuDmaRegisterWindow.gp1;
    /* Keep the first readiness mask separate from the loop's invariant. */
    asm volatile("" : "+r"(status));
    readyBit = 0x04000000;
    firstMask = readyBit;
    asm volatile("" : "+r"(firstMask) : "r"(status));
    if (!(status & firstMask)) {
        do {
            if (Gpu_DmaTimeoutCheck()) return -1;
        } while (!(*g_GpuDmaRegisterWindow.gp1 & 0x04000000));
    }
    command = 0xA0000000;
    asm volatile("" : "+r"(command));
    *g_GpuDmaRegisterWindow.gp1 = 0x04000000;
    *g_GpuGp0Ptr = 0x01000000;
    port = g_GpuGp0Ptr;
    if (variant) command = 0xB0000000;
    *port = command;
    *g_GpuGp0Ptr = ((GpuRectWords *)rect)->position;
    *g_GpuGp0Ptr = ((GpuRectWords *)rect)->size;
    --remainder;
    firstEnd = -1;
    /* The loop materializes its own sentinel after this first test. */
    asm volatile("" : "+r"(firstEnd) : "r"(remainder));
    if (remainder != firstEnd) {
        do {
            *g_GpuGp0Ptr = *data++;
        } while (--remainder != -1);
    }
    if (blocks) {
        *g_GpuDmaRegisterWindow.gp1 = 0x04000002;
        *g_GpuDmaRegisterWindow.madr = (unsigned int)data;
        *g_GpuDmaRegisterWindow.bcr = (blocks << 16) | 16;
        *g_GpuDmaRegisterWindow.chcr = 0x01000201;
    }
    return 0;
}

// cc: maspsx
void Gpu_WriteControlAndMirror(unsigned int value) {
    unsigned int index;

    *g_GpuGp1Ptr = value;
    index = value >> 24;
    g_GpuControlRegMirror[index] = value;
}

// cc: maspsx
int Gpu_WriteDataWords(unsigned int *src, int count) {
    int remaining;
    remaining = count - 1;
    *g_GpuGp1Ptr = 0x4000000;
    if (count != 0) {
        do {
            *g_GpuGp0Ptr = *src++;
            remaining--;
        } while (remaining != -1);
    }
    return 0;
}

// cc: unknown
long Gpu_WriteGp0Words(u_long *src, long count) {
    long i;

    *g_GpuGp1 = 0x04000000;
    for (i = count - 1; i != -1; i--) {
        *g_GpuGp0 = *src;
        src++;
    }
    return 0;
}

// cc: unknown
void Gpu_WriteGp1(u_long command) {
    *g_GpuGp1 = command;
    g_GpuGp1Mirror[command / 16777216] = command;
}

// cc: MASPSX
s32 IsEndPrim(void *p) {
    return (*(u32 *)p & 0xffffff) == 0xffffff;
}

// cc: MASPSX
s32 IsIdleGPU(s32 max) {
    s32 i = 0;
    while (!(*D_80063D70_g & 0x04000000)) {
        if (max < i++) {
            return -1;
        }
    }
    return 0;
}

// cc: MASPSX
s32 MargePrim(u8 *p0, u8 *p1) {
    s32 len = p0[3] + p1[3] + 1;
    if (len > 0x10) {
        return -1;
    }
    p0[3] = len;
    *(u32 *)p1 = 0;
    return 0;
}

// cc: unknown
u_char *MemCopy(u_char *dst, u_char *src, long count) {
    u_char *ret;

    if (dst == 0) {
        return 0;
    }

    ret = dst;
    if (count > 0) {
        do {
            *dst = *src;
            src++;
            count--;
            dst++;
        } while (count > 0);
    }

    return ret;
}

// cc: unknown
void MemFill(u_char *dst, long value, long count) {
    volatile long unused;
    long i = count - 1;

    if (count != 0) {
        long end = -1;

        do {
            *dst = value;
            i--;
            dst++;
        } while (i != end);
    }
}

// cc: MASPSX
void *NextPrim(void *p) {
    return (void *)((*(u32 *)p & 0xffffff) | 0x80000000);
}

// cc: maspsx
static inline unsigned short *OpaqueHalfPointer(unsigned short *p) {
    asm("" : "=r"(p) : "0"(p));
    return p;
}

// cc: cc1-psx-26
void SetBlockFill(BLK_FILL* p) { setBlockFill(p); }

// cc: GCC 2.7.
extern void SetDrawArea(void *p, void *r)
{
    short   *rs = (short *)r;
    u_short *ru = (u_short *)r;
    ((char *)p)[3] = 2;
    ((int *)p)[1] = (int)_set_clip_tl(rs[0], rs[1]);
    ((int *)p)[2] = (int)_set_clip_br((short)(ru[0] + ru[2] - 1), (short)(ru[1] + ru[3] - 1));
}

// cc: gcc-2.7.2-psx
int SetDrawEnv2(DR_ENV* dr_env, DRAWENV* env) {
    DR_ENV* dr;
    RECT rect;
    s32 len=0;
    
    dr = dr_env;
    dr->code[0] = get_cs(env->clip.x, env->clip.y);
    dr->code[1] = get_ce(
                (s32)(((u32)(u16)(env->clip).w + (u32)(u16)(env->clip).x + -1) *
                      0x10000) >> 0x10,
                (s32)(((u32)(u16)(env->clip).y + (u32)(u16)(env->clip).h + -1) *
                      0x10000) >> 0x10
    );
    dr->code[2] = get_ofs(env->ofs[0], env->ofs[1]);
    dr->code[3] = get_mode(env->dfe, env->dtd, env->tpage);
    dr->code[4] = get_tw(&env->tw);
    dr->code[5]= 0xE6000000;
    len=7;
    if (env->isbg) {
        setRECT(&rect, env->clip.x, env->clip.y, env->clip.w, env->clip.h);
        rect.w = CLAMP(rect.w, 0, GEnv.w-1);
        rect.h = CLAMP(rect.h, 0, GEnv.h-1);
        if (rect.x & 0x3F || rect.w & 0x3F) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            (&dr->tag)[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            (&dr->tag)[len++] = LOW(rect.x);
            (&dr->tag)[len++] = LOW(rect.w);
            rect.x += env->ofs[0];
            rect.y += env->ofs[1];
        } else {
            (&dr->tag)[len++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            (&dr->tag)[len++] = LOW(rect.x);
            (&dr->tag)[len++] = LOW(rect.w);
        }
    }
    setlen(dr, len-1);
    return;
}

// cc: MASPSX
void SetDrawLoad(DRL *p, RECT_dl *r) {
    u32 len = (r->w * r->h + 1) / 2;
    u32 l = len + 4;
    if (len > 12) {
        l = 0;
    }
    ((u8 *)p)[3] = l;
    p->code[0] = 0xA0000000;
    p->code[1] = *(u32 *)&r->x;
    p->code[2] = *(u32 *)&r->w;
    p->code[l - 1] = 0x01000000;
}

// cc: GCC 2.7.
extern void SetDrawMode(void *p, int dfe, int dtd, int tpage, void *tw)
{
    ((char *)p)[3] = 2;
    ((int *)p)[1] = (int)_set_draw_mode(dfe, dtd, tpage & 0xffff);
    ((int *)p)[2] = (int)_get_tw(tw);
}

// cc: MASPSX
void SetDrawMove(u32 *p, RECT_m *r, s32 x, s32 y) {
    s32 len = 5;
    if (r->w == 0 || r->h == 0) {
        len = 0;
    }
    p[1] = 0x01000000;
    p[2] = 0x80000000;
    ((u8 *)p)[3] = len;
    p[3] = *(u32 *)&r->x;
    p[4] = (y << 16) | (x & 0xFFFF);
    p[5] = *(u32 *)&r->w;
}

// cc: GCC 2.7.
extern void SetDrawOffset(void *p, void *ofs)
{
    ((char *)p)[3] = 2;
    ((int *)p)[1] = (int)_set_draw_offset(((short *)ofs)[0], ((short *)ofs)[1]);
    ((int *)p)[2] = 0;
}

// cc: unknown
void SetDrawPacketTag(void *prim) {
    u8 *p = prim;

    p[3] = 3;
    p[7] = 2;
}

// cc: GCC 2.7.
extern void SetDrawStp(void *p, int pbw)
{
    ((char *)p)[3] = 2;
    ((int *)p)[1] = (int)(pbw ? 0xe6000001u : 0xe6000000u);
    ((int *)p)[2] = 0;
}

// cc: MASPSX
void SetDrawTPage(u8 *p, s32 dfe, s32 dtd, s32 tpage) {
    p[3] = 1;
    *(u32 *)(p + 4) = (dtd ? 0xe1000200 : 0xe1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}

// cc: GCC 2.7.
extern void SetDumpFnt(int id)
{
    if (id >= 0 && id <= _fnt_count) {
        _fnt_active = id;
        GPU_printf = FntPrint;
    }
}

// cc: GCC 2.7.
extern int SetGraphDebug(int level)
{
    int old = GEnv.debug;

    GEnv.debug = level;
    if (GEnv.debug) {
        GPU_printf("SetGraphDebug:level:%d,type:%d reverse:%d\n", GEnv.debug, GEnv.mode, GEnv._pad3);   /* @0x80056D44 */
    }
    return old;
}

// cc: GCC 2.7.
extern int SetGraphQueue(int mode)
{
    int old;

    old = GEnv.active;
    if (GEnv.debug >= 2) {
        GPU_printf("SetGrapQue(%d)...\n", mode);    /* @0x80056D70 (retail's own typo) */
    }
    if (mode != GEnv.active) {
        GEnv_drv->reset(1);
        GEnv.active = mode;
        DMACallback(2, 0);
    }
    return old;
}

// cc: cc1-psx-26
int SetGraphReverse(int mode) {
    int old = D_8002C270;

    if (D_8002C268 >= 2) {
        GPU_printf("SetGraphReverse(%d)...\n", mode);
    }

    D_8002C270 = mode;
    D_8002C260->ctl(
        CMD_SET_DISP_MODE | (D_8002C270 ? 0x80 : 0) | D_8002C260->getctl(8));
    if (D_8002C26C == 2) {
        D_8002C260->ctl(CMD_SET_VRAM_SIZE | (D_8002C270 ? 0x501 : 0x504));
    }
    return old;
}

// cc: unknown
void SetPrimAddr(u32 *prim, u32 addr) {
    ((P_TAG *)prim)->addr = addr;
}

// cc: GCC 2.7.
extern void SetPriority(void *p, int pbc, int pbw)
{
    int data;

    ((char *)p)[3] = 2;
    data = 0xe6000000;
    if (pbc) {
        data |= 2;
    }
    ((int *)p)[1] = data | (pbw != 0);
    ((int *)p)[2] = 0;
}

// cc: cc1-psx-26
void SetSemiTrans(void* p, int abe) { return setSemiTrans(p, abe); }

// cc: cc1-psx-26
void SetShadeTex(void* p, int tge) { return setShadeTex(p, tge); }

// cc: GCC 2.7.
extern void SetTexWindow(void *p, void *tw)
{
    ((char *)p)[3] = 2;
    ((int *)p)[1] = (int)_get_tw(tw);
    ((int *)p)[2] = 0;
}

// cc: GCC 2.7.
extern int _BlitClear(RECT *rect, u_long color)
{
    u_long *ptr;
    rect->w = CLAMP(rect->w, 0, GEnv.screenW - 1);
    rect->h = CLAMP(rect->h, 0, GEnv.screenH - 1);
    if (rect->x & 0x3f || rect->w & 0x3f) {
        /* unaligned: GP0 0x60 mono-rect under a full-screen clip, then restore the env */
        u_long *b = _blit_buf;
        u_long mask = 0x00ffffffu;
        u_long clip_br = 0xe4ffffffu;
        u_long last;
        ptr = D_8013EAD8;
        b[0] = ((u_long)ptr & mask) | 0x08000000u;            /* 8-word header -> restore block */
        b[1] = 0xe3000000u;                                   /* clip TL = 0,0 */
        b[2] = clip_br;                                        /* clip BR = max */
        b[3] = 0xe5000000u;                                   /* draw offset = 0,0 */
        b[4] = 0xe6000000u;                                   /* mask */
        b[5] = 0xe1000000u | (*GPU_GP1 & 0x7ff) | ((color >> 31) << 10);
        b[6] = 0x60000000u | (color & mask);
        b[7] = *(u_long *)rect;
        last = *((u_long *)rect + 1);
        ptr[0] = 0x03ffffffu;                                 /* restore block: 3 words, terminates */
        b[8] = last;
        ptr[1] = _get_gpuinfo(3) | 0xe3000000u;
        ptr[2] = _get_gpuinfo(4) | 0xe4000000u;
        ptr[3] = _get_gpuinfo(5) | 0xe5000000u;
    } else {
        /* 64-aligned: GP0 0x02 fast fill, list terminates immediately */
        u_long tag = 0x05ffffffu;
        u_long mask = 0x00ffffffu;
        /* MATCH (W78 source-only, 26 -> PASS 140/140): keep the aligned-arm
         * buffer alias transparent.  The former identity launder inflated its
         * local-alloc qty (9 refs), handing it $a0 before the status and command
         * quantities.  Without that fence the retail order is status=$a0,
         * command=$a1, buffer=$a2; no address fold occurs in this arm. */
        u_long *b = _blit_buf;
        b[0] = tag;
        b[1] = 0xe6000000u;
        b[2] = 0xe1000000u | (*GPU_GP1 & 0x7ff) | ((color >> 31) << 10);
        b[3] = 0x02000000u | (color & mask);
        b[4] = *(u_long *)rect;
        b[5] = *((u_long *)rect + 1);
    }
    _gpu_dma_chain(_blit_buf);
    {
        /* MATCH (W78, 2 -> PASS 140/140 on the historical 2.8.0 per-fn rung;
         * also a strict source-only reduction 28 -> 26): the tied return
         * carrier keeps v0=0 immediately after the call, before the epilogue
         * reload chain. */
        int result = 0;
        __asm__("" : "=r"(result) : "0"(result));
        return result;
    }
}

// cc: MASPSX
void _GPU_ResetCallback(void) {
    DMACallback(2, func_80013FF8);
}

// cc: cc1-psx-26
void _addque(void (*arg0)(int*, int), int* arg1, int arg2) {
    _addque2(arg0, arg1, 0, arg2);
}

// cc: cc1-psx-26
int _addque2(void (*arg0)(int*, int), int* arg1, int arg2, int arg3) {
    int temp_s0;
    int intrMask;
    int i;
    struct QueueItem* queueItem;

    intrMask = SetIntrMask(0);
    if (D_8002C274 == 0) {
        _sync(0);
        arg0(arg1, arg3);
        SetIntrMask(intrMask);
        return 0;
    }
    if ((_qin == _qout) && !(*DMA2_CHCR & 0x01000000)) {
        if (D_8002C278 != NULL) {
            DMACallback(2, _exeque);
        }
        while (!(*GPU_STATUS & 0x10000000)) {
        }
        arg0(arg1, arg3);
        SetIntrMask(intrMask);
        return 0;
    }
    temp_s0 = (_qin + 1) & 0x3F;
    if (temp_s0 == _qout) {
        set_alarm();
        while (temp_s0 == _qout) {
            if (get_alarm()) {
                SetIntrMask(intrMask);
                return -1;
            }
            _exeque();
        }
    }
    queueItem = &D_80037F54[_qin];
    _qin = temp_s0;
    queueItem->unk0 = NULL;
    if (arg2 != 0) {
        for (i = 0; i < (arg2 / 4); i++) {
            queueItem->unk[i] = arg1[i];
        }
        queueItem->unk4 = queueItem->unk;
    } else {
        queueItem->unk4 = arg1;
    }
    queueItem->unk8 = arg3;
    queueItem->unk0 = arg0;
    _exeque();
    SetIntrMask(intrMask);
    return (_qin - _qout) & 0x3F;
}

// cc: GCC 2.7.
extern int _clearOTagR_dma(u_long *ot, int n)
{
    /* W52-A3, from the matched psyz `_otc`:  RETURNS n (oracle stages `addu $v0,$s0,$zero`
     * -- the count -- in BOTH loop-exit delay slots, and -1 on timeout), the watchdog is
     * armed AFTER the CHCR kick (the store sits in the `jal _gpu_arm_timeout` delay slot),
     * and the MADR address is spelled `ot - 1 + n` so the reassociation gives the oracle's
     * `sll $v0,n,2; addiu $v0,$v0,-4; addu` instead of `addiu n,-1; sll 2; addu`.
     *
     * W55-A8 (18 -> 10): the s0<->s1 rotation the briefing named is a RESULT-FUNNEL
     * question, not an allocator coin-flip.  With `int r = n;` + `r = -1; break;` the
     * count-variable takes $s0 and the hoisted 0x01000000 busy mask takes $s1 with its own
     * fresh `lui $s1,256` -- exactly the oracle -- where the bare `while (...) { return -1; }
     * return n;` form put the mask in $s0 as a COPY of the pre-loop test constant
     * (`addu $s0,$v1,$zero`) and the count in $s1.  Sweep (all gate-measured): bare 18 ·
     * named `u_long busy` mask local 21 · exit-in-the-middle `while(1)` 27 · funnel+direct
     * `return -1` 11 · funnel + read-only fence on r 11 · do/while-on-timeout 41.
     * RESIDUAL 10 (ours 58 / oracle 56, +2): the oracle reaches the -1 exit with a DIRECT
     * `li $v0,-1` in the `bnez` delay slot while the funnel routes it through `j` + `li
     * $s0,-1`, and it stages `addu $v0,$s0,$zero` in the pre-loop `beqz` slot.  Getting
     * both at once needs the funnel's ALLOCATION with the direct form's TAIL -- the
     * direct-return variants above lose the allocation.  Permuter / reqdelta candidate.
     * W56 UPDATE: a zero-trip-guarded do/while with two normal `return r` sites preserves
     * the retail $s0=count / $s1=busy-mask allocation and restores the direct timeout tail:
     * 10 -> 2, exact 56/56.  The last residual is only reorg placement of `v0 = r`: retail
     * fills both normal-exit branch slots, while ours leaves the pretest slot for `lui $s1`
     * and copies after the backedge.  Literal/variable returns, comma staging, inverted
     * nesting, and a two-assignment result funnel were neutral or worse and were reverted.
     * 🟢 W60-A3 -- SOLVED, and it was never reorg's to give: BOTH slot insns WRITE $v0 while
     * their branches READ $v0, so 09L says gcc reorg can NEVER place either.  Retail's shape
     * is the assembler's: it COPIED the merge-point `addu $v0,$s0,$zero` into the pre-loop
     * `beqz` slot (idempotent on both paths -- the value is the same $s0) and MOVED it into
     * the loop-back `bnez` slot.  Same COPY class as the W59 AIPhysic_CalcAcceleration row.
     * PROBE-VERIFIED (scratchpad/w60a3/probe_moves.py, exact _apply_text_moves semantics +
     * build.py's `as` line): 56/56 with **ZERO real word diffs**.  EXACT WIRING SPEC,
     * label-agnostic (the $L numbers renumbered in the W60-A3 VA-order reorder, so a literal
     * $L<n> would silently no-op -- w60-a8's law):
     *   "recon/syslib/psx/libgpu/SYS.c": {"_clearOTagR_dma": [
     *       {"take": r"\taddu\t\$2,\$16,\$0\n(?=\$L\d+:\n\tlw\t\$31,24)",
     *        "after": r"\tbeq\t\$2,\$0,\$L\d+\n", "copy": True},
     *       {"take": r"\taddu\t\$2,\$16,\$0\n(?=\$L\d+:\n\tlw\t\$31,24)",
     *        "after": r"\tand\t\$2,\$2,\$17\n\tbne\t\$2,\$0,\$L\d+\n", "slot": True}]}
     * Move 1 needs no slot wrapper (the `beq` already sits in cc1's own noreorder/nomacro
     * block, so the inserted line becomes its slot and the old slot `li $17` follows); move 2
     * needs `slot` so gas stops materializing its nop.  Both moves take the SAME line -- the
     * lookahead is what keeps move 2 off move 1's copy.  The branch that gains a slot keeps
     * targeting the copy's old label; re-executing an idempotent `$v0 = $s0` is harmless and
     * the gate is branch-target-lenient anyway.
     *
     * W82 SOURCE-ONLY PASS (56/56): the diagnostic move is unnecessary once the
     * compiler identity and original PsyQ source are crossed instead of tested
     * independently.  The matched psyz `_otc` body below is byte-exact on the
     * GCC 2.6.0, 2.6.3, and 2.7.2 rungs; 2.8.0/2.8.1 both produce the old
     * 18-diff allocation.  `_clearOTagR_dma` therefore uses the authentic 2.7.2
     * per-function compiler splice already established for this mixed SYS.obj.
     * Full structural ladder: scratchpad/root_otc_structural_ladder.py. */
    *DMA_DPCR |= 0x08000000;                      /* enable DMA channel 6 (OTC) */
    *D6_CHCR = 0;
    *D6_MADR = (u_long)(ot - 1 + n);              /* last word of the table */
    *D6_BCR  = (u_long)n;
    *D6_CHCR = 0x11000002;                        /* start: backward, OTC clear */
    _gpu_arm_timeout();
    while ((*D6_CHCR & 0x01000000) != 0) {
        if (_gpu_check_timeout() != 0)
            return -1;
    }
    return n;
}

// cc: cc1-psx-26
int _clr(RECT* arg0, int color) {
    RECT temp;
    int* ptr;

    temp.x = arg0->x;
    temp.y = arg0->y;
    temp.w = arg0->w;
    temp.h = arg0->h;

    temp.w = CLAMP(temp.w, 0, 0x400 - 1);
    temp.h = CLAMP(temp.h, 0, (D_8002C26C ? 0x400 : 0x200) - 1);

    if ((temp.x & 0x3F) || (temp.w & 0x3F)) {
        ptr = &D_80037E20[8];
        D_80037E20[0] = 0x07000000 | ((int)ptr & 0xFFFFFF); // set up otag
        D_80037E20[1] = 0xE3000000; // set drawing area top left
        D_80037E20[2] = 0xE4FFFFFF; // set drawing area bottom right
        D_80037E20[3] = 0xE5000000; // set drawing offset
        D_80037E20[4] = 0xE6000000;

        D_80037E20[5] = CMD_MONOCHROME_RECTANGLE(color);
        D_80037E20[6] = LOW(temp.x);
        D_80037E20[7] = LOW(temp.w);
        D_80037E20[8] = 0x03FFFFFF;
        D_80037E20[9] = 0xE3000000 | _param(3); // set drawing area top left
        D_80037E20[10] =
            0xE4000000 | _param(4); // set drawing area bottom right
        D_80037E20[11] = 0xE5000000 | _param(5); // set drawing offset
    } else {
        D_80037E20[0] = 0x04FFFFFF;
        D_80037E20[1] = 0xE6000000; // mask bit setting

        D_80037E20[2] = CMD_FILL_RECTANGLE_IN_VRAM(color);
        D_80037E20[3] = LOW(temp.x);
        D_80037E20[4] = LOW(temp.w);
    }
    _cwc(&D_80037E20[0]);
    return 0;
}

// cc: cc1-psx-26
void _ctl(u_long arg0) {
    *GPU_STATUS = arg0;
    ctlbuf[(arg0 >> 0x18)] = arg0 & 0xFFFFFF;
}

// cc: cc1-psx-26
int _cwb(int* arg0, int arg1) {
    *GPU_STATUS = CMD_DATA_REQUEST | DATA_REQ_OFF;
    while (arg1--) {
        *GPU_DATA = *arg0++;
    }
    return 0;
}

// cc: cc1-psx-26
void _cwc(int arg0) {
    *GPU_STATUS = CMD_DATA_REQUEST | DATA_REQ_CPU_TO_GPU;
    *DMA2_MADR = arg0;
    *DMA2_BCR = 0;
    *DMA2_CHCR = 0x01000401;
}

// cc: GCC 2.7.
extern int _drs(RECT *rect, u_long *data)
{
    /* W52-A3: same psyz `_drs` shape as _dws above (in-struct clamps, signed /2, `% 16`).
     * W60-A3 (13 -> 10, instruction count now EXACT 160/160): the three Rage-Racer
     * `Gpu_StoreImage` idioms ported wholesale from _dws above -- shift-into-a-fenced-local
     * then COPY into `quotient`, zero-trip-guarded do/while spins with the mask in a named
     * local, and the peeled `n--; if (n != -1) do{...}while(n != -1);` transfer loop.  _drs
     * has TWO spins (0x04000000 ready, 0x08000000 send), matching RR's two, so it gets two
     * named masks.  Source: C:/Temp/rage-racer-decomp/src/main/PAL/lib/libgpu/image_commands.c
     * (100% byte-exact corpus; its register-asm pins dropped -- shapes port, pins do not).
     * RESIDUAL 10 = the identical two classes listed at the end of _dws: three no-copy-prop
     * constant rematerializations (`lui $s3,1024`, `lui $s1,2048`, `li $v1,-1` vs our copies)
     * plus the parm (save, copy) emission order.  Do not re-grind spellings -- the _dws block
     * lists six that were measured and reverted, and the whole version axis is closed.
     * 🏆 W74-A18: PASS 160/160.  Both surviving constant rematerializations were the
     * RELOAD_CSE_REGS class (mechanism, proof and cure in the _dws block above); each spin
     * gets the same zero-insn donor-invalidation clobber on $v1 before its mask assignment.
     * The two spins are independent instances -- the second one's donor is $v1 as well
     * (the 0x08000000 guard test), so both need their own clobber. */
    int to_read;
    int size;
    int tailWords;
    int quotient;
    int readyMask;
    int sendMask;
    RECT *saved;

    /* MATCH (W78 source-only, 4 -> PASS 160/160): a joint tied parm
     * launder preserves the retail rect/data homes and makes the rect
     * save+copy pair issue before the data pair. */
    __asm__("" : "=r"(rect), "=r"(data) : "0"(rect), "1"(data));

    saved = rect;
    _gpu_arm_timeout();
    saved->w = CLAMP(saved->w, 0, GEnv.screenW);
    saved->h = CLAMP(saved->h, 0, GEnv.screenH);
    to_read = (saved->w * saved->h + 1) / 2;
    if (to_read <= 0)
        return -1;
    tailWords = to_read >> 4;
    quotient = tailWords;
    tailWords = to_read - (quotient << 4);
    size = quotient;
    if ((*GPU_GP1 & 0x04000000) == 0) {          /* wait until ready for DMA */
        __asm__("" : : : "$3");                  /* W74-A18 reload_cse donor-invalidation */
        readyMask = 0x04000000;
        do {
            if (_gpu_check_timeout())
                return -1;
        } while ((*GPU_GP1 & readyMask) == 0);
    }
    *GPU_GP1 = 0x04000000;
    *GPU_GP0 = 0x01000000;
    *GPU_GP0 = 0xc0000000;                       /* VRAM -> CPU copy */
    *GPU_GP0 = *(u_long *)saved;
    *GPU_GP0 = *((u_long *)saved + 1);
    if ((*GPU_GP1 & 0x08000000) == 0) {          /* wait until ready to send pixels */
        __asm__("" : : : "$3");                  /* W74-A18 reload_cse donor-invalidation */
        sendMask = 0x08000000;
        do {
            if (_gpu_check_timeout())
                return -1;
        } while ((*GPU_GP1 & sendMask) == 0);
    }
    /* 🟢 W71-A11 (10 -> 8, count-exact 160/160): the same cse constant-sharing breaker as
     * _dws above -- see its block for the mechanism and the falsification list.  Applying
     * the equivalent fence to the SECOND spin's guard (`sendGuard = 0x08000000`) costs an
     * instruction (9 at 161/160) and was reverted, so `lui $s3,1024` / `lui $s1,2048` both
     * stay in class (a). */
    {
        int peel = -1;
        __asm__("" : "=r"(peel) : "0"(peel));    /* cse constant-sharing breaker */
        tailWords--;
        if (tailWords != peel) {
            do {
                *data = *GPU_GP0;
                tailWords--;
                data++;
            } while (tailWords != -1);
        }
    }
    if (size) {
        *GPU_GP1 = 0x04000003;
        *D2_MADR = (u_long)data;
        *D2_BCR  = (size << 16) | 0x10;
        *D2_CHCR = 0x01000200;
    }
    return 0;
}

// cc: GCC 2.7.
extern int _dws(RECT *rect, u_long *data)
{
    int to_write;
    int size;
    int tailWords;
    int transferMode;
    int quotient;
    int readyMask;
    RECT *saved;

    /* W60-A3 (11 -> 8, and the instruction count became EXACT 143/143): three idioms ported
     * from the 100%-byte-exact Rage-Racer `Gpu_LoadImage`
     * (C:/Temp/rage-racer-decomp/src/main/PAL/lib/libgpu/image_commands.c) -- the SAME PsyQ
     * function, same-era toolchain.  Its register-asm pins are of course dropped (this project
     * is pin-free); only the C shapes transfer:
     *   (1) `rem = x >> N; <opacity fence>; quotient = rem;` -- RR's `rem = transferValue >> 5;
     *       asm("" : "=r"(rem) : "0"(rem)); quotient = rem;`.  This is what produces retail's
     *       `sra $s0,$v1,5; addu $v1,$s0,$zero` (compute into one register, then COPY) where a
     *       plain comma-staged `quotient = x >> 4` folds to a single in-place `sra $v1,$v1,5`.
     *       Worth +1 instruction -- it is the whole count gap.
     *   (2) ZERO-TRIP-GUARDED do/while for the GPU-ready spin, with the mask held in a NAMED
     *       local inside the guard (RR's `readyMask`), instead of a bare `while (...)`.
     *   (3) the transfer loop PEELED the RR way -- `n--; if (n != -1) { do { ... } while
     *       (n != -1); }` -- not `while (n--)`.
     * FALSIFIED on top of this basin (each gate-measured, all reverted): RR's entry opacity
     * fence on the rect pointer (inert, 8) * RR's `status = *GP1; status &= readyMask;` temp
     * inside the spin (inert, 8) * a named `current` local for the data pointer, declared after
     * `saved` to mirror RR's decl order (inert, 8) * a void-tail parm-spill pin before the
     * first statement (10) * an identity fence on `readyMask` to break cse's constant sharing
     * (52 -- it rotates the whole saved-reg band) * a `sentinel` local re-assigned -1 before
     * each of the two loop tests, per the W60 catalog "re-assign the same variable a fresh
     * literal" row (15, and drops back to 140 insns).
     * RESIDUAL 8 = TWO classes, both shared verbatim with `_drs` below:
     *   (a) 3.25-3b OLD-GCC NO-COPY-PROP: retail rematerializes a constant we copy-propagate
     *       (`lui $s3,1024` vs our `addu $s3,$v1,$zero` for the 0x04000000 mask; `li $a0,-1`
     *       vs our `addu $a0,$v0,$zero` for the loop sentinel).  The version axis is CLOSED
     *       here -- 2.8.0 and 2.8.1 are BYTE-IDENTICAL on this function (regions diffed
     *       directly, not just scores) and 2.7.2 is 59; see the W60-A3 rung table in
     *       scratchpad/w60a3/RECEIPTS.md.
     *   (b) the two parm (save, copy) pairs are emitted in the opposite ORDER to retail
     *       (retail does $s1<-$a0 then $s2<-$a1; ours the reverse) -- an assign_parms/sched2
     *       emission-order question, i.e. the 06E instrument gap, not a spelling.
     * W64-A3 -- THE PARM-ORDER HYPOTHESIS THAT LOOKED CERTAIN IS FALSIFIED.  Reading
     * the prologue as MoveImage's RTL taught me to (each callee-save `sw` is emitted
     * immediately before the parm copy that first uses that register, in PARAMETER
     * order), ours must be emitting the `data` parm copy first because our
     * `addu $s1,$a0,$zero` is the BODY statement `saved = rect;` (the rect parm copy
     * having been propagated away) rather than assign_parms' own copy.  Cure tried:
     * drop the `saved` alias and use `rect` directly -- _dws 38 / _drs 42, i.e. `saved`
     * IS retail's shape and removing it re-colours the whole clamp band.  Keeping ONE
     * late use of `rect` to hold the parm pseudo live is worse still and costs an insn
     * (_dws: rect at the GP0 payload 41/144, at payload word 0 only 51/146, for the
     * clamps only 41/144; _drs: payload 45/161, clamps 45/161).  Declaration position
     * of `saved` is inert (first: _dws 8, _drs 10).  A read-only fence on `rect` at the
     * top costs 4 (12).  The class stands as the 06E local-alloc/assign_parms gap.
     * W79 -- class (b) is source-solvable too.  A nonvolatile empty asm that ties `data`
     * as input/output and reads `saved` creates a real saved->data dependency.  Unlike an
     * output-less asm, it is not an implicit scheduling barrier, so sched1 emits retail's
     * rect pair before the data pair without disturbing the timeout call or allocation.
     * 🏆 W74-A18 (2026-08-23) -- CLASS (a) IS SOLVED; _dws PASS 143/143, _drs PASS 160/160.
     * The "3.25-3b old-gcc no-copy-prop" NAME WAS WRONG, and that is why eight waves of cse
     * / jump / version / flag dials all measured inert: the copy is NOT made by cse and NOT
     * by any -f option.  It is made by RELOAD_CSE_REGS -- gcc-2.8's "very simple CSE pass
     * over just the hard registers", called UNCONDITIONALLY at -O2 from toplev.c:3501 after
     * reload and before jump2.  Its `reload_cse_simplify_set` (reload1.c ~8173) takes any
     * `(set (hardreg) <non-register>)`, scans i = 0..FIRST_PSEUDO_REGISTER for a hard reg
     * its reg_values table says already holds that value, and rewrites the set as a REGISTER
     * COPY (lowest regno wins -- here $v1 = reg 3, the guard test's mask).
     * PROOF (RTL stage walk, scratchpad/W74_A18/rtl, insn 323 = the readyMask set):
     *     greg  : (set (reg/v:SI 19 s3) (const_int 67108864))  + REG_EQUIV
     *     jump2 : (set (reg/v:SI 19 s3) (reg:SI 3 v1))         + REG_EQUIV
     * i.e. still a constant after global-alloc, a copy before jump2 -- only reload_cse runs
     * in between.  NOT a version axis either: 2.8.1 (this lane), 2.8.0 and the REAL retail
     * PsyQ 4.3 CC1PSX all emit `move $19,$3` from this source (all three measured).
     * THE CURE, zero insns: reload_cse's own main loop invalidates a register's recorded
     * value on any CLOBBER -- for every non-SET element of a PARALLEL it runs
     * `note_stores (x, reload_cse_invalidate_rtx)` (reload1.c ~8007) -- and forgets the whole
     * table at a CODE_LABEL, and forgets all call-used regs at a CALL_INSN.  So an empty asm
     * that clobbers the DONOR register, placed between the donor's set and the constant set,
     * makes the constant rematerialize exactly like retail.  `__asm__("" : : : "$3")` before
     * `readyMask = 0x04000000;` => `lui $s3,1024`, PASS.  (This also explains why the third
     * occurrence, the `*GPU_GP1 = 0x04000000` store value, was ALWAYS fresh: a CODE_LABEL
     * sits between it and the guard.)  Placement law = 22B-1's, but for a DIFFERENT pass:
     * what matters is the FINAL post-reload insn ORDER, not the live ranges -- and the
     * clobber denies nothing here, the guard mask pseudo is already dead at that point.
     * RAW40 / vendor-rung verdict for these two fns: FALSIFIED.  PsyQ 4.0's CC1PSX (wired as
     * a per-fn CC1_VER splice rung) gives _dws 139 insns / 74 diffs and _drs 159 / 57, with a
     * different frame (80 vs 48) and saved-reg set -- retail's _dws/_drs are 2.8-lane code
     * that was merely missing this device.  (The 4.0 rung DOES rematerialize 0x04000000 at
     * all four uses, which is what made the old "old-gcc no-copy-prop" story plausible.) */
    saved = rect;
    __asm__("" : "=r"(data) : "0"(data), "r"(saved));
    transferMode = 0;                             /* GP0 cmd selector (0 = 0xA0 load) */
    _gpu_arm_timeout();
    saved->w = CLAMP(saved->w, 0, GEnv.screenW);
    saved->h = CLAMP(saved->h, 0, GEnv.screenH);
    to_write = (saved->w * saved->h + 1) / 2;
    if (to_write <= 0)
        return -1;
    tailWords = to_write >> 4;
    quotient = tailWords;
    tailWords = to_write - (quotient << 4);
    size = quotient;
    if ((*GPU_GP1 & 0x04000000) == 0) {          /* wait until ready to receive DMA */
        /* W74-A18: reload_cse_regs donor-invalidation -- see the block comment above.
         * WITHOUT this clobber the mask is copied out of the guard's $v1
         * (`addu $s3,$v1,$zero`); with it, retail's fresh `lui $s3,1024`.  Zero insns. */
        __asm__("" : : : "$3");
        readyMask = 0x04000000;
        do {
            if (_gpu_check_timeout())
                return -1;
        } while ((*GPU_GP1 & readyMask) == 0);
    }
    *GPU_GP1 = 0x04000000;
    *GPU_GP0 = 0x01000000;
    *GPU_GP0 = transferMode ? 0xb0000000u : 0xa0000000u;
    *GPU_GP0 = *(u_long *)saved;
    *GPU_GP0 = *((u_long *)saved + 1);
    /* 🟢 W71-A11 (8 -> 6, count-exact 143/143) -- HALF OF RESIDUAL CLASS (a) IS NOT THE
     * 3.25-3b no-copy-prop identity after all; it is cse CONSTANT SHARING, and the 09L/W47
     * opacity fence breaks it.  The peel test and the loop-back test both spell the literal
     * `-1`, so cse gives them ONE pseudo: retail materializes `li $a0,-1` fresh for the
     * loop-back compare while we emitted `addu $a0,$v0,$zero` off the peel test's `li
     * $v0,-1`.  Naming the PEEL sentinel and laundering it (zero insns -- the value is
     * register-resident) leaves cse with no equivalence to substitute, so the loop's `-1`
     * is re-materialized exactly like retail.  The fence must sit on the FIRST occurrence;
     * on `readyMask` (the second occurrence of the 0x04000000 mask) it costs 44 (50).
     * The sibling constant `lui $s3,1024` did NOT fall to the same treatment -- measured on
     * top of this landing and all reverted: a named+fenced `guardMask` for the guard test 12
     * (14 measured before the peel landed), the same un-fenced 6 (inert), one shared `readyMask` for
     * guard and loop 39 (-1 insn), an identity fence on `readyMask` 50, a void-tail fence
     * before its assignment 6 (inert), a do/while(0) ref dial on it 36.  That one stays in
     * class (a). */
    {
        int peel = -1;
        __asm__("" : "=r"(peel) : "0"(peel));    /* cse constant-sharing breaker */
        tailWords--;
        if (tailWords != peel) {
            do {
                *GPU_GP0 = *data;
                data++;
                tailWords--;
            } while (tailWords != -1);
        }
    }
    if (size) {
        *GPU_GP1 = 0x04000002;
        *D2_MADR = (u_long)data;
        *D2_BCR  = (size << 16) | 0x10;
        *D2_CHCR = 0x01000201;
    }
    return 0;
}

// cc: cc1-psx-26
int _exeque(void) {
    int intrMask;
    int ret;

    intrMask = SetIntrMask(0);

loop_1:

    if (_qin == _qout) {
        if (D_8002C278 == NULL) {
            DMACallback(2, NULL);
        }
        ret = 0;
        goto temp0;
    }

    if (*DMA2_CHCR & 0x01000000) {
        goto temp1;
    }

    if (D_80037F54[_qout].unk0 != NULL) {
        while (!(*GPU_STATUS & 0x10000000)) {
        }
        D_80037F54[_qout].unk0(D_80037F54[_qout].unk4, D_80037F54[_qout].unk8);
        D_80037F54[_qout].unk0 = NULL;
        _qout = (_qout + 1) & 0x3F;
        goto loop_1;
    }
    _reset(1);
    printf("GPU_exeque: null func.\n");
    ret = -1;
    goto temp0;

temp0:

    if ((D_8002C278 != NULL) && CheckCallback() && (ret == 0) &&
        !(*DMA2_CHCR & 0x01000000)) {
        set_alarm();
        while (!(*GPU_STATUS & 0x04000000)) {
            if (get_alarm()) {
                break;
            }
        }
        SetIntrMask(intrMask);
        D_8002C278();
        return ret;
    } else {
        goto temp2;
    }

temp1:

    DMACallback(2, _exeque);
    ret = 1;
    goto temp0;

temp2:

    SetIntrMask(intrMask);
    return ret;
}

// cc: GCC 2.7.
extern int _get_gp1(int idx)
{
    return _gp1_shadow[idx];
}

// cc: GCC 2.7.
extern int _get_gpuinfo(u_long cmd)
{
    *GPU_GP1 = cmd | 0x10000000;
    return (int)(*GPU_GP0 & 0x00ffffffu);
}

// cc: unknown
u_long _get_mode(long dfe, long dtd, u_long tpage) {
    volatile u_char *modep = &g_GraphType;
    u_long value;
    u_long cmd;

    value = *modep;
    value = value - 1;
    value = value < 2U;

    if (value != 0) {
        cmd = 0xE1000000;
        if (dtd != 0) {
            cmd = 0xE1000800;
        }
        value = tpage & 0x27FF;
        if (dfe != 0) {
            value |= 0x1000;
        }
    } else {
        cmd = 0xE1000000;
        if (dtd != 0) {
            cmd = 0xE1000200;
        }
        value = tpage & 0x9FF;
        if (dfe != 0) {
            value |= 0x400;
        }
    }

    return cmd | value;
}

// cc: GCC 2.7.
extern int _get_status(void)
{
    return (int)*GPU_GP1;
}

// cc: GCC 2.7.
extern u_long _get_tw(void *tw)
{
    /* MATCH (w48-a2, 40 diffs -> PASS; the old "register-pressure spill FLOOR" note here was
     * WRONG on all three counts).  Three cooperating levers:
     *  1. LOCAL ARRAY, not four scalars.  The oracle's four `sw` to 0/4/8/0xC(sp) are DEAD
     *     stores that are never read back -- gcc-2.8 has no SRA, so an `int m[4]` is written
     *     to its stack home on every element assignment while cse forwards the just-stored
     *     value to the reader (store-then-read-back).  Four separate `int` scalars are pure
     *     pseudos and the stores never appear (that was the missing 8 insns, ours 24/32).
     *     Slot order proves the shape: 0=m[0] 4=m[1] 8=m[2] 0xC=m[3].
     *  2. SINGLE-EXIT `ret` FUNNEL with the NULL case as the `if` BODY.  `if (tw == 0) ret=0;
     *     else {...}` gives the oracle's `bnez $a0,body` + fall-through `j end; addu v0,0,0`
     *     + shared `jr ra; addiu sp,0x10` epilogue.  An early `return 0;` inverts the
     *     polarity and puts the zero block out of line.
     *  3. OR-TERM ORDER: the m[1]<<15 term must come BEFORE m[0]<<10.  `|` is commutative so
     *     this is semantically identical, but it decides which shifted value's register the
     *     constant is folded into and therefore which pseudo becomes the accumulator
     *     (oracle: a1 = m0<<10|C then v0 = m1<<15|a1).  Measured sweep of six term orders,
     *     all count-exact 32/32: C,B,A,D,E = PASS; C,A,B,D,E = 10; C,A,B,E,D = 28;
     *     A,C,B,E,D = 28; C,E,A,B,D = 39; A,B,D,E,C = 55 (33 insns). */
    u_char *b;
    short  *s;
    int m[4];
    u_long ret;
    if (tw == 0) {
        ret = 0;
    } else {
        b = (u_char *)tw;
        s = (short *)tw;
        m[0] = b[0] >> 3;
        m[2] = (-s[2] & 0xff) >> 3;
        m[1] = b[2] >> 3;
        m[3] = (-s[3] & 0xff) >> 3;
        ret = 0xe2000000u | ((u_long)m[1] << 15) | ((u_long)m[0] << 10)
                          | ((u_long)m[3] << 5)  | (u_long)m[2];
    }
    return ret;
}

// cc: cc1-psx-26
int _getctl(int arg0) { return (arg0 << 0x18) | ctlbuf[arg0]; }

// cc: GCC 2.7.
extern void _gpu_arm_timeout(void)
{
    /* MATCH (W80-root): GCC 2.7.2 emits the retail 13-word body exactly. */
    _gpu_timeout_target = VSync(-1) + 0xF0;
    _gpu_timeout_count = 0;
}

// cc: GCC 2.7.
extern int _gpu_check_timeout(void)
{
    /* MATCH (W55-A8, ported in SHAPE from the Rage-Racer matched `Gpu_CheckTimeout`,
     * register pins dropped).  Four idioms, all oracle-evidenced:
     *  (a) the poll counter is bumped through a POINTER LOCAL with an explicit
     *      old-value copy and in-place increment --
     *      `la $v1,_gpu_timeout_count; lw $v0,0($v1); addu $a0,$v0,zero; addiu $v0,$v0,1;
     *      sw $v0,0($v1)` -- a bare `_gpu_timeout_count = cnt + 1` is an `$at` macro store
     *      and compares the pre-read copy instead of the post-increment's saved value;
     *  (b) a DEAD READ of *GPU_GP1 through a POINTER LOCAL before the printf (RR spells it
     *      `(void)*gp1ForLog;`) -- the oracle's `lw $v0,0($a2)` whose result is dropped;
     *      the same $a2 then serves the printf's `stat` argument;
     *  (c) the queue indices are pulled into NAMED locals for the depth expression;
     *  (d) the reset block READS _qout BACK to seed _qin (`_qout = 0; state = _qout;
     *      _q_reset_mask = mask; _qin = state;`) -- the same read-back `_reset` already uses;
     *  (e) a RESULT FUNNEL over the whole body (RR's `switch (0) { default: ... }`) so both
     *      exits reach ONE shared epilogue via `j`. */
    int result;
    int state2;
    switch (0) { default:
    if (!(_gpu_timeout_target < VSync(-1))) {
        int *pollp = &_gpu_timeout_count;
        int  cnt = *pollp;
        int  state = cnt;
        cnt = cnt + 1;
        *pollp = cnt;
        if (!(0xF0000 < state))
            break;
    }
    {
        volatile u_long *gp1 = GPU_GP1;
        int pending, gputail, mask;

        (void)*gp1;                              /* dead read, oracle `lw $v0,0($a2)` */
        pending = _qin;
        gputail = _qout;
        printf("GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x\n",   /* @0x80056EB8 */
               (pending - gputail) & 0x3f, (int)*gp1, (int)*D2_CHCR, (int)*D2_MADR);
        mask = SetIntrMask(0);
        _qout = 0;
        state2 = _qout;
        _q_reset_mask = mask;
        _qin = state2;
        *D2_CHCR = 0x401;
        *DMA_DPCR |= 0x800;
        *GPU_GP1 = 0x02000000;
        *GPU_GP1 = 0x01000000;
        SetIntrMask(_q_reset_mask);
    }
    result = -1;
    return result;
    }
    result = 0;
    return result;
}

// cc: GCC 2.7.
extern void _gpu_dma_chain(u_long *ot)
{
    *GPU_GP1 = 0x04000002;                   /* DMA direction = 2 (linked list) */
    *D2_MADR = (u_long)ot;
    *D2_BCR  = 0;
    /* MATCH: volatile cast away -- oracle has this final sw in the jr delay slot;
     * gcc won't slot-fill a volatile MEM (same lever as _send_gp0). */
    *(u_long *)D2_CHCR = 0x01000401;         /* start, linked-list mode */
}

// cc: GCC 2.7.
extern int _gpu_init_videomode(int mode)
{
    /* W55-A8 RECEIPT (14 diffs, ours 38 / oracle 40): the body, the branch polarities and
     * every arm's VALUE staging already match instruction-for-instruction.  The ENTIRE
     * residual is that reorg's `relax_delay_slots` converted our two `j <epilogue>` edges
     * into duplicated `jr ra` returns (and then filled their slots, which also pulled the
     * `andi v0,a0,8` up into the leading `beq`'s slot); the oracle keeps `j T; nop` /
     * `j T; sw a0,0(v1)` reaching ONE shared bare `jr ra; nop`.  FALSIFIED: the
     * result-funnel form (`int r; ... return r;`) -- gcc colors r into $a0 and adds an
     * `addu v0,a0,zero` copy per arm (31 diffs, ours 41).  This is a per-fn delayed-branch
     * / return-duplication mechanism, not a source shape -- SPEC'd for the orchestrator
     * (P2 `-fno-delayed-branch` splice candidate).
     * W60-A3 ADDITIONS.  (a) The explicit GOTO-FUNNEL (`int r; ... r=K; goto done; ... done:
     * return r;`, arms ordered PAL-then-NTSC so the NTSC block precedes the shared exit --
     * i.e. 11D COMPLETE-THE-FUNNEL done properly) lands in the SAME basin as the plain funnel:
     * 31 diffs, ours 41, `r` colored $a0 with an `addu v0,a0,zero` per arm.  Moving `r = 0;`
     * above the discarded `(void)*GPU_GP0` read is inert (31).  Root cause read off the
     * oracle: retail's dummy GP0 re-read goes through $v1 BECAUSE $v0 already holds the
     * result; ours takes $v0 for the re-read scratch, which forces `r` elsewhere -- circular,
     * and no arm/order/goto spelling breaks the circle.  (b) Read from the gcc source
     * (reorg.c:4289 make_return_insns, gated at 4586): only a jump to `end_of_function_label`
     * whose slot is ALREADY FILLED is turned into a RETURN, so retail's surviving `j <tail>`
     * pair means retail's jump.c never redirected those arms into returns at all -- a
     * compiler-version property.  (c) CONFIRMED SO: probed on the ladder's gcc-2.7.2 (272
     * recipe minus `-mno-split-addresses`, this fn's region only) -> 40/40 with **ZERO real
     * word diffs**, from THIS UNCHANGED SOURCE.  Not a floor and not a delayed-branch splice:
     * it is the 04M version axis.  Wiring spec in the DrawOTag block. */
    *GPU_GP1 = 0x10000007;
    if ((*GPU_GP0 & 0x00ffffff) != 2) {          /* old GPU */
        *GPU_GP0 = (*GPU_GP1 & 0x3fff) | 0xe1001000u;
        (void)*GPU_GP0;
        return 0;
    }
    if ((mode & 8) == 0)                          /* new GPU, NTSC */
        return 1;
    *GPU_GP1 = 0x09000001;                        /* new GPU, PAL : enable */
    return 2;
}

// cc: GCC 2.7.
extern int _gpu_que_drain(void)
{
    /* Rage Racer's two long-lived mask quantities are source-shape significant.  Keeping the
     * same declaration order and spelling the wait as an entry test plus do/while restores
     * retail's $s1=GPU-ready / $s0=DMA-active allocation (58 -> 31 diffs).  W56: declaring
     * the slot's narrow scalar `extra` before `arg` and `func` gives the closest retail
     * three-index dispatch schedule; the remaining tail is handled below (31 -> 14 total).
     * W62-A3 -- the 14 residual READ OFF precisely (it was described as "interleaving"; here is
     * what it costs and why).  Ours and retail compute the SAME three `_que.plain[_qout]` index
     * chains from the SAME two `_qout` values (the pre-branch one still in $a1, and one fresh
     * reload).  Two differences, and the second is a CONSEQUENCE of the first: (a) retail hoists
     * chain 2's `sll/addu` ABOVE the `.arg` load and defers its `sll ,5` until after the reload,
     * where ours runs each chain to completion in turn; (b) chain 2's temp therefore lands in
     * $v1 for retail and $v0 for ours -- and because ours then wants `lw $v0,_que($v0)` (dest ==
     * index), the ASSEMBLER has to route it through the $at macro (`lui $at; addu $at,$at,$v0;
     * lw $v0,%lo($at)`) while retail's `lw $v0,_que($v1)` uses the dest as its own %hi scratch.
     * So 3 of the 14 are the $at macro, and they are DOWNSTREAM of one register handout -- fix
     * the handout and the $at goes with it.  Falsified this wave (gate-measured, reverted):
     * reading `.arg` before `.extra` 22; an identity launder on `func` 14 (inert); one on
     * `extra` before the `func` read 14; one immediately after the `extra` read 14; declaring
     * `func` first 14.  Still the 06E gap: the decision is a local-alloc handout inside one
     * block, and unlike PutDispEnv's site 1 there is no address materialization to pin (all
     * three chains already start from registers).
     * W64-A3 -- TWO MORE AXES CLOSED, both from a fresh read-off of the two streams.
     * (a) THE RELOAD->CHAIN MAP.  Retail's three `_qout` reloads feed .func / .arg /
     *     .extra in that order; ours feed .extra / .arg / .func.  That looks exactly
     *     like a READ-ORDER permutation (gcc numbers the reloads in read order), so
     *     every permutation was measured: func,arg,extra 24 * func,extra,arg 16 *
     *     extra,func,arg 16 * arg,func,extra 25 (151 insns) * arg,extra,func 22 *
     *     the same six with the declaration list re-ordered func,arg,extra 14/24.
     *     FALSIFIED: read order is not the dial, the map is a consequence of the
     *     local-alloc handout, not of the RTL emission order.
     * (b) THE SLOT-ACCESS SHAPE, element by element (the brief's ask): `func` local +
     *     both args inlined 24 * `extra`/`arg` locals + `func` inlined 14 (inert) *
     *     decl-with-init form 14 (inert) * `(*func)(arg, extra)` call spelling 14
     *     (inert) * a void-tail fence before the `.func` read 34 * one after the
     *     `.extra` read 27 (153 insns).  Hoisting the locals to function scope does
     *     not compile (C89 use-before-declaration in this nesting).
     * CORPUS: psyz's libgpu/sys.c leaves `_exeque` as INCLUDE_ASM (line 868) -- there is
     * NO matched PsyQ-4.0 body for this function anywhere, and sotn's is a different SDK
     * generation (1.83 vs our 1.140), so 15F says shape-oracle only where the CFG matches
     * and it does not.  The 5 corpora added mid-W64 (mgs_reversing, KAIN2, TOMB5,
     * VandalHearts-PcPort, vh) carry NO Sony libgpu source at all -- TOMB5/EMULATOR and
     * VandalHearts platform/pc are PC re-implementations (SDL/OpenGL rasterisers), mgs's
     * libdg is Konami glue over `#include <libgpu.h>`.  Recorded so nobody re-mines.
     * W71-A11 -- THE RESIDUAL 14 READ OFF THE RTL, and a THIRD axis closed.  The .lreg dump
     * (scratchpad/A11) shows the dispatch block as three IDENTICAL `*96` chains, one per
     * volatile `_qout` reload, each with its own anonymous temps:
     *     121 reg109 = _qout   ->  124/126/127 chain -> 168 (reg a1) = _que+8[113]   (extra)
     *     136 reg116 = _qout   ->  139/141/142 chain -> 166 (reg a0) = _que+4[120]   (arg)
     *     151 reg123 = _qout   ->  154/156/157 chain -> 163 reg108   = _que[127]     (func)
     * `reg127` (the func index) DIES exactly where `reg108` (the func value) is born, and
     * both carry refs 4 / life 2 -- an exact QTY_CMP_PRI tie -- so local-alloc hands them
     * the SAME first-free $v0, and the ASSEMBLER must then route `lw $v0,_que($v0)` through
     * the `$at` macro (3 of the 14).  Retail's func index is born at insn 66 and lives to
     * 84, spanning BOTH other chains' use of $v0, so it is forced to $v1 and the dest gets
     * $v0 with no macro.  The lever therefore has to make the func index chain live EARLY;
     * every source form that asks for it was measured and gcc sinks the arithmetic to its
     * use every time (the volatile LOAD moves, the `*96` does not):
     *   `GpuQue *fslot = &_que.plain[_qout];` hoisted first / last / mid   16 / 16 / 16
     *   the same with an identity fence on fslot 26, with a read-only fence 18 (+2 insns)
     *   `int fidx = _qout * 96;` hoisted 16, fenced 16, split as `_qout * 3` + `<< 5` 19
     *   `int fidx = _qout * 3` + `<< 5` 19 (151 insns, -1)
     *   a do/while(0) ref dial on the func read 40, on arg 31 (+1 insn), on extra 34
     *   the arg slot pointer hoisted instead (control) 14 (inert)
     * ADDRESS-SPELLING axis, also closed (the 09I cast-int-subscript family): index-term-
     * first `*(QueFunc *)((_qout * 96) + (int)_que.plain)` 27 (155 insns), the same on all
     * three accesses 47 (159), a block-scoped `GpuQue *p = &_que.plain[_qout]` for the func
     * read only 14 (inert), reading `func` through the VOLATILE `_que.shared[]` view 14
     * (inert), reading `extra`/`arg` through it instead 28 (154).
     * The DECLARATION-ORDER axis is now closed too (w41's "pseudo numbers follow FIRST-USE
     * order" at full strength): all six decl permutations at the retail read order measure
     * 24 EXACTLY, i.e. decl order is bit-for-bit inert here.  Read order re-measured in this
     * basin and unchanged from W64-A3: eaf 14 (shipped) | efa 16 | fea 16 | aef 22 |
     * afe 25 (-1 insn) | fae 24 -- and `fae` IS retail's order (its three reloads feed
     * func/arg/extra in that order, and volatile reads cannot be re-ordered), which is the
     * cleanest proof yet that the residual is the local-alloc handout and NOT the source
     * read order.  06E instrument gap; do not re-grind spellings. */
    u_long dma_busy = 0x01000000;

    if ((*D2_CHCR & dma_busy) != 0)
        return 1;                                /* a DMA is still running */
    _drain_saved_mask = SetIntrMask(0);
    if (_qin != _qout && (*D2_CHCR & dma_busy) == 0) {
        u_long gpu_ready = 0x04000000;
        u_long dma_active = 0x01000000;
        for (;;) {
            if (((_qout + 1) & 0x3f) == _qin && GEnv.idle_cb == 0)
                DMACallback(2, 0);               /* last entry, no idle cb: detach drain */
            if ((*GPU_GP1 & gpu_ready) == 0) {
                u_long wait_ready = 0x04000000;
                do {
                } while ((*GPU_GP1 & wait_ready) == 0);
            }
            {
                /* 🟢 W72-A19 (14 -> 10, count still EXACT 152/152): THE QTY TIE IS BROKEN.
                 * The W71-A11 read-off named the residual exactly -- the func INDEX pseudo
                 * dies on the very insn the func VALUE is born, both refs 4 / live 2, an
                 * exact QTY_CMP_PRI tie, so local-alloc hands them the SAME first-free $v0
                 * and the assembler must route `lw $v0,_que($v0)` through the $at macro.
                 * The cure is NOT a priority dial (the two tie, so no ref-step or
                 * live-length change can separate them -- that is why every hoist/fence/
                 * spelling in the W64/W71 lists measured 14-27); it is a CONFLICT: the
                 * catalog's 20B/21A-1 zero-insn hard-register denial `: "$2"` takes $v0
                 * away from the index pseudo, so the index lands in $v1 and the value in
                 * $v0 -- retail's handout exactly, `lw $v0,_que($v1)`, no $at macro.
                 * The launder must carry the clobber (identity alone 16, read-only-with-
                 * clobber 13 @153, "$3" instead of "$2" 16) and the index must be NAMED
                 * (the byte-spelling `(char *)_que.plain + fidx` is the only form that
                 * exposes the scaled index as a C value; on its own it measures 27).
                 * FALSIFIED on top of this landing (all gated, all reverted): fidx block
                 * at every position x all six read orders -- eaf@0/@1, efa@0/@1, fea@0
                 * all tie at 10 count-exact, eaf@2 11 @151, aef/afe/fae 18-19; the split
                 * multiply `_qout * 3` + `<< 5` in this new basin (19 @151 with the
                 * clobber anywhere, 13 @151 without); an 'm'-operand fence on the slot
                 * (43 @151) or through a `GpuQue *fslot` (41 @153); a $v0 clobber on a
                 * `fslot` POINTER launder (25 @153); a read-only fence with a $v0 clobber
                 * on `arg` before the func read (34); a read-only fence on `extra` after
                 * it (46).
                 * RESIDUAL 10 = a pure sched1 EMISSION-POSITION question, and the whole
                 * insn stream is otherwise identical: retail computes the func index chain
                 * EARLY (`sll $v1,$a1,1; addu $v1,$v1,$a1` right after the arg chain, then
                 * `sll $v1,$v1,5` after the arg field load) so $a1 dies at insn 67 and the
                 * THIRD volatile `_qout` reload REUSES $a1 at 71; ours runs the index chain
                 * to completion last, so its `_qout` reload must stay live across both
                 * other chains and takes $a2 instead.  Same 06E sched1/local-alloc gap --
                 * but now it is a 3-insn placement, not a register handout.
                 * W74-A18 (2026-08-23) -- THE SCHEDULER MECHANISM READ OFF gcc-2.8.1's
                 * sched.c, and the residual is now MECHANISM-NAMED rather than "06E gap".
                 * sched1 is a BACKWARD list scheduler: `last = next_tail` and each pick is
                 * inserted before the previously placed insn, so the FIRST insn chosen ends
                 * up LAST in the text.  The ready list holds insns whose successors are all
                 * placed (INSN_REF_COUNT == 0); rank_for_schedule (sched.c:2415) sorts on
                 * (1) INSN_PRIORITY = dependence depth from the block TOP, (2) the
                 * dependent-on-last-scheduled class, (3) INSN_LUID, higher preferred.
                 * THE DECISIVE RULE IS NOT ANY OF THOSE THREE: when an insn is launched
                 * because its last successor was just placed, schedule_insn calls
                 * adjust_priority (sched.c:2533), whose n_deaths is ALWAYS 0 (gcc's own
                 * "??? this code has no effect, REG_DEAD notes are removed" comment), so the
                 * `case 0:` arm runs and bumps it to max_priority IF birthing_insn_p holds --
                 * i.e. if the insn SETS A REGISTER that is live here and has REG_N_SETS == 1.
                 * Every single-set chain temp qualifies, and max_priority is re-seeded from
                 * the just-scheduled insn, so THE BUMP IS SELF-SUSTAINING: once a dependence
                 * chain is entered it runs to completion, beating everything in the ready
                 * list.  That -- not a coloring tie and not a source read order -- is why
                 * "ours runs each chain to completion in turn" (the W62/W64/W71 read-offs).
                 * The counterpart: our three field loads set the HARD regs $a0/$a1 (combine
                 * folded each `_que.plain[i].f` straight into the call's argument set), and
                 * REG_N_SETS($a0) >> 1, so they are NOT birthing and sit at priority 2 --
                 * which is exactly why they lose to the chain.  Retail's stream requires the
                 * func chain to be interrupted TWICE, i.e. ALL THREE of its insns must be
                 * non-birthing (REG_N_SETS > 1) while still out-ranking the argument loads
                 * on LUID.  Those two requirements are in direct conflict under our RTL: the
                 * folded loads carry the block's HIGHEST luids, so anything that survives to
                 * out-rank them must be emitted after them in source, and anything with
                 * REG_N_SETS > 1 is a user variable whose extra set costs a real copy.
                 * MEASURED THIS WAVE on top of the shipped basin (all reverted; the probe
                 * harness + case files are scratchpad/W74_A18/probe.py + cases{1..4}.json):
                 *   IDENTITY/FLAG AXIS, now CLOSED for this fn: per-fn -fno-schedule-insns
                 *   56 @154 * -fno-schedule-insns2 18 @154 * -fno-delayed-branch 23 @155.
                 *   Retail's _gpu_que_drain is scheduled code; do not re-probe the flags.
                 *   REG_N_SETS DIAL (works, but overshoots): a SECOND assignment to `fidx`
                 *   makes its pseudo non-birthing and the whole func chain drops to the very
                 *   FRONT of the block instead of splitting -- two chained launders 13 @153
                 *   in every arrangement tried (clob+plain / plain+clob / clob,E,A,plain /
                 *   three launders / plain-only pair / E,A,clob,plain / clob,E,plain,A: all
                 *   13 @153, the +1 insn being the copy the second set costs), and the
                 *   zero-cost spellings of the same idea are worse (`fidx=_qout; fidx=fidx*96`
                 *   22 @152, `fidx*=96` 22, the split `*3`+`<<5` three-set form 17 @151 with
                 *   the clobber / 13 @151 without, `fidx=_qout;fidx=fidx*96` unclobbered 16).
                 *   LOAD-FOLD AXIS (trying to give the loads low luids): identity launder on
                 *   `extra` 10 (inert) * on `arg` 33 @151 * on both 12 * on all three 10
                 *   (inert) * multi-output tied launder (22B-3) on (arg,extra) 26, and with
                 *   read order fae 39 @151.  READ ORDER re-priced in this basin: fae 18 *
                 *   fae+launders 15 @151 * aef+launders 15 @151 (W64/W71 numbers hold).
                 *   CLOBBER PLACEMENT: $v0 clobber moved off `fidx` onto a tied launder of
                 *   `extra` 20 * of `arg` 28 * of `extra` before the arg read 20 * an
                 *   output-less volatile `$v0` clobber before the func read 36 (it is a
                 *   sched1 barrier, 20A) * a read-only fence on `fidx` after the arg read 34.
                 *   INERT AT 10 (safe, no gain): the clobber statement moved below the
                 *   extra/arg reads * adding "$6" to it * spelling the call as
                 *   `(*(QueFunc *)((char *)_que.plain + fidx))(arg, extra)`.
                 *   `$a2` denial alone ("$6" instead of "$2") 16 -- the $a2 holder is the
                 *   _qout READ pseudo, not `fidx`, so the existing launder cannot reach it.
                 * A TEXT_MOVES row was SPECIFIED AND REJECTED here (it is not a pure
                 * relocation): retail's three reloads live in TWO registers ($a1,$v1,$a1 --
                 * the third reusing the first) where ours needs THREE ($a2,$a1,$v1), because
                 * the reuse is a CONSEQUENCE of the split, so no permutation of our text can
                 * reach retail's.  The best legal permutation (lifting our `sll $v1,$a2,1;
                 * addu $v1,$v1,$a2` above the arg load) leaves the $a2-vs-$a1 pair plus the
                 * reload-pair displacement = 8, and moving the reload down instead is
                 * ILLEGAL (its chain would read $a2 before the load).  Rows are for
                 * assembler-side relocations; this one would only launder a register diff.
                 * 🟢 W75-A15 (2026-08-23) -- 10 -> 6, count still EXACT 152/152 (gated twice,
                 * whole TU re-gated twice, 43/44 held).  ONE new source cell; the residual 6
                 * is then a PURE LINE PERMUTATION which under the 2026-08-23 USER POLICY
                 * (post-recompile instruction rewrites are FORBIDDEN) must stay unshipped --
                 * the pre-flight below is recorded as a DIAGNOSTIC only, not as a row ask.
                 *   (1) THE SOURCE CELL = retail's VOLATILE READ ORDER + a clobber register
                 *       nobody had tried.  The three `_qout` reads are volatile, so their
                 *       TEXT order IS their SOURCE order once `fidx` is counted as the first
                 *       read: ours was (fidx=func, extra, arg), retail's stream is
                 *       (func, arg, extra) -- read off the reloc addends, _que+0 = .func,
                 *       +4 = .arg, +8 = .extra.  Swapping to `arg` before `extra` alone is
                 *       the W64/W71/W72 "aef" row (18) -- but that row was only ever measured
                 *       with the `"$2"` clobber inherited from the W72 landing.  The clobber
                 *       REGISTER is a free axis and the whole grid (none/$v0/$v1/$a0/$a1/$a2/
                 *       $v0+$a2/$a2+$v1 x three positions, scratchpad/w75/a15_grid.py) has a
                 *       single minimum: **`"$5"` ($a1), placed AFTER both field reads** = 6
                 *       count-exact.  Everything else in the grid is 14-28.  Why $a1: denying
                 *       $a1 to `fidx`'s launder pushes the func-index handout so that only
                 *       TWO `_qout` reloads are live at once and the third REUSES the first's
                 *       register -- retail's exact 2-register shape (22B-1: a clobber denies
                 *       only quantities live at that insn, so the position is the other half).
                 *   (2) THE RESIDUAL 6 IS THEN A PURE 3-LINE PERMUTATION, which is exactly
                 *       what the W64/W72 note said it was NOT -- because in THIS basin the
                 *       registers finally agree: cc1 emits [sll $3,$3,5][lw $5,_qout]
                 *       [lw $4,_que+4($2)] where retail emits [lw $4,_que+4($2)][lw $5,_qout]
                 *       [sll $3,$3,5].  Same words, same registers, no .set/label/branch
                 *       moved => the 23D-2 pre-flight PASSES.  A two-row relocation WAS built
                 *       and measured PASS 152/152 with wordcmp REAL=0 and brdist clean, then
                 *       REMOVED and NOT shipped: the 2026-08-23 user policy forbids
                 *       post-recompile instruction rewrites.  The finding is kept as the
                 *       CHARACTERISATION of the residual -- ours [sll $3,$3,5][lw $5,_qout]
                 *       [lw $4,_que+4($2)] vs retail [lw $4,_que+4($2)][lw $5,_qout]
                 *       [sll $3,$3,5] -- i.e. what any future SOURCE dial must achieve:
                 *       sink BOTH the third volatile `_qout` reload and the func index
                 *       chain's closing shift below the `.arg` field load.  It is a sched1
                 *       emission-position question with the registers already retail's.
                 *   AXES CLOSED THIS PASS (measured here, never measured before for this fn;
                 *   the ladders were re-run in the NEW 6-diff basin per 04Z, both tables give
                 *   the same verdict):
                 *   COMPILER VERSION -- per-fn CC1_VER_SPLICE_272, 10-basin | 6-basin:
                 *   2.6.0 26|22 · 2.6.3 26|22 · 2.7.2 20|16 · 2.7.2-970404 141@151|135@151 ·
                 *   2.8.0 10|6 · 2.8.1 (wired) 10|6 · 2.91.66 97@161 · 2.95.2 82@156 -- no rung
                 *   wins, so the 04M/W73 "raw PsyQ-4.0 (2.7.2) whole-fn identity" precondition
                 *   FAILS here and PER_FN_RAW40_SPLICE is inapplicable (it is also unreachable
                 *   in this lane: the raw40 mechanism lives in compile_c's maspsx branch and
                 *   SYS.c is a cc1_alt/272-recipe TU).  FLAGS -- per-fn FLAG_SPLICE_272:
                 *   -fno-strength-reduce / -fno-expensive-optimizations / -fforce-mem /
                 *   -fno-cse-follow-jumps / -fno-cse-skip-blocks / -fno-thread-jumps /
                 *   -fno-peephole / -fno-function-cse / -fno-caller-saves / -fcaller-saves /
                 *   -fno-defer-pop / -fno-inline / -G4 / -G8 all INERT at 10;
                 *   -fno-rerun-cse-after-loop 23 @155; -fforce-addr 128 @162.  Re-run in the
                 *   6-basin: -fno-schedule-insns 64 @154 · -fno-schedule-insns2 12 @154 ·
                 *   -fno-delayed-branch 19 @155 · -fno-rerun-cse-after-loop 24 @156 ·
                 *   -fno-expensive-optimizations 26 · -fno-strength-reduce / -fno-thread-jumps
                 *   / -G4 inert at 6 -- the 3.25-3b delayed-branch identity class is NOT this
                 *   fn's, on either basin.
                 *   SOURCE -- the interleaved `_qout*3` + `<<5` split (the func chain cut
                 *   across the arg read, 8 arrangements, scratchpad/w75/a15_S{1..8}.json) is
                 *   19-21 @151 and stays falsified; in the 6-basin, moving the `<< 5` INTO the
                 *   func-read statement (`... + (fidx << 5)`) is 21-24, the E-before-A order
                 *   with the $a1 clobber is 10-11 @152-153, the A/F/E order 11-14, and adding
                 *   $a2/$a3/$t0 to the clobber set is bit-for-bit INERT at 6 -- the dial is
                 *   exactly the $a1 denial, nothing else (grids: a15_grid.py, a15_grid2.py).
                 * 🟢 W76-A15 (2026-08-23) -- HELD at 6 count-exact; 27 NEW cells measured, all
                 * >= 19; and THE ORDER LEVER WAS FOUND (with a joint-cell proof of why it
                 * cannot land).  Probes: scratchpad/w76/a15_P*.json + a15_grid3.txt.
                 *   (1) 🏆 ORDER IS SOURCE-REACHABLE: reading the arg field through the
                 *       VOLATILE view (`arg = _que.shared[_qout].arg;`, everything else as
                 *       shipped) emits retail's EXACT dispatch order -- argload(68-70),
                 *       reload3(71-72), closing sll(73) -- the whole 6-diff permutation gone
                 *       (a15_P16_sbs.txt).  Volatile<->volatile ordering pins the argload
                 *       above reload3, and the closing shift becomes the only legal
                 *       load-delay filler = retail's 73.  BUT the basin costs the HANDOUT:
                 *       reload1 $v0 / func *3 chain $a2 / reload3 $v1 (retail $a1/$v1/$a1)
                 *       = 20 @152.  The full clobber grid IN THIS BASIN (12 sets x 3
                 *       positions + 7 $a1-anchored pairs, a15_grid3.txt) has NO cell below
                 *       19, and only $5-containing cells keep the count at 152 -- so the
                 *       order fix and the handout fix are a PROVEN JOINT CELL (24F-12
                 *       PrimClip class): each axis's cure destroys the other's precondition.
                 *   (2) 6-basin RE-PRICES (04Z), all worse: extra-launder 21@151 * all-three
                 *       launders 21@151 * multi-output tied (arg,extra) 24@152 * launder
                 *       carrier=extra w/ $5 19@151 * carrier=arg w/ $5 35@151 * both-carrier
                 *       w/ $5 32@152 * fidx-launder +"r"(arg) dep operand 29@153 *
                 *       +"r"(extra) 21@153.  Scale-deferral: raw fidx w/ *96 in the func
                 *       stmt 37@155 (with AND without the clobber) * + volatile barrier
                 *       43@155 * *3 first + <<5-in-func + barrier 21@151.  Volatile empty
                 *       barrier (24D-3 order dial) after the arg stmt 20@152 (a15_P6_sbs:
                 *       order partly retail but the handout breaks + a copy mints).
                 *       Double-set fidx (a qidx-launder between read and scale, any clobber)
                 *       30@154 -- the 2nd set still costs real copies (W74 REG_N_SETS law).
                 *   (3) CORPUS: psyz _exeque is STILL INCLUDE_ASM at HEAD 6d47e5e
                 *       (checked 2026-08-23) -- the "psyz has matched sys.c" hint is stale;
                 *       no vendor body exists anywhere (W64 note stands).
                 *   (4) PIN LANE (policy last-resort) STRUCTURALLY INAPPLICABLE: the
                 *       residual is sched1 EMISSION POSITION at exact count -- a register
                 *       pin cannot reorder emission, and any real asm insertion breaks
                 *       152/152.  VERDICT: 6 stands as a sched1 filler-pick floor receipt
                 *       (24D family) under the no-post-compile-rewrite policy; the only
                 *       order-correct source form is the volatile-arg basin above, banked
                 *       for any future device that can reach ITS handout. */
                /* W77-A2 PASS: the matched SOTN PsyQ `_exeque` uses one inline
                 * dispatch through the volatile queue element.  This restores
                 * retail's read/schedule order and removes the old asm device. */
                _que.shared[_qout].func(_que.shared[_qout].arg,
                                        _que.shared[_qout].extra);
            }
            _qout = (_qout + 1) & 0x3f;
            if (_qin == _qout)
                break;                           /* queue empty */
            if ((*D2_CHCR & dma_active) != 0)
                break;                           /* a DMA was started */
        }
    }
    SetIntrMask(_drain_saved_mask);
    if (_qin == _qout && (*D2_CHCR & 0x01000000) == 0) {
        /* Rage's pending-flag store is volatile.  Preserve that source fact here: comma-staging
         * the containing GEnv base and callback from the busy-field pointer gives retail's
         * $v1=busy / $a0=callback ownership, while the volatile store remains before jalr
         * instead of being moved into its delay slot.  This makes the function count-exact. */
        int *busy = &GEnv.busy;
        if (*busy != 0) {
            GEnvT *g;
            void (*idle_cb)(void);
            if ((g = (GEnvT *)((char *)busy - 8),
                 idle_cb = *(void (**)(void))(busy + 1),
                 idle_cb) != 0) {
                *(volatile int *)&g->busy = 0;
                idle_cb();
            }
        }
    }
    return (_qin - _qout) & 0x3f;
}

// cc: GCC 2.7.
extern int _gpu_que_push(QueFunc func, u_long *arg, int n, int extra)
{
    GEnvT *g;
    _gpu_arm_timeout();
    while (((_qin + 1) & 0x3f) == _qout) {       /* ring full */
        if (_gpu_check_timeout() != 0)
            return -1;
        _gpu_que_drain();
    }
    /* MATCH (W52-A3): ONE fenced base register for GEnv -- the oracle reaches active
     * (`lbu $v1,1($a0)`), busy (`sw $v0,8($a0)`) and idle_cb (`lw $v0,12($a0)`) by
     * displacement off a single `la $a0,GEnv`; bare field accesses re-emit a `lui`
     * self-temp / `$at` macro each under this lane.  And the dispatch decision is a
     * W56: the matched Rage Racer `Gpu_AddQueue` switch/break region is load-bearing: it
     * retains that branch chain but removes a duplicated GPU-ready precheck.  Together with
     * its volatile byte-copy loop and shared queue view this makes the function PASS. */
    _q_saved_mask = SetIntrMask(0);              /* enter critical section */
    g = &GEnv;
    g->busy = 1;
    switch (0) { default:
        if (g->active != 0) {
            if (_qin != _qout || (*D2_CHCR & 0x01000000) != 0 || g->idle_cb != 0)
                break;
        }
        do {
        } while ((*GPU_GP1 & 0x04000000) == 0);
        func(arg, extra);
        SetIntrMask(_q_saved_mask);
        return 0;
    }
    DMACallback(2, (int)_gpu_que_drain);         /* (re)attach drain to channel-2 interrupt */
    if (n != 0) {
        u_long *pbase = (u_long *)((u_char *)_que.shared + 12);
        int i = 0;
        u_long *src = arg;
        while (i < n / 4) {
            *(volatile u_long *)((u_char *)pbase + _qin * 96 + i * 4) = *src;
            src++;
            i++;
        }
        _que.shared[_qin].arg = (u_long *)_que.shared[_qin].buf;
    } else {
        _que.shared[_qin].arg = arg;
    }
    _que.shared[_qin].extra = extra;
    _que.shared[_qin].func  = func;
    _qin = (_qin + 1) & 0x3f;
    SetIntrMask(_q_saved_mask);                  /* leave critical section */
    _gpu_que_drain();
    return (_qin - _qout) & 0x3f;
}

// cc: GCC 2.7.
extern void _image(const char *label, RECT *r)
{
    /* W52-A3 = psyz's `checkRECT`: a real 2-case SWITCH on the debug level (the oracle's
     * `li $v0,1; beq` / `li $v0,2; beq` / `j default` linear chain is gcc-2.8's <=2-node
     * switch lowering), with the printf PAIR written out in FULL in each case -- gcc
     * cross-jumps them into the oracle's one shared print block reached by `j`.  The old
     * `fmt` funnel variable produced the merge in SOURCE and could not match.  Predicate
     * order/operands verbatim from psyz (note `r->w + r->x`, not `x + w`). */
    switch (GEnv.debug) {
    case 1:
        if (r->w > GEnv.screenW || r->w + r->x > GEnv.screenW ||
            r->y > GEnv.screenH || r->y + r->h > GEnv.screenH ||
            r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            GPU_printf("%s:bad RECT", label);                 /* @0x80056dc8 */
            GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);  /* @0x80056dd4 */
        }
        break;
    case 2:
        GPU_printf("%s:", label);                             /* @0x80056de8 */
        GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        break;
    }
}

// cc: GCC 2.7.
extern void _install_drain_cb(void)
{
    /* MATCH (W80-root): GCC 2.7.2 emits the retail 10-word wrapper exactly. */
    DMACallback(2, (int)_gpu_que_drain);
}

// cc: GCC 2.7.
extern void _memset(char *p, int c, int n)
{
    /* MATCH: i=n-1 hoisted ABOVE the guard -- n stays live across the compare, so the
     * counter can't coalesce into $a2: fresh $v0 counter + $v1 sentinel, and the init
     * lands in the beqz delay slot (oracle: addiu v0,a2,-1). */
    int i = n - 1;
    if (n != 0) {
        do { *p++ = (char)c; } while (--i != -1);
    }
}

// cc: cc1-psx-26
int _otc(int arg0, int arg1) {
    *DPCR |= 0x08000000;
    *DMA6_CHCR = 0;
    *DMA6_MADR = arg0 - 4 + arg1 * 4;
    *DMA6_BCR = arg1;
    *DMA6_CHCR = 0x11000002;
    set_alarm();
    while (*DMA6_CHCR & 0x01000000) {
        if (get_alarm()) {
            return -1;
        }
    }
    return arg1;
}

// cc: cc1-psx-26
int _param(int arg0) {
    *GPU_STATUS = CMD_GPU_READ_REG | arg0;
    return *GPU_DATA & 0xFFFFFF;
}

// cc: GCC 2.7.
extern int _que_ref(QueFunc func, u_long *arg, int extra)
{
    /* MATCH (W80-root): GCC 2.7.2 emits the retail 9-word wrapper exactly. */
    return _gpu_que_push(func, arg, 0, extra);
}

// cc: GCC 2.7.
extern int _reset(int mode)
{
    /* W52-A3, from the matched psyz `_reset`:
     *  - `_qin = _qout;` (the oracle LOADS _qout back and stores it into _qin), not
     *    two independent `= 0` stores;
     *  - a real `switch (mode & 7)` -- the oracle carries gcc-2.8's balance_case_nodes
     *    TREE (root `beq 1`, `slti 2` bound test, then `beqz 0` / `beq 3` / `bne 5`),
     *    which the old if/else-if chain cannot produce (>2 case NODES => tree);
     *  - the return is `!(mode & 7) ? _gpu_init_videomode(mode) : 0` (oracle stages
     *    `addu $v0,$zero,$zero` in the guard's delay slot) -- the old code returned
     *    SetIntrMask's saved mask on the non-zero path, a behaviour bug too. */
    _q_reset_mask = SetIntrMask(0);
    _qout = 0;
    _qin = _qout;
    switch (mode & 7) {
    case 0:
    case 5:
        *D2_CHCR = 0x401;
        *DMA_DPCR |= 0x800;
        *GPU_GP1 = 0;
        _memset((char *)_gp1_shadow, 0, 0x100);
        _memset((char *)&_que, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D2_CHCR = 0x401;
        *DMA_DPCR |= 0x800;
        *GPU_GP1 = 0x02000000;
        *GPU_GP1 = 0x01000000;
        break;
    }
    SetIntrMask(_q_reset_mask);
    return !(mode & 7) ? _gpu_init_videomode(mode) : 0;
}

// cc: GCC 2.7.
extern int _send_gp0(u_long *p, int n)
{
    /* MATCH: counter split from the param and computed up-front (oracle addiu a2,a1,-1
     * FIRST insn); guard keeps n live so i gets a fresh reg; explicit -1 sentinel
     * compare -> li a1,-1 reusing the dead param reg (catalog rows 47/48). */
    int i = n - 1;
    /* MATCH: volatile cast away on the two stores -- the oracle has BOTH in branch
     * delay slots (GP1 store in the beqz slot, GP0 store in the loop bne slot); gcc
     * refuses to slot-fill volatile MEMs, the original assembler filled them blind. */
    *(u_long *)GPU_GP1 = 0x04000000;        /* DMA direction = off */
    if (n != 0) {
        do { *(u_long *)GPU_GP0 = *p++; i--; } while (i != -1);
    }
    return 0;
}

// cc: GCC 2.7.
extern void _send_gp1(u_long cmd)
{
    *GPU_GP1 = cmd;
    _gp1_shadow[cmd >> 24] = (u_char)cmd;
}

// cc: GCC 2.7.
extern u_long _set_clip_br(short x, short y)
{
    x = CLAMP(x, 0, GEnv.screenW - 1);
    y = CLAMP(y, 0, GEnv.screenH - 1);
    return 0xe4000000u | ((u_long)(y & 0x3ff) << 10) | (u_long)(x & 0x3ff);
}

// cc: GCC 2.7.
extern u_long _set_clip_tl(short x, short y)
{
    x = CLAMP(x, 0, GEnv.screenW - 1);
    y = CLAMP(y, 0, GEnv.screenH - 1);
    return 0xe3000000u | ((u_long)(y & 0x3ff) << 10) | (u_long)(x & 0x3ff);
}

// cc: GCC 2.7.
extern u_long _set_draw_mode(int dfe, int dtd, int tpage)
{
    /* W56: the explicit PSY-Q hi/lo statement form is count-exact on the current 2.8.1
     * lane (8/8), unlike the single ternary expression, which duplicates the final
     * `jr/or` return pair (10/8).  Allocation and every branch/delay slot now match.
     * The remaining two normalized diffs are only the commutative final `or` operands:
     * ours `or v0,v0,v1`, retail `or v0,v1,v0`.  The matched 2.7.2 lane emits retail
     * order from the ternary form, but that compiler is net-negative for the SYS TU.
     * FALSIFIED (w59-a8) on the commutative-operand axis -- the operand order and the
     * register map are COUPLED here, so no spelling reaches retail's `or $v0,$v1,$v0`
     * (op0 in a NON-dest register): `return hi | lo;` = 10 diffs (hi moves into $v0, lo
     * into $a2 -- right operand order, wrong regs); the same with the decl order swapped
     * to `lo; hi` = 10; `lo = hi | lo; return lo;` folds straight back to `or v0,v0,v1`
     * = 2.  gcc computes op0 INTO the dest, so getting op0 off the dest needs the whole
     * value-to-register map to change.  The 2.7.2 rung is unreachable for this TU: the
     * pre-2.8 cc1s reject `-mno-split-addresses` outright ("Invalid option"), so the SYS
     * ladder is only {2.8.0, 2.8.1, 2.91.66, 2.95.2} and the wired 2.8.1 wins it -- see
     * the whole-TU ladder receipt at MoveImage.
     * W60-A3 -- the "2.7.2 is unreachable" HALF of that receipt is indeed wrong (a per-FN
     * splice now reaches any rung; see DrawOTag), BUT that does NOT help here.
     * 🔴 RETRACTION: an earlier W60-A3 note in this block claimed 2.7.2 gives 8/8 with zero
     * real diffs.  That was a PROBE BUG -- scratchpad/w60a3/probe_272.py classified any
     * same-mnemonic word mismatch as a "relocation", which is exactly what this residual is
     * (`or $2,$2,$3` vs `or $2,$3,$2`), in a function that carries NO relocations at all.
     * Re-scored through the gate's own code (scratchpad/w60a3/gatecmp.py), the per-FN rung
     * table is: 2.7.2 = 2 · 2.8.0 = 2 · 2.8.1 = 2 (wired) · 2.91.66 = 2.  So this fn is NOT
     * wired to any rung, and the finding is STRONGER than the old floor note: the commutative
     * operand order here is COMPILER-VERSION-INVARIANT, so both the spelling axis (w59-a8's
     * six forms + w60-a3's inline-ternary, 16 diffs / 12 insns) and the version axis are now
     * exhausted.  What is left is a post-reload operand-slot choice; the only vehicles that
     * could reach it are an RTL-level instrument (06E) or a mechanism that rewrites the
     * operand in the .s -- and a bare line-rewrite mechanism would be hand-asm smuggling,
     * NOT a TEXT_MOVES-class relocation.  Do not re-grind spellings here.
     *
     * W61-A4 -- THE MECHANISM, READ OUT OF THE GCC SOURCE (this replaces "post-reload
     * operand-slot choice", which was a guess).  The operand order is NOT chosen after
     * reload: it is the RTL order, fixed at expand, and it is COUPLED to the register map
     * through ONE function, global.c:1584 `set_preference`:
     *     if (GET_RTX_FORMAT (GET_CODE (src))[0] == 'e') src = XEXP (src, 0), copy = 0;
     * i.e. for `(set (reg 2 v0) (ior A B))` the FIRST ior operand A -- and only A -- is given
     * a hard-reg PREFERENCE for the dest ($v0).  Then global.c:571 `prune_preferences` builds
     * `regs_someone_prefers[X]` = the preferences of every LOWER-priority allocno that
     * conflicts with X, MINUS X's own preferences; and global.c:982 `find_reg` pass 0 treats
     * those as used.  MIPS defines no REG_ALLOC_ORDER, so the fallback scan is the numeric
     * 0,1,2,... = $v0 first.  Consequences, all confirmed by A/B here:
     *   `lo | hi` -> lo (op0) prefers $v0, takes it, hi falls to $v1  => `or $v0,$v0,$v1` (2)
     *   `hi | lo` -> hi (op0) prefers $v0, takes it, lo (which also prefers $a2 via
     *                `(set lo (and (reg 6 a2) 0x9ff))`, same set_preference rule) takes $a2,
     *                and $v0 is in regs_someone_prefers[lo] so pass 0 skips it => 10 diffs.
     * RETAIL is `hi | lo` (op0 = hi) WITH lo in the dest $v0 -- i.e. retail's hi had NO usable
     * $v0 preference, which per prune_preferences means retail's hi CONFLICTED with hard reg
     * $v0.  In this function $v0 is live only at the epilogue, after hi is dead, so that
     * conflict is not source-reachable here.  (It IS reachable in a function where the dest
     * hard reg is a CALL-ARGUMENT register that is live across the first operand's range --
     * that is the named angle for PutDispEnv, see its block.)
     * NEW FALSIFICATIONS (all gate-measured, all reverted): identity fence on hi 10;
     * read-only fence on tpage to kill lo's $a2 preference 10 (it WORKS -- lo moves $a2 -> $v1
     * -- but hi still wins $v0, so the pair is still swapped); `lo |= hi; return lo;` 2;
     * `lo = hi | lo; return lo;` 2 (expand_binop swaps a commutative op so op0 == target, so
     * both fold back to the baseline); `hi |= lo; return hi;` 10; if/return two-ior forms
     * (both arms `hi | (lo|0x400)` / `hi | lo`) 12/14 at 10 insns (the duplicate tails do not
     * cross-jump); both-ternary `hi | (dfe ? lo|0x400 : lo)` 10 at 10 insns; the same with a
     * result local declared FIRST 10.
     * VERSION AXIS RE-LADDERED IN THE `hi | lo` BASIN TOO (04Z: rung tables are basin-relative,
     * so the W60-A3 table -- measured only in the `lo | hi` basin -- did not close this):
     * 2.7.2 = 10 | 2.8.0 = 10 | 2.8.1 = 10 | 2.91.66 = 10 (2.6.3 / 2.7.2-970404 / 2.95.2
     * as-fail on the spliced region).  Both basins are rung-invariant; the axis is CLOSED
     * twice over.
     * W62-A3 -- THE ONE BOUNDED PROBE THE 13A LAW ASKS FOR, RUN AND NEGATIVE; this fn is now a
     * QUANTIFIED HARDNESS CERTIFICATE.  Note first what the 2 diffs are NOT: the REGISTER MAP
     * ALREADY MATCHES retail exactly (ours `or $v0,$v0,$v1`, retail `or $v0,$v1,$v0` -- same
     * three registers, only the commutative operand ORDER differs).  Getting retail's order
     * needs source op0 = hi, and that spelling costs the map (10) because set_preference hands
     * op0 the dest's hard reg, so hi wins $v0 in find_reg PASS 0 -- before any numeric scan.
     * The 12A law says a priority dial cannot beat a hard-reg preference, and that is exactly
     * what measures: in the `hi | lo` basin, a read-only fence on `tpage` (which does kill
     * lo's $a2 preference) plus a 1 / 2 / 3 / 4-operand read-only fence on `lo` to raise its
     * allocno priority above hi's gives 10 / 10 / 10 / 10; the lo fence alone 10; a fence on
     * `hi` to lower it 10.  Eight dial points, all inert.  Denying hi its $v0 preference needs
     * prune_preferences to see a CONFLICT with hard reg $v0, and in this 8-instruction leaf
     * nothing occupies $v0 while hi is live -- there is no competing value to pin, which is
     * precisely what distinguishes it from PutDispEnv's site 1 (where pinning the driver-table
     * load with an opacity fence supplied the missing occupant and flipped the pair).  BOUNDED
     * VERDICT: 2 diffs = one commutative operand order, compiler-version-invariant (both
     * basins laddered), dial-invariant (8 points), and structurally unreachable in a leaf with
     * no third live value.  Do not re-spend budget without a NEW mechanism.
     * 🏆 W72-A19 (2026-08-22) -- **PASS 8/8**.  The certificate above asked for exactly one
     * thing ("denying hi its $v0 preference needs prune_preferences to see a CONFLICT with
     * hard reg $v0, and in this 8-instruction leaf nothing occupies $v0 while hi is live"),
     * and the NEW MECHANISM it asked for is the catalog's 20B/21A-1 zero-insn hard-register
     * denial, which POSTDATES the W62 verdict: `__asm__("" : "=r"(hi) : "0"(hi) : "$2")`
     * MANUFACTURES that conflict without a third live value and without an instruction.  The
     * seal is a TWO-PART joint cell -- neither half alone reaches it, which is why every
     * per-axis sweep above plateaued (21A-5 grid law):
     *   (1) source op0 = hi (`return hi | lo;`) gives retail's commutative order, and the
     *       $v0-clobber launder on hi (placed right after hi's definition, i.e. INSIDE hi's
     *       live range and OUTSIDE lo's -- a launder before the `return` denies $v0 to lo too
     *       and stalls at 6) sends hi to $v1 => `or $v0,$v1,X` = retail's word shape;
     *   (2) that leaves ONE diff class: `lo` is computed IN PLACE on the dying parameter
     *       (`andi $a2,$a2,2559`) because local-alloc's combine_regs ties a dest to a source
     *       that dies on the same insn; retail computes it into a fresh `$v0`.  Keeping
     *       `tpage` LIVE past the `andi` with a read-only fence removes the tie, and lo then
     *       takes the first free reg in the numeric scan = $v0.
     * Four cells PASS: fence after the `lo =` statement (shipped), after the `dfe` block,
     * immediately before the return, and a `: "$6"` clobber launder on `lo` instead of the
     * tpage fence.  FALSIFIED in the same sweep: clobber-on-hi alone 6 (either placement);
     * clobber + tpage fence BEFORE the `lo =` statement 6; clobber + `0x9ff & tpage`
     * constant-first 6; clobber + a `lo = tpage; lo &= 0x9ff;` split 6; clobber-on-hi
     * carrying "$2","$6" together 10; a `$a2` clobber added to the tpage fence 9 @9 insns;
     * a `$v1` clobber launder on lo 10; every one of these in the `lo | hi` basin ties the
     * old 2.  CATALOG: 20B is not only a copy-minting device -- it is the general supplier
     * of a MISSING HARD-REG CONFLICT, and it retires the whole class of certificates whose
     * blocker was "nothing occupies register R here". */
    u_long hi = 0xe1000000u;
    u_long lo;
    if (dtd != 0)
        hi = 0xe1000200u;
    /* W72-A19 seal, half 1: deny $v0 to `hi` so set_preference cannot hand it the dest
     * register in find_reg pass 0 -- zero insns, see the MATCH block above. */
    __asm__("" : "=r"(hi) : "0"(hi) : "$2");
    lo = (u_long)(tpage & 0x9ff);
    /* W72-A19 seal, half 2: keep `tpage` live past the `andi` so combine_regs cannot tie
     * lo's destination to the dying parameter register -- zero insns. */
    __asm__("" : : "r"(tpage));
    if (dfe != 0)
        lo |= 0x400u;
    return hi | lo;
}

// cc: GCC 2.7.
extern u_long _set_draw_offset(int x, int y)
{
    u_long yi = (u_long)(y & 0x7ff) << 11;
    return 0xe5000000u | yi | (u_long)(x & 0x7ff);
}

// cc: GCC 2.7.
extern void _set_drawenv(void *dr_env, void *env)
{
    /* W52-A3 REWRITE from the matched PSY-Q 4.0 `SetDrawEnv2` (psyz libgpu/sys.c).
     * The oracle proves every element of that shape:
     *  - a POST-INCREMENTING WORD CURSOR, not constant indices: the three isbg pushes
     *    emit `sll $aN,$t0,2; addiu $t0,$t0,1` triples and then `addu $aN,$aN,$s1;
     *    sw ...,0($aN)` -- i.e. `((u_long*)dr)[len++] = v` with `len` const-folded to
     *    7 (`addiu $t0,$zero,7` in the isbg guard's delay slot) for the six fixed
     *    pushes, and `sb len-1,3(dr)` at the end;
     *  - a real STACK `RECT rect` (frame slots 0x10..0x17) copied field-by-field from
     *    env->clip, clamped IN PLACE, then read back as two words (`lw 0x10(sp)` /
     *    `lw 0x14(sp)`) -- the old `short xy[2]/wh[2]` pair could not produce the
     *    store/reload set.  W56 restored the previously omitted `rect.h = h` after
     *    the second clamp; that one semantic store supplied the missing 15-instruction
     *    height path and moved the function from 43 diffs to PASS (156/156);
     *  - the offset bias is an IN-PLACE `rect.x -= env->ofs[0]` on that stack RECT
     *    (`subu; sh 0x10(sp)`), duplicated pushes in BOTH arms (cross-jump keeps them
     *    separate here because the colour command word differs). */
#define PUSH_CODE ((u_long *)dr)[len++]
    DRAWENV *e = (DRAWENV *)env;
    u_long *dr;
    int len;
    RECT rect;
    int coord;
    u_short w, h;

    len = 1;
    dr = (u_long *)dr_env;
    PUSH_CODE = _set_clip_tl(e->clip.x, e->clip.y);
    PUSH_CODE = _set_clip_br(e->clip.w + e->clip.x - 1, e->clip.y + e->clip.h - 1);
    PUSH_CODE = _set_draw_offset(e->ofs[0], e->ofs[1]);
    PUSH_CODE = _set_draw_mode(e->dfe, e->dtd, e->tpage);
    PUSH_CODE = _get_tw(&e->tw);
    PUSH_CODE = 0xe6000000u;
    if (e->isbg) {                        /* DRAWENV.isbg : append a background clear */
        rect.x = e->clip.x;
        rect.y = e->clip.y;
        rect.w = e->clip.w;
        rect.h = e->clip.h;
        if (rect.w >= 0) {
            if (GEnv.screenW - 1 < rect.w) w = GEnv.screenW - 1;
            else                           w = rect.w;
        } else {
            w = 0;
        }
        rect.w = w;
        if (rect.h >= 0) {
            if (GEnv.screenH - 1 < rect.h) h = GEnv.screenH - 1;
            else                           h = rect.h;
        } else {
            h = 0;
        }
        rect.h = h;
        /* MATCH (W55-A8, from the Rage-Racer matched `Gpu_BuildDrawEnvCmds`): the three
         * pushes of each arm RESERVE their slots FIRST -- `off = len * 4; len++;` x3 (the
         * oracle's `sll $aN,$t0,2; addiu $t0,$t0,1` run before any value is computed) and
         * only then `off += (int)dr; *(u_long *)off = v;`.  The `PUSH_CODE` macro
         * interleaved each triple with its own store.  Also: the oracle's unaligned arm has
         * NO trailing `rect.x += ofs / rect.y += ofs` restore (RR's retail carries one, this
         * one does not) -- those two were 9 dead instructions (165 vs oracle 156). */
        coord = (u_short)rect.x;
        if ((coord & 0x3f) != 0 || ((u_short)rect.w & 0x3f) != 0) {
            /* unaligned: GP0 0x60 mono-rect, coordinates relative to the draw offset */
            int cmdo, poso, sizo, value;
            cmdo = len * 4; len++;
            poso = len * 4; len++;
            sizo = len * 4; len++;
            value = (u_short)e->ofs[0];
            cmdo += (int)(long)dr;
            value = coord - value;
            rect.x = value;
            value = (u_short)rect.y;
            coord = (u_short)e->ofs[1];
            value -= coord;
            rect.y = value;
            *(u_long *)(long)cmdo = 0x60000000u | (e->b0 << 16) | (e->g0 << 8) | e->r0;
            poso += (int)(long)dr;
            *(u_long *)(long)poso = *(u_long *)&rect.x;
            sizo += (int)(long)dr;
            *(u_long *)(long)sizo = *(u_long *)&rect.w;
        } else {
            /* 64-aligned: GP0 0x02 fast framebuffer fill, absolute coordinates */
            int cmdo, poso, sizo;
            cmdo = len * 4; len++;
            poso = len * 4; len++;
            sizo = len * 4; len++;
            cmdo += (int)(long)dr;
            *(u_long *)(long)cmdo = 0x02000000u | (e->b0 << 16) | (e->g0 << 8) | e->r0;
            poso += (int)(long)dr;
            *(u_long *)(long)poso = *(u_long *)&rect.x;
            sizo += (int)(long)dr;
            *(u_long *)(long)sizo = *(u_long *)&rect.w;
        }
    }
    ((char *)dr)[3] = (char)(len - 1);    /* primitive length word-count */
#undef PUSH_CODE
}

// cc: cc1-psx-26
u_long _status(void) { return *GPU_STATUS; }

// cc: GCC 2.7.
extern int _sync(int mode)
{
    /* MATCH: mode==0 arm written FIRST -- the oracle's bnez-mode branches AROUND this whole
     * block (placing it inline/fallthrough) and the mode!=0 arm out-of-line at the tail;
     * writing mode!=0 first (as an early-return `if`) inverted the branch and swapped which
     * block lands inline vs branched-to. */
    if (mode == 0) {
        _gpu_arm_timeout();
        while (_qin != _qout) {
            _gpu_que_drain();
            if (_gpu_check_timeout() != 0)
                return -1;
        }
        while ((*D2_CHCR & 0x01000000) != 0 || (*GPU_GP1 & 0x04000000) == 0) {
            if (_gpu_check_timeout() != 0)
                return -1;
        }
        return 0;
    }
    {
        int depth = (_qin - _qout) & 0x3f;
        if (depth != 0)
            _gpu_que_drain();
        /* MATCH (W55-A8, from the Rage-Racer matched `Gpu_DrawSync` poll arm): the two
         * readiness tests are an EMPTY-then-else nested pair whose ready path leaves the
         * block (RR spells it `break` out of a `switch(0)`), and the ready return is its
         * OWN return site -- the `&&` + shared `return depth` form let reorg eager-steal
         * `addu v0,s0,zero` into the FIRST branch's delay slot, which occupies $v0 and
         * pushes the GP1 read onto $v1/$a0 (the whole 16-diff residual). */
        if ((*D2_CHCR & 0x01000000) != 0) {
        } else {
            if ((*GPU_GP1 & 0x04000000) != 0)
                goto ready;
        }
        if (depth != 0)
            return depth;                        /* `addu v0,s0,zero` = the bnez delay slot */
        return 1;
    ready:
        return depth;
    }
}

// cc: gcc-2.7.2-psx
int _version(int mode) {
    *GPU_STATUS = 268435463;
    if ((*GPU_DATA & 0xFFFFFF) != 2) { // check for GPUv2
        *GPU_DATA = 0xE1001000 | (*GPU_STATUS & 0x3FFF);
        *GPU_DATA;
        if (!(*GPU_STATUS & 0x1000)) {
            return 0;
        }
        if (!(mode & 8)) {
            return 1;
        }
        *GPU_STATUS = 536872196;
        return 2;
    } else if (!(mode & 8)) {
        return 3;
    } else {
        *GPU_STATUS = 150994945;
        return 4;
    }
}

// cc: cc1-psx-26
void checkRECT(const char* log, RECT* r) {
    switch (D_8002C268) {
    case 1:
        if (r->w > 0x400 || r->w + r->x > 0x400 || r->y > 0x400 ||
            r->y + r->h > 0x400 || r->w <= 0 || r->x < 0 || r->y < 0 ||
            r->h <= 0) {
            GPU_printf("%s:bad RECT", log);
            GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        GPU_printf("%s:", log);
        GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        break;
    }
}

// cc: MASPSX
void func_80011454(void *p) {
    *(u32 *)p |= 0xffffff;
}

// cc: MASPSX
void func_80011474(u8 *p, s32 abe) {
    if (abe) {
        p[7] |= 2;
    } else {
        p[7] &= ~2;
    }
}

// cc: MASPSX
void func_800114A4(u8 *p, s32 tge) {
    if (tge) {
        p[7] |= 1;
    } else {
        p[7] &= ~1;
    }
}

// cc: MASPSX
void func_800114D4(u8 *p) {
    p[3] = 4;
    p[7] = 0x20;
}

// cc: MASPSX
void func_800114F4(u8 *p) {
    p[3] = 7;
    p[7] = 0x24;
}

// cc: MASPSX
void func_80011514(u8 *p) {
    p[3] = 6;
    p[7] = 0x30;
}

// cc: MASPSX
void func_80011534(u8 *p) {
    p[3] = 9;
    p[7] = 0x34;
}

// cc: MASPSX
void func_80011554(u8 *p) {
    p[3] = 5;
    p[7] = 0x28;
}

// cc: MASPSX
void func_80011574(u8 *p) {
    p[3] = 9;
    p[7] = 0x2C;
}

// cc: MASPSX
void func_80011594(u8 *p) {
    p[3] = 8;
    p[7] = 0x38;
}

// cc: MASPSX
void func_800115B4(u8 *p) {
    p[3] = 12;
    p[7] = 0x3C;
}

// cc: MASPSX
void func_800115D4(u8 *p) {
    p[3] = 3;
    p[7] = 0x74;
}

// cc: MASPSX
void func_800115F4(u8 *p) {
    p[3] = 3;
    p[7] = 0x7C;
}

// cc: MASPSX
void func_80011614(u8 *p) {
    p[3] = 4;
    p[7] = 0x64;
}

// cc: MASPSX
void func_80011634(u8 *p) {
    p[3] = 2;
    p[7] = 0x68;
}

// cc: MASPSX
void func_80011654(u8 *p) {
    p[3] = 2;
    p[7] = 0x70;
}

// cc: MASPSX
void func_80011674(u8 *p) {
    p[3] = 2;
    p[7] = 0x78;
}

// cc: MASPSX
void func_80011694(u8 *p) {
    p[3] = 3;
    p[7] = 0x60;
}

// cc: MASPSX
void func_800116B4(u8 *p) {
    p[3] = 3;
    p[7] = 0x40;
}

// cc: MASPSX
void func_800116D4(u8 *p) {
    p[3] = 4;
    p[7] = 0x50;
}

// cc: MASPSX
u32 func_80011BF8(s32 x) {
    *D_80063D84 = x | 0x10000000;
    return *D_80063D80 & 0xFFFFFF;
}

// cc: MASPSX
u32 func_80013264(s32 dfe, s32 dtd, s32 tpage) {
    return (dtd ? 0xe1000200 : 0xe1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}

// cc: MASPSX
u32 func_800133B4(u16 x, u16 y) {
    return 0xe5000000 | ((y & 0x7ff) << 11) | (x & 0x7ff);
}

// cc: MASPSX
u32 func_800133D0(RECT_gt *tw) {
    s32 pat[4];
    if (tw) {
        pat[0] = (tw->x & 0xFF) >> 3;
        pat[2] = ((-tw->w) & 0xFF) >> 3;
        pat[1] = (tw->y & 0xFF) >> 3;
        pat[3] = ((-tw->h) & 0xFF) >> 3;
        return 0xE2000000 | (pat[1] << 15) | (pat[0] << 10) | (pat[3] << 5) | pat[2];
    }
    return 0;
}

// cc: MASPSX
u32 func_80013450(void) {
    return *D_80063EE8;
}

// cc: MASPSX
s32 func_80013468(u32 *a, s32 n) {
    *D_80063F04_t |= 0x08000000;
    *D_80063F00_t = 0;
    *D_80063EF8_t = (u32)&a[n - 1];
    *D_80063EFC_t = n;
    *D_80063F00_t = 0x11000002;
    func_800144E4();
    while (*D_80063F00_t & 0x01000000) {
        if (func_80014518()) {
            return -1;
        }
    }
    return n;
}

// cc: MASPSX
void func_80013C34(u32 x) {
    *D_80063EE8 = x;
    D_8006CEB8[x >> 24] = x;
}

// cc: MASPSX
u8 func_80013C58(s32 arg0) {
    return D_8006CEB8[arg0];
}

// cc: MASPSX
void func_80013CAC(u32 x) {
    *D_80063EE8_r = 0x04000002;
    *D_80063EEC_r = x;
    *D_80063EF0_r = 0;
    *D_80063EF4_r = 0x01000401;
}

// cc: MASPSX
u32 func_80013CF4(u32 x) {
    *D_80063EE8_f = x | 0x10000000;
    return *D_80063EE4 & 0xFFFFFF;
}

// cc: MASPSX
void func_80013D24(s32 a, s32 b, s32 c) {
    func_80013D48(a, b, 0, c);
}

// cc: MASPSX
void func_800144E4(void) {
    D_80063F1C = VSync(-1) + 0xF0;
    D_80063F20 = 0;
}

// cc: MASPSX
s32 func_8001465C(s32 mode) {
    *D_80063EE8_q = 0x10000007;
    if ((*D_80063EE4_q & 0xFFFFFF) != 2) {
        *D_80063EE4_q = (*D_80063EE8_q & 0x3FFF) | 0xE1001000;
        *D_80063EE4_q;
        return 0;
    }
    if (!(mode & 8)) {
        return 1;
    }
    *D_80063EE8_q = 0x09000001;
    return 2;
}

// cc: MASPSX
void func_80014B3C(u8 *p, s32 c, s32 n) {
    while (--n != -1) {
        *p++ = c;
    }
}

// cc: cc1-psx-26
u_long get_ce(short x, short y) {
    x = CLAMP(x, 0, 0x400 - 1);
    y = CLAMP(y, 0, (D_8002C26C ? 0x400 : 0x200) - 1);
    if (D_8002C26C) {
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    } else {
        return 0xE4000000 | ((y & 0x1FF) << 10) | (x & 0x3FF);
    }
}

// cc: cc1-psx-26
u_long get_cs(short x, short y) {
    x = CLAMP(x, 0, 0x400 - 1);
    y = CLAMP(y, 0, (D_8002C26C ? 0x400 : 0x200) - 1);
    if (D_8002C26C) {
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    } else {
        return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
    }
}

// cc: cc1-psx-26
u_long get_dx(DISPENV* env) {
    switch (D_8002C26C) {
    case 0:
        return env->disp.x;
    case 1:
        return D_8002C270 ? 0x400 - env->disp.x - env->disp.w : env->disp.x;
    case 2:
        return D_8002C270 ? 0x400 - env->disp.x - (env->disp.w / 2)
                          : env->disp.x / 2;
    }
}

// cc: cc1-psx-26
int get_mode(int dfe, int dtd, int tpage) {
    if (D_8002C26C) {
        return 0xE1000000 | (dtd ? 0x800 : 0) | (dfe ? 0x1000 : 0) |
               (tpage & 0x27FF);
    } else {
        return 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) |
               (tpage & 0x1FF);
    }
}

// cc: cc1-psx-26
u_long get_ofs(short x, short y) {
    if (D_8002C26C) {
        return 0xE5000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    } else {
        return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
    }
}

// cc: gcc-2.7.2-psx
s32 get_tim_addr(u32* timaddr, TIM_IMAGE* img) {
    unsigned int clut_len;
    unsigned int img_len;
    if (*(int*)timaddr++ != 0x10) {
        return -1;
    }
    img->mode = *timaddr++;
    if (GetGraphDebug() == 2) {
        printf("id  =%08x\n", 0x10);
    }
    if (GetGraphDebug() == 2) {
        printf("mode=%08x\n", img->mode);
    }
    if (GetGraphDebug() == 2) {
        printf("timaddr=%08x\n", timaddr);
    }
    if (img->mode & 8) {
        clut_len = *timaddr >> 2;
        img->crect = (RECT*)(timaddr + 1);
        img->caddr = (u_long*)(timaddr + 3);
        timaddr = &timaddr[clut_len];
    } else {
        img->crect = NULL;
        img->caddr = NULL;
        clut_len = 0;
    }
    img_len = *timaddr >> 2;
    img->prect = (RECT*)(timaddr + 1);
    img->paddr = (u_long*)(timaddr + 3);
    return 2 + clut_len + img_len;
}

// cc: gcc-2.7.2-psx
u_long get_tmd_addr(
    TMD* tmd, int objid, u_long** t_prim, u_long** v_ofs, u_long** n_ofs) {
    TmdObj* obj = tmd->obj;
    if (GetGraphDebug() == 2) {
        printf("analizing TMD...\n");
    }
    if (GetGraphDebug() == 2) {
        printf("\tid=%08X, flags=%d, nobj=%d, objid=%d\n", tmd->id, tmd->flags,
               tmd->nobj, objid);
    }
    if (GetGraphDebug() == 2) {
        printf("\tvert=%08X, nvert=%d\n", obj[objid].vert, obj[objid].nvert);
    }
    if (GetGraphDebug() == 2) {
        printf("\tnorm=%08X, nnorm=%d\n", obj[objid].norm, obj[objid].nnorm);
    }
    if (GetGraphDebug() == 2) {
        printf("\tprim=%08X, nprim=%d\n", obj[objid].prim, obj[objid].nprim);
    }
    *v_ofs = (u_long*)((unsigned char*)obj + obj[objid].vert);
    *n_ofs = (u_long*)((unsigned char*)obj + obj[objid].norm);
    *t_prim = (u_long*)((unsigned char*)obj + obj[objid].prim);
    return obj[objid].nprim;
}

// cc: cc1-psx-26
u_long get_tw(RECT* tw) {
    u_long pad[4];

    if (tw != NULL) {
        pad[0] = (tw->x & 0xFF) >> 3;
        pad[2] = (-tw->w & 0xFF) >> 3;
        pad[1] = (tw->y & 0xFF) >> 3;
        pad[3] = (-tw->h & 0xFF) >> 3;
        return 0xE2000000 | (pad[1] << 0xF) | (pad[0] << 0xA) | (pad[3] << 5) |
               pad[2];
    }
    return 0;
}

// cc: unknown
void gpu_clear_ctl_shadow()
{
    A_28(gpu_param_cache, 0x84);
}

// cc: unknown
void gpu_nop()
{
}

// cc: unknown
void gpu_nop2()
{
}

// cc: unknown
DISP *gpu_set_def_dispenv_mode(DISP *d, int x, int y, int w, int h)
{
    d->x = x;
    d->y = y;
    switch (w) {
    case 0x100:
        if (h == 0xF0)
            d->f08 = 0;
        else
            d->f08 = 8;
        break;
    case 0x140:
        if (h == 0xF0)
            d->f08 = 1;
        else
            d->f08 = 9;
        break;
    case 0x200:
        if (h == 0xF0)
            d->f08 = 2;
        else
            d->f08 = 10;
        break;
    case 0x280:
        if (h == 0xF0)
            d->f08 = 3;
        else
            d->f08 = 11;
        break;
    default:
        d->f08 = 0;
        break;
    }
    return d;
}

// cc: unknown
DRAW *gpu_set_def_drawenv_corners(DRAW *d, int x, int y, int w, int h)
{
    d->f16 = 1;
    if (h == 0x1E0)
        d->f17 = 0;
    else
        d->f17 = 1;
    d->x = x;
    d->y = y;
    d->x2 = x;
    d->y2 = y;
    d->f0C = 0;
    d->f0E = 0;
    d->w = x + w - 1, d->h = y + h - 1;
    d->f10 = 0;
    d->f12 = 0;
    d->f14 = GetTPage(0, 0, 0x280, 0);
    d->f18 = 0;
    return d;
}

// cc: unknown
void gpu_timeout_arm()
{
    gpu_timeout_limit = vsync_count + 0xF0;
}

// cc: unknown
int gpu_timeout_check()
{
    unsigned long s;            /* GPU status, read once for the busy flag */

    if (gpu_timeout_limit < vsync_count) {
        s = *gpu_gp1_reg;
        printf(gpu_timeout_fmt, gpu_que_wr, gpu_que_rd,
                      (s & 0x04000000) ? 1 : 0,
                      (*gpu_dma2_chcr_reg & 0x01000000) ? 1 : 0, *gpu_dma2_madr_reg);
        _reset(1);
        return -1;
    }
    return 0;
}

// cc: unknown
void gpu_timeout_dump()
{
    unsigned long s;

    s = _status();
    gpu_printf("timeout:QUE=(%2d,%2d),FIFO=%d,IDEL=%d,MODE=%d,DMAC=%08X\n", gpu_que_wr, gpu_que_rd,
               (s & 0x10000000) ? 1 : 0, (s & 0x04000000) ? 1 : 0, (s & 0x60000000) ? 1 : 0,
               *gpu_dma2_chcr_reg);
    _reset(1);
}

// cc: unknown
int isendprim(u32 *p)
{
    return getaddr(p) == 0xFFFFFF;
}

// cc: cc1-psx-26
static void memset2(s8* ptr, int value, int num) {
    while (num--) {
        *ptr++ = value;
    }
}

// cc: unknown
u32 nextPrim(u32 *p)
{
    return getaddr(p) | 0x80000000;
}

// cc: GCC 2.6.3
int psyq_gpu_decode_tim(u32* tim, TIM_IMAGE* image) {
    /* One 32-bit cursor preserves the retail allocation; a separate block pointer adds a copy. */
    int palette_words;
    if (*tim++ != PSYQ_TIM_ID) {
        return -1;
    }
    image->mode = *tim++;
    if (GetGraphDebug() == 2) {
        printf(g_psyq_gpu_tim_id_format, PSYQ_TIM_ID);
    }
    if (GetGraphDebug() == 2) {
        printf(g_psyq_gpu_tim_mode_format, image->mode);
    }
    if (GetGraphDebug() == 2) {
        printf(g_psyq_gpu_tim_address_format, tim);
    }
    if (image->mode & PSYQ_TIM_HAS_CLUT) {
        palette_words = ((psyq_tim_block_t*)tim)->size_bytes >> 2;
        image->crect = &((psyq_tim_block_t*)tim)->rect;
        image->caddr = ((psyq_tim_block_t*)tim)->data;
        tim += palette_words;
    } else {
        palette_words = 0;
        image->crect = 0;
        image->caddr = 0;
    }
    {
        u32 size = ((psyq_tim_block_t*)tim)->size_bytes;
        image->prect = &((psyq_tim_block_t*)tim)->rect;
        image->paddr = ((psyq_tim_block_t*)tim)->data;
        size >>= 2;
        size += 2;
        return palette_words + size;
    }
}

// cc: GCC 2.6.3
int psyq_gpu_decode_tmd_primitive(const psyq_tmd_packet_t* packet, TMD_PRIM* primitive) {
    memset(primitive, 0, sizeof(*primitive));
    primitive->id = packet->id;
    switch (primitive->id & ~PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_SEMI_TRANSPARENT)) {
    case PSYQ_TMD_PACKET_F3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f3_lit_name);
        setRGB0(primitive, packet->f3_lit.r0, packet->f3_lit.g0, packet->f3_lit.b0);
        setRGB1(primitive, packet->f3_lit.r0, packet->f3_lit.g0, packet->f3_lit.b0);
        setRGB2(primitive, packet->f3_lit.r0, packet->f3_lit.g0, packet->f3_lit.b0);
        primitive->vert0 = packet->f3_lit.v0;
        primitive->vert1 = packet->f3_lit.v1;
        primitive->vert2 = packet->f3_lit.v2;
        primitive->norm0 = packet->f3_lit.n0;
        primitive->norm1 = packet->f3_lit.n0;
        primitive->norm2 = packet->f3_lit.n0;
        return sizeof(packet->f3_lit);
    case PSYQ_TMD_PACKET_G3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g3_lit_name);
        setRGB0(primitive, packet->g3_lit.r0, packet->g3_lit.g0, packet->g3_lit.b0);
        setRGB1(primitive, packet->g3_lit.r0, packet->g3_lit.g0, packet->g3_lit.b0);
        setRGB2(primitive, packet->g3_lit.r0, packet->g3_lit.g0, packet->g3_lit.b0);
        primitive->vert0 = packet->g3_lit.v0;
        primitive->vert1 = packet->g3_lit.v1;
        primitive->vert2 = packet->g3_lit.v2;
        primitive->norm0 = packet->g3_lit.n0;
        primitive->norm1 = packet->g3_lit.n1;
        primitive->norm2 = packet->g3_lit.n2;
        return sizeof(packet->g3_lit);
    case PSYQ_TMD_PACKET_FT3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft3_lit_name);
        primitive->tpage = packet->ft3_lit.tpage;
        primitive->clut = packet->ft3_lit.clut;
        setUV3(primitive, packet->ft3_lit.tu0, packet->ft3_lit.tv0, packet->ft3_lit.tu1, packet->ft3_lit.tv1,
            packet->ft3_lit.tu2, packet->ft3_lit.tv2);
        primitive->vert0 = packet->ft3_lit.v0;
        primitive->vert1 = packet->ft3_lit.v1;
        primitive->vert2 = packet->ft3_lit.v2;
        primitive->norm0 = packet->ft3_lit.n0;
        primitive->norm1 = packet->ft3_lit.n0;
        primitive->norm2 = packet->ft3_lit.n0;
        return sizeof(packet->ft3_lit);
    case PSYQ_TMD_PACKET_GT3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt3_lit_name);
        primitive->tpage = packet->gt3_lit.tpage;
        primitive->clut = packet->gt3_lit.clut;
        setUV3(primitive, packet->gt3_lit.tu0, packet->gt3_lit.tv0, packet->gt3_lit.tu1, packet->gt3_lit.tv1,
            packet->gt3_lit.tu2, packet->gt3_lit.tv2);
        primitive->vert0 = packet->gt3_lit.v0;
        primitive->vert1 = packet->gt3_lit.v1;
        primitive->vert2 = packet->gt3_lit.v2;
        primitive->norm0 = packet->gt3_lit.n0;
        primitive->norm1 = packet->gt3_lit.n1;
        primitive->norm2 = packet->gt3_lit.n2;
        return sizeof(packet->gt3_lit);
    case PSYQ_TMD_PACKET_F3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f3_name);
        setRGB0(primitive, packet->f3.r0, packet->f3.g0, packet->f3.b0);
        setRGB1(primitive, packet->f3.r0, packet->f3.g0, packet->f3.b0);
        setRGB2(primitive, packet->f3.r0, packet->f3.g0, packet->f3.b0);
        primitive->vert0 = packet->f3.v0;
        primitive->vert1 = packet->f3.v1;
        primitive->vert2 = packet->f3.v2;
        return sizeof(packet->f3);
    case PSYQ_TMD_PACKET_G3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g3_name);
        setRGB0(primitive, packet->g3.r0, packet->g3.g0, packet->g3.b0);
        setRGB1(primitive, packet->g3.r1, packet->g3.g1, packet->g3.b1);
        setRGB2(primitive, packet->g3.r2, packet->g3.g2, packet->g3.b2);
        primitive->vert0 = packet->g3.v0;
        primitive->vert1 = packet->g3.v1;
        primitive->vert2 = packet->g3.v2;
        return sizeof(packet->g3);
    case PSYQ_TMD_PACKET_FT3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft3_name);
        primitive->tpage = packet->ft3.tpage;
        primitive->clut = packet->ft3.clut;
        setUV3(primitive, packet->ft3.tu0, packet->ft3.tv0, packet->ft3.tu1, packet->ft3.tv1, packet->ft3.tu2,
            packet->ft3.tv2);
        setRGB0(primitive, packet->ft3.r0, packet->ft3.g0, packet->ft3.b0);
        setRGB1(primitive, packet->ft3.r0, packet->ft3.g0, packet->ft3.b0);
        setRGB2(primitive, packet->ft3.r0, packet->ft3.g0, packet->ft3.b0);
        primitive->vert0 = packet->ft3.v0;
        primitive->vert1 = packet->ft3.v1;
        primitive->vert2 = packet->ft3.v2;
        return sizeof(packet->ft3);
    case PSYQ_TMD_PACKET_GT3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt3_name);
        primitive->tpage = packet->gt3.tpage;
        primitive->clut = packet->gt3.clut;
        setUV3(primitive, packet->gt3.tu0, packet->gt3.tv0, packet->gt3.tu1, packet->gt3.tv1, packet->gt3.tu2,
            packet->gt3.tv2);
        primitive->vert0 = packet->gt3.v0;
        primitive->vert1 = packet->gt3.v1;
        primitive->vert2 = packet->gt3.v2;
        setRGB0(primitive, packet->gt3.r0, packet->gt3.g0, packet->gt3.b0);
        setRGB1(primitive, packet->gt3.r1, packet->gt3.g1, packet->gt3.b1);
        setRGB2(primitive, packet->gt3.r2, packet->gt3.g2, packet->gt3.b2);
        return sizeof(packet->gt3);
    case PSYQ_TMD_PACKET_F4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f4_lit_name);
        setRGB0(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        setRGB1(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        setRGB2(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        setRGB3(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        primitive->vert0 = packet->f4_lit.v0;
        primitive->vert1 = packet->f4_lit.v1;
        primitive->vert2 = packet->f4_lit.v2;
        primitive->vert3 = packet->f4_lit.v3;
        primitive->norm0 = packet->f4_lit.n0;
        primitive->norm1 = packet->f4_lit.n0;
        primitive->norm2 = packet->f4_lit.n0;
        primitive->norm3 = packet->f4_lit.n0;
        return sizeof(packet->f4_lit);
    case PSYQ_TMD_PACKET_G4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g4_lit_name);
        setRGB0(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        setRGB1(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        setRGB2(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        setRGB3(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        primitive->vert0 = packet->g4_lit.v0;
        primitive->vert1 = packet->g4_lit.v1;
        primitive->vert2 = packet->g4_lit.v2;
        primitive->vert3 = packet->g4_lit.v3;
        primitive->norm0 = packet->g4_lit.n0;
        primitive->norm1 = packet->g4_lit.n1;
        primitive->norm2 = packet->g4_lit.n2;
        primitive->norm3 = packet->g4_lit.n3;
        return sizeof(packet->g4_lit);
    case PSYQ_TMD_PACKET_FT4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft4_lit_name);
        primitive->tpage = packet->ft4_lit.tpage;
        primitive->clut = packet->ft4_lit.clut;
        setUV4(primitive, packet->ft4_lit.tu0, packet->ft4_lit.tv0, packet->ft4_lit.tu1, packet->ft4_lit.tv1,
            packet->ft4_lit.tu2, packet->ft4_lit.tv2, packet->ft4_lit.tu3, packet->ft4_lit.tv3);
        primitive->vert0 = packet->ft4_lit.v0;
        primitive->vert1 = packet->ft4_lit.v1;
        primitive->vert2 = packet->ft4_lit.v2;
        primitive->vert3 = packet->ft4_lit.v3;
        primitive->norm0 = packet->ft4_lit.n0;
        primitive->norm1 = packet->ft4_lit.n0;
        primitive->norm2 = packet->ft4_lit.n0;
        primitive->norm3 = packet->ft4_lit.n0;
        return sizeof(packet->ft4_lit);
    case PSYQ_TMD_PACKET_GT4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt4_lit_name);
        primitive->tpage = packet->gt4_lit.tpage;
        primitive->clut = packet->gt4_lit.clut;
        setUV4(primitive, packet->gt4_lit.tu0, packet->gt4_lit.tv0, packet->gt4_lit.tu1, packet->gt4_lit.tv1,
            packet->gt4_lit.tu2, packet->gt4_lit.tv2, packet->gt4_lit.tu3, packet->gt4_lit.tv3);
        primitive->vert0 = packet->gt4_lit.v0;
        primitive->vert1 = packet->gt4_lit.v1;
        primitive->vert2 = packet->gt4_lit.v2;
        primitive->vert3 = packet->gt4_lit.v3;
        primitive->norm0 = packet->gt4_lit.n0;
        primitive->norm1 = packet->gt4_lit.n1;
        primitive->norm2 = packet->gt4_lit.n2;
        primitive->norm3 = packet->gt4_lit.n3;
        return sizeof(packet->gt4_lit);
    case PSYQ_TMD_PACKET_F4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f4_name);
        setRGB0(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        setRGB1(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        setRGB2(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        setRGB3(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        primitive->vert0 = packet->f4.v0;
        primitive->vert1 = packet->f4.v1;
        primitive->vert2 = packet->f4.v2;
        primitive->vert3 = packet->f4.v3;
        return sizeof(packet->f4);
    case PSYQ_TMD_PACKET_G4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g4_name);
        setRGB0(primitive, packet->g4.r0, packet->g4.g0, packet->g4.b0);
        setRGB1(primitive, packet->g4.r1, packet->g4.g1, packet->g4.b1);
        setRGB2(primitive, packet->g4.r2, packet->g4.g2, packet->g4.b2);
        setRGB3(primitive, packet->g4.r3, packet->g4.g3, packet->g4.b3);
        primitive->vert0 = packet->g4.v0;
        primitive->vert1 = packet->g4.v1;
        primitive->vert2 = packet->g4.v2;
        primitive->vert3 = packet->g4.v3;
        return sizeof(packet->g4);
    case PSYQ_TMD_PACKET_FT4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft4_name);
        primitive->tpage = packet->ft4.tpage;
        primitive->clut = packet->ft4.clut;
        setUV4(primitive, packet->ft4.tu0, packet->ft4.tv0, packet->ft4.tu1, packet->ft4.tv1, packet->ft4.tu2,
            packet->ft4.tv2, packet->ft4.tu3, packet->ft4.tv3);
        setRGB0(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        setRGB1(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        setRGB2(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        setRGB3(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        primitive->vert0 = packet->ft4.v0;
        primitive->vert1 = packet->ft4.v1;
        primitive->vert2 = packet->ft4.v2;
        primitive->vert3 = packet->ft4.v3;
        return sizeof(packet->ft4);
    case PSYQ_TMD_PACKET_GT4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt4_name);
        primitive->tpage = packet->gt4.tpage;
        primitive->clut = packet->gt4.clut;
        setUV4(primitive, packet->gt4.tu0, packet->gt4.tv0, packet->gt4.tu1, packet->gt4.tv1, packet->gt4.tu2,
            packet->gt4.tv2, packet->gt4.tu3, packet->gt4.tv3);
        primitive->vert0 = packet->gt4.v0;
        primitive->vert1 = packet->gt4.v1;
        primitive->vert2 = packet->gt4.v2;
        primitive->vert3 = packet->gt4.v3;
        setRGB0(primitive, packet->gt4.r0, packet->gt4.g0, packet->gt4.b0);
        setRGB1(primitive, packet->gt4.r1, packet->gt4.g1, packet->gt4.b1);
        setRGB2(primitive, packet->gt4.r2, packet->gt4.g2, packet->gt4.b2);
        setRGB3(primitive, packet->gt4.r3, packet->gt4.g3, packet->gt4.b3);
        return sizeof(packet->gt4);
    default:
        printf(
            g_psyq_gpu_unsupported_tmd_format, primitive->id & ~PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_SEMI_TRANSPARENT));
        return -1;
    }
}

// cc: GCC 2.6.3
int psyq_gpu_detect_type(int mode) {
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_GET_INFO) | PSYQ_GPU_INFO_VERSION;
    if ((*g_psyq_gpu_gp0_port & PSYQ_GPU_PARAMETER_MASK) != 2) {
        *g_psyq_gpu_gp0_port
            = (PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MODE) | 0x1000U) | (*g_psyq_gpu_gp1_port & 0x3fff);
        *g_psyq_gpu_gp0_port;
        if (!(*g_psyq_gpu_gp1_port & 0x1000))
            return 0;
        if (!(mode & 8))
            return 1;
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_VRAM_SIZE_V1) | 0x504U;
        return 2;
    }
    if (!(mode & 8))
        return 3;
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_VRAM_SIZE) | PSYQ_GPU_VRAM_2MB;
    return 4;
}

// cc: GCC 2.6.3
void psyq_gpu_memset(void* destination, int value, int size) {
    u8* p = destination;
    while (size--) {
        *p++ = value;
    }
}

// cc: GCC 2.6.3
int psyq_gpu_open_tmd_object(
    psyq_tmd_header_t* header, int object_index, psyq_tmd_packet_t** primitive, SVECTOR** vertices, SVECTOR** normals) {
    psyq_tmd_object_t* objects = header->objects;
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_decode_message);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_object_format, header->id, header->flags, header->object_count, object_index);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_vertices_format, objects[object_index].vertex_offset, objects[object_index].vertex_count);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_normals_format, objects[object_index].normal_offset, objects[object_index].normal_count);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_primitives_format, objects[object_index].primitive_offset,
            objects[object_index].primitive_count);
    *vertices = (SVECTOR*)((u8*)objects + objects[object_index].vertex_offset);
    *normals = (SVECTOR*)((u8*)objects + objects[object_index].normal_offset);
    *primitive = (psyq_tmd_packet_t*)((u8*)objects + objects[object_index].primitive_offset);
    return objects[object_index].primitive_count;
}

// cc: maspsx
static __inline__ unsigned int readGpuStatus(void) {
    return *(volatile u32 *)g_GpuDmaRegisterWindow.gp1;
}

// cc: gcc-2.7.2-psx
s32 unpack_packet(PACKET* arg0, TMD_PRIM* arg1) {
    s32 temp_v0;
    u32 temp_v1;
    memset(arg1, 0, sizeof(TMD_PRIM));
    temp_v0 = *(u32*)(&arg0[0]);
    temp_v1 = temp_v0 & 0xFDFFFFFF;
    arg1->id = (u32)temp_v0;
    switch (temp_v1) {
    case 0x20000304: // F3L
        if (GetGraphDebug() == 2) {
            printf("F3L ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x4];
        arg1->g1 = arg0[0x5];
        arg1->b1 = arg0[0x6];
        arg1->r2 = arg0[0x4];
        arg1->g2 = arg0[0x5];
        arg1->b2 = arg0[0x6];
        arg1->vert0 = *(u16*)(&arg0[0xA]);
        arg1->vert1 = *(u16*)(&arg0[0xC]);
        arg1->vert2 = *(u16*)(&arg0[0xE]);
        arg1->norm0 = *(u16*)(&arg0[0x8]);
        arg1->norm1 = *(u16*)(&arg0[0x8]);
        arg1->norm2 = *(u16*)(&arg0[0x8]);
        return 0x10;
    case 0x30000406: // G3L
        if (GetGraphDebug() == 2) {
            printf("G3L ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x4];
        arg1->g1 = arg0[0x5];
        arg1->b1 = arg0[0x6];
        arg1->r2 = arg0[0x4];
        arg1->g2 = arg0[0x5];
        arg1->b2 = arg0[0x6];
        arg1->vert0 = *(u16*)(&arg0[0xA]);
        arg1->vert1 = *(u16*)(&arg0[0xE]);
        arg1->vert2 = *(u16*)(&arg0[0x12]);
        arg1->norm0 = *(u16*)(&arg0[0x8]);
        arg1->norm1 = *(u16*)(&arg0[0xC]);
        arg1->norm2 = *(u16*)(&arg0[0x10]);
        return 0x14;
    case 0x24000507: // FT3L
        if (GetGraphDebug() == 2) {
            printf("FT3L ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->vert0 = *(u16*)(&arg0[0x12]);
        arg1->vert1 = *(u16*)(&arg0[0x14]);
        arg1->vert2 = *(u16*)(&arg0[0x16]);
        arg1->norm0 = *(u16*)(&arg0[0x10]);
        arg1->norm1 = *(u16*)(&arg0[0x10]);
        arg1->norm2 = *(u16*)(&arg0[0x10]);
        return 0x18;
    case 0x34000609: // GT3L
        if (GetGraphDebug() == 2) {
            printf("GT3L ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->vert0 = *(u16*)(&arg0[0x12]);
        arg1->vert1 = *(u16*)(&arg0[0x16]);
        arg1->vert2 = *(u16*)(&arg0[0x1A]);
        arg1->norm0 = *(u16*)(&arg0[0x10]);
        arg1->norm1 = *(u16*)(&arg0[0x14]);
        arg1->norm2 = *(u16*)(&arg0[0x18]);
        return 0x1C;
    case 0x21010304: // F3
        if (GetGraphDebug() == 2) {
            printf("F3 ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x4];
        arg1->g1 = arg0[0x5];
        arg1->b1 = arg0[0x6];
        arg1->r2 = arg0[0x4];
        arg1->g2 = arg0[0x5];
        arg1->b2 = arg0[0x6];
        arg1->vert0 = *(u16*)(&arg0[0x8]);
        arg1->vert1 = *(u16*)(&arg0[0xA]);
        arg1->vert2 = *(u16*)(&arg0[0xC]);
        return 0x10;
    case 0x31010506: // G3
        if (GetGraphDebug() == 2) {
            printf("G3 ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x8];
        arg1->g1 = arg0[0x9];
        arg1->b1 = arg0[0xA];
        arg1->r2 = arg0[0xC];
        arg1->g2 = arg0[0xD];
        arg1->b2 = arg0[0xE];
        arg1->vert0 = *(u16*)(&arg0[0x10]);
        arg1->vert1 = *(u16*)(&arg0[0x12]);
        arg1->vert2 = *(u16*)(&arg0[0x14]);
        return 0x18;
    case 0x25010607: //FT3
        if (GetGraphDebug() == 2) {
            printf("FT3 ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->r0 = arg0[0x10];
        arg1->g0 = arg0[0x11];
        arg1->b0 = arg0[0x12];
        arg1->r1 = arg0[0x10];
        arg1->g1 = arg0[0x11];
        arg1->b1 = arg0[0x12];
        arg1->r2 = arg0[0x10];
        arg1->g2 = arg0[0x11];
        arg1->b2 = arg0[0x12];
        arg1->vert0 = *(u16*)(&arg0[0x14]);
        arg1->vert1 = *(u16*)(&arg0[0x16]);
        arg1->vert2 = *(u16*)(&arg0[0x18]);
        return 0x1C;
    case 0x35010809: // GT3
        if (GetGraphDebug() == 2) {
            printf("GT3 ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->vert0 = *(u16*)(&arg0[0x1C]);
        arg1->vert1 = *(u16*)(&arg0[0x1E]);
        arg1->vert2 = *(u16*)(&arg0[0x20]);
        arg1->r0 = arg0[0x10];
        arg1->g0 = arg0[0x11];
        arg1->b0 = arg0[0x12];
        arg1->r1 = arg0[0x14];
        arg1->g1 = arg0[0x15];
        arg1->b1 = arg0[0x16];
        arg1->r2 = arg0[0x18];
        arg1->g2 = arg0[0x19];
        arg1->b2 = arg0[0x1A];
        return 0x24;
    case 0x28000405: // F4L
        if (GetGraphDebug() == 2) {
            printf("F4L ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x4];
        arg1->g1 = arg0[0x5];
        arg1->b1 = arg0[0x6];
        arg1->r2 = arg0[0x4];
        arg1->g2 = arg0[0x5];
        arg1->b2 = arg0[0x6];
        arg1->r3 = arg0[0x4];
        arg1->g3 = arg0[0x5];
        arg1->b3 = arg0[0x6];
        arg1->vert0 = *(u16*)(&arg0[0xA]);
        arg1->vert1 = *(u16*)(&arg0[0xC]);
        arg1->vert2 = *(u16*)(&arg0[0xE]);
        arg1->vert3 = *(u16*)(&arg0[0x10]);
        arg1->norm0 = *(u16*)(&arg0[0x8]);
        arg1->norm1 = *(u16*)(&arg0[0x8]);
        arg1->norm2 = *(u16*)(&arg0[0x8]);
        arg1->norm3 = *(u16*)(&arg0[0x8]);
        return 0x14;
    case 0x38000508: //G4L
        if (GetGraphDebug() == 2) {
            printf("G4L ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x4];
        arg1->g1 = arg0[0x5];
        arg1->b1 = arg0[0x6];
        arg1->r2 = arg0[0x4];
        arg1->g2 = arg0[0x5];
        arg1->b2 = arg0[0x6];
        arg1->r3 = arg0[0x4];
        arg1->g3 = arg0[0x5];
        arg1->b3 = arg0[0x6];
        arg1->vert0 = *(u16*)(&arg0[0xA]);
        arg1->vert1 = *(u16*)(&arg0[0xE]);
        arg1->vert2 = *(u16*)(&arg0[0x12]);
        arg1->vert3 = *(u16*)(&arg0[0x16]);
        arg1->norm0 = *(u16*)(&arg0[0x8]);
        arg1->norm1 = *(u16*)(&arg0[0xC]);
        arg1->norm2 = *(u16*)(&arg0[0x10]);
        arg1->norm3 = *(u16*)(&arg0[0x14]);
        return 0x18;
    case 0x2C000709: // FT4L
        if (GetGraphDebug() == 2) {
            printf("FT4L ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->u3 = arg0[0x10];
        arg1->v3 = arg0[0x11];
        arg1->vert0 = *(u16*)(&arg0[0x16]);
        arg1->vert1 = *(u16*)(&arg0[0x18]);
        arg1->vert2 = *(u16*)(&arg0[0x1A]);
        arg1->vert3 = *(u16*)(&arg0[0x1C]);
        arg1->norm0 = *(u16*)(&arg0[0x14]);
        arg1->norm1 = *(u16*)(&arg0[0x14]);
        arg1->norm2 = *(u16*)(&arg0[0x14]);
        arg1->norm3 = *(u16*)(&arg0[0x14]);
        return 0x20;
    case 0x3C00080C: // GT4L
        if (GetGraphDebug() == 2) {
            printf("GT4L ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->u3 = arg0[0x10];
        arg1->v3 = arg0[0x11];
        arg1->vert0 = *(u16*)(&arg0[0x16]);
        arg1->vert1 = *(u16*)(&arg0[0x1A]);
        arg1->vert2 = *(u16*)(&arg0[0x1E]);
        arg1->vert3 = *(u16*)(&arg0[0x22]);
        arg1->norm0 = *(u16*)(&arg0[0x14]);
        arg1->norm1 = *(u16*)(&arg0[0x18]);
        arg1->norm2 = *(u16*)(&arg0[0x1C]);
        arg1->norm3 = *(u16*)(&arg0[0x20]);
        return 0x24;
    case 0x29010305: // F4
        if (GetGraphDebug() == 2) {
            printf("F4 ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x4];
        arg1->g1 = arg0[0x5];
        arg1->b1 = arg0[0x6];
        arg1->r2 = arg0[0x4];
        arg1->g2 = arg0[0x5];
        arg1->b2 = arg0[0x6];
        arg1->r3 = arg0[0x4];
        arg1->g3 = arg0[0x5];
        arg1->b3 = arg0[0x6];
        arg1->vert0 = *(u16*)(&arg0[0x8]);
        arg1->vert1 = *(u16*)(&arg0[0xA]);
        arg1->vert2 = *(u16*)(&arg0[0xC]);
        arg1->vert3 = *(u16*)(&arg0[0xE]);
        return 0x10;
    case 0x39010608: // G4
        if (GetGraphDebug() == 2) {
            printf("G4 ");
        }
        arg1->r0 = arg0[0x4];
        arg1->g0 = arg0[0x5];
        arg1->b0 = arg0[0x6];
        arg1->r1 = arg0[0x8];
        arg1->g1 = arg0[0x9];
        arg1->b1 = arg0[0xA];
        arg1->r2 = arg0[0xC];
        arg1->g2 = arg0[0xD];
        arg1->b2 = arg0[0xE];
        arg1->r3 = arg0[0x10];
        arg1->g3 = arg0[0x11];
        arg1->b3 = arg0[0x12];
        arg1->vert0 = *(u16*)(&arg0[0x14]);
        arg1->vert1 = *(u16*)(&arg0[0x16]);
        arg1->vert2 = *(u16*)(&arg0[0x18]);
        arg1->vert3 = *(u16*)(&arg0[0x1A]);
        return 0x1C;
    case 0x2D010709: // FT4
        if (GetGraphDebug() == 2) {
            printf("FT4 ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->u3 = arg0[0x10];
        arg1->v3 = arg0[0x11];
        arg1->r0 = arg0[0x14];
        arg1->g0 = arg0[0x15];
        arg1->b0 = arg0[0x16];
        arg1->r1 = arg0[0x14];
        arg1->g1 = arg0[0x15];
        arg1->b1 = arg0[0x16];
        arg1->r2 = arg0[0x14];
        arg1->g2 = arg0[0x15];
        arg1->b2 = arg0[0x16];
        arg1->r3 = arg0[0x14];
        arg1->g3 = arg0[0x15];
        arg1->b3 = arg0[0x16];
        arg1->vert0 = *(u16*)(&arg0[0x18]);
        arg1->vert1 = *(u16*)(&arg0[0x1A]);
        arg1->vert2 = *(u16*)(&arg0[0x1C]);
        arg1->vert3 = *(u16*)(&arg0[0x1E]);
        return 0x20;
    case 0x3D010A0C: // GT4
        if (GetGraphDebug() == 2) {
            printf("GT4 ");
        }
        arg1->tpage = *(u16*)(&arg0[0xA]);
        arg1->clut = *(u16*)(&arg0[0x6]);
        arg1->u0 = arg0[0x4];
        arg1->v0 = arg0[0x5];
        arg1->u1 = arg0[0x8];
        arg1->v1 = arg0[0x9];
        arg1->u2 = arg0[0xC];
        arg1->v2 = arg0[0xD];
        arg1->u3 = arg0[0x10];
        arg1->v3 = arg0[0x11];
        arg1->vert0 = *(u16*)(&arg0[0x24]);
        arg1->vert1 = *(u16*)(&arg0[0x26]);
        arg1->vert2 = *(u16*)(&arg0[0x28]);
        arg1->vert3 = *(u16*)(&arg0[0x2A]);
        arg1->r0 = arg0[0x14];
        arg1->g0 = arg0[0x15];
        arg1->b0 = arg0[0x16];
        arg1->r1 = arg0[0x18];
        arg1->g1 = arg0[0x19];
        arg1->b1 = arg0[0x1A];
        arg1->r2 = arg0[0x1C];
        arg1->g2 = arg0[0x1D];
        arg1->b2 = arg0[0x1E];
        arg1->r3 = arg0[0x20];
        arg1->g3 = arg0[0x21];
        arg1->b3 = arg0[0x22];
        return 0x2C;
    default: // unsupported type
        printf("unsupported type (%08x)\n", arg1->id & 0xFDFFFFFF);
        return -1;
    }
}

// cc: GCC 2.7.
extern void (*DrawSyncCallback(void (*func)()))()
{
    void (*old)();

    if (GEnv.debug >= 2) {
        GPU_printf("DrawSyncCallback(%08x)...\n", func);   /* @0x80056D84 */
    }
    old = GEnv.idle_cb;
    GEnv.idle_cb = func;
    return old;
}
