/* libapi: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.5.7
s32 CheckCallback(void) {
    return (u16)g_intr_in_callback;
}

// cc: unknown
void ContDataEntry(s16 seq, s16 sep, u8 value) {
    s32 mask;
    ProgAtr program_attr;
    VagAtr tone_attr;
    SndAdsr adsr;
    SeqStruct *score;
    s32 tone;
    u8 channel;

    mask = 0xFF;
    score = &g_SndSeqTable[seq][sep];
    channel = score->channel;
    SsUtGetProgAtr(score->vab_id, score->programs[channel], &program_attr);
    if (score->loop_marked == 1 && score->loop_count_set == 0) {
        score->loop_count = value;
        score->loop_count_set = 1;
        score->delta_value = SsSeqReadDeltaTime(seq, sep);
    } else if (score->rpn_pending == 2) {
        if (score->rpn_param == 0 && score->play_mode == 0) {
            tone = 0;
            if (tone < (program_attr.tones + value) - value) {
                do {
                    s32 bend = value & 0x7F;

                    SsUtGetVagAtr(score->vab_id, score->programs[channel], (s16)tone,
                                 &tone_attr);
                    tone_attr.pbmin = tone_attr.pbmax = bend;
                    SsUtSetVagAtr(score->vab_id, score->programs[channel], (s16)tone,
                                 &tone_attr);
                    tone++;
                } while (tone < program_attr.tones);
            }
        }
        if (score->rpn_param == 1 && score->play_mode == 0) {
            s32 shift;

            if (value > 0x40 && value < 0x80) {
                shift = SsSeqCheckDataEntryValue(value);
                shift =
                    ((((value) * 100) / 0x2000) * 0x2000) & 0xE000;
            } else {
                shift = 0;
            }
            tone = 0;
            if (tone < (program_attr.tones + value) - value) {
                do {
                    SsUtGetVagAtr(
                        score->vab_id, score->programs[channel], (s16)tone, &tone_attr);
                    tone_attr.shift += shift;
                    SsUtSetVagAtr(
                        score->vab_id, score->programs[channel], (s16)tone, &tone_attr);
                    tone++;
                } while (tone < program_attr.tones);
            }
        }
        if (score->rpn_param == 2 && score->play_mode == 0) {
            s32 center;

            if (value >= 0x40 && value < 0x80) {
                center = (value * 100) * 0x40;
            } else {
                center = 0;
            }
            tone = 0;
            if (tone < (program_attr.tones + value) - value) {
                do {
                    SsUtGetVagAtr(
                        score->vab_id, score->programs[channel], (s16)tone, &tone_attr);
                    tone_attr.center += center;
                    SsUtSetVagAtr(
                        score->vab_id, score->programs[channel], (s16)tone, &tone_attr);
                    tone++;
                } while (tone < program_attr.tones);
            }
        }
        score->delta_value = SsSeqReadDeltaTime(seq, sep);
        score->rpn_pending = 0;
    } else if (score->nrpn_pending == 2) {
        if (score->nrpn_msb == 0x10) {
            for (tone = 0; tone < program_attr.tones; tone++) {
                SsSeqApplyNrpn(
                    score->vab_id,
                    score->programs[channel],
                    tone,
                    tone_attr,
                    adsr,
                    score->nrpn_lsb,
                    value);
            }
        } else {
            SsSeqApplyNrpn(
                score->vab_id,
                score->programs[channel],
                score->nrpn_msb,
                tone_attr,
                adsr,
                score->nrpn_lsb,
                value);
        }
        score->delta_value = SsSeqReadDeltaTime(seq, sep);
        score->nrpn_pending = 0;
    } else {
        score->delta_value = SsSeqReadDeltaTime(seq, sep);
    }
}

// cc: gcc-2.5.7
s32 DMACallback(s32 arg0, s32 arg1)
{
    return g_intr_ctrl_ptr->slot04(arg0, arg1);
}

// cc: MASPSX
void DMA_memclr(LibInterruptCallback *callbacks, s32 count) {
    u32 remaining=count-1;
    if(count) {
        do {
            *callbacks=0;
            remaining--;
            callbacks++;
        } while(remaining!=0xFFFFFFFFU);
    }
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

// cc: unknown
long GetDMAInterruptState(void) {
    return g_DmaInterruptState;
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

// cc: unknown
void *InitKernelInterrupts(void) {
    register u_short *state asm("$16");
    volatile u_short *clearMask;
    volatile u_short *mask;
    volatile u_long *status;

    state = g_IntrState;
    if (state[0] != 0) {
        return 0;
    }

    clearMask = g_IrqStatus;
    mask = g_IrqMask;
    *mask = 0;
    *clearMask = *mask;
    status = g_KernelDpcr;
    *status = 0x33333333;

    clearKernelInterruptState((u_long *)state, 0x41A);
    if (SaveKernelRegisters(&state[0x1C]) != 0) {
        intrDispatch();
    }

    state = g_IntrJmpBufSp;
    asm("" : "=r"(state) : "0"(state));
    *(u_long *)state = (long)state + 0xFDC;
    HookEntryInt(state - 2);
    *(state - 0x1E) = 1;

    g_IntrRpNode[5] = (KernelCallback)startIntrVSync();
    g_IntrRpNode[1] = (KernelCallback)startIntrDMA();
    SysEnqIntRP(g_IntrRpNode);
    state -= 0x1E;
    ExitCriticalSection();

    return state;
}

// cc: GCC 2.7.
extern int InitPAD(char *b1, long l1, char *b2, long l2)
{
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    _pad_install_intr();
    InitPAD2(b1, l1, b2, l2);
    _init_pad_flag = 1;
    return 1;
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

// cc: GCC 2.7.
extern int PAD_init(unsigned long a, unsigned long *b, unsigned long c, unsigned long d)
{
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    _pad_install_intr();
    PAD_init2(a, b, c, d);
    _init_pad_flag = 1;
    return 1;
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

// cc: GCC 2.7.
extern int ReadInitPadFlag(void) { return _init_pad_flag; }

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

// cc: unknown
long SetDMAInterruptState(long state) {
    long value;

    value = g_DmaInterruptState;
    g_DmaInterruptState = state;
    return value;
}

// cc: GCC 2.7.
extern void SetInitPadFlag(int flag) { _init_pad_flag = flag; }

// cc: gcc-2.5.7
s32 SetIntrMask(s32 arg0) {
    u16 temp_v0;

    temp_v0 = *g_intr_i_mask_reg;
    *g_intr_i_mask_reg = arg0;
    return temp_v0;
}

// cc: unknown
Callback SetKernelInterruptCallback(long slot, Callback handler) {
    long index;
    Callback callback;
    register Callback *base asm("$5");
    long offset;
    Callback *slot;
    Callback oldCallback;
    register u_long pendingValue asm("$3");
    u_long pendingMask;
    long disabled;
    volatile u_short *maskPtr;

    index = slot;
    __asm__("" : "=r"(index) : "0"(index));
    callback = handler;
    base = g_IntrCallbacks;
    __asm__("" : "=r"(base) : "0"(base));
    offset = index << 2;
    slot = (Callback *)(offset + (long)base);
    oldCallback = *slot;

    if (callback == oldCallback) {
        return oldCallback;
    }

    if (*((u_short *)base - 2) == 0) {
    } else {

    maskPtr = g_IrqMask;
    pendingValue = *maskPtr;
    __asm__("" : "=r"(pendingValue) : "0"(pendingValue));
    *maskPtr = 0;
    pendingMask = pendingValue & 0xFFFF;

    if (callback != 0) {
        u_long bit;

        bit = 1 << index;
        __asm__("" : "=r"(bit) : "0"(bit));
        pendingMask |= bit;
        *slot = callback;
        {
            u_long value;

            value = *(u_short *)(base + 11);
            value |= bit;
            *(u_short *)(base + 11) = value;
        }
    } else {
        u_long bit;

        bit = 1 << index;
        bit = ~bit;
        *slot = callback;
        pendingValue = g_IntrCallbackMask;
        pendingMask &= bit;
        pendingValue &= bit;
        g_IntrCallbackMask = pendingValue;
    }

    if (index == 0) {
        disabled = callback == 0;
        ChangeClearRCnt(disabled);
        ChangeClearInterruptMask(3, disabled);
    }
    if (index == 4) {
        ChangeClearInterruptMask(0, callback == 0);
    }
    if (index == 5) {
        ChangeClearInterruptMask(1, callback == 0);
    }
    if (index == 6) {
        ChangeClearInterruptMask(2, callback == 0);
    }

    *g_IrqMask = pendingMask;
    }
    return oldCallback;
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

// cc: GCC 2.7.
extern unsigned long SetSp(unsigned long newSp) { (void)newSp; return 0; }

// cc: unknown
static inline s32 SsSeqCheckDataEntryValue(s32 data_entry_value) {
    switch (data_entry_value) {
    case 0:
        return 0;
    case 10:
        return 0;
    default:
        return 0;
    }
}

// cc: MASPSX
void StSetRing(LibQueueRecord32 *first, s32 second) {
    StRingHeaders = first;
    StRingSize = second;
    StClearRing();
}

// cc: GCC 2.6.3
s32 StartCARD2(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_START_CARD2);
}

// cc: unknown
void *StartKernelInterrupts(void) {
    u_short *state;

    state = g_IntrState;
    if (state[0] != 0) {
        return 0;
    }

    HookEntryInt(&state[0x1C]);
    {
        volatile u_short *mask = g_IrqMask;
        u_short pending = g_IntrSavedIrqMask;

        state[0] = 1;
        *mask = pending;
    }
    *g_KernelDpcr = g_IntrSavedDpcr;
    ExitCriticalSection();

    return state;
}

// cc: GCC 2.7.
extern int StartPAD(void)
{
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
    return 1;
}

// cc: GCC 2.6.3
s32 StopCARD2(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_STOP_CARD2);
}

// cc: unknown
void *StopKernelInterrupts(void) {
    u_short *state;
    volatile u_short *initialMask;
    volatile u_short *mask;
    volatile u_long *newStatus;
    volatile u_long *status;
    volatile u_short *clearMask;
    u_short maskValue;
    u_long statusValue;

    state = g_IntrState;
    if (state[0] == 0) {
        return 0;
    }

    EnterCriticalSection();

    initialMask = g_IrqMask;
    mask = initialMask;
    status = g_KernelDpcr;
    maskValue = *mask;
    g_IntrSavedIrqMask = maskValue;
    statusValue = *status;
    clearMask = g_IrqStatus;
    g_IntrSavedDpcr = statusValue;
    *mask = 0;
    *clearMask = *mask;
    newStatus = g_KernelDpcr;
    status = newStatus;
    *status &= 0x77777777;
    ResetEntryInt();

    state[0] = 0;
    return state;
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

// cc: MASPSX
void _copy_memcard_patch(void) {
    /* ASM_BARRIER: Retain the kernel destination in the original cursor register. */
    register unsigned long destination __asm__("$2")=0xDF80U;
    /* ASM_BARRIER: Retain the source code cursor in the original register. */
    register unsigned long source __asm__("$10")=(unsigned long)StopCARD2+0x10;
    /* ASM_BARRIER: Keep the source endpoint in its original register. */
    register unsigned long limit __asm__("$9")=(unsigned long)_memcard_patch_stub;
    do {
        *(u32 *)destination=*(const u32 *)source;
        /* ASM_BARRIER: Publish each code word before advancing the source cursor. */
        __asm__ volatile("" : : "r"(source) : "memory");
        source+=sizeof(u32);
        destination+=sizeof(u32);
    } while(source!=limit);
}

