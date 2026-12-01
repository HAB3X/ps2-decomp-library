/* libapi: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.5.7
s32 CheckCallback(void) {
    return (u16)g_intr_in_callback;
}

// cc: gcc-2.5.7
s32 DMACallback(s32 arg0, s32 arg1)
{
    return g_intr_ctrl_ptr->slot04(arg0, arg1);
}

// cc: maspsx
void DisablePAD(void) {
    PadToggle(jtbl_800A2F8C);
}

// cc: maspsx
void EnablePAD(void) {
    PadToggle(jtbl_800A2F88);
}

// cc: GCC 2.6.3
void GPU_cw(u32 command) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_GPU_CW);
}

// cc: gcc-2.5.7
u16 GetIntrMask(void) {
    return *g_intr_i_mask_reg;
}

// cc: GCC 2.6.3
void HookEntryInt(jmp_buf jump_buffer) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_HOOK_ENTRY_INT);
}

// cc: GCC 2.6.3
void InitCARD2(s32 pad_enable) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_INIT_CARD2);
}

// cc: PsyQ 4.0
s32 InitPAD(char *bufA, s32 lenA, char *bufB, s32 lenB) {
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    InitPAD2(bufA, lenA, bufB, lenB);
    _send_pad();
    is_pad_init = 1;
}

// cc: gcc-2.5.7
void * InterruptCallback(s32 index, IrqHandler callback)
{
    return g_intr_ctrl_ptr->slot08(index, callback);
}

// cc: maspsx
int LIBAPI_PAD_text_254(void) {
    volatile int delay[4];
    PadWork *work;

    work = g_PadSioBasePtr;
    work->unk_a = 0;

    delay[0] = 10;
    if (--delay[0] != -1) {
        do {
        } while (--delay[0] != -1);
    }

    return 0;
}

// cc: maspsx
int LIBAPI_PAD_text_2BC(void)
{
  register int *state;
  register int result;
  int new_var;
  state = g_PadIntrRegsPtr;
  new_var = state[1];
  result = new_var;
  result = result & 1;
  if ((new_var & 1) == 0)
  {
    result = 0;
  }
  else if ((state[0] & 1) != 0)
  {
    new_var = 1;
    result = new_var;
  }
  else
  {
    result = (long) 0;
  }
  return result;

}

// cc: GCC 2.6.3
void PAD_dr(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_PAD_DR);
}

// cc: PsyQ 4.0
void PAD_init(s32 a0, s32 a1, s32 a2, s32 a3) {
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    PAD_init2(a0, a1, a2, a3);
    _send_pad();
    is_pad_init = 1;
}

// cc: GCC 2.6.3
s32 PAD_init2(s32 type, u32* buttons) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_PAD_INIT2);
}

// cc: maspsx
static inline void PadToggle(PadToggleFunc target) {
    register PadToggleFunc callback asm("$9") = target;
    goto *(void *)callback;
}

// cc: maspsx
int ReadInitPadFlag(void) {
    return g_InitPadFlag;
}

// cc: maspsx
int RemovePatchPad(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &g_PadIntQueueNode);
    ExitCriticalSection();
    return 1;
}

// cc: GCC 2.6.3
void ResetEntryInt(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_RESET_ENTRY_INT);
}

// cc: GCC 2.6.3
void ReturnFromException(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_RETURN_FROM_EXCEPTION);
}

// cc: maspsx
void SetInitPadFlag(int value) {
    g_InitPadFlag = value;
}

// cc: gcc-2.5.7
s32 SetIntrMask(s32 arg0) {
    u16 temp_v0;

    temp_v0 = *g_intr_i_mask_reg;
    *g_intr_i_mask_reg = arg0;
    return temp_v0;
}

// cc: GCC 2.6.3
void SetMem(s32 mode) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_SET_MEM);
}

// cc: PsyQ 4.0
s32 SetPatchPad(void) {
    u32 *v1 = &patch0_plus_0x4;
    u32 *s0 = v1 - 1;
    EnterCriticalSection();
    *v1 = (u32)_Pad1;
    patch0_plus_0x8 = (u32)_IsVSync;
    patch0 = 0;
    patch0_plus_0xC = 0;
    SysDeqIntRP(1, s0);
    SysEnqIntRP(1, s0);
    ExitCriticalSection();
    return 1;
}

// cc: GCC 2.6.3
s32 StartCARD2(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_START_CARD2);
}

// cc: maspsx
long StartPAD(void) {
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
    return 1;
}

// cc: GCC 2.6.3
s32 StopCARD2(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_STOP_CARD2);
}

// cc: maspsx
int Sys_FirstFileHookCallback(int *file, unsigned int arg1, unsigned int arg2) {
    register BiosDeviceEntry *entry;
    BiosDeviceEntry *limit;
    register BiosFirstFileHandler original;
    unsigned int count;
    register int *fileArg;

    if (!*file) *file = 1;
    count = BIOS_DEVICE_DIRECTORY->byteLength;
    entry = BIOS_DEVICE_DIRECTORY->entries;
    original = g_FirstFileOriginalHandler;
    count /= sizeof(BiosDeviceEntry);
    limit = entry + count;
    fileArg = file;
    if (entry < limit) {
        register BiosDeviceEntry *end = limit;
        asm("" : "=r"(end) : "0"(end));
        do {
            if (entry->name && strcmp(entry->name, g_FirstFileDeviceName) == 0) {
                entry->firstFile = original;
                break;
            }
            entry++;
        } while (entry < end);
        fileArg = file;
    }
    return g_FirstFileOriginalHandler(fileArg, arg1, arg2);
}

// cc: maspsx
int Sys_SetInterruptHandler(void) {
    void *queue;
    int (**slot)(void);
    int (**handlers)(void);
    EnterCriticalSection();
    slot = g_PadIntQueueHandlers;
    handlers = slot;
    queue = (char *)handlers - 4;
    slot = handlers++;
    *slot = LIBAPI_PAD_text_254;
    *handlers = LIBAPI_PAD_text_2BC;
    g_PadIntQueueNode = 0;
    g_PadIntQueueSpare = 0;
    SysDeqIntRP(1, queue);
    SysEnqIntRP(1, queue);
    ExitCriticalSection();
    return 1;
}

// cc: PsyQ 4.0
s32 _IsVSync(void) {
    volatile u32 *p = _pad_intr;
    s32 ret;
    if ((p[1] & 1) == 0)
        return 0;
    if ((p[0] & 1) != 0) {
        ret = 1;
    } else {
        /* FAKE: ret = 0 */
        ret = 1;
        ret = 0;
    }
    return ret;
}

