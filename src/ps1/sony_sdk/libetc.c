/* libetc: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
long GetKernelStatus(void) {
    return g_IntrInDispatch;
}

// cc: unknown
long KernelCallbackSlot2(void) {
    return ((long (*)())g_IntrRpNode[2])();
}

// cc: unknown
void KernelCallbackSlot3(void) {
    ((CallbackTable *)g_IntrRpNode)->callback();
}

// cc: unknown
void KernelCallbackSlot4(void) {
    g_IntrRpNode[4]();
}

// cc: unknown
void KernelCallbackSlot5(void) {
    g_IntrRpNode[5]();
}

// cc: unknown
void KernelCallbackSlot6(void) {
    g_IntrRpNode[6]();
}

// cc: unknown
char *PadIdentifier()
{
    return "MW305";
}

// cc: maspsx
void Render_InitSceneGeom(void)
{
    InterruptCallbackState *state = (InterruptCallbackState *) g_IntrState;
    unsigned short pending;
    unsigned short bits;
    int channel;
    PsyqInterruptHandler *handlers;
    if (!state->active)
    {
        printf(g_IntrUnexpectedFormat, *g_IntrStatusRegPtr);
        ReturnFromException();
    }
    state->inCallback = 1;
    bits = (state->enabled & (*g_IntrStatusRegPtr)) & (*((u16 *) D_8009513C));
    pending = bits;
    if (bits)
    {
        int bit = 1;
        handlers = state->handlers;
        do
        {
            for (channel = 0; pending && (channel < 11); channel++, pending >>= 1)
            {
                if (pending & 1)
                {
                    *g_IntrStatusRegPtr = ~(bit << channel);
                    if (handlers[channel])
                    {
                        handlers[channel]();
                    }
                }
            }

            bits = (g_IntrEnabledMask & (*g_IntrStatusRegPtr)) & (*((u16 *) D_8009513C));
            pending = bits;
        }
        while (bits);
    }

    if ((*g_IntrStatusRegPtr) & (*((u16 *) D_8009513C)))
    {
        if ((g_IntrTimeoutCounter++) > 0x800)
        {
            const char *format = g_IntrTimeoutFormat;
            /* These equivalent calls let GCC merge the branch after scheduling
              * the format address before the two MMIO reads, as in the SDK. */
            if (g_IntrStatusRegPtr) {
                printf(format, *g_IntrStatusRegPtr, *((u16 *)D_8009513C));
            } else {
                printf(g_IntrTimeoutFormat, *g_IntrStatusRegPtr, *((u16 *)D_8009513C));
            }
            g_IntrTimeoutCounter = 0;
            *g_IntrStatusRegPtr = 0;
        }
    }
    else
    {
        g_IntrTimeoutCounter = 0;
    }

    g_IntrInCallback = 0;
    ReturnFromException();
}

// cc: maspsx
void Sys_ClearWordBuf(int *dst, int count) {
    int i = count - 1;

    if (count != 0) {
        do {
            *dst = 0;
            i--;
            dst++;
        } while (i != -1);
    }
}