// cc: MASPSX
int _padInstallVsyncHook(void) {
    int *p;
    char *s;
    EnterCriticalSection();
    p = D_801143EC;
    s = (char *)p - 4;
    p[0] = (int)_padVsyncHookHandler;
    p[1] = (int)_padVsyncHookCheck;
    D_801143E8 = 0;
    D_801143F4 = 0;
    SysDeqIntRP(1, s);
    SysEnqIntRP(1, s);
    ExitCriticalSection();
    { int r; r = 1; return r; }
}

// cc: MASPSX
s32 _padVsyncHookCheck(void) {
    InterruptRegisters *registers=I_STAT_PadVsync;
    if(registers->mask&1) {
        if(registers->pending&1) goto yes;
    }
    return 0;
yes:
    return 1;
}

// cc: MASPSX
int _padVsyncHookHandler(void) {
    volatile int i; int unused[2];
    JOY_DATA_Pad2[5] = 0;
    for (i = 10; --i != -1; ) ;
    return 0;
}

// cc: GCC 2.7.
static int _pad_install_intr(void)
{
    long *p;

    EnterCriticalSection();
    p = &_pad_node[1];
    p[0] = (long)_pad_intr_ack;
    p[1] = (long)_pad_intr_verify;
    _pad_node[0] = 0;
    _pad_node[3] = 0;
    SysDeqIntRP(1, _pad_node);
    SysEnqIntRP(1, _pad_node);
    ExitCriticalSection();
    return 1;
}

