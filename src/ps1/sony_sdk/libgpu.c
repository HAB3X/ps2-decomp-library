/* libgpu: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void CatPrim(void* p0, void* p1) { catPrim(p0, p1); }

// cc: maspsx
int ClearImage2(RECT *rect, u8 r, u8 g, u8 b) {
    GpuCallbacks *callbacks;
    u32 color;

    checkRECT(g_ClearImage2Name, rect);
    color = 0x80000000 | (b << 16) | (g << 8) | r;
    callbacks = g_GpuCallbacks;
    return callbacks->addque2(callbacks->clr, rect, 8, color);
}

// cc: maspsx
int DrawOTag2(void *packet)
{
    if (g_GpuSystemState.queueState.debugLevel >= 2) g_GpuDebugPrintf(g_DrawOTagFormat, packet);
    g_GpuDmaTimeoutDeadline = VSync(-1) + 240;
    g_GpuDmaWaitLoopCounter = 0;
    /* Read GPU readiness only after the volatile DMA status reports idle. */
    while ((*g_GpuDmaChcrPtr & 0x01000000) || !GPU_STATUS_READY()) {
        if (Gpu_DmaTimeoutCheck()) return -1;
    }
    DMACallback(2, Gpu_RestoreDmaCallback);
    g_GpuCallbacks->u18.moveImage(packet);
    return 0;
}

// cc: cc1-psx-26
void DrawPrim(void* p) {
    int len = getlen(p);
    D_8002C260->sync(0);
    D_8002C260->cwb((u_long*)&((P_TAG*)p)->r0, len);
}

