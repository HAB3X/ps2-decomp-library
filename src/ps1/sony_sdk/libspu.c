/* libspu: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
void _SpuDataCallback(void (*callback)(void)) {
    DMACallback(4, callback);
}

// cc: GCC 2.6.3
void _SpuInit(s32 hot) {
    s32 i;
    u16 sample_note;
    ResetCallback();
    _spu_init(hot);
    sample_note = 0xc000;
    if (!hot) {
        for (i = 23; i >= 0; i--) {
            _spu_voice_centerNote[i] = sample_note;
        }
    }
    SpuStart();
    _spu_rev_flag = SPU_OFF;
    _spu_rev_reserve_wa = SPU_OFF;
    _spu_rev_attr.mode = SPU_REV_MODE_OFF;
    _spu_rev_attr.depth.left = 0;
    _spu_rev_attr.depth.right = 0;
    _spu_rev_attr.delay = 0;
    _spu_rev_attr.feedback = 0;
    _spu_rev_offsetaddr = _spu_rev_startaddr[SPU_REV_MODE_OFF];
    _spu_FsetRXX(PSYQ_SPU_REG_REVERB_START, _spu_rev_offsetaddr, PSYQ_SPU_REGISTER_RAW);
    _spu_AllocBlockNum = 0;
    _spu_AllocLastNum = 0;
    _spu_memList = 0;
    _spu_trans_mode = SPU_TRANSFER_BY_DMA;
    _spu_transMode = SPU_TRANSFER_BY_DMA;
    _spu_keystat = 0;
    _spu_RQmask = 0;
    _spu_RQvoice = 0;
    _spu_env = 0;
}

// cc: GCC 2.6.3
s32 _SpuIsInAllocateArea(u32 address) {
    s32 index;
    u32 start;
    if (_spu_memList == 0) {
        return 0;
    }
    for (index = 0;; index++) {
        start = _spu_memList[index].address;
        if (start & PSYQ_SPU_HEAP_FREE) {
            continue;
        }
        if (start & PSYQ_SPU_HEAP_TAIL) {
            break;
        }
        start &= PSYQ_SPU_HEAP_ADDRESS_MASK;
        if (start >= address) {
            return 1;
        }
        if (address < start + _spu_memList[index].size) {
            return 1;
        }
    }
    return 0;
}

// cc: GCC 2.6.3
s32 _SpuIsInAllocateArea_(u32 address) {
    s32 index;
    u32 start;
    address <<= _spu_mem_mode_plus;
    if (_spu_memList == 0) {
        return 0;
    }
    for (index = 0;; index++) {
        start = _spu_memList[index].address;
        if (start & PSYQ_SPU_HEAP_FREE) {
            continue;
        }
        if (start & PSYQ_SPU_HEAP_TAIL) {
            break;
        }
        start &= PSYQ_SPU_HEAP_ADDRESS_MASK;
        if (start >= address) {
            return 1;
        }
        if (address < start + _spu_memList[index].size) {
            return 1;
        }
    }
    return 0;
}

// cc: GCC 2.6.3
u32 _SpuSetAnyVoice(s32 on_off, u32 voice_bit, s32 reg_index_low, s32 reg_index_high) {
    u32 current;
    u8 high_voices;
    if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
        high_voices = _spu_RQ[reg_index_high - PSYQ_SPU_REG_KEY_ON_LOW];
        current = (high_voices << 16) | _spu_RQ[reg_index_low - PSYQ_SPU_REG_KEY_ON_LOW];
    } else {
        high_voices = _spu_RXX->raw[reg_index_high];
        current = (high_voices << 16) | _spu_RXX->raw[reg_index_low];
    }
    switch (on_off) {
    case SPU_ON:
        if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
            _spu_RQ[reg_index_low - PSYQ_SPU_REG_KEY_ON_LOW] |= voice_bit;
            _spu_RQ[reg_index_high - PSYQ_SPU_REG_KEY_ON_LOW] |= (voice_bit >> 16) & 0xff;
            _spu_RQmask |= 1 << ((reg_index_low - PSYQ_SPU_REG_KEY_OFF_LOW) >> 1);
        } else {
            _spu_RXX->raw[reg_index_low] |= voice_bit;
            _spu_RXX->raw[reg_index_high] |= (voice_bit >> 16) & 0xff;
        }
        current |= voice_bit & SPU_ALLCH;
        break;
    case SPU_OFF:
        if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
            _spu_RQ[reg_index_low - PSYQ_SPU_REG_KEY_ON_LOW] &= ~voice_bit;
            _spu_RQ[reg_index_high - PSYQ_SPU_REG_KEY_ON_LOW] &= ~((voice_bit >> 16) & 0xff);
            _spu_RQmask |= 1 << ((reg_index_low - PSYQ_SPU_REG_KEY_OFF_LOW) >> 1);
        } else {
            _spu_RXX->raw[reg_index_low] &= ~voice_bit;
            _spu_RXX->raw[reg_index_high] &= ~((voice_bit >> 16) & 0xff);
        }
        current &= ~(voice_bit & SPU_ALLCH);
        break;
    }
    return current & SPU_ALLCH;
}

// cc: GCC 2.6.3
u32 _spu_FgetRXXa(s32 reg_index, s32 raw) {
    u16 value = _spu_RXX->raw[reg_index];
    if (raw == -1) {
        return value;
    }
    return value << _spu_mem_mode_plus;
}

// cc: GCC 2.6.3
void _spu_FiDMA(void) {
    u32 wait;
    if (g_psyq_spu_dma_direction == 0) {
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    _spu_RXX->rxx.control &= 0xffcf;
    wait = 0;
    while (_spu_RXX->rxx.control & 0x30) {
        if (++wait > 3840) {
            break;
        }
    }
    if (_spu_transferCallback != 0) {
        _spu_transferCallback();
    } else {
        DeliverEvent(HwSPU, EvSpCOMP);
    }
}

// cc: GCC 2.6.3
u32 _spu_Fr(void* addr, u32 size) {
    _spu_t(PSYQ_SPU_DMA_SET_ADDRESS, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(PSYQ_SPU_DMA_READ);
    _spu_t(PSYQ_SPU_DMA_START_TRANSFER, addr, size);
    return size;
}

// cc: GCC 2.6.3
void _spu_Fr_(void* destination, u16 address, u32 blocks) {
    _spu_RXX->rxx.transfer_address = address;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_RXX->rxx.control |= 0x30;
    _spu_Fw1ts();
    _spu_Fw1ts();
    _spu_FsetDelayW();
    *g_psyq_spu_dma_address_register = (u32)destination;
    *g_psyq_spu_dma_block_register = (blocks << 16) | 0x10;
    g_psyq_spu_dma_direction = 1;
    *g_psyq_spu_dma_control_register = 0x01000200;
}

// cc: GCC 2.6.3
void _spu_FsetDelayR(void) {
    *g_psyq_spu_delay_register = (*g_psyq_spu_delay_register & 0xf0ffffff) | 0x20000000;
}

// cc: GCC 2.6.3
void _spu_FsetDelayW(void) {
    *g_psyq_spu_delay_register = (*g_psyq_spu_delay_register & 0xf0ffffff) | 0x22000000;
}

// cc: GCC 2.6.3
void _spu_FsetPCR(s32 enabled) {
    *g_psyq_spu_dma_priority_register &= 0xfff8ffff;
    if (enabled) {
        *g_psyq_spu_dma_priority_register |= 0x30000;
    } else {
        *g_psyq_spu_dma_priority_register |= 0x50000;
    }
}

// cc: GCC 2.6.3
void _spu_FsetRXX(s32 reg_index, u32 value, s32 is_address) {
    if (is_address == PSYQ_SPU_REGISTER_RAW) {
        _spu_RXX->raw[reg_index] = value;
    } else {
        _spu_RXX->raw[reg_index] = value >> _spu_mem_mode_plus;
    }
}

// cc: GCC 2.6.3
u32 _spu_FsetRXXa(s32 reg_index, u32 address) {
    u32 units;
    u16 unit_address;
    if (_spu_mem_mode && address % _spu_mem_mode_unit) {
        address += _spu_mem_mode_unit;
        address &= ~_spu_mem_mode_unitM;
    }
    units = address >> _spu_mem_mode_plus;
    switch (reg_index) {
    case PSYQ_SPU_ADDRESS_AS_UNITS:
        unit_address = units;
        return unit_address;
    case PSYQ_SPU_ADDRESS_ALIGNED_BYTES:
        return address;
    default:
        _spu_RXX->raw[reg_index] = units;
        return address;
    }
}

// cc: GCC 2.6.3
u32 _spu_Fw(void* source, u32 size) {
    if (_spu_transMode == SPU_TRANSFER_BY_DMA) {
        _spu_t(PSYQ_SPU_DMA_SET_ADDRESS, _spu_tsa << _spu_mem_mode_plus);
        _spu_t(PSYQ_SPU_DMA_WRITE);
        _spu_t(PSYQ_SPU_DMA_START_TRANSFER, source, size);
    } else {
        _spu_writeByIO(source, size);
    }
    return size;
}

// cc: GCC 2.6.3
void _spu_Fw1ts(void) {
    /* Both stack variables provide the delay; the multiplier wraps modulo 2^32. */
    volatile s32 count;
    volatile u32 value;
    value = 13;
    for (count = 0; count < 240; count++) {
        value *= 3;
    }
}

