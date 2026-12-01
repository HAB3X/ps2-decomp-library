/* libetc: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
s32 GetVideoMode(void) {
    return g_psyq_etc_video_mode;
}

// cc: GCC 2.6.3
void PadInit(int mode) {
    g_psyq_etc_pad_mode = mode;
    g_psyq_etc_pad_buttons = -1;
    ResetCallback();
    PAD_init2(0x20000001, &g_psyq_etc_pad_buttons);
    ChangeClearPAD(0);
}

// cc: PSYQ41
u32 PadRead(void) {
    PAD_dr();
    return ~D_8008A6D0;
}

// cc: GCC 2.6.3
void PadStop(void) {
    StopPAD();
}

// cc: PSYQ41
s32 ReadInitPadFlag(void) {
    return D_8005E97C;
}

// cc: GCC 2.6.3
s32 SetIntrMask(s32 mask) {
    s32 previous = *g_psyq_etc_irq_mask;
    *g_psyq_etc_irq_mask = mask;
    return previous;
}

// cc: GCC 2.6.3
s32 SetVideoMode(s32 mode) {
    s32 previous = g_psyq_etc_video_mode;
    g_psyq_etc_video_mode = mode;
    return previous;
}

// cc: GCC 2.6.3
s32 VSync(s32 mode) {
    u32 status = *g_psyq_etc_gpu_status;
    s32 elapsed = (*g_psyq_etc_timer1_count - Hcount) & 0xffff;
    if (mode < 0)
        return Vcount;
    if (mode == 1)
        return elapsed;
    v_wait(mode > 0 ? g_psyq_etc_last_vblank + (mode - 1) : g_psyq_etc_last_vblank, mode > 0 ? mode - 1 : 0);
    status = *g_psyq_etc_gpu_status;
    v_wait(Vcount + 1, 1);
    if ((status & PSYQ_GPU_STATUS_HEIGHT_480) && !((status ^ *g_psyq_etc_gpu_status) & PSYQ_GPU_STATUS_ODD_LINE)) {
        do { } while (!((status ^ *g_psyq_etc_gpu_status) & PSYQ_GPU_STATUS_ODD_LINE)); }
    g_psyq_etc_last_vblank = Vcount;
    Hcount = *g_psyq_etc_timer1_count;
    return elapsed;
}

// cc: GCC 2.6.3
s32 VSyncCallback(psyq_interrupt_callback_t callback) {
    /* Return the previous callback address as a 32-bit integer. */
    return (s32)g_psyq_etc_dispatch->vblank_callback(0, callback);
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

// cc: GCC 2.6.3
psyq_interrupt_state_t* restartIntr(void) {
    if (g_psyq_etc_interrupt_state.initialized)
        return 0;
    HookEntryInt(g_psyq_etc_interrupt_state.jump_buffer);
    g_psyq_etc_interrupt_state.initialized = 1;
    *g_psyq_etc_irq_mask = g_psyq_etc_interrupt_state.saved_mask;
    *g_psyq_etc_dma_dpcr = g_psyq_etc_interrupt_state.saved_dma_priority;
    ExitCriticalSection();
    return &g_psyq_etc_interrupt_state;
}

// cc: GCC 2.6.3
psyq_interrupt_callback_t setIntr(s32 slot, psyq_interrupt_callback_t callback) {
    psyq_interrupt_callback_t old;
    s32 saved_mask;
    old = g_psyq_etc_interrupt_state.callbacks[slot];
    if (callback != old && g_psyq_etc_interrupt_state.initialized) {
        saved_mask = *g_psyq_etc_irq_mask;
        *g_psyq_etc_irq_mask = 0;
        if (callback) {
            g_psyq_etc_interrupt_state.callbacks[slot] = callback;
            saved_mask |= 1 << slot;
            g_psyq_etc_interrupt_state.callback_mask |= 1 << slot;
        } else {
            g_psyq_etc_interrupt_state.callbacks[slot] = 0;
            saved_mask &= ~(1 << slot);
            g_psyq_etc_interrupt_state.callback_mask &= ~(1 << slot);
        }
        if (slot == PSYQ_IRQ_VBLANK) {
            ChangeClearPAD(callback == 0);
            ChangeClearRCnt(PSYQ_ETC_VBLANK_ROOT_COUNTER, callback == 0);
        }
        if (slot == PSYQ_IRQ_TIMER0)
            ChangeClearRCnt(0, callback == 0);
        if (slot == PSYQ_IRQ_TIMER1)
            ChangeClearRCnt(1, callback == 0);
        if (slot == PSYQ_IRQ_TIMER2)
            ChangeClearRCnt(2, callback == 0);
        *g_psyq_etc_irq_mask = saved_mask;
    }
    return old;
}

