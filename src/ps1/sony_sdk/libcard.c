/* libcard: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
void CardPatchFunctions(void) {
    if (cardPatchIo->interruptMask & 0x80) {
        while (cardPatchIo->serialStatus & 0x80) {
        }
        /* GNU computed goto: continue the installed BIOS code without
         * changing ra. This is a patch entry, not a normal C-callable API. */
        goto *g_CardPatchContinuation;
    }
}

// cc: GCC 2.7.
extern void InitCARD(long val)
{
    ChangeClearPAD(0);
    EnterCriticalSection();
    if (ReadInitPadFlag() == 0)
        val = 0;
    InitCARD2((int)val);
    _copy_memcard_patch();
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

// cc: maspsx
void LIBCARD_PATCH_text_70(void) {
    goto *(void *)D_A000DFAC;
}

// cc: MASPSX
int MemCardSync(int mode, int *command, int *result) {
    if (CardCurrentCommand == 0 || CardCommandStatus == 1) {
        *result = 0;
        *command = 0;
        return -1;
    }
    if (mode == 0) {
        while (CardCommandStatus < 5);
    }
    *command = CardCurrentCommand;
    switch (CardCommandStatus) {
    case 4:
    case 2:
        *result = 0;
        return 0;
    case 17:
        {
            int transmitted = CardTxCount;
            if (transmitted == 1) {
                *result = transmitted;
            } else {
                *result = 2;
            }
        }
        break;
    case 33:
        *result = 2;
        break;
    default:
        if (D_80114741 == 8) {
            *result = 3;
        } else {
            *result = 0;
        }
        break;
    }
    CardCurrentCommand = 0;
    return 1;
}

// cc: GCC 2.7.
extern long StartCARD(void)
{
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

// cc: GCC 2.7.
extern long StopCARD(void)
{
    StopCARD2();
    _ExitCard();
}

// cc: MASPSX
s32 _cardChkSioIrq(void) {
    InterruptRegisters *registers=I_STAT_Card;
    s32 result;
    if(registers->mask&0x80) {
        if(registers->pending&0x80) result=1;
        else {
            result=0;
            /* ASM_BARRIER: Preserve the conditional false-result block instead of folding the predicate. */
            __asm__ volatile("" : : "r"(result));
        }
    } else result=0;
    return result;
}

// cc: MASPSX
s32 _cardChkVsyncIrq(void) {
    InterruptRegisters *registers=I_STAT_Card;
    s32 result;
    if(registers->mask&1) {
        if(registers->pending&1) result=1;
        else {
            result=0;
            /* ASM_BARRIER: Preserve the conditional false-result block instead of folding the predicate. */
            __asm__ volatile("" : : "r"(result));
        }
    } else result=0;
    return result;
}

// cc: MASPSX
s32 _cardCmd58Begin(s32 request, u32 *first, u32 *second) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 100;
    CardCommandReader = _cardCmd58Tx;
    CardWriteHandler = _cardCmd58Rx;
    active = 2;
    CardCmdResultPtrA = first;
    CardCmdResultPtrB = second;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
s32 _cardCmd58Rx(s32 value) {
    s32 result;
    switch(CardRxCount) {
    case 3: CardBytesRemaining=value & 255; break;
    case 4: *(u32 *)CardCmdResultPtrA=value & 255; break;
    case 5: *CardCmdResultPtrB=value & 255; break;
    }
    result=0;
    return result;
}

// cc: MASPSX
int _cardCmd58Tx() {
    if (CardTxCount == 2) return 0x58;
    return 0;
}

// cc: MASPSX
s32 _cardCmd59Begin(s32 a0, u32 *a1) {
    int r;
    if (!(CardCommandStatus & 1)) {
        r = 0;
    } else {
        CardReceiveIndex = 0; CardRxCount = 0; CardBytesRemaining = 0; CardTxCount = 0; CardCommandRequest = a0;
        r = 1;
    }
    if (!r) return 0;
    CardCmdSector = -2;
    CardCurrentCommand = 1;
    CardCommandReader = _cardCmd59Tx;
    CardWriteHandler = _cardCmd59Rx;
    CardCmdResultPtrA = a1;
    CardCommandStatus = 2;
    return 1;
}

// cc: MASPSX
s32 _cardCmd59ParamBegin(s32 request, s32 parameter, u8 *buffer) {
    s32 mode;
    if (parameter >= 0) {
        if (parameter >= 16) return 0;
        {
            s32 *base;
            /* PAL mapping: base[0x4724 / 4] is CardCmdSector. */
            base = (s32 *)0x80110000U;
            base[0x4724 / 4] = parameter;
        }
    } else CardCmdSector = -1;
    if (!rr_command_begin(request)) return 0;
    mode = 2;
    /* ASM_BARRIER: Form command state 2 before callback materialization and parameter stores. */
    __asm__ volatile("" : "=r"(mode) : "0"(mode) : "$4", "memory");
    CardCommandReader = _cardCmd59ParamTx;
    CardCmdParam.buffer = buffer;
    CardCmdBuffer = buffer;
    CardCurrentCommand = mode;
    CardWriteHandler = _cardRxStatusByte;
    CardCommandStatus = mode;
    return 1;
}

// cc: MASPSX
int _cardCmd59ParamTx() {
    switch (CardTxCount) {
    case 2: return 0x59;
    case 4: return D_80114725;
    case 5: return *(u8 *)&CardCmdSector;
    }
    if (CardTxCount < 6) return 0;
    if (CardTxCount >= 10) return 0;
    return CardCmdBuffer[CardTxCount - 6];
}

// cc: MASPSX
s32 _cardCmd59Rx(s32 value) {
    s32 result;
    switch(CardRxCount) {
    case 3: CardBytesRemaining=value & 255; break;
    case 4: *(u32 *)CardCmdResultPtrA=value & 255; break;
    case 5: *(u32 *)CardCmdResultPtrA+=(value & 255) * 0x100U; break;
    }
    result=0;
    return result;
}

// cc: MASPSX
int _cardCmd59Tx() {
    int a; 
    register int r __asm__("$2");
    int t; 
    int c; 
    a = CardTxCount;
    t = 2;
    if (a == t) {
        r = 0x59;
        goto out;
    }
    r = 0;
    if (a < 2) goto out;
    if (a >= 6) goto out;
    c = a < 4;
    if (c) goto out;
    /* ASM_BARRIER: stops 2.7.2 if-converting the last compare into xori/negu/andi */
    __asm__("" : "=r"(r) : "0"(0xFF));
out:
    return r;
}

// cc: MASPSX
s32 _cardCmd5ABegin(s32 request, u8 *buffer) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 12;
    CardCommandReader = _cardCmd5ATx;
    CardWriteHandler = _cardCmd5ARx;
    active = 2;
    CardCmdBuffer = buffer;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
int _cardCmd5ATx() {
    if (CardTxCount == 2) return 0x5A;
    return 0;
}

// cc: MASPSX
s32 _cardCmd5BBegin(s32 request, u8 *buffer) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 3;
    CardCommandReader = _cardCmd5BTx;
    CardWriteHandler = _cardCmd5BRx;
    active = 2;
    CardCmdBuffer = buffer;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
s32 _cardCmd5BRangeBegin(s32 request, u8 *buffer, s32 sector, s32 input_count) {
    s32 result;
    s32 active;
    /* ASM_BARRIER: retain the count in the original callee-saved register across validation calls. */
    register s32 count __asm__("$17") = input_count;
    /* ASM_BARRIER: finish preserving count before preparing the first validation call. */
    __asm__("" : "=r"(count) : "0"(count));
    if (!_cardValidateSector(0, sector)) return 0;
    if (!_cardValidateSector(0, ((u32)sector + count - 1))) return 0;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 4;
    CardCommandReader = _cardCmd5BRangeTx;
    CardWriteHandler = _cardCmd5BRangeRx;
    active = 2;
    CardCmdBuffer = buffer;
    CardCmdSector = sector;
    CardCmdCount = count;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
s32 _cardCmd5BRangeRx(s32 value) {
    s32 phase=CardRxCount;
    s32 result;
    if(phase==9) CardBytesRemaining=CardCmdCount+1U;
    else if(phase>=11) CardCmdBuffer[phase-11]=value;
    result=0;
    return result;
}

// cc: MASPSX
int _cardCmd5BRangeTx() {
    switch (CardTxCount) {
    case 2: return 0x5B;
    case 3: return 1;
    case 5: return *(u8 *)&CardCmdSector;
    case 6: return D_80114725;
    case 7: return D_80114726;
    case 8: return D_80114727;
    case 9: return CardCmdCount;
    }
    return 0;
}

// cc: MASPSX
s32 _cardCmd5BRx(s32 value) {
    u8 v=value;
    s32 phase=CardRxCount;
    if(phase==5) CardBytesRemaining=v;
    else if(phase==10) CardCmdBuffer[4]=v-1U;
    else if(phase>=6) CardCmdBuffer[phase-6]=v;
    return 0;
}

// cc: MASPSX
int _cardCmd5BTx() {
    /* ASM_BARRIER: share $v0 between threshold and return value. */
    register int r asm("$2") = 2;
    int d = CardTxCount;
    if (d == r) r = 0x5B;
    else r = 0;
    return r;
}

// cc: MASPSX
s32 _cardCmd5BVarBegin(s32 request, s32 parameter, u8 *buffer, u8 *first) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 14;
    CardCommandReader = _cardCmd5BVarTx;
    CardWriteHandler = _cardCmd5BVarRx;
    active = 2;
    CardCmdSector = parameter;
    CardCmdBuffer = buffer;
    CardCmdResultPtrA = first;
    CardCmdCount = 0;
    CardCmdParam.value = 0;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
s32 _cardCmd5BVarRx(s32 value) {
    s32 saved=value;
    s32 received;
    SerialPortRegisters *port;
    s32 result;
    if(CardRxCount==3) {
        port=CardCmdSioRegs;
        RR_NOP_DEP_ON(port);
        while(!(port->status & 2)) { }
        CardCmdCount=CardCmdSioRegs->data;
    } else if(CardRxCount>=4) {
        if(CardRxCount==CardCmdCount+4U) {
            port=CardCmdSioRegs;
            RR_NOP_DEP_ON(port);
            while(!(port->status & 2)) { }
            received=CardCmdSioRegs->data;
            CardCmdBuffer=CardCmdResultPtrA;
            CardCmdParam.value=1;
            CardBytesRemaining=received+1;
        }
        {
            s32 count=CardCmdCount;
            s32 phase=CardRxCount;
            if((s32)(count+5U)<phase) {
                /* Preserve native pointer width and the original wrapping 32-bit difference. */
                unsigned long address=(phase-count);
                address+=(unsigned long)CardCmdBuffer;
                ((u8 *)address)[-6]=saved;
            }
        }
    }
    result=0;
    return result;
}

// cc: MASPSX
int _cardCmd5BVarTx() {
    switch (CardTxCount) {
    case 2: return 0x5B;
    case 3: return CardCmdSector;
    }
    if (CardTxCount < 5) return 0;
    if (CardCmdParam.value != 0) return 0;
    if (CardTxCount >= CardCmdCount + 5) return 0;
    return CardCmdBuffer[CardTxCount - 5];
}

// cc: MASPSX
s32 _cardCmd5CRangeBegin(s32 request, u8 *buffer, s32 sector, s32 input_count) {
    s32 result;
    s32 active;
    /* ASM_BARRIER: retain the count in the original callee-saved register across validation calls. */
    register s32 count __asm__("$17") = input_count;
    /* ASM_BARRIER: finish preserving count before preparing the first validation call. */
    __asm__("" : "=r"(count) : "0"(count));
    if (!_cardValidateSector(1, sector)) return 0;
    if (!_cardValidateSector(1, ((u32)sector + count - 1))) return 0;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 5;
    CardCommandReader = _cardCmd5CRangeTx;
    CardWriteHandler = _cardCmd5CRangeRx;
    active = 2;
    CardCmdBuffer = buffer;
    CardCmdSector = sector;
    CardCmdCount = count;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
int _cardCmd5CRangeRx() { if (CardRxCount == 9) CardBytesRemaining = CardCmdCount + 1; return 0; }

// cc: MASPSX
int _cardCmd5CRangeTx() {
    switch (CardTxCount) {
    case 2: return 0x5C;
    case 3: return 1;
    case 5: return *(u8 *)&CardCmdSector;
    case 6: return D_80114725;
    case 7: return D_80114726;
    case 8: return D_80114727;
    case 9: return CardCmdCount;
    case 4:
    case 10: break;
    default: return CardCmdBuffer[CardTxCount - 0xB];
    }
    return 0;
}

// cc: MASPSX
s32 _cardCmd5CVarBegin(s32 request, s32 parameter, u8 *buffer, u8 *first) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 15;
    CardCommandReader = _cardCmd5CVarTx;
    CardWriteHandler = _cardCmd5CVarRx;
    active = 2;
    CardCmdSector = parameter;
    CardCmdBuffer = buffer;
    CardCmdResultPtrA = first;
    CardCmdCount = 0;
    CardCmdParam.value = 0;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
s32 _cardCmd5CVarRx(s32 unused) {
    s32 received;
    SerialPortRegisters *port;
    s32 result;
    if(CardRxCount==3) {
        port=CardCmdSioRegs;
        RR_NOP_DEP_ON(port);
        while(!(port->status & 2)) { }
        CardCmdCount=CardCmdSioRegs->data;
    } else if(CardRxCount>=4) {
        if(CardRxCount==CardCmdCount+4U) {
            port=CardCmdSioRegs;
            RR_NOP_DEP_ON(port);
            while(!(port->status & 2)) { }
            received=CardCmdSioRegs->data;
            CardCmdBuffer=CardCmdResultPtrA;
            CardCmdParam.value=1;
            CardBytesRemaining=received+1;
        }
    }
    result=0;
    return result;
}

// cc: MASPSX
int _cardCmd5CVarTx() {
    switch (CardTxCount) {
    case 2: return 0x5C;
    case 3: return CardCmdSector;
    }
    if (CardTxCount < 5) return 0;
    if (CardCmdParam.value == 0) {
        if (CardTxCount >= CardCmdCount + 5) return 0;
        return CardCmdBuffer[CardTxCount - 5];
    }
    return CardCmdBuffer[CardTxCount - CardCmdCount - 6];
}

// cc: MASPSX
s32 _cardCmd5DBegin(s32 request, s32 parameter, s32 count) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 6;
    CardCommandReader = _cardCmd5DTx;
    CardWriteHandler = _cardRxStatusByte;
    active = 2;
    CardCmdSector = parameter;
    CardCmdCount = count;
    CardCmdParam.value = 0;
    {
        s32 *base;
        /* PAL RAM mapping: base[-0x421C / 4] is CardCommandStatus. */
        base = (s32 *)0x800B0000U;
        base[-0x421C / 4] = active;
    }
    return result;
}

// cc: MASPSX
s32 _cardCmd5DTx(void) {
    s32 result;
    switch(CardTxCount) {
    case 2: result=0x5D; break;
    case 4: result=CardCmdSector; break;
    case 5: result=CardCmdParam.value; break;
    case 6: result=CardCmdCount; break;
    default: result=0; break;
    }
    return result;
}

// cc: MASPSX
s32 _cardCmd5DValueBegin(s32 request, s32 parameter) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 7;
    CardCommandReader = _cardCmd5DTx;
    CardWriteHandler = _cardRxStatusByte;
    active = 2;
    CardCmdParam.value = parameter;
    {
        s32 *base;
        /* PAL RAM mapping: base[-0x421C / 4] is CardCommandStatus. */
        base = (s32 *)0x800B0000U;
        base[-0x421C / 4] = active;
    }
    return result;
}

// cc: MASPSX
s32 _cardCmd5EBegin(s32 request, s32 parameter, s32 count) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 13;
    CardCommandReader = _cardCmd5ETx;
    CardWriteHandler = _cardRxStatusByte;
    active = 2;
    CardCmdSector = parameter;
    CardCmdCount = count;
    {
        s32 *base;
        /* PAL RAM mapping: base[-0x421C / 4] is CardCommandStatus. */
        base = (s32 *)0x800B0000U;
        base[-0x421C / 4] = active;
    }
    return result;
}

// cc: MASPSX
int _cardCmd5ETx() {
    int v = CardTxCount;
    int r;
    if (v == 4) goto c4;
    if (v < 5) {
        if (v == 2) goto c2;
        r = 0;
        goto end;
    }
    if (v == 5) goto c5;
    r = 0;
    goto end;
c2:
    r = 0x5E;
    goto end;
c4:
    r = CardCmdSector;
    goto end;
c5:
    r = CardCmdCount;
end:
    return r;
}

// cc: MASPSX
s32 _cardCmd5FBegin(s32 request, s32 parameter) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 8;
    CardCommandReader = _cardCmd5FTx;
    CardWriteHandler = _cardRxStatusByte;
    active = 2;
    CardCmdSector = parameter;
    {
        s32 *base;
        /* PAL RAM mapping: base[-0x421C / 4] is CardCommandStatus. */
        base = (s32 *)0x800B0000U;
        base[-0x421C / 4] = active;
    }
    return result;
}