// cc: GCC 2.6.3
void _spu_gcSPU(void) {
    s32 index;
    s32 successor;
    for (index = 0; index <= _spu_AllocLastNum;) {
        if (_spu_memList[index].address & PSYQ_SPU_HEAP_FREE) {
            successor = index + 1;
            while (1) {
                if (_spu_memList[successor].address != PSYQ_SPU_HEAP_DELETED)
                    break;
                successor++;
            }
            if ((_spu_memList[successor].address & PSYQ_SPU_HEAP_FREE)
                && (_spu_memList[successor].address & PSYQ_SPU_HEAP_ADDRESS_MASK)
                    == (_spu_memList[index].address & PSYQ_SPU_HEAP_ADDRESS_MASK) + _spu_memList[index].size) {
                _spu_memList[successor].address = PSYQ_SPU_HEAP_DELETED;
                _spu_memList[index].size += _spu_memList[successor].size;
                continue;
            }
        }
        index++;
    }
    for (index = 0; index <= _spu_AllocLastNum; index++) {
        if (_spu_memList[index].size == 0)
            _spu_memList[index].address = PSYQ_SPU_HEAP_DELETED;
    }
    for (index = 0; index <= _spu_AllocLastNum; index++) {
        if (_spu_memList[index].address & PSYQ_SPU_HEAP_TAIL)
            break;
        for (successor = index + 1; successor <= _spu_AllocLastNum; successor++) {
            if (_spu_memList[successor].address & PSYQ_SPU_HEAP_TAIL)
                break;
            if ((_spu_memList[successor].address & PSYQ_SPU_HEAP_ADDRESS_MASK)
                < (_spu_memList[index].address & PSYQ_SPU_HEAP_ADDRESS_MASK)) {
                u32 address = _spu_memList[index].address;
                u32 size;
                _spu_memList[index].address = _spu_memList[successor].address;
                size = _spu_memList[index].size;
                _spu_memList[index].size = _spu_memList[successor].size;
                _spu_memList[successor].address = address;
                _spu_memList[successor].size = size;
            }
        }
    }
    for (index = 0; index <= _spu_AllocLastNum; index++) {
        if (_spu_memList[index].address & PSYQ_SPU_HEAP_TAIL)
            break;
        if (_spu_memList[index].address == PSYQ_SPU_HEAP_DELETED) {
            _spu_memList[index].address = _spu_memList[_spu_AllocLastNum].address;
            _spu_memList[index].size = _spu_memList[_spu_AllocLastNum].size;
            _spu_AllocLastNum = index;
            break;
        }
    }
    for (index = _spu_AllocLastNum - 1; index >= 0; index--) {
        if (!(_spu_memList[index].address & PSYQ_SPU_HEAP_FREE))
            break;
        _spu_memList[index].address = (_spu_memList[index].address & PSYQ_SPU_HEAP_ADDRESS_MASK) | PSYQ_SPU_HEAP_TAIL;
        _spu_memList[index].size += _spu_memList[_spu_AllocLastNum].size;
        _spu_AllocLastNum = index;
    }
}