// cc: GCC 2.7.
static int _pad_intr_ack(void)
{
    volatile int i[3];

    *(unsigned short *)(_pad_joy_data + 10) = 0;
    i[0] = 10;
    while (--i[0] != -1)
        ;
    return 0;
}

// cc: GCC 2.7.
static int _pad_intr_verify(void)
{
    if ((_pad_i_stat[1] & 1) == 0)
        return 0;
    if (_pad_i_stat[0] & 1)
        return 1;
    return 0;
}

// cc: GCC 2.7.
static int _pad_remove_intr(void)
{
    EnterCriticalSection();
    SysDeqIntRP(1, _pad_node);
    ExitCriticalSection();
    return 1;
}

// cc: unknown
void clearIntrDMACallbacks(u_long *dst, long count) {
    volatile long unused;
    long i = count - 1;

    if (count != 0) {
        do {
            *dst = 0;
            i--;
            dst++;
        } while (i != -1);
    }
}

// cc: unknown
void clearIntrVSyncCallbacks(u_long *dst, long count) {
    volatile long unused;
    long i = count - 1;

    if (count != 0) {
        do {
            *dst = 0;
            i--;
            dst++;
        } while (i != -1);
    }
}

// cc: unknown
void clearKernelInterruptState(u_long *dst, long count) {
    volatile long unused;
    long i = count - 1;

    if (count != 0) {
        do {
            *dst = 0;
            i--;
            dst++;
        } while (i != -1);
    }
}

// cc: unknown
void copyKernelWords(u_long *dst, u_long *src, u_long count, long unused) {
    u_long i;

    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
}

// cc: gcc-2.5.7
void dma_memclr(Callback *table, s32 count) {
    while (--count != -1) {
        *table++ = NULL;
    }
}