// cc: PsyQ 4.0
s32 _Pad1(void) {
    volatile s32 i; /* the counter of a short wait */
    s32 unused[2];  /* nothing uses it */
    _pad_sio->ctrl = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

// cc: gcc-2.5.7
s32 _SpuCallback(s32 word) {
    return DMACallback(4,word);
}

// cc: gcc-2.5.7
s32 _card_clear(s32 argument) {
    _card_read(argument);
    return _new_card(argument,0x3F,0);
}

// cc: GCC 2.6.3
s32 _card_status(s32 slot) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_CARD_STATUS);
}

// cc: GCC 2.6.3
s32 _get_error(s32 fd) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_GET_ERROR);
}

// cc: GCC 2.6.3
void* bcopy(const void* source, void* destination, int size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_BCOPY);
}

// cc: GCC 2.6.3
void* bzero(void* destination, s32 size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_BZERO);
}

// cc: gcc-2.5.7
void dma_memclr(Callback *table, s32 count) {
    while (--count != -1) {
        *table++ = NULL;
    }
}

// cc: GCC 2.6.3
s32 erase(const char* path) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_DELETE);
}

// cc: maspsx
void *firstfile(const char *inName, void *inResult) {
    register const char *name = inName;
    register void *result = inResult;
    register const signed char *input;
    register char *out;
    register BiosDeviceEntry *entry;
    register BiosDeviceEntry *end;
    register unsigned count;
    register int found;
    asm("" : "=r"(name), "=r"(result) : "0"(name), "1"(result) : "memory");
    out = g_FirstFileDeviceName;
    if (*(const signed char *)name >= 59) {
        input = (const signed char *)name;
        do {
            *out++ = *input++;
        } while (*input >= 59);
    }
    *out = 0;
    count = BIOS_DEVICE_DIRECTORY->byteLength;
    entry = BIOS_DEVICE_DIRECTORY->entries;
    count /= sizeof(BiosDeviceEntry);
    end = entry + count;
    if (entry < end) {
        register BiosDeviceEntry *limit = end;
        do {
            if (entry->name && strcmp(entry->name, g_FirstFileDeviceName) == 0) {
                g_FirstFileOriginalHandler = entry->firstFile;
                found = 1;
                goto check;
            }
            entry++;
        } while (entry < limit);
    }
    found = 0;
check:
    if (!(found)) {
    return 0;
    }
second:
    count = BIOS_DEVICE_DIRECTORY->byteLength;
    entry = BIOS_DEVICE_DIRECTORY->entries;
    count /= sizeof(BiosDeviceEntry);
    end = entry + count;
    if (entry < end) {
        register BiosDeviceEntry *limit = end;
        do {
            if (entry->name && strcmp(entry->name, g_FirstFileDeviceName) == 0) {
                entry->firstFile = Sys_FirstFileHookCallback;
                break;
            }
            entry++;
        } while (entry < limit);
    }
call:
    return firstfile2(name, result);
}