// cc: maspsx
u16 *Sys_InitIntrManager(void) {
    register InterruptCallbackState *intr asm("$16");
    u32 *entrySp;
    u16 *dst;
    volatile u16 *src;
    InterruptDispatchTable *ptr;
    InterruptDispatchTable *vsyncPtr;
    VSyncCallbackSetter result;
    DmaCallbackSetter dmaSetter;

    intr = (InterruptCallbackState *)g_IntrState;
    if (intr->active != 0) {
        return 0;
    }

    dst = g_IntrStatusRegPtr;
    src = D_8009513C;
    *src = 0;
    *dst = *src;
    *g_IntrDmaControlRegPtr = 0x33333333;

    Sys_ClearWordBuf((int *)intr, sizeof(InterruptCallbackState) / 4);
    if (setjmp(intr->entry) != 0) {
        Render_InitSceneGeom();
    }

    /* The interrupt context's stack pointer: near the top of its stack. */
    entrySp = &((InterruptCallbackState *)g_IntrState)->entry[1];
    *entrySp = PSX_ADDRESS(&((InterruptCallbackState *)g_IntrState)->interruptStack[1004]);
    HookEntryInt(((InterruptCallbackState *)g_IntrState)->entry);
    ((InterruptCallbackState *)g_IntrState)->active = 1;

    result = startIntrVSync();
    vsyncPtr = g_EventCallbackTable;
    vsyncPtr->vsync = result;

    dmaSetter = startIntrDMA();
    ptr = g_EventCallbackTable;
    ptr->dma = dmaSetter;

    _96_remove(g_EventCallbackTable);
    intr = (InterruptCallbackState *)g_IntrState;
    ExitCriticalSection();

    return &intr->active;
}

// cc: maspsx
InterruptCallbackState *Sys_RestoreIntr(void) {
    InterruptCallbackState *state = (InterruptCallbackState *)g_IntrState;
    InterruptCallbackState *result;
    if (!state->active) {
        HookEntryInt(state->entry);
        state->active = 1;
        *D_8009513C = state->interruptMask;
        *(volatile u32 *)g_IntrDmaControlRegPtr = state->dmaControl;
        ExitCriticalSection();
        result = state;
    } else {
        result = 0;
    }
    return result;
}

// cc: maspsx
InterruptCallbackState *Sys_SaveDisableIntr(void) {
    InterruptCallbackState *state;
    /* Keep the I_MASK pointer in the register used by the retail stopIntr. */
    register volatile u16 *mask asm("$2");
    u32 *control;
    u16 *status;
    u32 value;

    state = (InterruptCallbackState *)g_IntrState;
    if (state->active == 0) {
        return 0;
    }

    EnterCriticalSection();
    mask = g_IntrMaskRegPtr;
    control = g_IntrDmaControlRegPtr;
    state->interruptMask = *mask;
    value = *control;
    status = g_IntrStatusRegPtr;
    state->dmaControl = value;
    *mask = 0;
    *status = *mask;

    control = g_IntrDmaControlRegPtr;
    *control &= 0x77777777;
    ResetEntryInt();
    state->active = 0;
    return state;
}

// cc: maspsx
PsyqInterruptHandler Sys_SetIntrCallback(int channel, PsyqInterruptHandler handler) {
    PsyqInterruptHandler *handlers = g_IntrHandlers;
    InterruptCallbackState *state;
    PsyqInterruptHandler old = handlers[channel];
    unsigned int mask;
    if (handler == old) {
        return old;
    }
    state = (InterruptCallbackState *)((char *)handlers -
                      PE1_OFFSETOF(InterruptCallbackState, handlers));

    if (state->active) {
        mask = *D_8009513C;
        *D_8009513C = 0;
        if (handler) {
            handlers[channel] = handler;
            mask |= 1 << channel;
            state->enabled |= 1 << channel;
        } else {
            handlers[channel] = 0;
            mask &= ~(1 << channel);
            ((InterruptCallbackState *)((char *)handlers -
                      PE1_OFFSETOF(InterruptCallbackState, handlers)))->enabled &= ~(1 << channel);
        }
        if (channel == 0) {
            int clear = !handler;
            ChangeClearPAD(clear);
            ChangeClearRCnt(3, clear);
        }
        /* This loop scope preserves the SDK register allocation under GCC 2.8.1. */
        do {
            if (channel == 4) ChangeClearRCnt(0, !handler);
            if (channel == 5) ChangeClearRCnt(1, !handler);
            if (channel == 6) ChangeClearRCnt(2, !handler);
        } while (0);
        *D_8009513C = mask;
    }
    return old;
}

// cc: cc1-psx-26
void VSync_memclr(int* ptr, int size) {
    while (size--) {
        *ptr++ = 0;
    }
}