// cc: MASPSX
int _cardCmd5FTx() {
    switch (CardTxCount) {
    case 2: return 0x5F;
    case 4: return CardCmdSector;
    }
    return 0;
}

// cc: MASPSX
s32 _cardCmdReset(s32 value) {
    s32 result;
    if (!(CardCommandStatus & 1)) return 0;
    CardReceiveIndex = 0;
    CardRxCount = 0;
    CardBytesRemaining = 0;
    CardTxCount = 0;
    result = 1;
    CardCommandRequest = value;
    return result;
}

// cc: MASPSX
s32 _cardCmdStep(void) {
    s32 initial=CardTxCount;
    s32 one;
    /* ASM_BARRIER: Preserve the original masked exchange argument and delay slot. */
    register s32 byte __asm__("$4");
    s32 value;
    one=1;
    if(initial==one) {
        s32 slot=CardCommandRequest;
        u32 header;
        u32 count;
        CardCommandStatus=4;
        _cardSelectSlot(slot>>4);
        _cardXferByte(~((CardCommandRequest&15)+0x81));
        header=*(u8 *)&CardCommandRequest;
        count=CardReceiveIndex;
        D_801147D8[0]=(header&15)-0x7F;
        CardReceiveIndex=count+1;
        return 0;
    }
    {
        u32 remaining=CardBytesRemaining;
        CommandReadCallback reader=CardCommandReader;
        s32 *page;
        remaining--;
        page=(s32 *)0x80110000U;
        page[0x4730/4]=remaining;
        byte=reader()&255;
    }
    {
        s32 *count=&CardReceiveIndex;
        u32 index;
        index=*count;
        D_801147D8[index]=byte;
        *count=index+1;
        value=_cardXferByte(byte);
    }
    byte=value&255;
    if(value<0) {return value-1000U;}
    {
        s32 *phase=&CardRxCount;
        u32 index;
        CommandWriteCallback writer;
        index=*phase;
        CardRxTrace[index]=value;
        writer=CardWriteHandler;
        *phase=index+1;
        value=writer(byte);
    }
    if(value) {return value-2000;}
    if(CardBytesRemaining!=one) {return 0;}
    if(CardCurrentCommand==14) goto special;
    /* ASM_BARRIER: Retain the separate fresh subtype read for the second comparison. */
    __asm__("" : : : "$2", "$3", "memory");
    if(CardCurrentCommand!=15) goto wait;
special:
    if(CardRxCount==CardCmdCount+4U) goto final_byte;
wait:
    {
        SerialPortRegisters *port=CardCmdSioRegs;
        /* ASM_BARRIER: Keep the captured-port load gap before the shared polling label. */
        RR_NOP_DEP_ON(port);
        while(!(port->status&2)) {}
    }
final_byte:
    {
        s32 *phase=&CardRxCount;
        u32 tick;
        u32 remaining,index;
        SerialPortRegisters *port;
        CommandWriteCallback writer;
        tick=((s32 *)0x800B0000U)[-0x4218/4];
        remaining=CardBytesRemaining;
        CardTxCount=tick+1;
        port=CardCmdSioRegs;
        CardBytesRemaining=remaining-1;
        value=port->data;
        index=*phase;
        CardRxTrace[index]=value;
        index++;
        /* ASM_BARRIER: Increment the trace index before preparing the fresh writer and argument. */
        __asm__("" : "+r"(index) : : "$2", "$4");
        writer=CardWriteHandler;
        *phase=index;
        value=writer(value);
    }
    if(value) return value-3000;
    return 1;
}

// cc: MASPSX
s32 _cardGetIdBegin(s32 request, u32 *first, u32 *second) {
    s32 result;
    s32 active;
    if (!rr_command_begin(request)) return 0;
    /* ASM_BARRIER: keep success initialization before the command configuration stores. */
    __asm__ volatile("" : "=r"(result) : "0"(1) : "$3", "memory");
    CardCurrentCommand = 101;
    CardCommandReader = _cardGetIdTx;
    CardWriteHandler = _cardGetIdRx;
    active = 2;
    CardCmdResultPtrA = first;
    CardCmdResultPtrB = second;
    CardCommandStatus = active;
    return result;
}

// cc: MASPSX
s32 _cardGetIdRx(s32 value) {
    switch (CardRxCount) {
    case 2:CardBytesRemaining=8;break;
    case 3:if ((value&255)!=0x5A) return -1;break;
    case 7:*(u32 *)CardCmdResultPtrA=value&255;break;
    case 8:*(u32 *)CardCmdResultPtrA=(*(u32 *)CardCmdResultPtrA<<8)+(value&255);break;
    case 9:*CardCmdResultPtrB=value&255;break;
    case 10:{
        u32 *word=CardCmdResultPtrB;
        /* ASM_BARRIER: Place the pointer load gap before the shared accumulation entry. */
        RR_NOP_DEP_ON(word);
        *word=(*word<<8)+(value&255);
        break;
    }
    }
    return 0;
}

// cc: MASPSX
int _cardGetIdTx() {
    if (CardTxCount == 2) return 0x53;
    return 0;
}

// cc: MASPSX
s32 _cardSectorBegin(s32 a0, s32 a1, s32 a2) {
    int r;
    CardCmdSector = a1;
    if ((a1 - 1U) < 0xF) {
        if (!(CardCommandStatus & 1)) {
            r = 0;
        } else {
            r = 1;
            CardReceiveIndex = 0;
            CardRxCount = 0;
            CardBytesRemaining = 0;
            CardTxCount = 0;
            CardCommandRequest = a0;
        }
        if (r != 0) {
            CardCmdParam.value = a2 != 0;
            CardCurrentCommand = 0xB;
            CardCommandReader = _cardSectorTx;
            CardWriteHandler = _cardSectorRx;
            CardRetriesLeft = 1;
            CardCommandStatus = 2;
            return 1;
        }
        return 0;
    }
    return 0;
}

// cc: MASPSX
s32 _cardSectorRx(s32 input) {
    s32 original = input;
    u8 value;
    value = original;
    if (CardRetriesLeft) {
        switch (CardRxCount) {
        case 2:
            if (value == 8) {
                CardRetriesLeft = 0;
                CardBytesRemaining = 1;
                return 0;
            }
            CardBytesRemaining = 138;
            return 0;
        case 3:
            goto handshake;
        case 8:
            if (value != 0x5D) return -8;
            CardSectorRxChecksum = 0;
            return 0;
        case 9:
            if (value != ((u8 *)&CardCmdSector)[1]) return -9;
            goto fold_original;
        case 10:
            if (value != *(u8 *)&CardCmdSector) return -10;
fold_original:
            CardSectorRxChecksum ^= original;
            goto success;
        case 139:
            if (value == CardSectorRxChecksum) goto success;
            return -139;
        case 140:
            if (value != 0x47) return -140;
            /* fallthrough */
        default:
            if (CardRxCount - 11U < 128) CardSectorRxChecksum ^= value;
            return 0;
        }
    } else {
        switch (CardRxCount) {
        case 2:
            if (value == 8) {
                CardBytesRemaining = 1;
                return 0;
            }
            CardBytesRemaining = 136;
            return 0;
        case 3:
handshake:
            if (value != 0x5A) return -3;
            goto success;
        case 137:
            if (value != 0x5D) return -137;
            goto success;
        default:
            return 0;
        case 138:
            if (value != 0x47) return -138;
            break;
        }
    }
success:
    return 0;
}

// cc: MASPSX
s32 _cardSectorTx(void) {
    s32 result;
    if(CardRetriesLeft) {
        switch(CardTxCount) {
        case 2: return 0x52;
        case 5: return ((u8 *)&CardCmdSector)[1];
        case 6: return *(u8 *)&CardCmdSector;
        default: return 0;
        }
    }
    switch(CardTxCount) {
    case 2: CardChecksum=0; return 0x57;
    case 5: return ((u8 *)&CardCmdSector)[1];
    case 6: return *(u8 *)&CardCmdSector;
    case 133: result=CardCmdParam.value; CardChecksum^=result; return result;
    case 134: return CardChecksum;
    case 135: return ((CardCmdSector>>8)^CardCmdSector)&255;
    default:
        if(CardTxCount<7) return 0;
        if(CardTxCount>=133) return 0;
        result=CardRxTrace[CardTxCount+3];
        CardChecksum^=result;
        return result;
    }
}

// cc: MASPSX
s32 _cardSioHandler(void) {
    s32 result;
    InterruptRegisters *registers;
    u32 count=CardTxCount+1U;
    CardTxCount=count;
    result=_cardCmdStep();
    registers=I_STAT_Card;
    registers->pending=~0x80U;
    registers->mask|=0x80;
    if(result!=0) {
        /* ASM_BARRIER: Prepare the event argument in the original branch delay slots. */
        register s32 flag __asm__("$4");
        void *event;
        /* ASM_BARRIER: Keep argument preparation after the zero-result gate. */
        __asm__("" : : : "$2", "$4");
        {
            s32 one=1;
            /* ASM_BARRIER: Retain the explicit success-comparison value before the branch. */
            __asm__("" : "+r"(one) : : "$4");
            flag=1;
            if(result==one) {
                s32 retry=CardRetriesLeft;
                /* ASM_BARRIER: Retain argument preparation and retry load before status store. */
                __asm__ volatile("" : "+r"(flag) : "r"(retry));
                CardCommandStatus=0x41;
                if(retry!=0) {
                    _cardCmdReset(CardCommandRequest);
                    CardCommandStatus=2;
                    CardRetriesLeft=CardRetriesLeft-1;
                    /* ASM_BARRIER: Finish retry bookkeeping before preparing the event argument again. */
                    __asm__("" : : : "$4", "memory");
                    flag=1;
                } else {
                    flag=1;
                }
                event=CardIrqQueueEntryPtr;
                /* Stop the SIO transfer through the actual hardware register. */
                CardSio0Regs->control=0;
            } else {
                event=CardIrqQueueEntryPtr;
                /* Stop the SIO transfer through the actual hardware register. */
                CardSio0Regs->control=0;
                CardCommandStatus=0x21;
            }
        }
        CardTxCount=0;
        SysDeqIntRP(flag,event);
    }
    return 0;
}

// cc: MASPSX
void _cardStartCom(void)
{
    InterruptRegisters *q;
    CardSio0Regs->control = 0x40;
    CardSio0Regs->baud = 0x88;
    CardSio0Regs->mode = 0xD;
    EnterCriticalSection();
    SysDeqIntRP(2, &CardIrqQueueEntry);
    SysEnqIntRP(2, &CardIrqQueueEntry);
    q = I_STAT_Card;
    q->pending = ~1U;
    *(u32 *)&q->mask = q->mask | 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
}

// cc: MASPSX
void _cardStopCom() { EnterCriticalSection(); ChangeClearRCnt(3, 1); SysDeqIntRP(2, &CardIrqQueueEntry); ExitCriticalSection(); }

// cc: MASPSX
int _cardVsyncHandler() {
    InterruptRegisters *g;
    SerialPortRegisters *h;
    if (CardTxCount) {
        g = I_STAT_Card;
        CardCommandStatus = 0x11;
        CardTxCount = 0;
        g->pending = ~0x80U;
        g->mask &= ~0x80U;
        h = CardSio0Regs;
        *(u16 *)&h->control = 0;
        SysDeqIntRP(1, CardIrqQueueEntryPtr);
        CardSio0Regs->control = 0x40;
        CardSio0Regs->baud = 0x88;
        CardSio0Regs->mode = 0xD;
        CardSio0Regs->control = 0;
        return 0;
    }
    if (CardCommandStatus & 1) return 0;
    SysDeqIntRP(1, CardIrqQueueEntryPtr);
    SysEnqIntRP(1, CardIrqQueueEntryPtr);
    _cardSioHandler();
    return 0;
}

// cc: MASPSX
s32 _cardXferByte(s32 value) {
    s32 ready, completed, input;
    SerialPortRegisters *initial=CardSio0Base;
    SerialPortRegisters *port;
    u32 *interrupt;
    {
        u8 byte=initial->data;
        s32 *page;
        input=value;
        page=(s32 *)0x80110000U;
        page[0x4700/4]=byte;
    }
    if(input<0) {
        while(!(initial->status&1)) {}
        while(!chkRC2wait()) {}
        CardSio0Base->data = ~input;
        goto success;
    }
    goto irq_test;
irq_wait:
    if(chkRC2wait()) { ready=0;goto irq_done; }
irq_test:
    if(!(*I_STAT_CardSel&0x80)) goto irq_wait;
    ready=1;
irq_done:
    if(!ready) return (u32)-0x200-D_80114700;
    setRC2wait(5);
    while(!chkRC2wait()) {}
    CardSio0Base->data = input;
    setRC2wait(60);
    interrupt=I_STAT_CardSel;
    port=CardSio0Base;
    *interrupt=~0x80U;
    if(port->status&0x80) {
        do {
            if(chkRC2wait()) { completed=0;goto transmit_done; }
        } while(CardSio0Base->status&0x80);
    }
    completed=1;
    CardSio0Base->control|=0x10;
transmit_done:
    if(!completed) return (u32)-0x300-D_80114700;
success:
    return D_80114700;
}

// cc: MASPSX
s32 _card_format(s32 arg0){
    s32 port=arg0;
    s32 i=0;
    CardFormatSector *scratch=&D_80114328;
    CardDirectoryRecord *base=CardFormatDirRecords;
    s32 state=0xA0,last=0xFFFF,success=1;
    s32 next;
    s32 status;
    s32 result;
    CardDirectoryRecord *entry;
    u32 offset;
    CardBrokenRecord *slot;

    do {
        PsyqBzero(scratch,128);
        offset=i*32U;
        entry=(CardDirectoryRecord*)(offset+(unsigned long)base);
        PsyqBzero(entry,32);

        CardFormatDirRecords[i].fields.state=state;
        CardFormatDirRecords[i].fields.size=0;
        CardFormatDirRecords[i].fields.next=last;
        scratch->directory=entry->wire;
        next=i+1;
        if(_card_sector_write(port,next,scratch->bytes)!=success){result=0;goto done;}
        i=next;
    }while(i<15);
    {
    CardFormatSector *second;
    s32 invalid;
    s32 one;
    i=0;
    invalid=-1;second=scratch;one=1;
    slot=D_801142D8;

    do {
        slot->value=invalid;
        PsyqBzero(second,128);
        second->broken=slot->wire;
        status=_card_sector_write(port,i+16,second->bytes);
        i++;
        if(status!=one){result=0;goto done;}
        slot++;
    }while(i<20);
    PsyqBzero(second,128);
    second->bytes[0]='M';second->bytes[1]='C';
    result=_card_sector_write(port,0,second->bytes)==1;
}
done:
    return result;
}