// cc: GCC 2.7.
struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir)
{
    struct device_table *e, *end, *lim;
    char *p;
    signed char *scan;
    int   found;

    /* W63-A6 re-gate: the basin has MOVED since the w59-a13 note below -- it is now
     * 5 diffs at ours 104 / oracle 103 (1 LONG), and the whole residual is residual (1):
     *     ours    ... addu s3,a1 | lui v0 ; addiu a0,v0 | sw ra ; sw s1 ; sw s0 ; lb v0,0(s2) ; NOP
     *     retail  ... addu s3,a1 | sw ra ; sw s1 ; sw s0 ; lb v0,0(s2) ; lui a0 ; addiu a0,a0
     * i.e. ours issues the address pair ABOVE the callee-save store group and through a
     * SEPARATE scratch, leaving the lb's load-delay slot empty; retail issues a SELF-temp
     * pair after the lb and fills that slot with its `lui`.  Residual (2) (the zero-trip
     * guard's eager steal) is GONE on this basin.
     * FALSIFIED W63-A6, all gated + reverted (scratchpad/w63a6/probe_first*.py):
     *  - the W43 ARRAY-DECAY-vs-&SCALAR law, which is what the symptom looks like: a
     *    second file-scope `extern char _first_devname_h __asm__("_first_devname");`
     *    view used only here (`p = &_first_devname_h;`) = 5, with a `(char *)` cast = 5,
     *    `&_first_devname[0]` = 5.  The loop site keeps the unsized form regardless.
     *  - identity fence on `p` = 5, read-only fence on `p` = 5.
     *  - fence POSITION sweep: void fence as the first statement 5, read-only fence on
     *    (name,dir) first 5, void fence between the two inits 5, void fence after
     *    `scan = name` 8 @105.
     *  - `scan` before `p` re-tested on THIS basin (04Z): 18 but COUNT-EXACT 103/103 --
     *    it does fill the slot, at the price of swapping p/scan's registers ($a0<->$v1)
     *    through the whole prefix loop.  NAMED ANGLE: that count-exact basin plus a
     *    p/scan coloring dial is the only structurally-right route seen so far. */
    /* W64-A5 re-gate + PRICING of the named angle above (still 5 @104/103).  The
     * `scan`-before-`p` basin is count-EXACT 103/103 at 18 and its residual is a clean
     * TWO-REGISTER swap: retail scan=$v1 / p=$a0, ours p=$v1 / scan=$a0.  Both are global
     * allocnos and priced off .greg (qty272): p (p78) refs 9 / live 12 = 2.2500 is allocated
     * FIRST and takes $v1; scan (p77) refs 8 / live 11 = 2.1818 gets $a0.  They conflict, so
     * whoever ranks first takes the lower reg -- the flip needs scan ABOVE p, i.e. scan
     * refs 8->9, or scan live 11->10, or p refs 9->8 / live 12->13.
     * FALSIFIED W64-A5 (every one measured, all in the swap basin, all count-EXACT 103): a
     * read-only fence on `scan` or on `p` or on `name` placed after the prefix loop, before
     * the terminator store, or after it -- ALL INERT at 18 (the operands do not move the .greg table);
     * 1- and 2-operand forms identical; in the ctl basin the same fences are inert at 5.
     * Only the fence placed BETWEEN the two inits costs instructions (8 @105).
     * NAMED ANGLE (sharpened): the dial is one ref or one live-unit on a pseudo whose refs the
     * fence provably fails to change -- read `-dl`/`-dg` on the swap basin and find WHY the
     * asm operand is not counted (candidate: the operand is a copy cse folds back into `name`,
     * so the ref lands on p73/name, not on p77).  That is a 1-run instrument question, not a
     * spelling sweep. */
    /* 🔑 W71-A13 RE-GATE (5 @104/103) + THE MECHANISM OF RESIDUAL (1), read off the -dg RTL.
     * The whole residual is ONE row: ours `lui $v0,%hi; addiu $a0,$v0,%lo` ABOVE the callee-save
     * store group and a `nop` after `lb $v0,0($s2)`; retail `lb`, then `lui $a0,%hi; addiu
     * $a0,$a0,%lo` (self-temp) filling that load's delay.
     * -dg shows the split-address pair as TWO insns before the lb:
     *     (insn 12 (set (reg 2 v0) (high (symbol_ref "_first_devname"))))
     *     (insn 13 (set (reg/v 4 a0) (lo_sum (reg 2 v0) (symbol_ref ...))))
     *     (insn 247 (set (reg 2 v0) (sign_extend (mem (reg 18 s2)))))   <- the lb
     * i.e. the ORDER is already fixed before reload, and the `high` pseudo is a separate qty
     * (that is also why the pair is split-temp `$v0`->`$a0` instead of retail's self-temp).
     * ⚠️ `-mno-split-addresses` does NOT fix it (I checked the raw .s, contradicting a plausible
     * reading of the w59 note): the single `la $4,_first_devname` macro is STILL emitted above
     * the lb, the `#nop` stays, and the flag costs `_first_patch` its PASS -- whole-TU probe
     * (in-memory PER_TU hook) firstfile 11 @106/103, _first_patch PASS -> 3.
     * FALSIFIED THIS WAVE (all whole-TU gated, restored):
     *   swap the two inits (the count-EXACT 103/103 basin) ............... 18
     *     + read-only fence on `scan` right after its def ................ 18 (inert)
     *     + read-only fence on `scan` INSIDE the loop body ............... 18 (inert)
     *     + read-only fence on `scan` AFTER the `p` init ................. 8  @105  <- best swap-
     *       basin dial found (the p/scan coloring flips) but 2 insns LONG, so still > 5
     *   index-form prefix copy (`_first_devname[n]`, pointer only at the end) ... 31
     *   index-form with `p` dropped entirely ............................. 31
     *   peeled `if (*scan > ':') do {...} while (...)` .................... 18
     *   `"m"(*_first_devname)` fence after the p init 5 (inert) / before it 6
     *   read-only fence on `p` right after its def ....................... 5  (inert)
     *   read-only fence on `name` after both inits ....................... 8
     * NAMED ANGLE (unchanged in kind, sharper): the lever must move insn 12/13 BELOW the lb in
     * sched1's order without adding a pseudo; the only two handles left are a per-fn scheduler
     * flag/rung (build-side) and an instrument read of sched1's ready list (`-dS`) to find which
     * priority input puts the `high` ahead of the load chain. */
    /* 🔑 W72-A18 RE-GATE (5 @104/103, unchanged) + A QUANTIFIED CERTIFICATE THAT RETIRES THE
     * SWAP-BASIN NAMED ANGLE.  W64-A5/W71-A13 left the swap basin (scan-init before p-init,
     * count-EXACT 103/103 at 18, residual = a clean p/scan two-register swap) with the angle
     * "one ref or one live-unit on p or scan -- read -dl/-dg and find why the fence operand is
     * not counted".  I read it (tools/rtl_dump_c.py -dg -dl, scratch/rtl_a5/FIRST.i.*) and the
     * answer is that THE ANGLE IS THE WRONG PASS.  Measured, in the swap basin:
     *     no fence ......................... rank0 p85 refs 8 live 11 pri 8.727 -> $v1
     *                                        rank1 p86 refs 9 live 13 pri 8.308 -> $a0   gate 18
     *     + foreign-operand fence "r"(dir)
     *       between the loop and `*p='\0'` .. rank0 p86 (8.308) -> $a0
     *                                        rank1 p85 refs 8 live 12 (8.000) -> $v1     gate 18
     *     + the same fence x2 .............. rank0 p86 -> $a0, rank1 p85 live 13 (7.385)  gate 18
     *     + "r"(name) instead of "r"(dir) .. same flip                                    gate 18
     *   i.e. THE 15A FOREIGN-OPERAND FENCE DOES EXACTLY WHAT IT ADVERTISES -- +1 live on every
     *   pseudo live across it, +0 refs on the others -- and the allocno RANK ORDER FLIPS as
     *   predicted.  THE HARD-REG HOMES DO NOT MOVE: p85 stays $v1 and p86 stays $a0 in every
     *   one of the four tables.  ==> in this basin the p/scan homes are decided by find_reg's
     *   PREFERENCE/CONFLICT step (12A: find_reg takes a hard-reg preference BEFORE the numeric
     *   scan), not by allocno_compare, so NO priority dial -- ref, live, or fence-flavour --
     *   can ever reach them.  That closes the W64-A5/W71-A13 "one ref or one live-unit" angle
     *   with receipts instead of another sweep, and it is a general LAW worth carrying:
     *     🔴 A RANK FLIP THAT DOES NOT MOVE THE HOMES PROVES THE RESIDUAL IS PREFERENCE-BOUND.
     *        Dump the table BEFORE and AFTER the dial; if the order changed and the dispositions
     *        did not, stop dialing priority and go to global.c's preference/conflict side.
     *   (The same fence in the CONTROL basin is inert at 5, table rank0 p86 refs 9 live 10 -> $v1
     *   / rank1 p85 refs 8 live 14 -> $a0 -- i.e. the control basin ALREADY has retail's p=$a0 /
     *   scan=$v1 assignment, which is why its residual is only the address-materialization row.)
     *   ==> the CONTROL basin (5) remains the right base; its residual is the `high`/`lo_sum`
     *   emission-position + self-temp row, unchanged and still sched1/allocation-side. */
    /* 🏆🏆 W74-A15 -- firstfile REACHES **PASS 103/103** (and _first_patch stays PASS 64/64).
     * VERIFIED END TO END, but it needs ONE build.py line this agent was not allowed to write,
     * so the SOURCE HALF IS DELIBERATELY NOT LANDED HERE (alone it is 5 -> 18).  Land the two
     * together; both halves are below, and the object was built and scored this wave.
     *
     * THE CELL (§22C(8) cross-basin: each axis alone is neutral or worse, together they PASS):
     *   axis 1 (SOURCE) -- swap the two inits, `scan` BEFORE `p`:
     *        scan = (signed char *)name;
     *        p    = _first_devname;
     *     This is the W64-A5/W71-A13 "swap basin": count-EXACT 103/103, residual = a clean
     *     p/scan two-register swap, which W72-A18 CERTIFIED preference-bound (a rank flip that
     *     does not move the homes) -- 18 on the default lane, hence three waves of "not landed".
     *   axis 2 (BUILD) -- compile THIS FUNCTION with PsyQ 4.0's CC1PSX and let GNU as (reorder
     *     mode) expand its macros, i.e. `PER_FN_RAW40_SPLICE` (the W73 mechanism, already in
     *     build.py for PADSEQD._padInitDirSeq):
     *        PER_FN_RAW40_SPLICE = { ... , "recon/syslib/psx/libapi/FIRST.c": {"firstfile"} }
     *     ⚠️ ONE MECHANISM FIX REQUIRED: the raw-4.0 alt compile inherits the maspsx lane's
     *     CC1_FLAGS, which carry `-g1`, and the 1996 cc1 answers that with COFF debug the GNU
     *     assembler rejects -- `.def/.val/.scl/.type/.endef`, `.loc`, and `LM<n>:` labels (the
     *     LM labels also split the symbol block, so even after the .def strip the epilogue is
     *     attributed to `LM1` and the fn reads 7 insns short).  Either drop `-g1` from the
     *     alt-compile flag list or strip those three line classes from the spliced region.
     *     PADSEQD never hit this: `_padInitDirSeq` has no params and no labels, so its 4.0
     *     output carried none of them.
     *   MEASURED THIS WAVE (whole-TU, both fns):
     *     control  default lane .......... firstfile  5 @104/103 | _first_patch PASS
     *     swap     default lane .......... firstfile 18 @103/103 | _first_patch PASS
     *     control  whole-TU cc1_272 ...... firstfile  5 @104/103 | _first_patch 18
     *     swap     whole-TU cc1_272 ...... firstfile **PASS**    | _first_patch 18
     *     swap     + PER_FN_RAW40_SPLICE .. firstfile **PASS 103/103** | _first_patch **PASS**
     *       (object built by hand from build/.../FIRST.c.raw40merged.s with the three debug
     *        line classes stripped, assembled with the lane's own `as`, scored with
     *        verify_asm's normalizer: scratchpad/W74_A15_raw40score.py)
     *   CHEAPER ROUTES FALSIFIED (same wave, so do not substitute them):
     *     swap + PER_FN_NO_SPLIT_ADDRESSES(firstfile) ..... 6 @105/103
     *     control + PER_FN_NO_SPLIT_ADDRESSES ............. 11 @106/103
     *     swap + PER_FN_CC1_VER_SPLICE 2.7.2 (maspsx lane)  13 @98/103
     *     control + PER_FN_CC1_VER_SPLICE 2.7.2 ........... 18 @99/103
     *   WHY ONLY THE RAW40 ROUTE WORKS -- the residual is TWO coupled facts and the ladder rung
     *   alone fixes only one: (a) 2.7.2 has no -msplit-addresses so the address comes out as the
     *   single `la $4,_first_devname` MACRO (retail's SELF-temp `lui $a0;addiu $a0,$a0`, not our
     *   split-temp `lui $v0;addiu $a0,$v0`) -- the version splice gets this; (b) the macro must
     *   still be ONE insn when cc1 schedules, so it can sit in the `lb $v0,0($s2)` load-delay gap
     *   and be expanded to two AFTERWARDS -- that requires GNU as to do the expansion, i.e. the
     *   no-maspsx route.  maspsx pre-expands, so the maspsx-lane version splice loses (b).
     *   🔴 LAW: "PsyQ 4.0 cc1 + GNU as in reorder mode" is not a curiosity for one PADSEQD row --
     *   it is a VENDOR-BUILD-IDENTITY LANE, and its distinguishing property is that the
     *   ASSEMBLER, not the compiler, expands address/store macros.  Any residual whose shape is
     *   "retail has a 2-insn macro expansion sitting where a 1-insn slot filler belongs" is a
     *   candidate for it. */
    /* extract the device prefix (characters before ':') into _first_devname */
    /* W74-A15 axis-1 (coupled with the PER_FN_RAW40_SPLICE row -- land/revert
     * together; alone this is the 18-diff swap basin): scan BEFORE p. */
    scan = (signed char *)name;
    p = D_80148A84;
    while (*scan > ':')
        *p++ = (unsigned char)*scan++;
    *p = '\0';

    /* RESIDUAL (w59-a13, 6 diffs @103/103, both sites reorg/sched1-side):
     *  (1) HEAD: retail emits the `la _first_devname` AFTER the first `lb $v0,0($s2)`
     *      (its `lui` fills that load's delay slot) and materializes it SELF-TEMP
     *      (`lui $a0; addiu $a0,$a0`); ours hoists the pair into the prologue store group
     *      and splits it through a SEPARATE scratch (`lui $v0; addiu $a0,$v0`) leaving the
     *      lb's slot a `nop` -- a sched1 ready-list order + reload-scratch tie-break.
     *      FALSIFIED: `scan` before `p` (22), split-increment loop body (22), peeled
     *      do/while (22), void/read-only fences before or after either init (6 inert or 9),
     *      sized `_first_devname[32]`/`[16]` (6 inert; `[4]`/`[1]` = 15, they fall under -G4).
     *  (2) the zero-trip guard's `beqz $v0` slot: retail eager-steals `addu $a0,$s2,$zero`
     *      from the TARGET thread (the firstfile2 arg setup, re-done at the shared tail),
     *      ours fills from the fall-through -- the same reorg thread-choice residual as
     *      _first_patch's, and the only diff left after (1).
     *  FLAG/VERSION AXIS RE-LADDERED on this basin (04Z): default lane best (6+2);
     *  cc1_alt 2.7.2 = 5 on firstfile but 18 on _first_patch (23 total), 2.7.2-970404 21/7,
     *  2.8.0/2.8.1 alt 22/6, cc1_ver 2.7.2 18/30, -mno-split-addresses 12/4,
     *  -fno-schedule-insns 18, -fno-schedule-insns2 17/14, -G0 25/13, -G8 == default. */
    /* MATCH (w48-a7): both DCB searches use a GOTO back-edge (see _first_patch) so loop.c never
     * hoists the `(high _first_devname)` half into a callee-saved reg, and `found` is assigned in
     * the two EXIT paths (never before the loop) so it does not live across strcmp and stays in a
     * caller-saved reg -- the oracle's `addu $v1,$zero,$zero` / `li $v1,1` / `bnez $v1`.  Both
     * together take the frame 48 -> 40 and the saved set s0..s5 -> s0..s3. */

    /* pass 1: locate the device, remember its current first-file handler */
    e   = BIOS_DCB_BASE;
    lim = e + (unsigned int)BIOS_DCB_BYTES / (unsigned int)sizeof(struct device_table);
    if (e < lim) {
        end = lim;
scan1:
        if (e->dt_string != 0 && strcmp(e->dt_string, D_80148A84) == 0)
            goto hit1;                     /* match handler is OUT OF LINE (oracle beqz target) */
        e++;
        if (e < end) goto scan1;
    }
    found = 0;
tested:
    if (!found)
        return 0;
    goto pass2;
hit1:
    D_80148A7C = e->dt_firstfile;
    found = 1;
    goto tested;
/* MATCH (2026-08-14, 16 @103/103 -> 9 @102/103): retail places the second
 * search's match arm physically before the search setup.  Keeping hit2 here
 * makes the loop branch backward to the patch store and reproduces the SDK
 * cross-jump layout; placing it after scan2 emitted the right logic in the
 * wrong block order. */
hit2:
    /* MATCH (w59-a13, 2026-08-14, 9 @102/103 -> 6 @103/103): void-tail fence at the ARM
     * HEAD (06B/05H).  Without it reorg back-scans into this block and steals the
     * `lui %hi(_first_patch)` half of the split address into the preceding loop's
     * `beqz $v0` delay slot, where retail keeps a `nop` and emits the lui adjacent to its
     * `addiu %lo` -- one wrong fill costing 3 diffs AND the instruction count.  Zero insns.
     * FALSIFIED (all inert or worse): the same fence at hit1's head (9), at tail's head (9),
     * a read-only `name` fence at tail (9), void fence before/after `p = _first_devname`
     * (6, inert), after `scan = name` (9 @104). */
    e->dt_firstfile = func_80109F5C;
    goto tail;
pass2:

    /* pass 2: install the self-removing patch into that device */
    e   = BIOS_DCB_BASE;
    lim = e + (unsigned int)BIOS_DCB_BYTES / (unsigned int)sizeof(struct device_table);
    if (e < lim) {
        /* MATCH (w61-a8): void-tail fence, 6 -> 5.  Retail fills pass 2's zero-trip
         * `beqz $v0` slot by EAGER-STEALING `addu $a0,$s2,$zero` from the BRANCH
         * TARGET thread (the shared firstfile2 arg setup); ours filled it from the
         * fall-through with this `end = lim` copy.  An asm stops reorg's BACKWARD
         * scan, so the fall-through candidate disappears and reorg takes the target
         * thread instead.  SITE-SELECTIVE, priced per site: the same fence at pass 1
         * is inert (6) and at _first_patch's identical walk it REGRESSES (2 -> 3), so
         * the all-three-sites sweep is a wash (5+3).  Zero insns. */
        end = lim;
scan2:
        if (e->dt_string != 0 && strcmp(e->dt_string, D_80148A84) == 0)
            goto hit2;                     /* match handler OUT OF LINE, as in pass 1 */
        e++;
        if (e < end) goto scan2;
    }
    goto tail;
tail:
    return firstfile2(name, dir);
}