// cc: unknown
int Vsync(int mode) {
    int nGpuStatusReg;
    int nResult;
    int nMax;
    int nWaitCount;

    nGpuStatusReg = *g_pGPUSTAT;
    nResult = (*g_pTMR_HRETRACE_VAL - g_HsyncInterruptCount) & 0xFFFF;
    
    if (mode < 0)
        return g_VsyncInterruptCount;
    
    if (mode == 1)
        return nResult;
    
    if (mode > 0) {
        nWaitCount = 1;
        nWaitCount = (g_VsyncPrevInterruptCount - nWaitCount) + mode;
    } else {
        nWaitCount = g_VsyncPrevInterruptCount;
    }
    
    nMax = 0;
    if (mode > 0)
        nMax = mode - 1;
    
    v_wait(nWaitCount, nMax);
    nGpuStatusReg = *g_pGPUSTAT;
    v_wait(g_VsyncInterruptCount + 1, 1);
    if ((nGpuStatusReg & 0x400000) && ((nGpuStatusReg ^ *g_pGPUSTAT) >= 0)) {
        do {} while (!((nGpuStatusReg ^ *g_pGPUSTAT) & 0x80000000));
    }
    g_VsyncPrevInterruptCount = g_VsyncInterruptCount;
    g_HsyncInterruptCount = *g_pTMR_HRETRACE_VAL;
    return nResult;
}

// cc: unknown
void dma_bus_error_cb()
{
    printf("DMA Bus Error: code=%08x\n", *dma_dicr_reg);
}

// cc: unknown
void *dma_cb_init()
{
    int i;

    if (InterruptCallback(3, dma_irq_handler) != (void *)dma_irq_handler) {
        *dma_dicr_reg = 0;
        for (i = 0; i < 7; i++) {
            dma_callbacks[i] = 0;
        }
        dma_error_callback = dma_bus_error_cb;
    }
    return dma_set_callback;
}

// cc: unknown
void dma_irq_handler()
{
    int unused;
    int i;
    unsigned bit;
    void (*cb)();

    if (*dma_dicr_reg & 0x7F000000) {
        do {
            for (i = 0, bit = 0x01000000; i != 7; i++, bit *= 2) {
                if (*dma_dicr_reg & bit) {
                    *dma_dicr_reg &= bit | 0xFFFFFF;
                    cb = dma_callbacks[i];
                    *dma_dicr_reg;
                    if (cb != 0) {
                        cb();
                    }
                }
            }
        } while (*dma_dicr_reg & 0x7F000000);
    }
    if ((*dma_dicr_reg & 0xFF000000) == 0x80000000 || (*dma_dicr_reg & 0x8000)) {
        printf("DMA bus error: code=%08x\n", *dma_dicr_reg);
    }
}

// cc: MASPSX
void func_80027A5C(s32 n, s32 t) {
    volatile s32 cnt = t << 15;
    while (D_8006AD38_w < n) {
        if (--cnt == -1) {
            puts(D_8006278C);
            ChangeClearPAD_w(0);
            ChangeClearRCnt_w(3, 0);
            return;
        }
    }
}

// cc: MASPSX
s32 func_80027BE8(void) {
    return D_8006ACF8_d[4]();
}

// cc: MASPSX
void func_80028190(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}

// cc: MASPSX
void func_8002825C(void) {
    s32 i;
    D_8006AD38_c++;
    for (i = 0; i < 8; i++) {
        if (D_8006AD18_c[i] != 0) {
            D_8006AD18_c[i]();
        }
    }
}

// cc: MASPSX
void func_800282C8(s32 i, s32 f) {
    if (f != D_8006AD18[i]) {
        D_8006AD18[i] = f;
    }
}

// cc: MASPSX
void *func_80028324(void) {
    func_8002859C_r(D_8006AD4C, 8);
    *D_8006AD48_r = 0;
    InterruptCallback_r(3, func_80028370);
    return func_800284F0;
}