// cc: MASPSX
s32 _card_sector_write(s32 port,s32 sector,u8 *buffer) {
    u8 readback[128];
    s32 tries=0,count;
    u8 *cursor;
    u8 *scratch;
    s32 one;
    u32 checksum=0;
    {
        u8 *p=buffer;
        u32 sum;
        s32 count;
        u32 next;
        sum = 0;
        count=126;
        do {
            u32 byte=*p++;
            count--;
            next=sum^byte;
            sum=next;
        } while(count>=0);
        *p=next;
    }
    one=1;
    scratch=readback;
    for(;;) {
        if(tries>=8) return 0;
        _new_card();
        if(_card_write(port,sector,buffer)!=one) return 0;
        while(!(_card_status(port>>4)&1)) {}
        PsyqBzero(scratch,128);
        _new_card();
        if(_card_read(port,sector,scratch)!=one) {
            DebugPrintStub(CardReadErrorMsg);
        } else {
            while(!(_card_status(port>>4)&1)) {}
        }
        cursor=readback;checksum=0;count=126;
        do {checksum^=*cursor++;} while(--count>=0);
        tries++;
        if(buffer[127]==(checksum&255)) return 1;
    }
}

// cc: MASPSX
s32 _firstfile_hook(s32 *a0,s32 a1,s32 a2) {
    BiosDeviceHandler handler;
    BiosDevice *device, *end, *limit;
    if(*a0==0) *a0=1;
    device=*(BiosDevice **)0x150;
    handler=CardFirstFileHandler;
    end=device+(*(u32 *)0x154/sizeof(BiosDevice));
    if(device<end) {
        limit=end;
        do {
            if(device->name && PsyqStrcmp(device->name,D_801143C0)==0) {
                device->handler=handler;
                break;
            }
            device++;
        } while(device<limit);
    }
    return CardFirstFileHandler(a0,a1,a2);
}

// cc: GCC 2.6.3
void _patch_card(void) {
    /* Pins preserve the original scratch registers and call ABI. */
    psyq_bios_c0_table_t* table;
    register u32* destination __asm__("$2");
    u32 word;
    register u32 first __asm__("$9");
    register u32 second __asm__("$10");
    register u32* source __asm__("$10");
    register u32* end __asm__("$9");
    PSYQ_CPU_GLOBAL_SAVE_RA(g_psyq_card_patch_saved_ra);
    PSYQ_CPU_GLOBAL_CALL(EnterCriticalSection);
    PSYQ_CARD_BIOS_TABLE(table, PSYQ_BIOS_B_GET_C0_TABLE);
    destination = table->exception_handler;
    PSYQ_CPU_LOAD_WAIT();
    word = ((volatile u32*)destination)[PSYQ_CARD_EXCEPTION_ADDRESS_HIGH_WORD];
    PSYQ_CPU_LOAD_WAIT();
    first = word & 0xffff;
    word = ((volatile u32*)destination)[PSYQ_CARD_EXCEPTION_ADDRESS_LOW_WORD];
    first <<= 16;
    second = word & 0xffff;
    word = first + second;
    PSYQ_CPU_ADDRESS_HIGH(source, g_psyq_card_interrupt_jump_template);
    PSYQ_CPU_ADDRESS_HIGH(end, g_psyq_card_interrupt_jump_template_end);
    destination = (u32*)word + PSYQ_CARD_INTERRUPT_PATCH_WORD;
    PSYQ_CPU_ADDRESS_LOW(source, g_psyq_card_interrupt_jump_template);
    PSYQ_CPU_ADDRESS_LOW(end, g_psyq_card_interrupt_jump_template_end);
    do {
        word = *source++;
        destination++;
        destination[-1] = word;
    } while (source != end);
    PSYQ_CARD_FLUSH_AND_SAVE_CONTINUATION(FlushCache, g_psyq_card_patch_continuation, destination);
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_card_patch_saved_ra);
}

// cc: GCC 2.6.3
void _patch_card2(void) {
    /* Pins preserve the original scratch registers and call ABI. */
    psyq_card_bios_b0_table_t* table;
    u32* destination;
    register u32 old_word __asm__("$3");
    register u32 replacement __asm__("$8");
    register u32* source __asm__("$10");
    register u32* end __asm__("$9");
    PSYQ_CPU_GLOBAL_SAVE_RA(g_psyq_card_patch_saved_ra);
    PSYQ_CPU_GLOBAL_CALL(EnterCriticalSection);
    PSYQ_CARD_BIOS_TABLE(table, PSYQ_BIOS_B_GET_B0_TABLE);
    destination = table->change_clear_pad;
    PSYQ_CPU_ADDRESS_HIGH(source, g_psyq_card_delay_template);
    PSYQ_CPU_ADDRESS_HIGH(end, g_psyq_card_delay_template_end);
    old_word = destination[PSYQ_CARD_PAD_DELAY_PATCH_WORD];
    __asm__ volatile("" : : "r"(old_word)); /* Retain the original unused prefetch in v1. */
    PSYQ_CPU_ADDRESS_LOW(source, g_psyq_card_delay_template);
    PSYQ_CPU_ADDRESS_LOW(end, g_psyq_card_delay_template_end);
    do {
        old_word = destination[PSYQ_CARD_PAD_DELAY_PATCH_WORD];
        replacement = *source++;
        source[-1] = old_word;
        __asm__ volatile(""
            :
            :
            : "memory"); /* The swapped 32-bit template value is saved before advancing the BIOS pointer. */
        destination++;
        __asm__("" : "=r"(destination) : "0"(destination)); /* Original store uses the advanced code pointer. */
        destination[PSYQ_CARD_PAD_DELAY_PATCH_WORD - 1] = replacement;
    } while (source != end);
    PSYQ_CPU_GLOBAL_CALL(FlushCache);
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_card_patch_saved_ra);
}

// cc: ASPSX
void advance_card_boot_stream_pair(CardChoiceOwner *state) {
    advance_timed_tagged_stream(&state->choice_cursors[0]);
    advance_timed_tagged_stream(&state->choice_cursors[1]);
}

// cc: ASPSX
void card_boot_activate_message_dialog(CardMessageDialogBody *object_arg)
{
    CardMessageDialogBody *object = object_arg;
    void *callback;
    s32 entry_index;

    card_boot_build_message_window_packets((u8 *)object + 0x24, object);
    card_boot_layout_five_entry_list(object);
    entry_index = object->entry_index;
    object->selected_choice = card_menu_entry_values[entry_index].default_choice;
    card_boot_update_message_choice_highlight(object);
    if (object->mode == 2) {
        callback = card_boot_close_dialog_when_response_clears;
    } else {
        callback = card_boot_handle_message_dialog_input;
    }
    NODE_HEADER(object)->update_callback = callback;
}

// cc: ASPSX
s32 card_boot_animate_command_panel_selection(CardCommandPanelBody *state)
{
    s32 start_index;
    s32 index_delta;
    s32 scaled_frame;
    s32 position_delta;
    register s32 frame;
    s32 end_frame;
    s32 entry_index;
    s32 result;
    s32 result_2;
    u8 *offset_slot;
    s32 old_offset;
    s32 next_offset;
    u8 offset;
    CardMenuDisplayNode *color_node;
    CardMenuDisplayNode *marker_node;
    MenuDisplayBlock *marker_data;

    start_index = state->previous_selection;
    index_delta = state->selected_entry - start_index;
    scaled_frame = state->animation_tick * 0x10;
    position_delta = (index_delta * scaled_frame) / state->animation_frames;
    entry_index = 0;
    marker_node = state->marker;
    marker_data = marker_node->block;
    position_delta += 10;
    marker_data->fields.y = start_index * 0x10 + position_delta;

    do {
        old_offset = state->row_offsets[entry_index];
        /* Keep the byte-walk address used by the retail induction. */
        offset_slot = ((u8 *)state + entry_index) + 0x7C;
        if (entry_index == state->selected_entry) {
            s32 offset_left;
            s32 active_offset;
            register s32 offset_step;

            active_offset = old_offset;
            offset_left = 8;
            result_2 = state->animation_frames;
            frame = state->animation_tick;
            offset_left -= active_offset;
            result_2 -= frame;
            result_2++;
            offset_step = offset_left / result_2;
            next_offset = active_offset + offset_step;
        } else {
            next_offset = old_offset;
            if (next_offset != 0) {
                next_offset--;
            }
        }
        *offset_slot = next_offset;
        offset = state->row_offsets[entry_index];

        state->highlight[entry_index]->block->fields.x =
            offset + 0x24;
        state->labels[entry_index]->block->fields.x =
            offset + 0x8F;
        state->left[entry_index]->block->fields.x =
            offset + 9;
        state->right[entry_index]->block->fields.x =
            offset + 0x42;

        state->highlight[entry_index]->block->color.r =
            state->row_offsets[entry_index] * 3 + 0x68;
        state->highlight[entry_index]->block->color.g =
            state->row_offsets[entry_index] * 3 + 0x68;
        color_node = state->highlight[entry_index];
        color_node->block->color.b =
            state->row_offsets[entry_index] * 4 + 0x60;
        entry_index++;
    } while (entry_index < 3);

    end_frame = state->animation_tick;
    if (end_frame < state->animation_frames) {
        result = end_frame + 1;
        state->animation_tick = result;
    } else {
        result = end_frame + 1;
    }
    return result;
}

// cc: ASPSX
void card_boot_apply_slot_deletion_response(CardSlotMenuState *object) {
    s32 entry_index;

    if (object->dialog_response != 0) {
        NODE_HEADER(object)->update_callback = card_boot_handle_slot_selection_input;
        return;
    }

    if (card_boot_erase_slot_file(object->selected_slot) != 0) {
        NODE_HEADER(object)->update_callback = card_boot_handle_slot_selection_input;
        entry_index = 0;
        do {
            card_boot_refresh_slot_window(object->slots[entry_index]);
            entry_index++;
        } while (entry_index < 5);
    } else {
        object->saved_callback = card_boot_handle_slot_selection_input;
        card_boot_show_delete_failure_notice(NODE_HEADER(object));
        NODE_HEADER(object)->update_callback = card_boot_restore_saved_selection_callback;
    }

    card_boot_recheck_selected_channel();
    object->progress_dialog_active = 0;
}

// cc: ASPSX
void card_boot_begin_selected_value_transition(ObjectNodeHeader *panel, s32 value) {
    CardCommandPanelBody *state;
    s32 previous_value;

    if (panel != 0) {
        state = NODE_BODY(panel);
        previous_value = state->selected_entry;
        state->animation_tick = 0;
        state->animation_frames = 3;
        state->selected_entry = value;
        state->previous_selection = previous_value;
    }
}

// cc: ASPSX
void card_boot_bind_command_panel_resources(CardCommandPanelBody *object)
{

    void *shared_data;
    void *primary_table;
    void *secondary_table;
    void *kind_value;
    s32 slot_index;

    kind_value = get_menu_count_template(3);
    slot_index = 0;
    primary_table = cached_selection_row_left_template;
    secondary_table = cached_selection_row_middle_template;
    shared_data = object->highlight_packets;
    object->heading->payload.data = kind_value;
    object->marker->payload.data = menu_leaf_template_6;
    do {
        object->left[slot_index]->payload.data = primary_table;
        object->right[slot_index]->payload.data = secondary_table;
        object->highlight[slot_index]->payload.data = shared_data;
        object->labels[slot_index]->payload.data = object->label_text[slot_index];
        slot_index++;
    } while (slot_index < 3);
}

// cc: ASPSX
void card_boot_bind_message_dialog_record(CardMessageDialogBody *record, ObjectNodeHeader *value_14, s32 entry_index, s32 value_0c, s32 *result) {
    record->owner = value_14;
    record->result = result;
    record->entry_index = entry_index;
    record->mode = value_0c;
    card_boot_measure_five_line_message(&card_menu_entry_values[entry_index]);
}

// cc: ASPSX
void card_boot_bind_save_heading(CardSaveHeadingDisplayPrefix *record_arg) {
    CardSaveHeadingDisplayPrefix *record = record_arg;

    record->left->payload.data = cached_selection_row_left_template;
    record->right->payload.data = cached_selection_row_middle_template;
    record->value->payload.data = record_arg->value_text;
    record->heading->payload.data = record_arg->heading_text;
}

// cc: ASPSX
void *card_boot_build_paired_dialog_packets(void *buffer, CardMessageDialogBody *unused)
{
    Bytes4 values;
    s32 value_index;
    s32 first_x;
    s32 first_y;
    s32 kind;
    u32 address;
    s32 second_x;
    s32 second_y;
    u8 *record;
    Fields *fields;
    Fields *fields2;
    u8 *value;

    record = buffer;
    values = *(Bytes4 *)D_800200A0;
    value_index = 0;
    first_x = 5;
    first_y = first_x;
    kind = 0x48;
    address = 0x104058;
    second_x = 6;
    second_y = second_x;
    do {
        fields = (Fields *)(record + 4);
        fields->x = first_x;
        fields->y = first_y;
        ((u8 *)fields)[-3] = kind;
        fields->address = address;
        value = &values.bytes[value_index];
        record[0] = *value;
        record += 12;
        fields2 = (Fields *)(record + 4);
        fields2->x = second_x;
        fields2->y = second_y;
        ((u8 *)fields2)[-3] = kind;
        fields2->address = address;
        record[0] = *value;
        record += 12;
        value_index++;
    } while (value_index < 4);
    record[-24] |= 0x80;
    return record;
}

// cc: ASPSX
s32 card_boot_build_resident_bit_mask(void) {
    s16 *entry;
    s32 index;
    s32 result_mask;
    s32 bit;

    result_mask = 0;
    index = 0;
    bit = 1;
    entry = D_80028010;
    do {
        if (test_resident_bitmap_bit(*entry) != 0) {
            result_mask += bit << index;
        }
        index += 1;
        entry += 1;
    } while (index < 8);
    return result_mask;
}

// cc: ASPSX
void card_boot_build_save_description(CardSaveImage *save, s32 index) {
    u8 number_buffer[16];
    s32 *text_fragments;
    char *output_text_target;
    char *suffix_text_target;
    char *append_target;
    s32 saved_index;
    s32 selected_text;
    s32 trailing_value;

    saved_index = index;
    output_text_target = save->title_and_reserved;
    text_fragments = D_80028294;
    strcpy(output_text_target, text_fragments[0]);
    format_fullwidth_decimal(saved_index + 1, number_buffer);
    strcat(output_text_target, number_buffer);
    strcat(output_text_target, text_fragments[3]);
    strcat(output_text_target, GAME_STATE->player_name);
    strcat(output_text_target, text_fragments[3]);

    append_target = output_text_target;
    if (GAME_STATE->dungeon_save_marker != 0) {
        selected_text = text_fragments[1];
    } else {
        selected_text = text_fragments[2];
    }
    strcat(append_target, selected_text);

    suffix_text_target = save->title_and_reserved;
    strcat(suffix_text_target, D_800282A0);
    trailing_value = GAME_STATE->tower_entry_count;
    format_fullwidth_decimal(trailing_value, number_buffer);
    strcat(suffix_text_target, number_buffer);
}