// cc: GCC 2.6.3
s32 _spu_init(s32 hot) {
    u32 wait;
    s32 i;
    *g_psyq_spu_dma_priority_register |= 0xb0000;
    _spu_transMode = SPU_TRANSFER_BY_DMA;
    _spu_addrMode = 0;
    _spu_tsa = 0;
    _spu_RXX->rxx.main_volume_left = 0;
    _spu_RXX->rxx.main_volume_right = 0;
    _spu_RXX->rxx.control = 0;
    _spu_Fw1ts();
    _spu_RXX->rxx.main_volume_left = 0;
    _spu_RXX->rxx.main_volume_right = 0;
    wait = 0;
    while (_spu_RXX->rxx.status & PSYQ_SPU_STATUS_MASK) {
        if (++wait > PSYQ_SPU_POLL_LIMIT) {
            printf(g_psyq_spu_timeout_format, g_psyq_spu_init_timeout_name);
            break;
        }
    }
    _spu_mem_mode = 2;
    _spu_mem_mode_plus = 3;
    _spu_mem_mode_unit = 8;
    _spu_mem_mode_unitM = 7;
    _spu_RXX->rxx.transfer_control = 4;
    _spu_RXX->rxx.reverb_depth_left = 0;
    _spu_RXX->rxx.reverb_depth_right = 0;
    _spu_RXX->rxx.key_off_low = 0xffff;
    _spu_RXX->rxx.key_off_high = 0xffff;
    _spu_RXX->rxx.reverb_low = 0;
    _spu_RXX->rxx.reverb_high = 0;
    for (i = 0; i < 10; i++) {
        _spu_RQ[i] = 0;
    }
    if (!hot) {
        _spu_tsa = 0x200;
        _spu_RXX->rxx.pitch_lfo_low = 0;
        _spu_RXX->rxx.pitch_lfo_high = 0;
        _spu_RXX->rxx.noise_low = 0;
        _spu_RXX->rxx.noise_high = 0;
        _spu_RXX->rxx.cd_volume_left = 0;
        _spu_RXX->rxx.cd_volume_right = 0;
        _spu_RXX->rxx.external_volume_left = 0;
        _spu_RXX->rxx.external_volume_right = 0;
        _spu_writeByIO(g_psyq_spu_init_fifo_data, 16);
        for (i = 0; i < 24; i++) {
            _spu_RXX->rxx.voices[i].volume_left = 0;
            _spu_RXX->rxx.voices[i].volume_right = 0;
            _spu_RXX->rxx.voices[i].pitch = 0x3fff;
            _spu_RXX->rxx.voices[i].start_address = 0x200;
            _spu_RXX->rxx.voices[i].adsr1 = 0;
            _spu_RXX->rxx.voices[i].adsr2 = 0;
        }
        _spu_RXX->rxx.key_on_low = 0xffff;
        _spu_RXX->rxx.key_on_high = 0xff;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_RXX->rxx.key_off_low = 0xffff;
        _spu_RXX->rxx.key_off_high = 0xff;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    _spu_inTransfer = 1;
    _spu_RXX->rxx.control = 0xc000;
    _spu_transferCallback = 0;
    _spu_IRQCallback = 0;
    return 0;
}

// cc: GCC 2.6.3
void _spu_setReverbAttr(psyq_spu_reverb_parameters_t* parameters) {
    u32 mask = parameters->mask;
    s32 all = mask == 0;
    if (all || (mask & 0x1)) {
        _spu_RXX->rxx.reverb.apf1_delay = parameters->registers.apf1_delay;
    }
    if (all || (mask & 0x2)) {
        _spu_RXX->rxx.reverb.apf2_delay = parameters->registers.apf2_delay;
    }
    if (all || (mask & 0x4)) {
        _spu_RXX->rxx.reverb.reflection_volume1 = parameters->registers.reflection_volume1;
    }
    if (all || (mask & 0x8)) {
        _spu_RXX->rxx.reverb.comb1_volume = parameters->registers.comb1_volume;
    }
    if (all || (mask & 0x10)) {
        _spu_RXX->rxx.reverb.comb2_volume = parameters->registers.comb2_volume;
    }
    if (all || (mask & 0x20)) {
        _spu_RXX->rxx.reverb.comb3_volume = parameters->registers.comb3_volume;
    }
    if (all || (mask & 0x40)) {
        _spu_RXX->rxx.reverb.comb4_volume = parameters->registers.comb4_volume;
    }
    if (all || (mask & 0x80)) {
        _spu_RXX->rxx.reverb.reflection_volume2 = parameters->registers.reflection_volume2;
    }
    if (all || (mask & 0x100)) {
        _spu_RXX->rxx.reverb.apf1_volume = parameters->registers.apf1_volume;
    }
    if (all || (mask & 0x200)) {
        _spu_RXX->rxx.reverb.apf2_volume = parameters->registers.apf2_volume;
    }
    if (all || (mask & 0x400)) {
        _spu_RXX->rxx.reverb.same_reflection1_left = parameters->registers.same_reflection1_left;
    }
    if (all || (mask & 0x800)) {
        _spu_RXX->rxx.reverb.same_reflection1_right = parameters->registers.same_reflection1_right;
    }
    if (all || (mask & 0x1000)) {
        _spu_RXX->rxx.reverb.comb1_left = parameters->registers.comb1_left;
    }
    if (all || (mask & 0x2000)) {
        _spu_RXX->rxx.reverb.comb1_right = parameters->registers.comb1_right;
    }
    if (all || (mask & 0x4000)) {
        _spu_RXX->rxx.reverb.comb2_left = parameters->registers.comb2_left;
    }
    if (all || (mask & 0x8000)) {
        _spu_RXX->rxx.reverb.comb2_right = parameters->registers.comb2_right;
    }
    if (all || (mask & 0x10000)) {
        _spu_RXX->rxx.reverb.same_reflection2_left = parameters->registers.same_reflection2_left;
    }
    if (all || (mask & 0x20000)) {
        _spu_RXX->rxx.reverb.same_reflection2_right = parameters->registers.same_reflection2_right;
    }
    if (all || (mask & 0x40000)) {
        _spu_RXX->rxx.reverb.different_reflection1_left = parameters->registers.different_reflection1_left;
    }
    if (all || (mask & 0x80000)) {
        _spu_RXX->rxx.reverb.different_reflection1_right = parameters->registers.different_reflection1_right;
    }
    if (all || (mask & 0x100000)) {
        _spu_RXX->rxx.reverb.comb3_left = parameters->registers.comb3_left;
    }
    if (all || (mask & 0x200000)) {
        _spu_RXX->rxx.reverb.comb3_right = parameters->registers.comb3_right;
    }
    if (all || (mask & 0x400000)) {
        _spu_RXX->rxx.reverb.comb4_left = parameters->registers.comb4_left;
    }
    if (all || (mask & 0x800000)) {
        _spu_RXX->rxx.reverb.comb4_right = parameters->registers.comb4_right;
    }
    if (all || (mask & 0x1000000)) {
        _spu_RXX->rxx.reverb.different_reflection2_left = parameters->registers.different_reflection2_left;
    }
    if (all || (mask & 0x2000000)) {
        _spu_RXX->rxx.reverb.different_reflection2_right = parameters->registers.different_reflection2_right;
    }
    if (all || (mask & 0x4000000)) {
        _spu_RXX->rxx.reverb.apf1_left = parameters->registers.apf1_left;
    }
    if (all || (mask & 0x8000000)) {
        _spu_RXX->rxx.reverb.apf1_right = parameters->registers.apf1_right;
    }
    if (all || (mask & 0x10000000)) {
        _spu_RXX->rxx.reverb.apf2_left = parameters->registers.apf2_left;
    }
    if (all || (mask & 0x20000000)) {
        _spu_RXX->rxx.reverb.apf2_right = parameters->registers.apf2_right;
    }
    if (all || (mask & 0x40000000)) {
        _spu_RXX->rxx.reverb.input_volume_left = parameters->registers.input_volume_left;
    }
    if (all || (mask & 0x80000000)) {
        _spu_RXX->rxx.reverb.input_volume_right = parameters->registers.input_volume_right;
    }
}

// cc: GCC 2.6.3
s32 _spu_t(s32 operation, ...) {
    va_list arguments;
    u32 wait;
    u32 dma_control_word;
    u32 argument;
    u16 control;
    va_start(arguments, operation);
    switch (operation) {
    case PSYQ_SPU_DMA_SET_ADDRESS:
        argument = va_arg(arguments, u32);
        _spu_tsa = argument >> _spu_mem_mode_plus;
        _spu_RXX->rxx.transfer_address = _spu_tsa;
        break;
    case PSYQ_SPU_DMA_WRITE:
        g_psyq_spu_dma_direction = 0;
        wait = 0;
        while (_spu_RXX->rxx.transfer_address != _spu_tsa) {
            if (++wait > PSYQ_SPU_POLL_LIMIT) {
                va_end(arguments);
                return -2;
            }
        }
        control = _spu_RXX->rxx.control;
        control = (control & PSYQ_SPU_TRANSFER_MODE_CLEAR) | PSYQ_SPU_TRANSFER_MODE_DMA_WRITE;
        _spu_RXX->rxx.control = control;
        break;
    case PSYQ_SPU_DMA_READ:
        g_psyq_spu_dma_direction = 1;
        wait = 0;
        while (_spu_RXX->rxx.transfer_address != _spu_tsa) {
            if (++wait > PSYQ_SPU_POLL_LIMIT) {
                va_end(arguments);
                return -2;
            }
        }
        control = _spu_RXX->rxx.control;
        control |= PSYQ_SPU_TRANSFER_MODE_DMA_READ;
        _spu_RXX->rxx.control = control;
        break;
    case PSYQ_SPU_DMA_START_TRANSFER:
        control = g_psyq_spu_dma_direction == 1 ? PSYQ_SPU_TRANSFER_MODE_DMA_READ : PSYQ_SPU_TRANSFER_MODE_DMA_WRITE;
        wait = 0;
        while ((_spu_RXX->rxx.control & PSYQ_SPU_TRANSFER_MODE_MASK) != control) {
            if (++wait > PSYQ_SPU_POLL_LIMIT) {
                va_end(arguments);
                return -2;
            }
        }
        if (g_psyq_spu_dma_direction == 1) {
            _spu_FsetDelayW();
        } else {
            _spu_FsetDelayR();
        }
        /* Reading this pointer slot as a 32-bit value preserves the native transfer setup. */
        argument = va_arg(arguments, u32);
        g_psyq_spu_dma_buffer = (void*)argument;
        argument = va_arg(arguments, u32);
        g_psyq_spu_dma_blocks = (argument >> 6) + ((argument & 0x3f) ? 1 : 0);
        *g_psyq_spu_dma_address_register = (u32)g_psyq_spu_dma_buffer;
        *g_psyq_spu_dma_block_register = (g_psyq_spu_dma_blocks << 16) | 0x10;
        dma_control_word = 0x01000201;
        if (g_psyq_spu_dma_direction == 1) {
            dma_control_word = 0x01000200;
        }
        *g_psyq_spu_dma_control_register = dma_control_word;
        break;
    }
    va_end(arguments);
    return 0;
}

// cc: GCC 2.6.3
void _spu_writeByIO(const u16* source, u32 size) {
    u16 status;
    u16 control;
    s32 chunk;
    s32 i;
    u32 wait;
    const u16* data;
    status = _spu_RXX->rxx.status & PSYQ_SPU_STATUS_MASK;
    data = source;
    _spu_RXX->rxx.transfer_address = _spu_tsa;
    _spu_Fw1ts();
    while (size != 0) {
        chunk = size > PSYQ_SPU_FIFO_CHUNK_BYTES ? PSYQ_SPU_FIFO_CHUNK_BYTES : size;
        for (i = 0; i < chunk; i += 2) {
            _spu_RXX->rxx.transfer_fifo = *data++;
        }
        control = _spu_RXX->rxx.control;
        control = (control & PSYQ_SPU_TRANSFER_MODE_CLEAR) | PSYQ_SPU_TRANSFER_MODE_IO;
        _spu_RXX->rxx.control = control;
        _spu_Fw1ts();
        wait = 0;
        while (_spu_RXX->rxx.status & PSYQ_SPU_STATUS_TRANSFER_BUSY) {
            if (++wait > PSYQ_SPU_POLL_LIMIT) {
                printf(g_psyq_spu_timeout_format, g_psyq_spu_fifo_ready_timeout_name);
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        size -= chunk;
    }
    control = _spu_RXX->rxx.control;
    control &= PSYQ_SPU_TRANSFER_MODE_CLEAR;
    _spu_RXX->rxx.control = control;
    wait = 0;
    while ((_spu_RXX->rxx.status & PSYQ_SPU_STATUS_MASK) != status) {
        if (++wait > PSYQ_SPU_POLL_LIMIT) {
            printf(g_psyq_spu_timeout_format, g_psyq_spu_status_restore_timeout_name);
            break;
        }
    }
}

// cc: GCC 2.6.3
static inline void psyq_spu_copy_reverb_parameters(
    psyq_spu_reverb_parameters_t* destination, const psyq_spu_reverb_parameters_t* source) {
    u8* destination_bytes = (u8*)destination;
    const u8* source_bytes = (const u8*)source;
    u32 size = sizeof(*destination);
    while (size--)
        *destination_bytes++ = *source_bytes++;
}