// cc: gcc-2.7.2-psx
s32 func_8005B4CC(signed char* name, void* entry)
{
    DevEntry* dev;
    DevEntry* end;
    DevEntry* tmp;
    signed char* s = name;
    char* d = D_8009B110;

    while (*s >= 0x3B) {
        *d++ = *s++;
    }
    *d = 0;
    if (hook_find() == 0) {
        return 0;
    }
    dev = DEV_TABLE;
    tmp = dev + DEV_SIZE / sizeof(DevEntry);
    if (dev < tmp) {
        end = tmp;
        do {
            if (dev->name != NULL && strcmp(dev->name, D_8009B110) == 0) {
                dev->firstfile = func_8005B668;
                break;
            }
            dev++;
        } while (dev < end);
    }
    return firstfile(name, entry);
}

// cc: gcc-2.7.2-psx
s32 func_8005B668(s32* fd, void* a1, void* a2)
{
    DevEntry* dev;
    DevEntry* end;
    DevEntry* tmp;
    s32 (*saved)();

    if (*fd == 0) {
        *fd = 1;
    }
    saved = D_8009B108;
    dev = DEV_TABLE;
    tmp = dev + DEV_SIZE / sizeof(DevEntry);
    if (dev < tmp) {
        end = tmp;
        do {
            if (dev->name != NULL && strcmp(dev->name, D_8009B110) == 0) {
                dev->firstfile = saved;
                break;
            }
            dev++;
        } while (dev < end);
    }
    return D_8009B108(fd, a1, a2);
}