// cc: GCC 2.6.3
psyq_interrupt_callback_t setIntrDMA(s32 channel, psyq_interrupt_callback_t callback) {
    psyq_interrupt_callback_t previous = g_psyq_etc_dma_callbacks[channel];
    if (callback != previous) {
        if (callback) {
            g_psyq_etc_dma_callbacks[channel] = callback;
            *g_psyq_etc_dma_dicr = (*g_psyq_etc_dma_dicr & PSYQ_DMA_IRQ_CONTROL_MASK) | PSYQ_DMA_IRQ_MASTER_ENABLE
                | (1 << (channel + PSYQ_DMA_IRQ_CHANNEL_ENABLE_SHIFT));
        } else {
            g_psyq_etc_dma_callbacks[channel] = 0;
            *g_psyq_etc_dma_dicr = ((*g_psyq_etc_dma_dicr & PSYQ_DMA_IRQ_CONTROL_MASK) | PSYQ_DMA_IRQ_MASTER_ENABLE)
                & ~(1 << (channel + PSYQ_DMA_IRQ_CHANNEL_ENABLE_SHIFT));
        }
    }
    return previous;
}

// cc: GCC 2.6.3
psyq_interrupt_callback_t setIntrVSync(s32 slot, psyq_interrupt_callback_t callback) {
    psyq_interrupt_callback_t previous = g_psyq_etc_vblank_callbacks[slot];
    if (callback != previous)
        g_psyq_etc_vblank_callbacks[slot] = callback;
    return previous;
}

// cc: GCC 2.6.3
psyq_interrupt_state_t* startIntr(void) {
    if (g_psyq_etc_interrupt_state.initialized)
        return 0;
    *g_psyq_etc_irq_status = *g_psyq_etc_irq_mask = 0;
    *g_psyq_etc_dma_dpcr = PSYQ_DMA_DEFAULT_PRIORITY;
    psyq_etc_clear_interrupt_state_words(
        (u32*)&g_psyq_etc_interrupt_state, sizeof(g_psyq_etc_interrupt_state) / sizeof(u32));
    if (setjmp(g_psyq_etc_interrupt_state.jump_buffer))
        trapIntr();
    g_psyq_etc_interrupt_state.jump_buffer[1]
        = (u32)&g_psyq_etc_interrupt_state
              .stack[sizeof(g_psyq_etc_interrupt_state.stack) / sizeof(u32) - PSYQ_ETC_INTERRUPT_STACK_RESERVED_WORDS];
    HookEntryInt(g_psyq_etc_interrupt_state.jump_buffer);
    g_psyq_etc_interrupt_state.initialized = 1;
    g_psyq_etc_dispatch->vblank_callback = startIntrVSync();
    {
        psyq_callback_setter_t setter = startIntrDMA();
        /* Retail loads the table pointer into a0, as if it were also passed to _96_remove; a plain store selects v1. */
        register psyq_interrupt_dispatch_t* dispatch __asm__("$4") = g_psyq_etc_dispatch;
        dispatch->dma_callback = setter;
    }
    _96_remove();
    ExitCriticalSection();
    return &g_psyq_etc_interrupt_state;
}

// cc: GCC 2.6.3
psyq_callback_setter_t startIntrDMA(void) {
    psyq_etc_clear_dma_callbacks(g_psyq_etc_dma_callbacks, PSYQ_ETC_CALLBACK_SLOTS);
    *g_psyq_etc_dma_dicr = 0;
    InterruptCallback(PSYQ_IRQ_DMA, trapIntrDMA);
    return setIntrDMA;
}

// cc: GCC 2.6.3
psyq_callback_setter_t startIntrVSync(void) {
    *g_psyq_etc_timer1_mode = PSYQ_ETC_VBLANK_COUNTER_MODE;
    Vcount = 0;
    psyq_etc_clear_vblank_callbacks(g_psyq_etc_vblank_callbacks, PSYQ_ETC_CALLBACK_SLOTS);
    InterruptCallback(PSYQ_IRQ_VBLANK, trapIntrVSync);
    return setIntrVSync;
}

// cc: GCC 2.6.3
psyq_interrupt_state_t* stopIntr(void) {
    if (!g_psyq_etc_interrupt_state.initialized)
        return 0;
    EnterCriticalSection();
    g_psyq_etc_interrupt_state.saved_mask = *g_psyq_etc_irq_mask;
    g_psyq_etc_interrupt_state.saved_dma_priority = *g_psyq_etc_dma_dpcr;
    *g_psyq_etc_irq_status = *g_psyq_etc_irq_mask = 0;
    *g_psyq_etc_dma_dpcr &= 0x77777777;
    ResetEntryInt();
    g_psyq_etc_interrupt_state.initialized = 0;
    return &g_psyq_etc_interrupt_state;
}