// cc: ASPSX
void *card_boot_build_shaded_panel_packets(CardShadedPanelPackets *packets, u32 x, u32 y) {
    s32 packet_index;
    u8 *table_entry;
    CardShadedPanelQuad *quad;
    u8 *packet = (u8 *)packets;
    CardPanelBoundary *end;
    s8 opcode;
    s32 main_color;
    s32 dark_color;
    s32 half_x;
    u8 *packet_tags;

    packets->begin.opcode = 0x81;
    packets->begin.command_value = 0x20;
    packets->begin.end = 0;
    packet += sizeof(packets->begin);
    packet_index = 0;
    opcode = 0x38;
    main_color = 0x9CBCBC;
    dark_color = 0x8C9C9C;
    half_x = (s32) ((x >> 0x1F) + x) >> 1;
    x = (s32) ((y >> 0x1F) + y) >> 1;
    packet_tags = D_80027FD0;
    do {
        quad = (CardShadedPanelQuad *)packet;
        table_entry = (u8 *) (packet_index + (long)packet_tags);
        packet_index += 1;
        quad->opcode = opcode;
        quad->color0 = main_color;
        quad->color1 = main_color;
        quad->color2 = main_color;
        quad->color3 = dark_color;
        quad->half_width = half_x;
        quad->half_height = x;
        *packet = *table_entry;
        packet += sizeof(*quad);
    } while (packet_index < 4);
    end = (CardPanelBoundary *)packet;
    end->opcode = 0x81;
    end->command_value = 0x20;
    end->end = 1;
    end->id = 0x80;
    return end + 1;
}

// cc: ASPSX
void card_boot_clear_slot_words(CardSlotDetails *object) {
    s32 slot_index;

    for (slot_index = 0; slot_index < 3; slot_index++) {
        noop_release_notification(object->text_nodes[slot_index]->payload.word);
        object->text_nodes[slot_index]->payload.word = 0;
    }

    slot_index = 0;
    for (; slot_index < 4; slot_index++) {
        object->text_nodes[3 + slot_index]->payload.word = 0;
    }

    slot_index = 0;
    for (; slot_index < 0xA; slot_index++) {
        object->icon_nodes[slot_index]->payload.word = 0;
    }
}

// cc: ASPSX
void card_boot_clear_ten_display_slots(CardSlotWindow *object) {
    s32 slot;
    for (slot = 0; slot < 10; slot++) {
        object->pointers[slot]->draw_commands = 0;
    }
}

// cc: ASPSX
void card_boot_close_events_and_resume_timer(void) {
    animation_tick_scale = 2;
    card_boot_close_events();
    open_timer_2_update_event();
    if (runtime_dispatch_state.mode == 1) {
        SD_Call(0x200);
    } else {
        scene_music_hold = 0;
    }
    runtime_dispatch_state.flags0F &= 0x7F;
}

// cc: ASPSX
void card_boot_confirm_selected_slot_deletion(CardSlotMenuState *menu) {
    ObjectNodeHeader *object = NODE_HEADER(menu);
    s32 table_index = menu->selected_slot;

    if (card_save_slot_metadata[table_index].words[0] != 0) {
        s32 *state_data = &D_80025788;
        s32 *update_data = &menu->dialog_response;
        menu->saved_callback = state_data;
        card_boot_show_delete_confirmation(object, update_data);
        NODE_HEADER(menu)->update_callback = card_boot_poll_status_and_dismiss_dialog;
    } else {
        menu->saved_callback = card_boot_handle_slot_selection_input;
        card_boot_show_no_saved_game_notice(object);
        NODE_HEADER(menu)->update_callback = card_boot_poll_status_and_dismiss_dialog;
    }

}

// cc: ASPSX
ObjectNodeHeader *card_boot_create_choice_panel(ObjectNodeHeader *owner, s32 stored_value)
{
    ObjectNodeHeader *object;
    void *data;

    object = D_8002B850;
    data = NODE_BODY(object);
    if (find_active_list_node(object) == 0) {
        object = initialize_scene_object_in_buffer(0, object, 0x45);
        register_node(object, card_boot_render_panel_hierarchy);
    } else {
        card_boot_mark_object_complete(object);
        object->flags &= 0x7FFF;
        bzero(data, 0xF0);
    }
    init_card_choice_nodes(data, 4);
    object->sprite = (u8 *)data + 0x50;
    *(void **)((u8 *)data + 0x5C) = card_boot_link_choice_panel_nodes((u8 *)data + 0x60);
    *(s32 *)((u8 *)data + 0x24) = stored_value;
    card_boot_initialize_paired_choice_panel(data, owner);
    object->update_callback = advance_card_boot_stream_pair;
    return object;
}

// cc: ASPSX
ObjectNodeHeader *card_boot_create_command_panel(ObjectNodeHeader *owner)
{
    ObjectNodeHeader *object;
    CardCommandPanelState *state;
    void *body;

    object = card_command_panel_object;
    state = NODE_BODY(object);
    if (find_active_list_node(object) == 0) {
        object = initialize_scene_object_in_buffer(0, object, 0x112);
        register_node(object, card_boot_render_panel_hierarchy);
    } else {
        card_boot_destroy_command_panel(object);
        object->flags &= 0x7FFF;
        bzero(state, 0x428);
    }

    init_card_continue_nodes(state, 0x12);
    object->sprite = state->sprite;
    state->chain = card_boot_link_command_panel_nodes(state->nodes);
    card_boot_init_command_panel(state, owner);
    object->update_callback = card_boot_animate_command_panel_selection;
    body = state;
    card_boot_animate_command_panel_selection(body);
    return object;
}

// cc: ASPSX
void card_boot_create_menu_child_panels(CardChooserBody *chooser) {
    ObjectNodeHeader *owner;

    owner = NODE_HEADER(chooser);
    chooser->backdrop = create_menu_backdrop(owner, &chooser->selected_channel);
    chooser->choices = card_boot_create_choice_panel(owner, chooser->selected_channel);
    card_boot_toggle_channel();
    NODE_HEADER(chooser)->update_callback = &card_boot_update_card_chooser_input;
}

// cc: ASPSX
ObjectNodeHeader *card_boot_create_or_reset_file_list_panel(ObjectNodeHeader *parent, s32 context, s32 mode)
{
    ObjectNodeHeader *base;
    CardFileListPanel *work;

    base = card_rotated_grid_object;
    work = NODE_BODY(card_rotated_grid_object);
    if (find_active_list_node(base) == 0) {
        base = initialize_scene_object_in_buffer(0, base, 0x394);
        register_node(base, card_boot_render_panel_hierarchy);
    } else {
        func_80024EEC(base);
        base->flags &= 0x7FFF;
        bzero(work, 0xE30);
    }

    work->selected_slot = context;
    work->mode = mode;
    init_card_file_list_nodes(work, 0x15);
    base->sprite = &work->list_heading;
    work->list_heading.next = link_file_list_node_pointers(work->pointers);
    init_card_file_list_panel(work, parent);
    base->update_callback = 0;
    return base;
}

// cc: ASPSX
ObjectNodeHeader *card_boot_create_or_reset_message_dialog(ObjectNodeHeader *value_14, s32 entry_index, s32 value_0c, s32 *result) {
    ObjectNodeHeader *base;
    CardMessageDialogBody *context;

    base = D_800287E8;
    context = NODE_BODY(base);
    if (find_active_list_node(base) == 0) {
        base = initialize_scene_object_in_buffer(0, base, 0x27A);
        register_node(base, card_boot_render_panel_hierarchy);
    } else {
        card_boot_close_message_dialog(context->mode != 2);
        base->flags &= 0x7FFF;
        bzero(context, 0x9C8);
    }
    card_boot_initialize_dialog_draw_nodes(context, 7);
    base->sprite = context->display_data;
    context->chain = card_boot_link_message_display_entries(context->entries);
    card_boot_initialize_message_dialog_layout(context, value_14, entry_index, value_0c, result);
    set_handler(base);
    return base;
}

// cc: ASPSX
void *card_boot_create_save_slot_menu(ObjectNodeHeader *init_value, s32 state_value)
{
    ObjectNodeHeader *object;
    CardSaveMenuBody *state;

    object = allocate_flagged_object_node(0);
    if (object != NULL) {
        state = NODE_BODY(object);
        state->mode = state_value;
        card_boot_initialize_save_menu_request(state, init_value);
        card_boot_erase_temporary_file();
        card_boot_refresh_directory_summary();
        state->backdrop = create_menu_backdrop(object, 0);
        state->surface = card_boot_create_or_reset_file_list_panel(object, state->selection, 3);
        state->heading = create_save_heading(object);
        state->state = 0;
        object->update_callback = create_next_save_slot_window;
    }
    return object;
}

// cc: ASPSX
void *card_boot_create_slot_selection_menu(ObjectNodeHeader *init_value, s32 unused) {
    CardSlotMenuState *state;
    ObjectNodeHeader *object;

    object = initialize_scene_object_in_buffer(0, (&D_8002B7E0), 0x1C);
    state = NODE_BODY(object);
    card_boot_initialize_slot_menu_request(state, init_value);
    card_boot_erase_temporary_file();
    card_boot_refresh_directory_summary();
    state->slot_focus = 1;
    state->backdrop = create_menu_backdrop(object, ((void *)object) + 0x68);
    state->command_panel = card_boot_create_command_panel(object);
    state->slot_details = card_boot_create_or_reset_file_list_panel(object, state->selected_slot, 0);
    state->mode = 0;
    object->update_callback = &create_next_card_slot_window;
    return object;
}

// cc: ASPSX
void card_boot_destroy_card_chooser(Struct80014C90 *entry) {
    Struct80014C90 *entry_data = (Struct80014C90 *)((s8 *)entry + 0x20);

    set_object_cleanup_flag(entry_data->mode);
    card_boot_mark_object_complete((struct ObjectNodeHeader *)entry_data->unk24);
    if (entry->mode == 2) {
        configure_shared_fade_primitive();
    }
    entry->header.flags |= 0x8000;
    D_800814A0 |= OBJECT_REMOVE_PENDING;
}

// cc: ASPSX
void card_boot_destroy_command_panel(ObjectNodeHeader *record) {
    void *record_data;

    if (record != 0) {
        record_data = record + 1;
        card_boot_release_command_panel_text(record_data);
        *(u16 *) ((s8 *) record_data - 2) = *(u16 *) ((s8 *) record_data - 2) | NODE_REMOVE;
        object_flag_block.flags = object_flag_block.flags | OBJECT_REMOVE_PENDING;
    }
}

// cc: ASPSX
void card_boot_destroy_slot_selection_menu(ObjectNodeHeader *object)
{
    s32 handle;
    s32 handle_count;
    void *handle_cursor;

    handle_cursor = (u8 *)object + 0x20;
    if (object != 0) {
        handle_count = 0;
        set_object_cleanup_flag(*(unsigned short **)((u8 *)object + 0x20));
        card_boot_destroy_command_panel(*(s32 *)((u8 *)handle_cursor + 0x18));
        func_80024EEC(*(s32 *)((u8 *)handle_cursor + 0x1C));
        do {
            handle = *(s32 *)((u8 *)handle_cursor + 4);
            handle_cursor = (u8 *)handle_cursor + 4;
            handle_count += 1;
            func_80024184(handle);
        } while (handle_count < 5);
        object->flags |= 0x8000;
        D_800814A0 |= OBJECT_REMOVE_PENDING;
    }
}

// cc: ASPSX
void card_boot_dispatch_selected_menu_action(CardSlotMenuState *object)
{
    CallbackTable callbacks;

    callbacks = card_boot_menu_actions;
    callbacks.cb[object->selected_command](object);
}

// cc: ASPSX
void card_boot_enter_copying_progress(CardSlotMenuState *object_data) {
    object_data->countdown = 1;
    card_boot_show_copying_progress(NODE_HEADER(object_data), &object_data->progress_dialog_active);
    object_data->progress_dialog_active = 1;
    NODE_HEADER(object_data)->update_callback = &card_boot_wait_before_copying_slot;
}

// cc: ASPSX
void card_boot_enter_insufficient_space_advice(CardSaveMenuBody *record_part) {
    record_part->saved_callback = card_boot_update_save_slot_menu_input;
    card_boot_show_no_space_overwrite_notice(NODE_HEADER(record_part));
    NODE_HEADER(record_part)->update_callback = &D_800261F0;
}

// cc: ASPSX
void card_boot_enter_overwrite_confirmation(CardSaveMenuBody *menu) {
    menu->saved_callback = &card_boot_handle_overwrite_answer;
    card_boot_show_overwrite_confirmation(NODE_HEADER(menu), &menu->overwrite_answer);
    NODE_HEADER(menu)->update_callback = &D_800261F0;
}

// cc: ASPSX
void card_boot_enter_slot_selection_input(CardSlotMenuState *record_data) {
    card_boot_refresh_five_slot_selection(record_data);
    card_boot_recheck_selected_channel();
    (NODE_HEADER(record_data))->update_callback = card_boot_handle_slot_selection_input;
}

// cc: ASPSX
void card_boot_format_card_with_retry(CardFormatOperationBody *state) {
    s32 retry_status;
    s32 status;
    s32 retry_count;
    ObjectNodeHeader *context;

    retry_count = 0;
    retry_status = 5;
    do {
        status = card_boot_format_card_and_wait(state->selected_channel);
        if (status != retry_status) {
            break;
        }
    } while (retry_count++ < 6);

    state->wait_notice_state = 0;
    card_boot_recheck_selected_channel();
    if (status == 1) {
        context = NODE_HEADER(state);
        state->resume_input = card_boot_update_card_chooser_input;
        card_boot_show_format_success_notice(context);
        NODE_HEADER(state)->update_callback = D_800274D8;
    } else if (status == 4) {
        context = NODE_HEADER(state);
        state->resume_input = card_boot_update_card_chooser_input;
        card_boot_show_no_memory_card_notice(context);
        NODE_HEADER(state)->update_callback = card_boot_restore_chooser_mode;
    } else {
        context = NODE_HEADER(state);
        state->resume_input = card_boot_update_card_chooser_input;
        card_boot_show_format_failure_notice(context);
        NODE_HEADER(state)->update_callback = D_800274D8;
    }
}

// cc: ASPSX
void card_boot_format_command_panel_labels(CardCommandPanelBody *panel) {
    u8 **tableEntry;
    u8 *entry_text;
    u8 *tableValue;
    s32 entriesProcessed;

    entriesProcessed = 0;
    tableEntry = D_800282BC;
    do {
        tableValue = *tableEntry;
        tableEntry += 1;
        entry_text = panel->label_text[entriesProcessed];
        entriesProcessed += 1;
        decode_fullwidth_text(entry_text, tableValue, 1);
    } while (entriesProcessed < 3);
}

// cc: ASPSX
void card_boot_format_default_empty_slot_guidance(CardSlotDetails *context) {
    s32 entry_index;
    s16 x;
    s16 y;
    s32 buffer_offset;
    void *buffer;
    CardDetailDisplayNode *entry;
    MenuDisplayBlock *position;
    void *entry_cursor;

    decode_fullwidth_text(context->text_buffers[0], card_empty_slot_guidance_lines[0], 1);
    decode_fullwidth_text(context->text_buffers[1], card_empty_slot_guidance_lines[1], 1);
    entry_index = 0;
    x = 0xA9;
    y = 0x110;
    buffer_offset = 0x84;
    entry_cursor = context;
    do {
        buffer = (u8 *)context + buffer_offset;
        entry = ((CardSlotDetails *)entry_cursor)->text_nodes[0];
        buffer_offset += 0x180;
        position = entry->block;
        entry_cursor = (u8 *)entry_cursor + 4;
        entry->payload.data = buffer;
        position->fields.x = x;
        entry_index += 1;
        entry->block->fields.y = y;
        y += 0x10;
    } while (entry_index < 2);
}