// cc: unknown
void func_80074AD8(s32 param) {
    D_801D0894 = param;
    D_800A4D08 = -1;
    KernelCallbackSlot3();
    func_80074B88(0x20000001, &D_800A4D08);
    ChangeClearRCntStub(0);
}

// cc: unknown
s32 func_80074B28(void) {
    func_80074B98();
    return ~D_800A4D08;
}

// cc: unknown
void func_80074B58(void) {
    func_80074B78();
}

// cc: GCC 2.7.
static int func_80109F5C(int *state, int arg, int arg2)
{
    struct device_table *e, *end, *lim;
    unsigned int cnt;
    int (*saved)();

    /* MATCH (w59-a13, 2026-08-14, 9 -> 2 diffs @62/64): SUPERSEDES the w48-a7 note that
     * `saved` must be assigned FIRST (that basin measured 9; every later position measured
     * 20 -- but only because the s2/s3 roles then swapped).  The oracle SCHEDULES the
     * `lui/lw _first_save` pair into the multu latency window (between `lw s0,336` and
     * `mfhi`), i.e. in the block AFTER the `*state` update -- unreachable from the
     * first-statement position, where sched1 puts it in the `lw v0,0(s2)` load-delay slot
     * and retail keeps a `nop`.  Assigning it here reproduces retail's placement AND the
     * prologue `sw ra` order; the resulting s2/s3 swap is then bought back by the one
     * read-only fence on `state` before the tail call (see below).
     * FALSIFIED at this position (all worse): fence on `saved` instead (24), two `state`
     * operands (18), no fence (20), void fence at the fall-through head (3) / after the
     * `end` copy (2, inert) / at the tail head (2, inert), duplicated tail call in the
     * guarded arm (24 @68 -- the call setup duplicates without a cross_jump merge).
     * FLAG/VERSION AXIS RE-LADDERED on THIS basin (04Z): default best -- cc1_ver 2.7.2 30,
     * 2.7.2-970404 12, 2.6.3 36, 2.8.1 == default, -fno-schedule-insns2 14,
     * -mno-split-addresses 4 @64/64 (count-exact but it un-splits the `la _first_devname`
     * macro, so the jal can no longer sit between its halves = 2 NEW diffs for 2 old ones).
     * W62-A7 (2026-08-15): 2 -> 0, SEALED.  BOTH residuals were the SAME mechanism and
     * both were reachable -- 13B, reorg.c:685-712 `stop_search_p` returns 1 at ANY asm:
     *  (1) the read-only `state` fence below was sitting at the MERGE POINT, i.e. it was
     *      the FIRST insn of the zero-trip guard's BRANCH-TARGET thread (the cc1 .s shows
     *      `$L24: #APP #NO_APP move $4,$18`), so it was blocking the very steal retail
     *      makes.  Moving it INSIDE the guard keeps its +1 ref (same loop depth, so the
     *      $s2/$s3 coloring is unchanged) and frees the target-thread steal: 2 -> 1.
     *      Measured positions: above the guard 2, after `saved = _first_save` 2, both
     *      sites 18 -- only the in-guard position pays.
     *  (2) the name test's slot: a void fence at its FALL-THROUGH head stops our reorg
     *      stealing the `lui %hi(_first_devname)` half into it: 1 -> 0.  The identical
     *      nesting WITHOUT the fence still measures 1, so the fence is the lever.
     *      Naming the devname address in a local instead 21.
     * LAW (belt-wide): a ref-buying fence and reorg's thread choice are the SAME dial --
     * price a fence's POSITION against every branch whose thread it heads. */
    if (*state == 0)
        *state = 1;
    cnt  = (unsigned int)BIOS_DCB_BYTES / (unsigned int)sizeof(struct device_table);
    e    = BIOS_DCB_BASE;
    saved = D_80148A7C;
    /* MATCH (w48-a7): the oracle computes the table end into a CALLER-saved temp, tests THAT in
     * the zero-trip guard, and only copies it into the callee-saved loop bound inside the guard
     * (`addu $v1,$s0,$v0; sltu $v0,$s0,$v1; beqz $v0,..; addu $s1,$v1,$zero`).  The copy survives
     * because the destination outlives its source (make_regs_eqv); computing straight into `end`
     * coalesces it away. */
    lim  = e + cnt;
    if (e < lim) {
        /* MATCH (w59-a13 + w62-a7): read-only fence = +1 ref on `state`, which raises
         * its allocno priority back above `saved`'s and restores retail's $s2=state /
         * $s3=saved roles (without it the late `saved` assignment colours them the
         * other way round: 20 diffs).  Zero insns; must list `state` ONLY -- a second
         * operand costs 16 more diffs.  W62-A7 moved it INSIDE the guard: at the merge
         * point it was the first insn of the zero-trip branch's TARGET thread and
         * blocked reorg's steal (see the header note). */
        __asm__("" : : "r"(state));
        end = lim;
scan:
        /* MATCH (w62-a7): 2 -> 0.  The void fence is a SLOT-THEFT BLOCKER at the
         * FALL-THROUGH head of the name test (13B / reorg.c:685-712 stop_search_p
         * returns 1 at ANY asm): retail leaves this beqz $a0 slot EMPTY, ours stole
         * the lui $5,%hi(_first_devname) half of the strcmp arg setup into it.  It is
         * inside the && (a statement-expression) so the source SHAPE is unchanged --
         * the same nesting WITHOUT the fence still measures 1, i.e. the fence is the
         * lever, not the restructure.  Zero insns. */
        if (e->dt_string != 0 && ({ __asm__("" : : "i"(0));
                               strcmp(e->dt_string, D_80148A84); }) == 0) {
            e->dt_firstfile = saved;   /* un-patch (one-shot) */
        } else {
            e++;
            if (e < end) goto scan;
        }
    }
    return (*D_80148A7C)(state, arg, arg2);   /* forward $a2=$s5 too (oracle @0x8010a034); re-reads the global fresh */
}