// cc: MASPSX
void func_8002859C(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}

// cc: MASPSX
s32 func_800285C4(s32 mode) {
    s32 old = D_8006AD78;
    D_8006AD78 = mode;
    return old;
}

// cc: gcc-2.8.1-psx
void func_800B5730(int target, int timeout) {
    volatile int count = timeout << 15;
    while (Vcount < target) {
        if (count-- == 0) {
            puts(vsyncTimeoutMessage);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            break;
        }
    }
}

// cc: unknown
void intr_gpu_reset_check()
{
    *(volatile int *)0x1F801810 = (*(volatile int *)0x1F801814 & 0x3FFF) | 0xE1001000;
    *(volatile int *)0x1F801810 = (*(volatile int *)0x1F801814 & 0x3FFF) | 0xE1001000;
    *(volatile int *)0x1F801810 = (*(volatile int *)0x1F801814 & 0x3FFF) | 0xE1001000;
    if (!(*(volatile int *)0x1F801814 & 0x1000)) {
        printf("ResetCallback: _96_remove ..\n");
        _96_remove(intr_module_ptr);
    }
}

// cc: unknown
void intr_reset_callback()
{
    int i;
    int n;
    int bit;
    void (*cb)();

    if (intr_initialized == 0) {
        SYS_EnterCriticalSection();
        intr_gpu_reset_check();
        intr_enabled_mask = 0;
        for (i = 0; i < 11; i++) {
            intr_callbacks[i] = 0;
        }
        if (setjmp(intr_jmpbuf) != 0) {
            intr_in_handler = 1;
            n = 0x100;
            while (intr_enabled_mask & *intr_stat_reg & *intr_mask_reg) {
                if (n-- == 0) {
                    printf("Too many interrupts\n");
                    break;
                }
                for (i = 0, bit = 1; i != 11; i++, bit *= 2) {
                    if (bit & intr_enabled_mask & *intr_stat_reg & *intr_mask_reg) {
                        *intr_stat_reg = ~bit;
                        cb = intr_callbacks[i];
                        *intr_stat_reg;
                        if (cb != 0) {
                            cb(intr_mask_reg);
                        }
                    }
                }
            }
            intr_in_handler = 0;
            B_ReturnFromException();
        }
        intr_jmpbuf_sp = (int)intr_stack_top;
        HookEntryInt(intr_jmpbuf);
        intr_initialized = 1;
        intr_module_ptr->f14 = vsync_cb_init();
        intr_module_ptr->f4 = dma_cb_init();
        SYS_ExitCriticalSection();
    }
}

// cc: unknown
void intr_start()
{
    int unused[5];
    int i;
    int bit;
    unsigned long icr;

    intr_set_critical(1);
    *intr_dicr_reg = 0;
    *intr_mask_reg |= 8;
    for (i = 0; i < 7; i++)
        intr_dma_callbacks[i] = 0;
    for (i = 0; i < 11; i++)
        intr_irq_callbacks[i] = 0;
    if (setjmp(intr_jmpbuf) != 0) {
        if (*intr_stat_reg & *intr_mask_reg & 8) {
            while (*intr_dicr_reg & 0x7F000000) {
                for (i = 0; i < 7; i++) {
                    bit = 1 << (i + 24);
                    if (*intr_dicr_reg & bit) {
                        if (intr_dma_callbacks[i] != 0)
                            intr_dma_callbacks[i]();
                        icr = *intr_dicr_reg;
                        icr &= 0xFFFFFF;
                        icr |= bit;
                        *intr_dicr_reg = icr;
                        *intr_dicr_reg;
                    }
                }
                *intr_stat_reg = ~8;
                *intr_stat_reg;
            }
            if ((*intr_dicr_reg & 0xFF000000) == 0x80000000)
                printf("icr error = %08x\n", *intr_dicr_reg);
        }
        for (i = 0; i < 11; i++) {
            bit = 1 << i;
            if (*intr_stat_reg & *intr_mask_reg & bit) {
                if (intr_irq_callbacks[i] != 0) {
                    intr_irq_callbacks[i]();
                    *intr_stat_reg = ~bit;
                    *intr_stat_reg;
                }
            }
        }
        B_ReturnFromException();
    }
    intr_jmpbuf[1] = (int)&intr_stack[1004];
    HookEntryInt(intr_jmpbuf);
    intr_set_critical(0);
}