// cc: ASPSX
void card_boot_format_empty_slot_guidance(CardSlotDetails *context)
{
    u8 text_buf[0x40];
    u8 number_buf[0x10];
    s32 mode_one;
    s32 state;
    s32 below_three;
    s32 selection;
    s32 node_count;
    void *first_buffer;
    void *text_buffer;
    s32 text;

    selection = context->mode;
    mode_one = selection == 1;
    state = card_boot_get_remaining_block_summary();
    if (mode_one != 0 && card_boot_count_cached_slots() == 0) {
        decode_fullwidth_text(context->text_buffers[0], card_empty_slot_guidance_lines[0], 1);
        text_buffer = context->text_buffers[1];
        text = (s32)card_empty_slot_guidance_lines[1];
        decode_fullwidth_text(text_buffer, (void *)text, 1);
        node_count = 2;
    } else {
        below_three = state < 3;
        first_buffer = context->text_buffers[0];
        if (below_three != 0) {
            void **table;
            void *message_buffer;
            s32 selected_entry;

            decode_fullwidth_text(first_buffer, D_800283C4, 1);
            message_buffer = context->text_buffers[1];
            table = D_800283B8;
            selected_entry = mode_one << 2;
            decode_fullwidth_text(message_buffer, *(void **)((u8 *)table + selected_entry), 1);
            decode_fullwidth_text(context->text_buffers[2], table[2], 1);
            node_count = 3;
        } else {
            {
                void **table;
                s32 selected_entry;

                table = D_800283F4;
                selected_entry = mode_one << 2;
                decode_fullwidth_text(first_buffer, *(void **)((u8 *)table + selected_entry), 1);
            }
            format_fullwidth_decimal(state / 3, number_buf);
            strcpy(text_buf, number_buf);
            strcat(text_buf, D_800283FC);
            text_buffer = context->text_buffers[1];
            text = (s32)text_buf;
            decode_fullwidth_text(text_buffer, (void *)text, 1);
            node_count = 2;
        }
    }
    {
        register s32 buffer_offset;
        register s16 node_value;
        s32 node_kind;

        text = 0;
        if (node_count != 0) {
            node_kind = 0xA9;
            node_value = 0x110;
            buffer_offset = 0x84;
            do {
                CardDetailDisplayNode *node;

                node = context->text_nodes[text];
                node->payload.data = (u8 *)context + buffer_offset;
                node->block->fields.x = node_kind;
                node->block->fields.y = node_value;
                buffer_offset += 0x180;
                text += 1;
                node_value += 0x10;
            } while (text < node_count);
        }
    }
}

// cc: ASPSX
void card_boot_format_occupied_slot_window(CardSlotWindow *slot_owner) {
    s32 data_buffer[2];
    CardMenuDisplayNode *slot;

    slot = (CardMenuDisplayNode *)slot_owner->pointers[5];
    slot->block->fields.x = 0x70;
    slot->block->fields.y = 0x10;
    slot->payload.data = &D_80078FD0;

    slot = (CardMenuDisplayNode *)slot_owner->pointers[1];
    slot->payload.data = decode_fullwidth_text(slot_owner->title_glyphs, card_slot_payload + (slot_owner->slot_index << 7), 1);
    slot->block->fields.x = 0xF0;
    slot->block->fields.y = 0x91;

    slot = (CardMenuDisplayNode *)slot_owner->pointers[4];
    func_8004E5A0((void *) *(s32 *) (card_slot_payload + (slot_owner->slot_index << 7) + 0x20), 4, data_buffer);
    remap_flagged_string_bytes(data_buffer);
    slot->payload.data = build_positioned_text_glyphs(slot_owner->value_glyphs, data_buffer, 1);
    slot->block->fields.x = 0x147;
    slot->block->fields.y = 0x91;

    slot = (CardMenuDisplayNode *)slot_owner->pointers[7];
    slot->payload.data = slot_owner->wide_panel;
    slot->block->fields.x = 0xAE;
    slot->block->fields.y = 0x18;
}

// cc: ASPSX
void card_boot_format_saved_slot_details(CardSlotDetails *record) {
    char textBuffer[256];
    char numberBuffer[16];
    s32 coordinate;
    s32 *tableCursor;
    s32 totalMinutes;
    s32 hours;
    s32 elapsedSeconds;
    s32 value;
    u32 displayValue;
    u32 boundedValue;
    u32 one;
    s32 width;
    s32 scaledTime;
    CardSaveSlot *recordBase;
    char *slot_titles;
    CardSaveSlot *loop_base;
    u8 *asset0;
    u8 *asset1;
    u8 *asset2;
    u8 *asset3;
    u8 *asset4;
    u8 *asset5;
    u8 *asset6;
    CardSlotNumberText *number_text;
    CardDetailDisplayNode *assetSlot;
    CardSaveSlot *recordData;
    s32 *global_table;

    assetSlot = record->text_nodes[0];
    format_fullwidth_decimal(record->selected_slot + 1, (u8 *)textBuffer);
    strcat(textBuffer, card_slot_name_label_message);
    slot_titles = (char *)card_slot_payload;
    strcat(textBuffer, (record->selected_slot << 7) + slot_titles);
    asset0 = record->text_buffers[0];
    decode_fullwidth_text(asset0, (u8 *)textBuffer, 1);
    assetSlot->payload.data = asset0;
    assetSlot->block->fields.x = 0xA8;
    assetSlot->block->fields.y = 0x110;
    assetSlot = record->text_nodes[1];
    strcpy(textBuffer, D_800282E8);
    asset1 = record->text_buffers[1];
    decode_fullwidth_text(asset1, (u8 *)textBuffer, 1);
    assetSlot->payload.data = asset1;
    assetSlot->block->fields.x = 0xA0;
    assetSlot->block->fields.y = 0x110;
    recordBase = (CardSaveSlot *)(slot_titles - 0xC);
    if (recordBase[record->selected_slot].halfwords[4] != 0) {
        number_text = &D_800283A8;
        assetSlot = record->text_nodes[2];
        strcpy(textBuffer, number_text->prefix);
        format_fullwidth_decimal(recordBase[record->selected_slot].fields.unk_34, (u8 *)numberBuffer);
        strcat(textBuffer, numberBuffer);
        strcat(textBuffer, number_text->suffix);
        asset2 = record->text_buffers[2];
        decode_fullwidth_text(asset2, (u8 *)textBuffer, 1);
        assetSlot->payload.data = asset2;
        assetSlot->block->fields.x = 0xB8;
        assetSlot->block->fields.y = 0x140;
    }
    assetSlot = record->text_nodes[3];
    format_int_space_padded(recordBase[record->selected_slot].fields.unk_24, 0xA, textBuffer);
    remap_flagged_string_bytes((u8 *)textBuffer);
    asset3 = record->text_buffers[3];
    build_positioned_text_glyphs(asset3, (u8 *)textBuffer, 1);
    assetSlot->payload.data = asset3;
    assetSlot->block->fields.x = 0x148;
    assetSlot->block->fields.y = 0x110;
    recordData = recordBase + record->selected_slot;
    scaledTime = recordData->fields.play_frames / 60;
    elapsedSeconds = scaledTime;
    assetSlot = record->text_nodes[4];
    hours = elapsedSeconds / 3600;
    value = 0x3E7;
    if (hours < 0x3E8) {
        value = hours;
    }
    format_int_space_padded(value, 3, textBuffer);
    strcat(textBuffer, D_800200A4);
    totalMinutes = elapsedSeconds / 60;
    format_int_zero_padded(totalMinutes - (hours * 0x3C), 2, numberBuffer);
    strcat(textBuffer, numberBuffer);
    strcat(textBuffer, D_800200A4);
    format_int_zero_padded(elapsedSeconds - (totalMinutes * 0x3C), 2, numberBuffer);
    strcat(textBuffer, numberBuffer);
    remap_flagged_string_bytes((u8 *)textBuffer);
    asset4 = record->text_buffers[4];
    build_positioned_text_glyphs(asset4, (u8 *)textBuffer, 1);
    assetSlot->payload.data = asset4;
    assetSlot->block->fields.x = 0x150;
    assetSlot->block->fields.y = 0x120;
    displayValue = (u32)recordBase[record->selected_slot].fields.unk_2C;
    assetSlot = record->text_nodes[5];
    boundedValue = 0x3E7;
    if (displayValue < 0x3E8U) {
        boundedValue = displayValue;
    }
    format_int_space_padded((s32) boundedValue, 3, textBuffer);
    remap_flagged_string_bytes((u8 *)textBuffer);
    asset5 = record->text_buffers[5];
    build_positioned_text_glyphs(asset5, (u8 *)textBuffer, 1);
    assetSlot->payload.data = asset5;
    assetSlot->block->fields.x = 0x100;
    assetSlot->block->fields.y = 0x120;
    assetSlot = record->text_nodes[6];
    format_int_space_padded(recordBase[record->selected_slot].words[10], 2, textBuffer);
    remap_flagged_string_bytes((u8 *)textBuffer);
    asset6 = record->text_buffers[6];
    build_positioned_text_glyphs(asset6, (u8 *)textBuffer, 1);
    value = 0;
    loop_base = recordBase;
    global_table = D_80027FD4;
    one = 1;
    width = 0xB0;
    coordinate = 0x34;
    tableCursor = global_table;
    assetSlot->payload.data = asset6;
    assetSlot->block->fields.x = 0x188;
    assetSlot->block->fields.y = 0x130;
    do {
        assetSlot = record->icon_nodes[value];
        recordData = (CardSaveSlot *)((record->selected_slot * sizeof(*recordData)) + (u32)loop_base);
        if (recordData->fields.icon_flags & (one << value)) {
            displayValue = *tableCursor;
        } else {
            displayValue = global_table[8];
        }
        tableCursor += 1;
        value += 1;
        assetSlot->payload.word = (s32) displayValue;
        assetSlot->block->fields.x = coordinate;
        assetSlot->block->fields.y = width;
        coordinate += 0x10;
    } while (value < 8);
}

// cc: ASPSX
void card_boot_handle_format_answer(CardFormatOperationBody *state) {
    void (*handler)(CardChooserBody *);

    if (state->format_answer != 0) {
        handler = card_boot_update_card_chooser_input;
    } else {
        state->format_countdown = 1;
        card_boot_show_formatting_progress(NODE_HEADER(state), &state->wait_notice_state);
        state->wait_notice_state = 1;
        handler = card_boot_wait_before_formatting_card;
    }
    NODE_HEADER(state)->update_callback = handler;
}

// cc: ASPSX
void card_boot_handle_message_dialog_input(CardMessageDialogBody *menu)
{
    s32 direction;
    s32 held_buttons;
    s32 pressed_buttons;
    s32 repeat_delay;
    s32 right_pressed;
    s32 next_delay;
    s32 *input;

    input = ((s32 *)(&g_game_work));
    direction = 0;
    held_buttons = input[2];
    if (held_buttons == 0) {
        return;
    }
    pressed_buttons = input[4];
    if (pressed_buttons & 0x20) {
        s32 *exit_status;

        SD_Call(AUDIO_CANCEL);
        card_boot_close_message_dialog(1);
        exit_status = menu->result;
        if (exit_status != 0) {
            *exit_status = 1;
        }
    } else if (pressed_buttons & 0x40) {
        s32 *exit_status;
        s32 *updated_status;
        s32 exit_result;

        SD_Call(AUDIO_ACCEPT);
        exit_status = menu->result;
        if (exit_status != 0) {
            exit_result = card_boot_close_message_dialog(1);
            updated_status = menu->result;
            *updated_status = exit_result;
        } else {
            card_boot_close_message_dialog(1);
        }
    } else if ((held_buttons & 0xA000) != 0 && (pressed_buttons & 0xA000) != 0) {
        menu->repeat_delay = 0;
        pressed_buttons = input[4];
        if (pressed_buttons & 0x8000) {
            direction = -1;
        } else {
            if (pressed_buttons & 0x2000) {
                direction = 1;
            }
        }
    } else if (held_buttons & 0xA000) {
        repeat_delay = menu->repeat_delay;
        if (repeat_delay >= 3) {
            if (held_buttons & 0x8000) {
                direction = -1;
            } else if (held_buttons & 0x2000) {
                direction = 1;
            }
        } else {
            next_delay = repeat_delay + 1;
            menu->repeat_delay = next_delay;
        }
    }

    if (direction != 0) {
        s32 new_selection;

        new_selection = advance_index_with_directional_clamp(
            menu->selected_choice,
            direction,
            card_menu_entry_values[menu->entry_index].choice_count);
        if (new_selection != menu->selected_choice) {
            menu->selected_choice = new_selection;
            SD_Call(AUDIO_CURSOR_MOVE);
        }
        card_boot_update_message_choice_highlight(menu);
    }
}

// cc: ASPSX
void card_boot_handle_overwrite_answer(CardSaveMenuBody *menu) {
    if (menu->overwrite_answer != 0) {
        NODE_HEADER(menu)->update_callback = card_boot_update_save_slot_menu_input;
        return;
    }
    func_800263C0(menu);
}

// cc: ASPSX
void card_boot_handle_slot_selection_input(CardSlotMenuState *object)
{
    s32 held_buttons;
    s32 pressed_buttons;
    s32 repeat_buttons;
    s32 selection_step;
    s32 repeat_ticks;
    s32 needs_refresh;
    s32 update_status;

    held_buttons = g_game_work.buttons;
    selection_step = 0;
    needs_refresh = selection_step;
    if (held_buttons != 0) {
        pressed_buttons = (g_game_work.pressed_buttons);
        if (pressed_buttons & 0x20) {
            SD_Call(AUDIO_CANCEL);
            card_boot_destroy_slot_selection_menu(NODE_HEADER(object));
            init_card_boot_request_object(object->request, 0);
            return;
        }
        if (pressed_buttons & 0x40) {
            SD_Call(AUDIO_MENU_CONFIRM);
            if (object->slot_focus == 0) {
                set_record_pair_to_one(object);
                needs_refresh = 1;
            } else {
                card_boot_dispatch_selected_menu_action(object);
            }
        } else if (held_buttons & 0x5000) {
            if (pressed_buttons & 0x5000) {
                object->repeat_ticks = 0;
                pressed_buttons = (g_game_work.pressed_buttons);
                if (pressed_buttons & 0x1000) {
                    selection_step = -1;
                } else if (pressed_buttons & 0x4000) {
                    selection_step = 1;
                }
            } else {
                repeat_ticks = object->repeat_ticks;
                if (repeat_ticks >= 13) {
                    object->repeat_ticks = repeat_ticks - 4;
                    repeat_buttons = g_game_work.buttons;
                    if (repeat_buttons & 0x1000) {
                        selection_step = -1;
                    } else if (repeat_buttons & 0x4000) {
                        selection_step = 1;
                    }
                } else {
                    object->repeat_ticks = repeat_ticks + 1;
                }
            }
        } else if (held_buttons & 0xA000) {
            if (held_buttons & 0x2000) {
                object->slot_focus = 1;
            } else {
                object->slot_focus = 0;
            }
            needs_refresh = 1;
        }

        if (selection_step != 0) {
            SD_Call(AUDIO_CURSOR_MOVE);
            if (object->slot_focus == 1) {
                object->selected_slot =
                    advance_index_with_single_wrap(object->selected_slot, selection_step, 5);
            } else {
                object->selected_command =
                    advance_index_with_single_wrap(object->selected_command, selection_step, 3);
            }
            card_boot_refresh_five_slot_selection(object);
        }
    }

    update_status = card_boot_debounce_card_status_events();
    no_op_card_stub();
    if (update_status != 0) {
        if (update_status != 1) {
            card_boot_destroy_slot_selection_menu(NODE_HEADER(object));
            init_card_boot_request_object(object->request, 0);
        }
    }

    if (needs_refresh != 0) {
        card_boot_refresh_five_slot_selection(object);
    }
    return;
}