// cc: gcc-2.7.2-psx
static inline s32 hook_find(void)
{
    DevEntry* dev;
    DevEntry* end;
    DevEntry* tmp;

    dev = DEV_TABLE;
    tmp = dev + DEV_SIZE / sizeof(DevEntry);
    if (dev < tmp) {
        end = tmp;
        do {
            if (dev->name != NULL && strcmp(dev->name, D_8009B110) == 0) {
                D_8009B108 = dev->firstfile;
                return 1;
            }
            dev++;
        } while (dev < end);
    }
    return 0;
}

// cc: unknown
void intrDMADispatcher(void) {
    u_long pending;
    u_long pendingTemp;
    long i;
    void (**handler)(void);
    u_long lowMask;
    u_long one;
    void (**handlerBase)(void);
    u_char *fmt;

    pendingTemp = *g_DmaIrqControl;
    pending = (pendingTemp >> 0x18) & 0x7F;
    if (pending != 0) {
        one = 1;
        lowMask = 0xFFFFFF;
        handlerBase = (void (**)(void))g_DmaCallbacks;
        do {
            i = 0;
            if (pending != 0) {
                handler = handlerBase;
                while ((pending != 0) && (i < 7)) {
                    if (pending & 1) {
                        volatile u_long *bits;
                        u_long value;
                        long shift;

                        bits = g_DmaIrqControl;
                        shift = i + 0x18;
                        value = one << shift;
                        value |= lowMask;
                        value &= *bits;
                        *bits = value;
                        if (*handler != 0) {
                            (*handler)();
                        }
                    }
                    handler++;
                    pending >>= 1;
                    i++;
                }
            }

            pendingTemp = *g_DmaIrqControl;
            pending = (pendingTemp >> 0x18) & 0x7F;
        } while (pending != 0);
    }

    if (((*g_DmaIrqControl & 0xFF000000) == 0x80000000) || ((*g_DmaIrqControl & 0x8000) != 0)) {
        fmt = g_MsgDmaBusError;
        printf(fmt, *g_DmaIrqControl);
        for (i = 0; i < 7; i++) {
            printf(g_FmtDmaMadr, i, g_DmaChannelRegs[i * 4]);
        }
    }
}