// cc: unknown
void intr_stop()
{
    int i;

    *intr_mask_reg = 0;
    *intr_dicr_reg = 0;
    for (i = 0; i < 7; i++)
        intr_dma_callbacks[i] = 0;
    for (i = 0; i < 11; i++)
        intr_irq_callbacks[i] = 0;
}

// cc: unknown
void intr_stop_callback()
{
    int i;

    SYS_EnterCriticalSection();
    *intr_stat_reg = 0;
    *intr_mask_reg = 0;
    for (i = 0; i < 11; i++) {
        intr_callbacks[i] = 0;
    }
    intr_initialized = 0;
    SYS_ExitCriticalSection();
}

// cc: cc1-psx-26
void memclr(void* ptr, size_t size) {
    int* e = (int*)ptr;

    while (size--) {
        *e++ = 0;
    }
}

// cc: unknown
static void memclrIntr(void(**callbacks)(void), unsigned int numCallbacks) {
    while (numCallbacks--) {
        *callbacks++ = NULL;
    }
}

// cc: unknown
static void memclrIntrDMA(void(**callbacks)(void), unsigned int numCallbacks) {
    while (numCallbacks--) {
        *callbacks++ = NULL;
    }
}

// cc: unknown
static void memclrIntrVSync(void(**callbacks)(void), unsigned int numCallbacks) {
    while (numCallbacks--) {
        *callbacks++ = NULL;
    }
}

// cc: PsyQ 4.0
void memclr_dma(s32 *ptr, s32 size) {
    s32 i;
    for (i = size - 1; i != -1; i--) {
        *ptr++ = 0;
    }
}

// cc: PsyQ 4.0
void memclr_vb(s32 *ptr, s32 size) {
    s32 i;
    for (i = size - 1; i != -1; i--) {
        *ptr++ = 0;
    }
}

// cc: GCC 2.6.3
void psyq_etc_clear_interrupt_state_words(u32* words, s32 count) {
    s32 i;
    for (i = count - 1; i != -1; i--) {
        *words++ = 0;
    }
}

// cc: GCC 2.6.3
void psyq_etc_clear_vblank_callbacks(psyq_interrupt_callback_t* callbacks, s32 count) {
    s32 i;
    for (i = count - 1; i != -1; i--) {
        *callbacks++ = 0;
    }
}

// cc: unknown
void *vsync_cb_init()
{
    if (InterruptCallback(0, vsync_irq_handler) != (void *)vsync_irq_handler) {
        *vsync_rcnt1_target_reg = -1;
        *vsync_rcnt1_mode_reg = 0x148;
        ChangeClearPAD(0, vsync_irq_handler);
        ChangeClearRCnt(3, 0);
        vsync_callback = 0;
    }
    return vsync_set_callback;
}

// cc: unknown
void vsync_irq_handler()
{
    vsync_count++;
    if (vsync_callback != 0) {
        vsync_callback();
    }
}

// cc: unknown
void waitVSync(long target, long timeoutFrames) {
    volatile long timeout;

    timeout = timeoutFrames << 15;
    if (g_VSyncCount < target) {
        do {
            if (--timeout == -1) {
                puts(g_MsgVSyncTimeout);
                ChangeClearRCnt(0);
                ChangeClearInterruptMask(3, 0);
                break;
            }
        } while (g_VSyncCount < target);
    }
}