// cc: ASPSX
void card_boot_init_channel_record(CardChooserBody *record, ObjectNodeHeader *request, s32 value_00) {
    record->request = request;
    record->mode = value_00;
    record->selected_channel = card_boot_has_selected_channel();
}

// cc: ASPSX
void card_boot_init_command_panel(void *record, ObjectNodeHeader *owner) {
    CardCommandPanelBody *panel = record;

    card_dev_store_word(&panel->owner, owner);
    func_80023730(&panel->display, &panel->display_block, &panel->display_vector);
    card_boot_layout_command_panel(panel);
}

// cc: ASPSX
void card_boot_init_dialog_packets(CardMessageDialogBody *record) {
    card_boot_build_paired_dialog_packets(record->window_packets, record);
    card_boot_center_message_dialog_display(record);
}

// cc: ASPSX
void card_boot_initialize_message_dialog_layout(CardMessageDialogBody *record, ObjectNodeHeader *value_14, s32 entry_index, s32 value_0c, s32 *result) {
    card_boot_bind_message_dialog_record(record, value_14, entry_index, value_0c, result);
    card_boot_initialize_message_render_templates(record->display_data, &record->frame_block, &record->frame_vector);
    card_boot_init_dialog_packets(record);
}

// cc: ASPSX
void card_boot_initialize_paired_choice_layout(CardChoiceOwner *state) {
    card_boot_layout_left_right_labels(state);
    position_paired_choice_items(state);
    card_boot_set_paired_choice_animations(state, D_8002807C, D_80028084);
    card_boot_refresh_paired_choice_labels(state);
}

// cc: ASPSX
void card_boot_initialize_paired_choice_panel(CardChoiceOwner *record, struct ObjectNodeHeader *owner) {
    record->owner = owner;
    init_card_choice_templates(&record->display, &record->display_block, &record->display_vector);
    card_boot_initialize_paired_choice_layout(record);
}

// cc: ASPSX
void card_boot_initialize_save_heading_layout(CardHeadingDrawState *object_arg) {
    CardSaveHeadingDisplayPrefix *object = (CardSaveHeadingDisplayPrefix *)object_arg;

    format_save_heading_text(object);
    func_80027080(object->value_text, 0x36, 0x10);
    card_boot_bind_save_heading(object);
    object->heading->block->fields.x = 0x8E;
    object->heading->block->fields.y = 0x82;
    object->left->block->fields.x = 9;
    object->left->block->fields.y = 0xA;
    object->right->block->fields.x = 0x42;
    object->right->block->fields.y = 0xA;
    object->value->block->fields.x = 0x24;
    object->value->block->fields.y = 0xA;
}

// cc: ASPSX
void card_boot_initialize_slot_window_frame(CardDisplayNode *entity, CardDisplayBlock *primary, DisplayPositionWords *secondary, s32 slot_index) {
    CardDisplayBlock *primary_template = &display_block_defaults;
    DisplayPositionWords *secondary_template = &display_vector_defaults;
    s32 *secondary_head;

    primary->words[0] = primary_template->words[0];
    secondary_head = &secondary_template->unk0;
    primary->words[1] = primary_template->words[1];
    primary->words[2] = primary_template->words[2];
    primary->words[3] = primary_template->words[3];

    secondary->unk0 = *secondary_head;
    secondary->unk4 = secondary_template->unk4;
    secondary->unk8 = secondary_template->unk8;

    entity->block = primary;
    entity->vector = secondary;
    entity->draw_commands = 0;

    entity->block->fields.x = -0xA0;
    entity->block->fields.y = (slot_index * 0x18) - 0x78;
    entity->block->fields.depth = 0x200;
    entity->block->fields.mode = 4;
}

// cc: ASPSX
void card_boot_layout_alternate_slot_window(CardSlotWindow *context) {
    CardMenuDisplayNode *target;

    target = (CardMenuDisplayNode *)context->pointers[6];
    target->block->fields.x = 0xFA;
    target->block->fields.y = 0x10;
    target->payload.data = &D_80027F7C;

    target = (CardMenuDisplayNode *)context->pointers[3];
    target->payload.data = decode_fullwidth_text(context->alternate_glyphs, (u8 *)&D_800282B0, 1);
    target->block->fields.x = 0x178;
    target->block->fields.y = 0x90;

    target = (CardMenuDisplayNode *)context->pointers[8];
    target->payload.data = context->small_panel;
    target->block->fields.x = 0x10C;
    target->block->fields.y = 0x18;
}

// cc: ASPSX
void card_boot_layout_command_panel(CardCommandPanelBody *panel) {
    s32 lower_x;
    s32 left_x;
    s32 right_x;
    s32 middle_x;
    s32 row_y;
    s32 lower_y;
    s32 row_index;

    panel->animation_frames = 1;
    panel->animation_tick = 1;
    card_boot_format_command_panel_labels(panel);
    card_boot_set_centered_rectangle(panel->highlight_packets, 0x36, 0x10);
    card_boot_bind_command_panel_resources(panel);
    row_index = 0;
    lower_x = 0x8E;
    left_x = 9;
    right_x = 0x42;
    middle_x = 0x24;
    row_y = 0xA;
    lower_y = 0x82;
    panel->heading->block->fields.y = 0x1A;
    do {
        panel->labels[row_index]->block->fields.x = lower_x;
        panel->labels[row_index]->block->fields.y = lower_y;
        panel->left[row_index]->block->fields.x = left_x;
        panel->left[row_index]->block->fields.y = row_y;
        panel->right[row_index]->block->fields.x = right_x;
        panel->right[row_index]->block->fields.y = row_y;
        panel->highlight[row_index]->block->fields.x = middle_x;
        lower_y += 0x10;
        panel->highlight[row_index]->block->fields.y = row_y;
        row_y += 0x10;
        row_index += 1;
    } while (row_index < 3);
    card_boot_reset_command_panel_highlight(panel);
}

// cc: ASPSX
void card_boot_layout_five_entry_list(CardMessageDialogBody *context)
{
    s32 entry_index;
    MainEntry *entry;

    for (entry_index = 0; entry_index < 5; entry_index++) {
        entry = ((MainEntry **)((u8 *)context + 0x8CC))[entry_index];
        entry->position->x = 0x124 - (context->width / 2);
        entry->position->y = entry_index * 0x11 - (context->height / 2) + 0xFC;
        entry->value = decode_fullwidth_text(context->text_buffers[entry_index],
                                     card_menu_entry_values[context->entry_index].words[entry_index], 1);
    }
}

// cc: ASPSX
void card_boot_layout_left_right_labels(CardChoiceOwner *owner) {
    CardChoiceDisplayNode *left_entry;

    left_entry = owner->pointers[0];
    left_entry->block->fields.x = 0x40;
    left_entry->block->fields.y = 0x20;
    left_entry->payload.data = &D_80028418;
    left_entry = (owner->pointers[1]);
    left_entry->block->fields.x = 0xC0;
    left_entry->block->fields.y = 0x20;
    left_entry->payload.data = &D_80028430;
}

// cc: ASPSX
S_800491F4 *card_boot_link_choice_panel_nodes(S_800491F4 **nodes) {
    return build_reverse_indexed_chain(nodes, card_choice_chain_indices, 4);
}

// cc: ASPSX
S_800491F4 *card_boot_link_command_panel_nodes(S_800491F4 **input) {
    return build_reverse_indexed_chain(input, card_panel_chain_indices, 0x12);
}

// cc: ASPSX
void card_boot_mark_object_complete(ObjectNodeHeader *object) {
    u16 of = object->flags;
    int gf = object_flag_block.flags;
    object->flags = of | 0x8000;
    object_flag_block.flags = gf | 0x8000;
}

// cc: ASPSX
void card_boot_measure_five_line_message(CardMenuEntry *entry)
{
    u8 **strings;
    u8 *text;
    u8 *next_text;
    s32 longest;
    s32 last_nonempty;
    s32 length;
    s32 string_index;
    u8 character;

    longest = 0;
    last_nonempty = longest;
    string_index = longest;
    strings = entry->words;
    do {
        length = 0;
        text = *strings;
        goto check;
        do {
            length++;
            text = next_text;
            last_nonempty = string_index;
            if (longest < length) {
                longest = length;
            }
check:
            character = *text;
            next_text = text + 1;
        } while (character != 0);
        string_index++;
        strings++;
    } while (string_index < 5);
    entry->max_chars = longest;
    entry->line_count = last_nonempty + 1;
}

// cc: ASPSX
CardChooser *card_boot_open_request_at_screen_center(ObjectNodeHeader *request) {
    card_boot_stop_timer_and_init_server();
    g_game_work.view.projection_distance = 0x200;
    SetGeomScreen(0x200);
    SetGeomOffset(0xA0, 0x78);
    return init_card_boot_request_object(request, 0);
}

// cc: ASPSX
CardChooser *card_boot_open_request_mode_two(ObjectNodeHeader *request) {
    save_and_clear_actor_blind_flag();
    card_boot_stop_timer_and_init_server();
    return init_card_boot_request_object(request, 2);
}

// cc: ASPSX
CardChooser *card_boot_open_save_slot_selection(ObjectNodeHeader *request) {
    card_boot_stop_timer_and_init_server();
    return init_card_boot_request_object(request, 1);
}

// cc: ASPSX
void card_boot_open_selected_request_menu(CardChooserBody *record) {
    s32 mode;

    card_boot_destroy_card_chooser((CardChooser *)NODE_HEADER(record));
    mode = record->mode;
    if (mode == 0) {
        card_boot_create_slot_selection_menu(record->request, 0);
        return;
    } else {
        card_boot_create_save_slot_menu(record->request, mode);
    }
}

// cc: ASPSX
void card_boot_populate_slot_window_display(CardSlotWindow *window) {
    func_80023BE4(window->wide_panel, 0x80, 0x18);
    func_80023BE4(window->small_panel, 0x2A, 0x14);
    if (card_save_slot_metadata[window->slot_index].words[0] != 0) {
        card_boot_format_occupied_slot_window(window);
        if (card_save_slot_metadata[window->slot_index].halfwords[4] != 0) {
            card_boot_layout_alternate_slot_window(window);
            return;
        }
    } else {
        card_boot_layout_empty_slot_window(window);
    }
}

// cc: ASPSX
void card_boot_prepare_save_buffer(CardSaveImage *save, s32 config, s32 mode) {
    GameState *gs = GAME_STATE;
    s16 is_mode_two;

    save->prefix = D_80028064;
    is_mode_two = (mode == 2);
    gs->dungeon_save_marker = is_mode_two;
    gs->resume_in_dungeon = is_mode_two;
    gs->saved_money = gs->town_money;
    gs->saved_flag_mask = card_boot_build_resident_bit_mask();
    gs->saved_building_total = card_boot_sum_slot_lookup_values();
    card_boot_build_save_description(save, config);
    card_boot_store_save_icon_clut_and_frames(save, config);
}

// cc: ASPSX
void card_boot_refresh_copy_slot_markers(CardSlotMenuState *menu)
{
    s32 index;

    for (index = 0; index < 5; index++) {
        if (index == menu->copy_source_slot) {
            card_boot_set_copy_source_marker(menu->slots[index], 1);
        } else if (index == menu->selected_slot) {
            card_boot_set_slot_selection_marker(menu->slots[index], 1);
        } else {
            card_boot_clear_slot_selection_marker(menu->slots[index]);
        }
    }

    card_boot_set_slot_details_selection(
        menu->slot_details,
        menu->selected_slot,
        menu->selected_command
        );
}

// cc: ASPSX
void card_boot_refresh_five_slot_selection(CardSlotMenuState *state) {
    s32 highlight;
    s32 i;

    if (state->slot_focus == 1) {
        highlight = 1;
    } else {
        card_boot_begin_selected_value_transition(state->command_panel, state->selected_command);
        highlight = 0;
    }
    for (i = 0; i < 5; i++) {
        if (i == state->selected_slot) {
            card_boot_set_slot_selection_marker(state->slots[i], highlight);
        } else {
            card_boot_clear_slot_selection_marker(state->slots[i]);
        }
    }
    card_boot_set_slot_details_selection(state->slot_details, state->selected_slot, state->selected_command);
}

// cc: ASPSX
void card_boot_refresh_paired_choice_labels(CardChoiceOwner *state)
{
    s32 slot;
    u8 *id_table;
    s32 *value_table;

    slot = 0;
    id_table = D_80028068;
    value_table = D_8002806C;
    do {
        unsigned long id_address;
        unsigned long second_id_address;
        CardChoiceDisplayNode *first_link;
        CardChoiceDisplayNode *second_link;
        u8 id;
        u8 second_id;
        s32 table_offset;
        s32 second_table_offset;
        s32 *first_dest;
        s32 *second_dest;
        CardChoiceDisplayNode *entry;
        s32 first_value;
        s32 second_value;

        /* Retail adds the selected row offset to the table address before the slot. */
        table_offset = state->selection * 2;
        id_address = table_offset;
        id_address += (unsigned long)id_table;
        id_address += slot;
        id = *(u8 *)id_address;
        entry = state->pointers[id + 2];
        if (entry->payload.word != 0) {
            initialize_scaled_entry_cursor(&state->choice_cursors[id], D_80028074[slot], &entry->payload.word);
        }

        table_offset = state->selection * 2;
        first_link = state->pointers[slot];
        id_address = table_offset;
        id_address += (unsigned long)id_table;
        id_address += slot;
        id = *(u8 *)id_address;
        first_dest = &first_link->block->fields.unk_00;
        first_value = value_table[id];
        *first_dest = first_value;

        second_table_offset = state->selection * 2;
        second_link = state->pointers[slot + 2];
        second_id_address = second_table_offset;
        second_id_address += (unsigned long)id_table;
        second_id_address += slot;
        second_id = *(u8 *)second_id_address;
        second_dest = &second_link->block->fields.unk_00;
        second_value = value_table[second_id];
        slot++;
        *second_dest = second_value;
    } while (slot < 2);
}

// cc: ASPSX
void card_boot_refresh_slot_details(CardSlotDetails *object)
{
    CardSaveSlot *entry_table;
    register s32 state;

    entry_table = card_save_slot_metadata;
    if (entry_table[object->selected_slot].words[0] != 0) {
        card_boot_format_saved_slot_details(object);
        return;
    }
    state = object->mode;
    if ((state != 0) && (state != 2)) {
        card_boot_format_empty_slot_guidance(object);
        return;
    }
    card_boot_format_default_empty_slot_guidance(object);
}

// cc: ASPSX
void card_boot_release_slot_window_texts(CardSlotWindow *window) {
    s32 slotIndex;

    for (slotIndex = 0; slotIndex < 3; slotIndex++) {
        noop_release_notification(window->pointers[slotIndex + 1]->draw_commands);
        window->pointers[slotIndex + 1]->draw_commands = 0;
    }
    window->pointers[4]->draw_commands = 0;
}

// cc: ASPSX
s16 card_boot_render_panel_hierarchy(s32 first_value, s32 second_value, CardDisplayNode *third_value) {
    return draw_tinted_node_sprites_scratch(first_value, second_value, third_value);
}