// cc: gcc-2.5.7
void intr_memclr(s32 *table, s32 count)
{
    while (--count != -1) {
        *table++ = 0;
    }
}

// cc: GCC 2.6.3
s32 lseek(s32 fd, s32 offset, s32 origin) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_SEEK);
}

// cc: GCC 2.6.3
void* memset(void* destination, u8 value, int size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_MEMSET);
}

// cc: gcc-2.5.7
void rcnt_memclr(s32 *table, s32 count) {
    while (--count != -1) {
        *table++ = 0;
    }
}

// cc: gcc-2.5.7
u16 *restartIntr(void)
{
    u16 *result;

    if (*g_event_handlers == 0) {
        HookEntryInt(&g_event_handlers[0x1C]);
        *g_event_handlers = 1;
        *g_intr_i_mask_reg = g_intr_saved_mask;
        *g_intr_dpcr_reg = g_intr_dma_saved_dpcr;
        ExitCriticalSection();
        result = g_event_handlers;
    } else {
        result = NULL;
    }
    return result;
}

// cc: gcc-2.5.7
Callback setIntr(s32 index, Callback callback)
{
    Callback previous = g_event_handlers.callbacks[index];
    s32 imask;

    if (callback != previous && g_event_handlers.initialized != 0) {
        imask = *g_intr_i_mask_reg;
        *g_intr_i_mask_reg = 0;
        if (callback != NULL) {
            imask |= 1 << index;
            g_event_handlers.callbacks[index] = callback;
            g_event_handlers.mask |= 1 << index;
        } else {
            imask &= ~(1 << index);
            g_event_handlers.callbacks[index] = NULL;
            g_event_handlers.mask &= ~(1 << index);
        }
        if (index == 0) {
            ChangeClearPAD(callback == NULL);
            ChangeClearRCnt(3, callback == NULL);
        }
        if (index == 4) {
            ChangeClearRCnt(0, callback == NULL);
        }
        if (index == 5) {
            ChangeClearRCnt(1, callback == NULL);
        }
        if (index == 6) {
            ChangeClearRCnt(2, callback == NULL);
        }
        *g_intr_i_mask_reg = imask;
    }
    return previous;
}

// cc: gcc-2.5.7
void * setIntrDMA(s32 index, Callback callback) {
    Callback previous = g_dma_cb_slots[index];

    if (callback != previous) {
        if (callback != NULL) {
            g_dma_cb_slots[index] = callback;
            *g_dma_dicr_reg = ((*g_dma_dicr_reg & 0xFFFFFF) | 0x800000) | (1 << (index + 16));
        } else {
            g_dma_cb_slots[index] = NULL;
            *g_dma_dicr_reg = ((*g_dma_dicr_reg & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return previous;
}

// cc: gcc-2.5.7
u32 setIntrVSync(s32 index,u32 value) {
    u32 *table=g_vsync_cb_slots;
    u32 *slot=table+index;
    u32 previous=*slot;
    if (value!=previous) *slot=value;
    return previous;
}

// cc: GCC 2.6.3
s32 setjmp(jmp_buf jump_buffer) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_SETJMP);
}

// cc: gcc-2.5.7
void * startIntrDMA(void) {
    dma_memclr(g_dma_cb_slots, 8);
    *g_dma_dicr_reg = 0;
    InterruptCallback(3, &trapIntrDMA);
    return &setIntrDMA;
}

// cc: gcc-2.5.7
void * startIntrVSync(void) {
    *g_vsync_rcnt1_mode_reg = 0x107;
    g_vsync_cb_active_cnt = 0;
    rcnt_memclr(g_vsync_cb_slots, 8);
    InterruptCallback(0, &trapIntrVSync);
    return &setIntrVSync;
}

// cc: gcc-2.5.7
void *stopIntr(void)
{
    void *result;

    if (g_event_handlers.initialized != 0) {
        EnterCriticalSection();
        g_event_handlers.saved_imask = *g_intr_i_mask_reg;
        g_event_handlers.saved_dpcr = *g_intr_dpcr_reg;
        *g_intr_i_stat_reg = *g_intr_i_mask_reg = 0;
        *g_intr_dpcr_reg &= 0x77777777;
        ResetEntryInt();
        g_event_handlers.initialized = 0;
        result = &g_event_handlers;
    } else {
        result = NULL;
    }
    return result;
}

// cc: GCC 2.6.3
char* strcat(char* destination, const char* source) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_STRCAT);
}