// cc: cc1-psx-26
void DumpClut(u_short clut) {
    GPU_printf("clut: (%d,%d)\n", (clut & 0x3F) * 0x10, clut >> 6);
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

// cc: cc1-psx-26
void DumpTPage(u_short tpage) {
    if (GetGraphType()) {
        GPU_printf("tpage: (%d,%d,%d,%d)\n", (tpage >> 9) & 3, (tpage >> 7) & 3,
                   (tpage << 6) & 0x7C0, (tpage * 8) & 0x300);
    } else {
        GPU_printf("tpage: (%d,%d,%d,%d)\n", (tpage >> 7) & 3, (tpage >> 5) & 3,
                   (tpage << 6) & 0x7C0, (tpage * 0x10) & 0x100);
    }
}

// cc: maspsx
void GPU_memset(unsigned char *dst, int value, int count)
{
    int remaining;

    remaining = count - 1;
    if (count != 0) {
        do {
            *dst++ = value;
            remaining--;
        } while (remaining != -1);
    }
}

// cc: cc1-psx-26
DISPENV* GetDispEnv(DISPENV* env) {
    *env = D_80037EBC;
    return env;
}

// cc: cc1-psx-26
DRAWENV* GetDrawEnv(DRAWENV* env) {
    *env = D_80037E60;
    return env;
}

// cc: cc1-psx-26
int GetGraphDebug(void) { return D_8002C268; }

// cc: cc1-psx-26
int GetGraphType(void) { return D_8002C26C; }

// cc: cc1-psx-26
u_long GetODE(void) { return D_8002C260->status() >> 0x1F; }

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

// cc: cc1-psx-26
int IsEndPrim(void* p) { return isendprim(p); }

// cc: maspsx
int LoadImage2(RECT *rect, unsigned int *data)
{
    checkRECT(g_LoadImage2Name, rect);
    g_GpuDmaTimeoutDeadline = VSync(-1) + 240;
    g_GpuDmaWaitLoopCounter = 0;
    /* Read GPU readiness only after the volatile DMA status reports idle. */
    while ((*g_GpuDmaChcrPtr & 0x01000000) || !GPU_STATUS_READY()) {
        if (Gpu_DmaTimeoutCheck()) return -1;
    }
    DMACallback(2, Gpu_RestoreDmaCallback);
    g_GpuCallbacks->u20.load(rect, data);
    return 0;
}

// cc: cc1-psx-26
int MargePrim(void* p1, void* p2) {
    int length = getlen(p1) + getlen(p2) + 1;
    if (length >= 0x21) {
        return -1;
    }
    setlen(p1, length);
    // Bug: this should also do *(u_long*)p2 = 0; so the link pointer of
    // prim2 isn't treated as a GPU command. Fixed in newer PSY-Q.
    return 0;
}

// cc: maspsx
int MoveImage2(RECT *rect, int x, int y)
{
    checkRECT(g_MoveImageName, rect);
    g_GpuDmaTimeoutDeadline = VSync(-1) + 240;
    g_GpuDmaWaitLoopCounter = 0;
    /* Read GPU readiness only after the volatile DMA status reports idle. */
    while ((*g_GpuDmaChcrPtr & 0x01000000) || !GPU_STATUS_READY()) {
        if (Gpu_DmaTimeoutCheck()) return -1;
    }
    DMACallback(2, Gpu_RestoreDmaCallback);
    if (!rect->w || !rect->h) return -1;
    g_GpuMoveImagePacket[0] = *(unsigned int *)&rect->x;
    g_GpuMoveImagePacket[1] = ((unsigned int)y << 16) | (x & 0xFFFF);
    g_GpuMoveImagePacket[2] = *(unsigned int *)&rect->w;
    g_GpuCallbacks->u18.moveImage((char *)g_GpuMoveImagePacket - 8);
    return 0;
}

// cc: cc1-psx-26
void* NextPrim(void* p) { return nextPrim(p); }

// cc: maspsx
static inline unsigned short *OpaqueHalfPointer(unsigned short *p) {
    asm("" : "=r"(p) : "0"(p));
    return p;
}

// cc: cc1-psx-26
void SetBlockFill(BLK_FILL* p) { setBlockFill(p); }

// cc: cc1-psx-26
void SetDrawArea(DR_AREA* p, RECT* r) {
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce(r->x + r->w - 1, r->y + r->h - 1);
}

// cc: PsyQ 4.0
void SetDrawEnv2(DR_ENV *out, DRAWENV *r) {
    DR_ENV *o = out; /* FAKE: out itself */
    RECT clip;
    s32 len;
    o->code[0] = get_cs(r->clip.x, r->clip.y);
    o->code[1] = get_ce(r->clip.w + r->clip.x - 1, r->clip.y + r->clip.h - 1);
    o->code[2] = get_ofs(r->ofs[0], r->ofs[1]);
    o->code[3] = get_mode(r->dfe, r->dtd, r->tpage);
    o->code[4] = get_tw(&r->tw);
    o->code[5] = 0xE6000000;
    len = 7;
    if (r->isbg != 0) {
        clip.x = r->clip.x;
        clip.y = r->clip.y;
        clip.w = r->clip.w;
        clip.h = r->clip.h;
        clip.w = clip.w < 0                    ? 0
                 : clip.w > gpu_info.width - 1 ? gpu_info.width - 1
                                               : clip.w;
        clip.h = clip.h < 0                     ? 0
                 : clip.h > gpu_info.height - 1 ? gpu_info.height - 1
                                                : clip.h;
        if ((clip.x & 0x3F) || (clip.w & 0x3F)) {
            clip.x -= r->ofs[0];
            clip.y -= r->ofs[1];
            *((u32 *)o + len++) = 0x60000000 | r->b0 << 16 | r->g0 << 8 | r->r0;
            *((u32 *)o + len++) = *(u32 *)&clip.x;
            *((u32 *)o + len++) = *(u32 *)&clip.w;
            clip.x += r->ofs[0];
            clip.y += r->ofs[1];
        } else {
            *((u32 *)o + len++) = 0x02000000 | r->b0 << 16 | r->g0 << 8 | r->r0;
            *((u32 *)o + len++) = *(u32 *)&clip.x;
            *((u32 *)o + len++) = *(u32 *)&clip.w;
        }
    }
    setlen(o, len - 1);
}

// cc: gcc-2.5.7
void SetDrawLoad(u32 *packet,GpuRect *rect)
{
    s32 words=(rect->w*rect->h+1)/2;
    s8 length=words+4;
    if((u32)(words-1)>=11) length=0;
    packet[1]=0x01000000;
    ((u8*)packet)[3]=length;
    packet[2]=0xA0000000;
    packet[3]=*(u32*)&rect->x;
    packet[4]=*(u32*)&rect->w;
}

// cc: cc1-psx-26
void SetDrawMode(DR_MODE* p, int dfe, int dtd, int tpage, RECT* tw) {
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, (u_short)tpage);
    p->code[1] = get_tw(tw);
}

// cc: gcc-2.8.1-psx
void SetDrawMove(DR_MOVE *p, RECT *rect, int x, int y) {
    int len = 5;
    if (!rect->w || !rect->h)
        len = 0;
    setlen(p, len);
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    p->code[2] = *(u32 *)&rect->x;
    p->code[3] = (y << 16) | (x & 0xffff);
    p->code[4] = *(u32 *)&rect->w;
}

// cc: cc1-psx-26
void SetDrawOffset(DR_OFFSET* p, u_short* ofs) {
    setlen(p, 2);
    p->code[0] = get_ofs(ofs[0], ofs[1]);
    p->code[1] = 0;
}