// cc: ASPSX
void card_boot_reset_command_panel_highlight(CardCommandPanelBody *panel) {
    s32 i;

    for (i = 0; i < 3; i++) {
        panel->highlight[i]->block->fields.x = 0x24;
        panel->highlight[i]->block->color.r = 0x68;
        panel->highlight[i]->block->color.g = 0x68;
        panel->highlight[i]->block->color.b = 0x60;
        panel->left[i]->block->fields.x = 9;
        panel->right[i]->block->fields.x = 0x42;
        panel->labels[i]->block->fields.x = 0x8F;
    }
}

// cc: ASPSX
void card_boot_restore_saved_selection_callback(void *object_data) {
    u16 flags;
    ObjectNodeHeader *object_header;

    object_header = NODE_HEADER(object_data);
    flags = object_header->flags;
    if (flags & 0x2000) {
        CardMenuCallbackPrefix *state = object_data;

        object_header->flags = (u16)(flags & 0xDFFF);
        NODE_HEADER(object_data)->update_callback = state->saved_callback;
    }
}

// cc: ASPSX
void card_boot_resume_menu_after_slot_refresh(CardSlotMenuState *menu) {
    card_boot_refresh_five_slot_selection(menu);
    (NODE_HEADER(menu))->update_callback = card_boot_handle_slot_selection_input;
}

// cc: ASPSX
void card_boot_return_from_save_menu(CardSaveMenuBody *menu) {
    release_card_record_handles(NODE_HEADER(menu));
    init_card_boot_request_object(menu->request, menu->mode);
}

// cc: ASPSX
void card_boot_return_from_slot_menu(CardSlotMenuState *object_data) {
    card_boot_destroy_slot_selection_menu(NODE_HEADER(object_data));
    init_card_boot_request_object(object_data->request, 0);
}

// cc: ASPSX
void *card_boot_save_selected_slot(CardSaveMenuBody *menu) {
    void *result;

    card_boot_prepare_save_buffer(0x80010000, menu->selection, menu->mode);
    if (card_boot_write_save_via_temporary_path(menu->selection, 0x80010000) == 0) {
        menu->saved_callback = card_boot_update_save_slot_menu_input;
        card_boot_show_overwrite_failure_notice(NODE_HEADER(menu));
        NODE_HEADER(menu)->update_callback = D_800261C0;
    } else {
        card_boot_set_slot_details_selection(menu->surface, menu->selection, 3);
        card_boot_refresh_five_slot_objects(menu);
        card_boot_set_slot_selection_marker(menu->slots[menu->selection], 1);
        if (GAME_STATE->dungeon_save_marker != 0) {
            configure_shared_fade_primitive();
            NODE_HEADER(menu)->update_callback = release_card_records_and_request_scene_state_three;
        } else {
            SD_Call(AUDIO_MENU_CONFIRM);
            NODE_HEADER(menu)->update_callback = card_boot_update_save_slot_menu_input;
        }
    }
    result = card_boot_recheck_selected_channel();
    menu->progress_dialog_active = 0;
    return result;
}

// cc: ASPSX
void card_boot_select_copy_source_slot(CardSlotMenuState *menu) {
    s32 entry_id = menu->selected_slot;

    if (card_save_slot_metadata[entry_id].words[0] != 0) {
        menu->copy_source_slot = entry_id;
        card_boot_refresh_copy_slot_markers(menu);
        (NODE_HEADER(menu))->update_callback = card_boot_update_copy_destination_selection;
    } else {
        menu->saved_callback = card_boot_handle_slot_selection_input;
        card_boot_show_no_saved_game_notice(NODE_HEADER(menu));
        (NODE_HEADER(menu))->update_callback = card_boot_poll_status_and_dismiss_dialog;
    }
}

// cc: ASPSX
u8 *card_boot_set_centered_rectangle(u8 *target, s32 width, s32 height) {
    RECT rect;

    rect.x = (s16) (-width / 2);
    rect.w = (s16) width;
    rect.y = (s16) (-height / 2);
    rect.h = (s16) height;
    init_packet_pair_and_gradient(target, &rect);
    return target;
}

// cc: ASPSX
void card_boot_set_copy_source_marker(ObjectNodeHeader *object_addr, s32 enable_table) {
    CardSlotWindow *window;
    MenuDisplayNode *marker;

    if (object_addr != 0) {
        window = NODE_BODY(object_addr);
        marker = window->pointers[9];
        window->frame_block.fields.unk_00 = 0x808080;
        if (enable_table != 0) {
            /* MenuDisplayNode.unk_00 is an s32 slot holding the marker table address. */
            marker->draw_commands = (s32)(unsigned long)item_menu_primary_page_data;
        } else {
            marker->draw_commands = 0;
        }
        marker->block->fields.x = 0x66;
        marker->block->fields.y = 0x18;
    }
}

// cc: ASPSX
void card_boot_set_menu_choice(s32 object_addr, s32 state_value) {
    S_80027DF4_0 *state;

    if (object_addr != 0) {
        state = object_addr + 0x20;
        state->unk_0C = state_value;
        card_boot_set_paired_choice_selection(state->unk_24, state_value);
    }
}

// cc: ASPSX
void card_boot_set_paired_choice_animations(CardChoiceOwner *object, s32 *enable_flags, s32 *active_flags)
{
    s32 *slot_value;
    s32 slot_index;
    s32 updated;

    updated = 0;
    for (slot_index = 0; slot_index < 2; slot_index++) {
        if (active_flags[slot_index] != 0) {
            slot_value = &object->pointers[2 + slot_index]->payload.word;
            updated = 1;
            if (enable_flags[slot_index] != 0) {
                initialize_scaled_entry_cursor(&object->choice_cursors[slot_index], &card_choice_cursor_data, slot_value);
            } else {
                *slot_value = 0;
                object->choice_cursors[slot_index].output = 0;
            }
        }
    }
    if (updated != 0) {
        card_boot_refresh_paired_choice_labels(object);
    }
}

// cc: ASPSX
void card_boot_set_slot_details_selection(ObjectNodeHeader *object, s32 value_7c, s32 value_80) {
    CardSlotDetails *object_data;

    if (object != 0) {
        object_data = NODE_BODY(object);
        object_data->selected_slot = value_7c;
        object_data->mode = value_80;
        card_boot_clear_slot_words(object_data);
        card_boot_refresh_slot_details(object_data);
    }
}

// cc: ASPSX
void card_boot_set_slot_index_and_owner(CardSlotWindow *window, struct ObjectNodeHeader *owner, s32 slot_index) {
    window->slot_index = slot_index;
    window->owner = owner;
}

// cc: ASPSX
void card_boot_set_slot_selection_marker(ObjectNodeHeader *object_addr, s32 enable_table) {
    CardSlotWindow *window;
    MenuDisplayNode *marker;

    if (object_addr != 0) {
        window = NODE_BODY(object_addr);
        marker = window->pointers[9];
        window->frame_block.fields.unk_00 = 0x808080;
        if (enable_table != 0) {
            marker->draw_commands = (s32)(unsigned long)card_selection_display_data;
        } else {
            marker->draw_commands = 0;
        }
        marker->block->fields.x = 0x60;
        marker->block->fields.y = 0x18;
    }
}

// cc: ASPSX
void card_boot_show_copy_failure_notice(ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 0x10, zero, NULL);
}

// cc: ASPSX
void card_boot_show_copying_progress(ObjectNodeHeader *owner, s32 *result) {
    card_boot_create_or_reset_message_dialog(owner, 0xf, 2, result);
}

// cc: ASPSX
void card_boot_show_damaged_memory_card_notice(ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 3, zero, NULL);
}

// cc: ASPSX
void card_boot_show_delete_confirmation(ObjectNodeHeader *owner, s32 *result) {
    card_boot_create_or_reset_message_dialog(owner, 0x12, 1, result);
}

// cc: ASPSX
void card_boot_show_delete_failure_notice(ObjectNodeHeader *command_arg) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(command_arg, 0x13, zero, NULL);
}

// cc: ASPSX
void card_boot_show_format_confirmation(ObjectNodeHeader *request_id, s32 *result) {
    card_boot_create_or_reset_message_dialog(request_id, 0, 1, result);
}

// cc: ASPSX
void card_boot_show_format_failure_notice(ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 0xc, zero, NULL);
}

// cc: ASPSX
void card_boot_show_format_success_notice(ObjectNodeHeader *input_value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(input_value, 0xd, zero, NULL);
}

// cc: ASPSX
void card_boot_show_formatting_progress(ObjectNodeHeader *owner, s32 *result) {
    card_boot_create_or_reset_message_dialog(owner, 4, 2, result);
}

// cc: ASPSX
void card_boot_show_loading_progress(ObjectNodeHeader *parent, s32 *result) {
    card_boot_create_or_reset_message_dialog(parent, 0xe, 2, result);
}

// cc: ASPSX
void card_boot_show_no_memory_card_notice(ObjectNodeHeader *context) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(context, 1, zero, NULL);
}

// cc: ASPSX
void card_boot_show_no_saved_game_notice(ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 7, zero, NULL);
}

// cc: ASPSX
void card_boot_show_no_space_card_notice(ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 0xa, zero, NULL);
}

// cc: ASPSX
void card_boot_show_no_space_overwrite_notice(ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 9, zero, NULL);
}

// cc: ASPSX
void card_boot_show_overwrite_confirmation(ObjectNodeHeader *owner, s32 *result) {
    card_boot_create_or_reset_message_dialog(owner, 5, 1, result);
}

// cc: ASPSX
void card_boot_show_overwrite_failure_notice(ObjectNodeHeader *owner) {
    card_boot_create_or_reset_message_dialog(owner, 8, 0, 0);
}

// cc: ASPSX
void card_boot_show_overwrite_protected_notice(ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 0x11, zero, NULL);
}

// cc: ASPSX
void card_boot_show_please_wait_notice(ObjectNodeHeader *input, s32 *result) {
    card_boot_create_or_reset_message_dialog(input, 2, 2, result);
}

// cc: ASPSX
void card_boot_show_saving_progress(ObjectNodeHeader *target, s32 *result) {
    card_boot_create_or_reset_message_dialog(target, 6, 2, result);
}

// cc: ASPSX
void card_boot_start_hardware_counter(void) {
    EnterCriticalSection();
    StartRCnt(0xF2000002);
    ExitCriticalSection();
}

// cc: ASPSX
void card_boot_stop_timer_and_init_server(void) {
    close_timer_2_update_event();
    animation_tick_scale = 1;
    card_boot_init_server();
}

// cc: ASPSX
s32 card_boot_sum_slot_lookup_values(void) {
    s32 sum = 0;
    s32 entry_index = 0;
    u8 *lookup_table = D_80028020;
    u8 *page_cursor = (u8 *)0x80010000;

    for (; entry_index < 0x22; entry_index++) {
        sum += *(u8 *)((s32)page_cursor[0x33A4] + (long)lookup_table);
        page_cursor += 2;
    }
    return sum;
}

// cc: ASPSX
void card_boot_update_card_chooser_input(CardChooserBody *menu)
{
    s32 state_changed[2];
    CardChooserPresence *state;
    CardChooserPresence *display_state;
    s32 buttons;
    s32 button_flags;
    s32 selection_changed;
    s32 selection;

    buttons = g_game_work.buttons;
    selection_changed = 0;
    if (buttons != 0) {
        button_flags = (g_game_work.pressed_buttons);
        if (button_flags & 0x20) {
            ObjectNodeHeader *object;

            SD_Call(AUDIO_CANCEL);
            card_boot_destroy_card_chooser((CardChooser *)NODE_HEADER(menu));
            card_boot_close_events_and_resume_timer();
            if (scene_mode_code == 3) {
                request_scene_dispatch_state(3);
            } else {
                create_deferred_resource_transition_task(0, 0, 0, 0);
                object = menu->request;
                object->flags |= 0x2000;
                if (menu->mode == 2) {
                    restore_actor_blind_flag();
                }
            }
        } else if (button_flags & 0x40) {
            SD_Call(AUDIO_MENU_CONFIRM);
            card_boot_select_channel_mode(menu->selected_channel);
            menu->unk_34 = 0;
            NODE_HEADER(menu)->update_callback = card_boot_poll_card_chooser_status;
            return;
        } else if (buttons & 0xA000) {
            if (buttons & 0x8000) {
                selection = menu->selected_channel;
                if (selection != 0) {
                    selection_changed = 1;
                }
                menu->selected_channel = 0;
            } else {
                selection = menu->selected_channel;
                if (selection == 0) {
                    selection_changed = 1;
                }
                menu->selected_channel = 1;
            }
        }

        if (selection_changed != 0) {
            SD_Call(AUDIO_CURSOR_MOVE);
            card_boot_set_paired_choice_selection(menu->choices, menu->selected_channel);
        }
    }

    state = card_boot_debounce_card_presence();
    state_changed[0] = state->first != menu->card_presence.first;
    state_changed[1] = state->second != menu->card_presence.second;
    display_state = state;
    menu->card_presence = *state;
    card_boot_update_paired_choice_animations(menu->choices, display_state, state_changed);
    no_op_card_stub();

    return;
}

// cc: ASPSX
void card_boot_update_copy_destination_selection(CardSlotMenuState *menu)
{
    s32 selection_delta;
    s32 transition_status;
    s32 repeat_timer;
    s32 buttons;

    selection_delta = 0;
    if (g_game_work.buttons != 0) {
        if ((g_game_work.pressed_buttons) & 0x20) {
            SD_Call(AUDIO_CANCEL);
            (NODE_HEADER(menu))->update_callback = card_boot_resume_menu_after_slot_refresh;
        }
        buttons = (g_game_work.pressed_buttons);
        if (buttons & 0x40) {
            SD_Call(AUDIO_MENU_CONFIRM);
            card_boot_prepare_copy_destination_message(menu);
        } else if (g_game_work.buttons & 0x5000) {
            if (buttons & 0x5000) {
                menu->repeat_ticks = 0;
                buttons = (g_game_work.pressed_buttons);
                if (buttons & 0x1000) {
                    selection_delta = -1;
                } else if (buttons & 0x4000) {
                    selection_delta = 1;
                }
            } else {
                repeat_timer = menu->repeat_ticks;
                if (repeat_timer >= 13) {
                    menu->repeat_ticks = repeat_timer - 2;
                    buttons = g_game_work.buttons;
                    if (buttons & 0x1000) {
                        selection_delta = -1;
                    } else if (buttons & 0x4000) {
                        selection_delta = 1;
                    }
                } else {
                    menu->repeat_ticks = repeat_timer + 1;
                }
            }
        }

        if (selection_delta != 0) {
            SD_Call(AUDIO_CURSOR_MOVE);
            menu->selected_slot =
                advance_index_with_single_wrap(menu->selected_slot, selection_delta, 5);
            card_boot_refresh_copy_slot_markers(menu);
        }
    }

    transition_status = card_boot_debounce_card_status_events();
    no_op_card_stub();
    if (transition_status == 0) {
        return;
    }
    if (transition_status == 1) {
        return;
    }
    card_boot_destroy_slot_selection_menu(NODE_HEADER(menu));
    init_card_boot_request_object(menu->request, 0);
}

// cc: ASPSX
void card_boot_wait_before_formatting_card(CardFormatOperationBody *state) {
    s32 countdown;

    countdown = state->format_countdown - 1;
    state->format_countdown = countdown;
    if (countdown < 0) {
        NODE_HEADER(state)->update_callback = card_boot_format_card_with_retry;
    }
}

// cc: ASPSX
void card_boot_wait_before_loading_slot(Object_800128C8 *record_data) {
    s32 countdown;

    countdown = record_data->countdown - 1;
    record_data->countdown = countdown;
    if (countdown < 0) {
        (NODE_HEADER(record_data))->update_callback = &card_boot_load_selected_slot;
    }
}

