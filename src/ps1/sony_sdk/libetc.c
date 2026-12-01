/* libetc: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void DMA_memclr(int* ptr, int size) {
    while (size--) {
        *ptr++ = 0;
    }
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

// cc: cc1-psx-26
void memclr(void* ptr, size_t size) {
    int* e = (int*)ptr;

    while (size--) {
        *e++ = 0;
    }
}

// cc: maspsx
void memclrIntrDMA(int *ptr, int count) {
    int i = count - 1;

    if (count != 0) {
        do {
            *ptr = 0;
            i--;
            ptr++;
        } while (i != -1);
    }
}

// cc: maspsx
void memclrIntrVSync(void *ptr, int count) {
    int *words = ptr;
    int i = count - 1;

    if (count != 0) {
        do {
            *words = 0;
            i--;
            words++;
        } while (i != -1);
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

// cc: cc1-psx-26
intrEnv_t* startIntr() {
    if (intrEnv.interruptsInitialized) {
        return NULL;
    }
    *i_stat = *g_InterruptMask = 0;
    *d_pcr = 0x33333333;
    memclr(&intrEnv, sizeof(intrEnv) / sizeof(s32));
    if (setjmp(intrEnv.buf) != 0) {
        trapIntr();
    }
    intrEnv.buf[JB_SP] = (s32)&intrEnv.stack[1004];
    HookEntryInt(intrEnv.buf);
    intrEnv.interruptsInitialized = true;
    pCallbacks->VSyncCallbacks = startIntrVSync();
    pCallbacks->DMACallback = startIntrDMA();
    _96_remove();
    ExitCriticalSection();
    return &intrEnv;
}