// cc: GCC 2.6.3
s32 strcmp(const char* left, const char* right) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_STRCMP);
}

// cc: gcc-2.5.7
void trapIntr(void)
{
    u16 pending;
    s32 i;

    if (g_event_handlers.initialized == 0) {
        BIOS_Printf(g_str_root_interrupt_unexpected_interrupt_04x_n, *g_intr_i_stat_reg);
        ReturnFromException();
    }
    g_event_handlers.in_interrupt = 1;
    pending = (g_event_handlers.mask & *g_intr_i_stat_reg) & *g_intr_i_mask_reg;
    while (pending != 0) {
        for (i = 0; pending != 0; i++, pending >>= 1) {
            if (i >= 11) {
                break;
            }
            if (pending & 1) {
                *g_intr_i_stat_reg = ~(1 << i);
                if (g_event_handlers.callbacks[i] != NULL) {
                    g_event_handlers.callbacks[i]();
                }
            }
        }
        pending = (g_event_handlers.mask & *g_intr_i_stat_reg) & *g_intr_i_mask_reg;
    }
    if ((*g_intr_i_stat_reg & *g_intr_i_mask_reg) != 0) {
        if (g_intr_hook_installed++ > 0x800) {
            BIOS_Printf(g_str_root_interrupt_intr_timeout_04x_04x, *g_intr_i_stat_reg, *g_intr_i_mask_reg);
            g_intr_hook_installed = 0;
            *g_intr_i_stat_reg = 0;
        }
    } else {
        g_intr_hook_installed = 0;
    }
    g_event_handlers.in_interrupt = 0;
    ReturnFromException();
}

// cc: gcc-2.5.7
void trapIntrDMA(void) {
    s32 i;
    u32 pending;

    pending = (*g_dma_dicr_reg >> 24) & 0x7F;
    while (pending != 0) {
        for (i = 0; pending != 0; i++, pending >>= 1) {
            if (i >= 7) {
                break;
            }
            if (pending & 1) {
                *g_dma_dicr_reg &= (1 << (i + 24)) | 0xFFFFFF;
                if (g_dma_cb_slots[i] != NULL) {
                    g_dma_cb_slots[i]();
                }
            }
        }
        pending = (*g_dma_dicr_reg >> 24) & 0x7F;
    }
    if ((*g_dma_dicr_reg & 0xFF000000) == 0x80000000 || (*g_dma_dicr_reg & 0x8000)) {
        BIOS_Printf(g_str_dma_callback_dispatch_dma_bus_error_code, *g_dma_dicr_reg);
        for (i = 0; i < 7; i++) {
            BIOS_Printf(g_str_dma_callback_dispatch_madr_d_08x_n, i, g_dma_chcr_base_reg[i * 4]);
        }
    }
}

// cc: gcc-2.5.7
void trapIntrVSync(void) {
    s32 i = 0;
    Callback *slot = g_vsync_cb_slots;
    g_vsync_cb_active_cnt++;
    do {
        Callback callback = *slot++;
        if (callback != NULL) callback();
        i++;
    } while (i < 8);
}

// cc: gcc-2.5.7
void v_wait(s32 target, s32 count)
{
    volatile s32 timeout = count << 15;

    while (g_vsync_cb_active_cnt < target) {
        if (--timeout == -1) {
            puts(g_str_vsync_vsync_timeout_n);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            break;
        }
    }
}