// cc: ASPSX
s16 card_dev_render_panel_hierarchy(void) { return draw_tinted_node_sprites_scratch_8004DBDC(); }

// cc: ASPSX
void configure_card_file_list_windows(CardFileListPanel *window_state) {
    CardShadedPanelPackets *window_data;
    WinObj *window;

    window_data = &window_state->panel_packets;
    card_boot_build_shaded_panel_packets(window_data, 0xF8, 0x48);

    window = (WinObj *)window_state->pointers[3];
    window->block->w = 0xA0;
    window->block->h = 0xB0;
    window->packet_data = window_data;

    window = (WinObj *)window_state->pointers[0];
    window->block->w = 0x60;
    window->block->h = 0x88;
    window->packet_data = &D_80079054;

    window = (WinObj *)window_state->pointers[1];
    window->block->w = 0xD0;
    window->block->h = 0x88;
    window->packet_data = &D_800790B4;

    window = (WinObj *)window_state->pointers[2];
    window->block->w = 0x20;
    window->block->h = 0x88;
    window->packet_data = &D_80079114;
}

// cc: ASPSX
CardSlotScreenEffect *create_card_dev_slot_screen_effect(ObjectNodeHeader *request, s32 mode) {
    CardSlotScreenEffect *effect = &card_slot_screen_effect_node;
    CardChooserBody *work = &effect->body;
    if (func_80047FD8(effect) ||
        ((effect = func_8003C714(0, effect, 0x19)) == 0 &&
         (printf_8007C040(D_8040086C, D_80400894, 0x173), exit_8007BEF0(1), 1))) {
        release_devkit_node_handles(&effect->node);
        D_8040C5DE &= 0x7FFF;
        bzero_8007BFE0(work, 0x44);
    }
    set_record_values(work, request, mode);
    effect->node.update_callback = card_dev_create_slot_screen_objects;
    return effect;
}

// cc: ASPSX
void create_next_card_slot_window(CardSlotMenuState *state) {
    s32 slot;

    slot = state->mode;
    if (slot < 5) {
        if (card_boot_load_slot_metadata(slot) != 0) {
            state->slots[slot] = card_boot_create_slot_window(NODE_HEADER(state), slot);
            state->mode = state->mode + 1;
        } else {
            state->saved_callback = card_boot_return_from_slot_menu;
            card_boot_show_load_failure_notice(NODE_HEADER(state));
            NODE_HEADER(state)->update_callback = card_boot_restore_saved_selection_callback;
        }
    }
    if (slot == 5) {
        NODE_HEADER(state)->update_callback = card_boot_enter_slot_selection_input;
    }
}

// cc: ASPSX
void create_next_save_slot_window(CardSaveMenuBody *menu) {
    s32 slot;

    slot = menu->state;
    if (slot < 5) {
        if (card_boot_load_slot_metadata(slot) != 0) {
            menu->slots[slot] = card_boot_create_slot_window(NODE_HEADER(menu), slot);
            menu->state = menu->state + 1;
        } else {
            menu->saved_callback = card_boot_return_from_save_menu;
            card_boot_show_load_failure_notice(NODE_HEADER(menu));
            NODE_HEADER(menu)->update_callback = card_boot_restore_save_slot_callback;
        }
    }
    if (slot == 5) {
        NODE_HEADER(menu)->update_callback = enter_save_slot_menu_input;
    }
}

// cc: ASPSX
ObjectNodeHeader *create_save_heading(ObjectNodeHeader *owner)
{
    ObjectNodeHeader *object;
    CardHeadingDrawState *work_state;

    object = card_save_heading_object;
    work_state = NODE_BODY(card_save_heading_object);
    if (find_active_list_node(object) == 0) {
        object = initialize_scene_object_in_buffer(0, object, 0x68);
        register_node(object, card_boot_render_panel_hierarchy);
    } else {
        card_boot_destroy_command_panel(object);
        object->flags &= 0x7FFF;
        bzero(work_state, 0x180);
    }

    initialize_save_heading_draw_state(work_state, 4);
    object->sprite = work_state->pad_E0;
    work_state->chain = link_save_heading_draw_nodes(work_state->links);
    prepare_save_heading_layout(work_state, owner);
    return object;
}

// cc: ASPSX
void enter_save_slot_menu_input(CardSaveMenuBody *record_data) {
    card_boot_highlight_selected_load_slot(record_data);
    card_boot_recheck_selected_channel();
    NODE_HEADER(record_data)->update_callback = card_boot_update_save_slot_menu_input;
}

// cc: MASPSX
s32 func_800190E4(void) {
    s32 s = func_80022964_q();
    func_80018D84_q();
    ChangeClearPAD_q(0);
    if (s == 1) {
        func_80022974_q();
    }
    return 0;
}

// cc: MASPSX
s32 func_8001912C(void) {
    func_80018D94();
    func_80019154();
    return 0;
}

// cc: ASPSX
Node8002BB08 *init_card_boot_request_object(ObjectNodeHeader *request, s32 mode) {
    Node8002BB08 *node = &D_8002BB08;
    void *node_data = NODE_BODY(node);

    if (find_active_list_node(node) == 0) {
        node = initialize_scene_object_in_buffer(0, node, 25);
    } else {
        card_boot_destroy_card_chooser(node);
        node->header.flags &= 0x7FFF;
        bzero(node_data, 0x44);
    }
    runtime_dispatch_state.flags0F |= 0x80;
    card_boot_init_channel_record(node_data, request, mode);
    node->header.update_callback = &D_80027A9C[0];
    return node;
}

// cc: ASPSX
void init_card_file_list_panel(CardFileListPanel *panel, ObjectNodeHeader *parent)
{
    set_file_list_selection(&panel->parent, parent);
    func_80024BB4(&panel->list_heading, &panel->heading_block, &panel->heading_vector);
    configure_card_file_list_windows(panel);
}

// cc: ASPSX
void initialize_save_heading_draw_state(CardHeadingDrawState *work, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        void *command;
        s32 first_word = D_8002E5D8.word0;
        work->links[i] = &work->nodes[i];
        work->commands[i].word0 = first_word;
        work->commands[i].word1 = D_8002E5D8.word1;
        work->commands[i].word2 = D_8002E5D8.word2;
        work->commands[i].word3 = D_8002E5D8.word3;
        command = &work->commands[i];
        work->nodes[i].command = command;
        work->nodes[i].common = &work->common;
    }
    work->common.word0 = D_8002E5E8.word0;
    work->common.word1 = D_8002E5E8.word1;
    work->common.word2 = D_8002E5E8.word2;
}

// cc: ASPSX
void libcard_init(s32 slot) {
    ChangeClearPAD_8007CB08(0); EnterCriticalSection_8007CA38(); InitCARD2_80408798(slot);
    install_card_bios_patch_804088A0(); swap_card_bios_patch_80408958(); ExitCriticalSection_8007CA48();
}

// cc: ASPSX
s32 libcard_select_slot(s32 slot) { _new_card_804086CC(slot); return _card_write_804086BC(slot, 0x3F, 0); }

// cc: ASPSX
void libcard_start(void) {
    EnterCriticalSection_8007CA38();
    StartCARD2_804087A8();
    ChangeClearPAD_8007CB08(0);
    ExitCriticalSection_8007CA48();
}

// cc: ASPSX
void libcard_stop(void) {
    StopCARD2_804087B8();
    swap_card_bios_patch_80408958();
    _ExitCard_804087C8();
}

// cc: ASPSX
void link_file_list_node_pointers(S_800491F4 **target) {
    build_reverse_indexed_chain(target, &D_80027FF8, 0x15);
}

// cc: ASPSX
struct S_800491F4 *link_save_heading_draw_nodes(void *input) {
    return build_reverse_indexed_chain(input, save_heading_chain_indices, 4);
}

// cc: ASPSX
void position_paired_choice_items(CardChoiceOwner *state) {
    CardChoiceDisplayNode *left_item;
    CardChoiceDisplayNode *right_item;

    left_item = state->pointers[2];
    left_item->block->fields.x = 0x40;
    left_item->block->fields.y = 0x20;
    initialize_scaled_entry_cursor(&state->choice_cursors[0], &card_choice_cursor_data, &left_item->payload.word);
    right_item = state->pointers[3];
    right_item->block->fields.x = 0xC0;
    right_item->block->fields.y = 0x20;
    initialize_scaled_entry_cursor(&state->choice_cursors[1], &card_choice_cursor_data, &right_item->payload.word);
}

// cc: ASPSX
void prepare_save_heading_layout(CardHeadingDrawState *work, ObjectNodeHeader *owner) {
    set_save_heading_owner(&work->owner, owner);
    func_800271C0(work->pad_E0, &work->display_block, &work->display_vector);
    card_boot_initialize_save_heading_layout(work);
}

// cc: GCC 2.6.3
void psyq_card_interrupt_tail(void) {
    /* BIOS enters with its live base in v1 and returns through the saved continuation. */
    psyq_card_interrupt_result = psyq_card_interrupt_base->interrupt_mask;
    PSYQ_CPU_LOAD_WAIT();
    psyq_card_interrupt_result &= PSYQ_CARD_IRQ_PENDING_MASK;
    if (psyq_card_interrupt_result == 0)
        goto interrupt_not_pending;
wait_clear:
    psyq_card_interrupt_result = psyq_card_interrupt_base->joy_status;
    PSYQ_CPU_LOAD_WAIT();
    psyq_card_interrupt_result &= PSYQ_CARD_IRQ_PENDING_MASK;
    if (psyq_card_interrupt_result != 0)
        goto wait_clear;
    psyq_card_interrupt_result = (u32)g_psyq_card_patch_continuation;
    PSYQ_CPU_LOAD_WAIT();
    goto*(void*)psyq_card_interrupt_result;
interrupt_not_pending:
}

// cc: GCC 2.6.3
void psyq_card_long_delay(void) {
    register s32 psyq_card_delay_count __asm__("$14"); /* Preserve the handwritten branch/count register. */
    psyq_card_delay_count = PSYQ_CARD_LONG_DELAY_COUNT;
    __asm__("" : "=r"(psyq_card_delay_count) : "0"(psyq_card_delay_count));
    --psyq_card_delay_count;
delay_test:
    /* The C decrement below occupies the original branch delay and runs on both edges. */
    PSYQ_CPU_SHARED_DELAY_BEGIN();
    if (psyq_card_delay_count != 0)
        goto delay_test;
    __asm__("" : "=r"(psyq_card_delay_count) : "0"(psyq_card_delay_count)); /* Hide the C fall-through zero identity. */
    --psyq_card_delay_count;
    __asm__ volatile(""
        :
        : "r"(psyq_card_delay_count)); /* Preserve the branch-delay decrement of the architectural counter. */
    PSYQ_CPU_SHARED_DELAY_END();
}

// cc: GCC 2.6.3
void psyq_card_restore_exception_prefix(void) {
    /* Pins preserve the original scratch registers and call ABI. */
    psyq_bios_c0_table_t* table;
    u32* destination;
    register u32 word __asm__("$3");
    register u32* source __asm__("$10");
    register u32* end __asm__("$9");
    PSYQ_CPU_GLOBAL_SAVE_RA(g_psyq_card_restore_saved_ra);
    PSYQ_CPU_GLOBAL_CALL(EnterCriticalSection);
    PSYQ_CARD_BIOS_TABLE(table, PSYQ_BIOS_B_GET_C0_TABLE);
    PSYQ_CPU_ADDRESS_HIGH(source, g_psyq_card_restore_template);
    PSYQ_CPU_ADDRESS_HIGH(end, g_psyq_card_restore_template_end);
    destination = table->exception_handler;
    PSYQ_CPU_ADDRESS_LOW(source, g_psyq_card_restore_template);
    PSYQ_CPU_ADDRESS_LOW(end, g_psyq_card_restore_template_end);
    do {
        word = *source++;
        destination++;
        destination[PSYQ_CARD_EXCEPTION_ADDRESS_HIGH_WORD - 1] = word;
    } while (source != end);
    PSYQ_CPU_GLOBAL_CALL(FlushCache);
    PSYQ_CPU_GLOBAL_CALL(ExitCriticalSection);
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_card_restore_saved_ra);
}

// cc: GCC 2.6.3
void psyq_card_short_delay(void) {
    register s32 psyq_card_delay_count __asm__("$8"); /* Unpinned allocation changes the timing loop bytes. */
    PSYQ_CPU_LOAD_WAIT();
    PSYQ_CPU_SIGNED_CONSTANT(psyq_card_delay_count, 200);
delay_next:
    --psyq_card_delay_count;
    PSYQ_CPU_SHARED_DELAY_BEGIN();
    if (psyq_card_delay_count != 0)
        goto delay_next;
    PSYQ_CPU_LOAD_WAIT();
    PSYQ_CPU_SHARED_DELAY_END();
}

// cc: ASPSX
void release_card_record_handles(ObjectNodeHeader *object) {
    void **cursor;
    s32 index;
    cursor = NODE_BODY(object);
    if (object != 0) {
        index = 0;
        set_object_cleanup_flag(cursor[0]);
        func_80024EEC(cursor[1]);
        func_80027458(cursor[2]);
        do {
            void *handle = cursor[3];
            cursor++;
            index++;
            func_80024184(handle);
        } while (index < 5);
        object->flags |= 0x8000;
        D_800814A0 |= OBJECT_REMOVE_PENDING;
    }
}

// cc: ASPSX
void release_devkit_node_handles(ObjectNodeHeader *node) {
    CardChooserBody *menu;

    if (node == 0) {
        printf_8007C040(D_8040086C, D_80400894, 0x183);
        exit_8007BEF0(1);
    }
    menu = NODE_BODY(node);
    card_dev_flag_object_dirty(menu->backdrop);
    assert_card_slot_and_set_high_bit(menu->choices);
    node->flags |= 0x8000;
    card_ui_dirty_flags |= 0x8000;
}

// cc: ASPSX
void route_save_slot_validation(CardSaveMenuBody *context) {
    CardSaveMenuBody *state = context;
    if (card_save_slot_metadata[state->selection].words[0] != 0) {
        (NODE_HEADER(context))->update_callback = D_8002644C;
        return;
    }
    if (card_boot_get_remaining_block_summary() >= 3) {
        (NODE_HEADER(context))->update_callback = D_800263C0;
        return;
    }
    if (card_boot_count_cached_slots() != 0) {
        card_boot_enter_insufficient_space_advice(context);
        return;
    }
    func_800264D8(context);
}

// cc: MASPSX
static __inline__ s32 save_first_file_handler(void) {
    BiosDevice *device, *end, *limit;

    device = *(BiosDevice **)0x150;
    end = device + (*(u32 *)0x154 / sizeof(BiosDevice));
    if (device < end) {
        limit = end;
        do {
            if (device->name && PsyqStrcmp(device->name, D_801143C0) == 0) {
                CardFirstFileHandler = device->handler;
                return 1;
            }
            device++;
        } while (device < limit);
    }
    return 0;
}

// cc: ASPSX
void set_file_list_selection(ObjectNodeHeader **dest, ObjectNodeHeader *parent) {
    *dest = parent;
}

// cc: ASPSX
static __inline__ void set_handler(ObjectNodeHeader *base) {
    base->update_callback = D_80022CD8;
}

// cc: ASPSX
void set_record_pair_to_one(CardSlotMenuState *record) {
    record->slot_focus = 1;
    record->unk_4C = 1;
}

// cc: ASPSX
void start_settings_after_transition(void *object_data_addr) {
    ObjectNodeHeader *object;

    object = object_data_addr;
    object -= 1;
    if (create_resource_transition_for_descriptor_check(object) != 0) {
        object->update_callback = create_settings_controller_and_flag_removal;
    }
}