// cc: GCC 2.6.3
void trapIntr(void) {
    s32 slot;
    u16 pending;
    if (!g_psyq_etc_interrupt_state.initialized) {
        printf(g_psyq_etc_uninitialized_irq_format, *g_psyq_etc_irq_status);
        ReturnFromException();
    }
    g_psyq_etc_interrupt_state.in_callback = 1;
    pending = (g_psyq_etc_interrupt_state.callback_mask & *g_psyq_etc_irq_status) & *g_psyq_etc_irq_mask;
    while (pending) {
        for (slot = 0; pending && slot < PSYQ_IRQ_SOURCES; slot++, pending >>= 1) {
            if (pending & 1) {
                *g_psyq_etc_irq_status = ~(1 << slot);
                if (g_psyq_etc_interrupt_state.callbacks[slot])
                    g_psyq_etc_interrupt_state.callbacks[slot]();
            }
        }
        pending = (g_psyq_etc_interrupt_state.callback_mask & *g_psyq_etc_irq_status) & *g_psyq_etc_irq_mask;
    }
    if (*g_psyq_etc_irq_status & *g_psyq_etc_irq_mask) {
        if (g_psyq_etc_unhandled_irq_count++ > PSYQ_ETC_UNHANDLED_IRQ_LIMIT) {
            printf(g_psyq_etc_unhandled_irq_format, *g_psyq_etc_irq_status, *g_psyq_etc_irq_mask);
            g_psyq_etc_unhandled_irq_count = 0;
            *g_psyq_etc_irq_status = 0;
        }
    } else {
        g_psyq_etc_unhandled_irq_count = 0;
    }
    g_psyq_etc_interrupt_state.in_callback = 0;
    ReturnFromException();
}

// cc: GCC 2.6.3
void trapIntrDMA(void) {
    s32 channel;
    u32 pending;
    pending = (*g_psyq_etc_dma_dicr >> PSYQ_DMA_IRQ_FLAG_SHIFT) & PSYQ_DMA_IRQ_CHANNEL_MASK;
    while (pending) {
        for (channel = 0; pending && channel < PSYQ_DMA_CHANNEL_COUNT; channel++, pending >>= 1) {
            if (pending & 1) {
                *g_psyq_etc_dma_dicr &= PSYQ_DMA_IRQ_CONTROL_MASK | (1 << (channel + PSYQ_DMA_IRQ_FLAG_SHIFT));
                if (g_psyq_etc_dma_callbacks[channel])
                    g_psyq_etc_dma_callbacks[channel]();
            }
        }
        pending = (*g_psyq_etc_dma_dicr >> PSYQ_DMA_IRQ_FLAG_SHIFT) & PSYQ_DMA_IRQ_CHANNEL_MASK;
    }
    if ((*g_psyq_etc_dma_dicr & PSYQ_DMA_IRQ_FLAGS_MASK) == PSYQ_DMA_IRQ_MASTER_FLAG
        || (*g_psyq_etc_dma_dicr & PSYQ_DMA_IRQ_BUS_ERROR)) {
        printf(g_psyq_etc_dma_error_format, *g_psyq_etc_dma_dicr);
        for (channel = 0; channel < PSYQ_DMA_CHANNEL_COUNT; channel++) {
            printf(g_psyq_etc_dma_channel_address_format, channel, g_psyq_etc_dma_channels[channel].address);
        }
    }
}

// cc: GCC 2.6.3
void trapIntrVSync(void) {
    s32 slot = 0;
    psyq_interrupt_callback_t callback;
    Vcount++;
    for (; slot < PSYQ_ETC_CALLBACK_SLOTS; slot++) {
        callback = g_psyq_etc_vblank_callbacks[slot];
        if (callback)
            callback();
    }
}

// cc: GCC 2.6.3
void v_wait(s32 vblank, s32 frames) {
    /* Volatile preserves the native per-iteration stack store/reload of the timeout. */
    volatile s32 timeout = frames << PSYQ_ETC_VSYNC_TIMEOUT_SHIFT;
    while (Vcount < vblank) {
        if (--timeout == -1) {
            puts(g_psyq_etc_vsync_timeout_message);
            ChangeClearPAD(0);
            ChangeClearRCnt(PSYQ_ETC_VBLANK_ROOT_COUNTER, 0);
            break;
        }
    }
}