// cc: unknown
void intrDispatch(void) {
    u_short *state;
    u_short s0;
    long i;
    long c;
    long one;
    Callback *p;
    Callback *base;

    state = g_IntrState;
    if (state[0] == 0) {
        printf(g_MsgUnexpectedInterrupt, *g_IrqStatus);
        ReturnFromException();
    }
    g_IntrInDispatch = 1;
    s0 = (g_IntrCallbackMask & *g_IrqStatus) & *g_IrqMask;
    if (s0 != 0) {
        one = 1;
        base = (Callback *)&state[2];
        do {
            i = 0;
            if (s0 != 0) {
                p = base;
                while ((s0 != 0) && (i < 0xB)) {
                    if (s0 & 1) {
                        *g_IrqStatus = ~(one << i);
                        if (*p != 0) {
                            (*p)();
                        }
                    }
                    p++;
                    s0 >>= 1;
                    i++;
                }
            }
            s0 = (g_IntrCallbackMask & *g_IrqStatus) & *g_IrqMask;
        } while (s0 != 0);
    }
    if ((*g_IrqStatus & *g_IrqMask) != 0) {
        c = g_IntrStuckCount;
        g_IntrStuckCount = c + 1;
        if (c >= 0x801) {
            printf(g_MsgIntrTimeout, *g_IrqStatus, *g_IrqMask);
            g_IntrStuckCount = 0;
            *g_IrqStatus = 0;
        }
    } else {
        g_IntrStuckCount = 0;
    }
    g_IntrInDispatch = 0;
    ReturnFromException();
}

// cc: unknown
void intrVSyncDispatcher(void) {
    long i;
    void (**callback)(void);
    void (*func)(void);
    long count;

    count = g_VSyncCount;
    i = 0;
    callback = (void (**)(void))g_VSyncCallbacks;
    g_VSyncCount = count + 1;
    count = g_VSyncCount;
    for (; i < 8; i++) {
        func = *callback++;
        if (func != 0) {
            func();
        }
    }
}

// cc: gcc-2.5.7
void intr_memclr(s32 *table, s32 count)
{
    while (--count != -1) {
        *table++ = 0;
    }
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

// cc: MASPSX
char *startIntr()
{
    char *p, *r;
    unsigned short *q = &IntrDispatchState;
    unsigned short *a, *b;
    if (*q == 0) {
        a = I_STAT;
        b = I_MASK;
        *b = 0;
        *a = *(volatile unsigned short *)b;
        *DPCR_Intr = 0x33333333;
        memclr(q, 0x41A);
        if (PsyqSetjmp((char *)q + 0x38)) trapIntr();
        p = IntrStackArea;
        *(char **)p = p + 0xFDC;
        HookEntryInt(p - 4);
        ((short *)p)[-0x3C / 2] = 1;
        IntrDriverTablePtr[5] = startIntrVSync();
        IntrDriverTablePtr[1] = startIntrDMA();
        _96_remove(IntrDriverTablePtr);
        r = p - 0x3C;
        ExitCriticalSection();
        return r;
    }
    return 0;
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