// cc: maspsx
void SetDrawStp(GpuCmdPacket *arg0, int arg1) {
    arg0->u0.head.code = 2;
    arg0->field4 = arg1 ? 0xE6000001 : 0xE6000000;
    arg0->field8 = 0;
}

// cc: gcc-2.8.1-psx
void SetDrawTPage(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage) {
    setlen(p, 1);
    p->code[0] = 0xe1000000 | (dtd ? 0x200 : 0) |
                 (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}

// cc: cc1-psx-26
void SetDumpFnt(int id) {
    if (id >= 0 && D_8002B810 >= id) {
        D_8002B814 = id;
        GPU_printf = FntPrint;
    }
}

// cc: cc1-psx-26
int SetGraphDebug(int level) {
    int old = D_8002C268;

    D_8002C268 = level;
    if (level) {
        GPU_printf("SetGraphDebug:level:%d,type:%d reverse:%d\n", level,
                   D_8002C26C, D_8002C270);
    }

    return old;
}

// cc: cc1-psx-26
int SetGraphQueue(int mode) {
    int old = D_8002C274;

    if (D_8002C268 >= 2) {
        GPU_printf("SetGraphQueue(%d)...\n", mode);
    }
    if (mode != D_8002C274) {
        D_8002C260->reset(1);
        D_8002C274 = mode;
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

// cc: cc1-psx-26
void SetPriority(DR_PRIO* p, int pbc, int pbw) {
    setlen(p, 2);
    p->code[0] = 0xE6000000 | (pbc ? 2 : 0) | (pbw ? 1 : 0);
    p->code[1] = 0;
}

// cc: cc1-psx-26
void SetSemiTrans(void* p, int abe) { return setSemiTrans(p, abe); }

// cc: cc1-psx-26
void SetShadeTex(void* p, int tge) { return setShadeTex(p, tge); }

// cc: cc1-psx-26
void SetTexWindow(DR_TWIN* p, RECT* tw) {
    setlen(p, 2);
    p->code[0] = get_tw(tw);
    p->code[1] = 0;
}

// cc: maspsx
int StoreImage2(RECT *rect, unsigned int *data)
{
    checkRECT(g_StoreImageName, rect);
    g_GpuDmaTimeoutDeadline = VSync(-1) + 240;
    g_GpuDmaWaitLoopCounter = 0;
    /* Read GPU readiness only after the volatile DMA status reports idle. */
    while ((*g_GpuDmaChcrPtr & 0x01000000) || !GPU_STATUS_READY()) {
        if (Gpu_DmaTimeoutCheck()) return -1;
    }
    DMACallback(2, Gpu_RestoreDmaCallback);
    g_GpuCallbacks->u1c.store(rect, data);
    return 0;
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

// cc: cc1-psx-26
int _drs(RECT* arg0, int* arg1) {
    RECT temp;
    int temp_a0;
    int size;
    int var_s0;

    set_alarm();
    temp.x = arg0->x;
    temp.y = arg0->y;
    temp.w = arg0->w;
    temp.h = arg0->h;

    temp.w = CLAMP(temp.w, 0, 0x400 - 1);
    temp.h = CLAMP(temp.h, 0, (D_8002C26C ? 0x400 : 0x200) - 1);

    temp_a0 = ((temp.w * temp.h) + 1) / 2;
    if (temp_a0 <= 0) {
        return -1;
    }
    var_s0 = temp_a0 % 16;
    size = temp_a0 / 16;
    while (!(*GPU_STATUS & STATUS_READY_TO_RECEIVE_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }

    *GPU_STATUS = CMD_DATA_REQUEST | DATA_REQ_OFF;

    *GPU_DATA = CMD_CLEAR_CACHE;
    *GPU_DATA = CMD_COPY_VRAM_TO_CPU;
    *GPU_DATA = LOW(temp.x);
    *GPU_DATA = LOW(temp.w);

    while (!(*GPU_STATUS & STATUS_READY_TO_SEND_VRAM_TO_CPU)) {
        if (get_alarm()) {
            return -1;
        }
    }

    while (var_s0--) {
        *arg1++ = *GPU_DATA;
    }

    if (size != 0) {
        *GPU_STATUS = CMD_DATA_REQUEST | DATA_REQ_GPU_TO_CPU;
        *DMA2_MADR = arg1;
        *DMA2_BCR = (size << 0x10) | 0x10;
        *DMA2_CHCR = 0x01000200;
    }

    return 0;
}

// cc: cc1-psx-26
int _dws(RECT* arg0, int* arg1) {
    RECT temp;
    int temp_a0;
    int size;
    int var_s0;
    int var_s4;

    set_alarm();
    temp.x = arg0->x;
    temp.y = arg0->y;
    temp.w = arg0->w;
    temp.h = arg0->h;
    var_s4 = 0;

    temp.w = CLAMP(temp.w, 0, 0x400 - 1);
    temp.h = CLAMP(temp.h, 0, (D_8002C26C ? 0x400 : 0x200) - 1);

    temp_a0 = ((temp.w * temp.h) + 1) / 2;
    if (temp_a0 <= 0) {
        return -1;
    }
    var_s0 = temp_a0 % 16;
    size = temp_a0 / 16;
    while (!(*GPU_STATUS & STATUS_READY_TO_RECEIVE_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }

    *GPU_STATUS = CMD_DATA_REQUEST | DATA_REQ_OFF;

    *GPU_DATA = CMD_CLEAR_CACHE;
    *GPU_DATA = var_s4 ? 0xB0000000 : CMD_COPY_CPU_TO_VRAM;
    *GPU_DATA = LOW(temp.x);
    *GPU_DATA = LOW(temp.w);

    while (var_s0--) {
        *GPU_DATA = *arg1++;
    }

    if (size != 0) {
        *GPU_STATUS = CMD_DATA_REQUEST | DATA_REQ_CPU_TO_GPU;
        *DMA2_MADR = arg1;
        *DMA2_BCR = (size << 0x10) | 0x10;
        *DMA2_CHCR = 0x01000201;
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

// cc: cc1-psx-26
int _getctl(int arg0) { return (arg0 << 0x18) | ctlbuf[arg0]; }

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

// cc: cc1-psx-26
inline int _reset(int arg0) {
    int intrMask;
    int i;

    intrMask = SetIntrMask(0);
    DMACallback(2, NULL);
    _qout = 0;
    _qin = _qout;

    for (i = 0; i < 64; i++) {
        D_80037F54[i].unk0 = 0;
    }

    switch (arg0) {
    case 0:
        *DMA2_CHCR = 0x401;
        *DPCR |= 0x800;
        *GPU_STATUS = CMD_RESET_GPU;
        break;
    case 1:
        *DMA2_CHCR = 0x401;
        *DPCR |= 0x800;
        *GPU_STATUS = CMD_ACK_GPU_INTR;
        *GPU_STATUS = CMD_RESET_CMD_BUF;
        break;
    default:
        break;
    }
    *GPU_DATA = (*GPU_STATUS & 0x3FFF) | 0xE1001000;
    SetIntrMask(intrMask);
    return ((u_long)*GPU_STATUS >> 0xC) & 1;
}

// cc: cc1-psx-26
u_long _status(void) { return *GPU_STATUS; }

// cc: cc1-psx-26
int _sync(int arg0) {
    if (arg0 == 0) {
        if (D_8002C278 == NULL) {
            DMACallback(2, NULL);
        }
        set_alarm();
        while (_qin != _qout) {
            if (!(*DMA2_CHCR & 0x01000000)) {
                _exeque();
            }
            if (get_alarm()) {
                return -1;
            }
        }
        while (*DMA2_CHCR & 0x01000000) {
            if (get_alarm()) {
                return -1;
            }
        }
        while (!(*GPU_STATUS & 0x04000000)) {
            if (get_alarm()) {
                return -1;
            }
        }
        return 0;
    }
    if ((_qin != _qout) && !(*DMA2_CHCR & 0x01000000)) {
        _exeque();
    }

    if (*DMA2_CHCR & 0x01000000) {
        return 1;
    } else if (!(*GPU_STATUS & 0x04000000)) {
        return 1;
    } else {
        return 0;
    }
}

// cc: gcc-2.5.7
s32 _version(s32 arg0) {
    *g_gpu_stat_reg = 0x10000007;
    if ((*g_gpu_gp0_reg & 0xFFFFFF) != 2) {
        *g_gpu_gp0_reg = (*g_gpu_stat_reg & 0x3FFF) | 0xE1001000;
        /* Retail consumes this GPU data read before querying status. */
        (void)*g_gpu_gp0_reg;
        if (!(*g_gpu_stat_reg & 0x1000)) {
            return 0;
        }
        if (!(arg0 & 8)) {
            return 1;
        }
        *g_gpu_stat_reg = 0x20000504;
        return 2;
    }
    if (!(arg0 & 8)) return 3;
    *g_gpu_stat_reg = 0x09000001;
    return 4;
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

// cc: cc1-psx-26
static void memset2(s8* ptr, int value, int num) {
    while (num--) {
        *ptr++ = value;
    }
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
