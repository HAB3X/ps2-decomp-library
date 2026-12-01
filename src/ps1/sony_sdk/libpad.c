/* libpad: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
int CardObj_CheckAbortOrDispatch(CardObj *arg0) {
    if (arg0->modeAlreadySelected != 0) {
        if (arg0->sequenceStep == 2) {
            return 1;
        }

        arg0->sequenceStep = 0xFE;
        return 0;
    }

    g_MemCardObjResetFn(arg0);
    return 0;
}

// cc: maspsx
void CardObj_EmitCommand45(CardObj *obj) {
    obj->command = 0x45;
    obj->payload_2c = 0;
    obj->payload_2c_len = 0;
}

// cc: maspsx
void CardObj_EmitCommand46(CardObj *obj, unsigned char value) {
    obj->command = 0x46;
    obj->payload_2c = (unsigned char *)obj + 0x24;
    obj->pad_24[0] = value;
    obj->payload_2c_len = 1;
}

// cc: maspsx
void CardObj_EmitCommand47(CardObj *obj, unsigned char value) {
    obj->command = 0x47;
    obj->payload_2c = (unsigned char *)obj + 0x24;
    obj->pad_24[0] = value;
    obj->payload_2c_len = 1;
}

// cc: maspsx
void CardObj_EmitCommand4B(CardObj *obj) {
    obj->command = 0x4B;
    obj->payload_2c = 0;
    obj->payload_2c_len = 0;
}

// cc: maspsx
void CardObj_EmitCommand4C(CardObj *obj, unsigned char value) {
    obj->command = 0x4C;
    obj->payload_2c = (unsigned char *)obj + 0x24;
    obj->pad_24[0] = value;
    obj->payload_2c_len = 1;
}

// cc: maspsx
void CardObj_EmitCommand4D(CardObj *arg0) {
    u8 *value = arg0->requestedActuatorMap;

    arg0->command = 0x4D;
    arg0->payload_2c_len = 6;
    arg0->payload_2c = value;
}

// cc: maspsx
void CardObj_EmitReadIdCommand(CardObj *arg0) {
    int state = arg0->sequenceStep;

    switch (state) {
    case 2:
        arg0->command = 0x44;
        arg0->payload_2c = (unsigned char *)arg0 + 0x51;
        arg0->payload_2c_len = state;
        break;
    case 3:
        arg0->command = 0x4D;
        arg0->payload_2c = arg0->actuatorMap;
        arg0->payload_2c_len = 6;
        break;
    }
}

// cc: maspsx
void CardObj_EmitReadTransferCommand(CardObj *arg0) {
    int state = arg0->sequenceStep;

    switch (state) {
    case 2:
        CardObj_EmitCommand4C(arg0, arg0->infoRecordIndex);
        break;
    case 3:
        CardObj_EmitCommand46(arg0, arg0->infoRecordIndex);
        break;
    case 4:
        if (arg0->combinationBytesRemaining == 0) {
            CardObj_EmitCommand47(arg0, arg0->infoRecordIndex);
        } else {
            CardObj_EmitCommand4B(arg0);
        }
        break;
    }
}

// cc: maspsx
int CardObj_GetChannelId(CardObj *entry) {
    CardObj *candidate;
    int index;
    int value;

    index = 0;
    value = 0x10;
    candidate = g_MemCardObjs;
    for (; index < 2; index++) {
        if (entry == candidate) {
            return value;
        }
        value += 0x10;
        candidate += 1;
    }

    return 0xFF;
}

// cc: maspsx
int CardObj_IsTransferActive(CardObj *obj) {
    int value;
    int field;

    if (obj->currentExtendedId != 0) {
        value = 0xFF;
        field = obj->sequenceStep;
        if (field == value) {
            goto ret_zero;
        }
    }

    return 1;

ret_zero:
    return 0;
}

// cc: maspsx
CardObj *CardObj_LookupByChannelId(int value) {
    CardObj *entry = g_MemCardObjs;

    if ((value & 0xF0) != 0) {
        entry += 1;
    }
    return entry;
}

// cc: maspsx
int CardObj_ReadPayloadByte(CardObj *arg0, int needsAck) {
    int index;
    int mode;
    u8 *ptr;

    index = arg0->payload_index - 3;
    mode = arg0->command;
    if (mode != 0) {
        if (mode == 0x4D) {
            goto mode4D;
        }

    }
    else
    {
mode0:
    if (index < 6) {
        if (arg0->actuatorEnabled[index] == 0) {
            return 0;
        }
    }

    if (index >= arg0->payload_28_len) {
        return 0;
    }
    ptr = arg0->payload_28 + index;

load:
    asm volatile("" : "=r"(ptr) : "0"(ptr));
    return *ptr;

mode4D:
    if (index < arg0->payload_2c_len) {
        ptr = arg0->payload_2c + index;
        goto load;
    }
    return 0xFF;

    }
other:
    if (index >= arg0->payload_2c_len) {
        return 0;
    }
    return arg0->payload_2c[index];
}

// cc: maspsx
void CardObj_ResetFields(CardObj *arg0) {
    int count;
    int value;
    char *ptr;

    if (arg0->communicationState != 0) {
        ptr = (char *)arg0->actuatorMap;
        value = 0xFF;
        count = 5;
        arg0->communicationState = 0;
        arg0->sequenceStep = 0;
        arg0->currentExtendedId = 0;
        arg0->fn_14 = 0;
        arg0->fn_18 = 0;
        arg0->modeCount = 0;
        arg0->currentModeIndex = 0;
        arg0->currentExtendedId = 0;
        arg0->actuatorCount = 0;
        arg0->combinationCount = 0;
        arg0->modeTable = 0;
        arg0->capabilities = 0;
        arg0->combinations = 0;

        do {
            *ptr = value;
            count -= 1;
            ptr += 1;
        } while (count >= 0);
    }
}

// cc: maspsx
void CardObj_SwapByteField(CardObj *obj) {
    u8 command;

    command = obj->command;
    obj->command = 0;
    obj->saved_command = command;
}

// cc: maspsx
void CardObj_WriteCommandByte(CardObj *obj) {
    if (g_PadActivePortIndex == g_MemCardPort1Present && D_8009B228 != 0) {
        D_8009B21C();
        D_8009B218();
    }

    if (g_MemCardDispatchResult != 0) {
        g_MemCardStateDispatchFn(obj->subPorts);
        g_MemCardStateDispatchFn(obj->subPorts + 1);
    }

    if (obj->command == 0) {
        MemCard_WriteByte(obj, 0x42);
    } else {
        MemCard_WriteByte(obj, obj->command);
    }
}

// cc: maspsx
int LIBPAD_PADCMD_text_3A0(CardObj *inPort) {
    register CardObj *port = inPort;
    switch (port->sequenceStep) {
    case 2:
        port->modeTable[port->infoRecordIndex] =
            port->response_3c[5] + (port->response_3c[4] << 8);
        port->infoRecordIndex++;
        if (port->infoRecordIndex >= port->modeCount) {
            port->infoRecordIndex = 0;
            break;
        }
        return 0;
    case 3: {
        PadCapabilityRecord *record =
            port->capabilities + port->infoRecordIndex;
        record->protocol[0] = port->response_3c[4];
        record->protocol[1] = port->response_3c[5] & 127;
        record->payloadBytes = port->response_3c[6];
        record->activationCost = port->response_3c[7];
        {
            register int high = port->response_3c[5];
            record->high_bit = high >> 7;
        }
        port->infoRecordIndex++;
        if (port->infoRecordIndex >= port->actuatorCount) {
            port->infoRecordIndex = 0;
            port->combinationBytesRemaining = 0;
            break;
        }
        return 0;
    }
    case 4: {
        PadCombinationRecord *record = port->combinations + port->infoRecordIndex;
        register u8 *source, *base;
        register int bytes asm("$4");
        unsigned offset;
        if (port->combinationBytesRemaining == 0) {
            {
                register int length = port->response_3c[4];
                bytes = 3;
                port->combinationBytesRemaining = length;
            }
            record->length = port->combinationBytesRemaining;
            {
                register u8 *response = port->response_3c;
                register int index = port->infoRecordIndex;
                source = response + 5;
                if (index == 0) {
                    base = (u8 *)port->combinations;
                    offset = port->combinationCount * 8;
                } else {
                    base = record[-1].data;
                    offset = (record[-1].length + 3) & 0x1fc;
                }
            }
            base = base + offset;
            record->data = base;
            g_PadInfoWriteCursor = base;
        } else {
            register u8 *response = port->response_3c;
            bytes = 6;
            source = response + 2;
        }
        bytes--;
        if (bytes != -1) {
            register u8 **destination = &g_PadInfoWriteCursor;
            do {
                register int remaining = port->combinationBytesRemaining;
                bytes--;
                if (!remaining)
                    goto exhausted;
                {
                    register u8 *dst = *destination;
                    register int value = *source++;
                    asm("" : "=r"(source) : "0"(source));
                    *dst = value;
                    *destination = dst + 1;
                }
                port->combinationBytesRemaining--;
            } while (bytes != -1);
        }

        if (port->combinationBytesRemaining != 0) {
    zero:
        return 0;
        }
    exhausted:
        {
            port->infoRecordIndex++;
            if (port->infoRecordIndex >= port->combinationCount) {
                port->communicationState = 6;
                port->sequenceStep = 254;
                return 0;
            }
            port->combinationBytesRemaining = 0;
        }
        goto zero;
    }
    default:
        return 1;
    }
complete:
    return 1;
}

// cc: maspsx
int LIBPAD_PADIF_text_26C(CardObj *inPort) {
    register CardObj *port = inPort;
    register int mode;
    register int index;
    register int offset;
    register CardObj *other asm("$19");
    register int three;
    register int result;
    register CardObj *arg;
    g_PadPortActuatorMapFn(inPort);
    mode = 0;
    if (g_MemCardCommandByte) {
        register int id = port->response_3c[0];
        {
            register int eight = 8;
            if (id >> 4 == eight) {
                register int command = port->command;
                mode = command == 0;
            }
        }
    }
    if (mode) {
        index = -1;
        offset = -240;
        while (1) {
            if (--g_MemCardWriteBlockCount <= 0)
                break;
        /* Keep the incremented byte cursor: typed indexing changes scheduling. */
        if (index >= 0)
        {
            CardObjAddress at;
            at.obj = port->subPorts;
            at.word += offset;
            g_PadPortActuatorMapFn(at.obj);
        }
        result = MemCard_WriteByte(port, (u8)g_MemCardObjReadPayloadByteFn(port, 1));
        if (result < 0)
            return result;
        setRC2wait(60);
        if (!MemCard_WaitReadyForTransfer())
            goto timeout;
        index++;
        offset += 240;
        if (index < 4)
                continue;
            break;
        }
    }
setup:
    {
        register int original = g_PadActivePortIndex;
        register int opposite;
        opposite = !original;
        if (g_MemCardWriteBlockCount >= 2) {
            register int *count;
            register CardObjAddress table;
            register int scaled;
            table.count = g_MemCardChannelCounts;
            scaled = opposite * 4;
            table.word = scaled + table.word;
            count = table.count;
            {
                register int product = opposite * 15;
                offset = product * 16;
            }
            three = 3;
            do {
                int remaining = *count;
                if (remaining < 0)
                    break;
                if (remaining > 0) {
                    /* Preserve the retail multiply and interior byte cursor. */
                    register int scaled;
                    register CardObjAddress child asm("$3");
                    scaled = remaining * sizeof(CardObj);
                    child.obj = g_MemCardObjArray;
                    child.word = offset + child.word;
                    child.obj = child.obj->subPorts;
                    child.word += scaled;
                    other = child.obj - 1;
                    g_MemCardResponseHandler(other);
                }
                {
                    register int value = *count;
                    if (value != three) {
                    if (value < 4) {
                        arg = port;
                        if (value >= 2)
                            goto call_transfer;
                        if (value < 0)
                            goto call_transfer;
                        goto primary;
                    }
                    arg = port;
                    if (value != 4)
                        goto call_transfer;
                    *count = three;
                    }
                    else
                    {
                paired:
                    do {
                    g_MemCardResponseHandler(other - 1);
                    result = 1;
                    break;
                primary:
                    {
                        register CardObjAddress base asm("$2");
                        base.obj = g_MemCardObjArray;
                        other = (CardObj *)(base.bytes + offset);
                    }
                    g_MemCardResponseHandler(other);
                    g_CardSwapByteFieldFn(other);
                    result = -1;
                    } while (0);
                    *count = result;
                }
            transfer:
                arg = port;
                    }
            call_transfer:
                result = _padSioRW(port, (u8)g_MemCardObjReadPayloadByteFn(arg, mode));
                if (result < 0)
                    return result;
                setRC2wait(60);
                if (!MemCard_WaitReadyForTransfer()) {
                timeout:
                    result = -3;
                    goto done;
                }
                --g_MemCardWriteBlockCount;
            } while (g_MemCardWriteBlockCount >= 2);
        }
    }
    while (--g_MemCardWriteBlockCount > 0) {
        result = _padSioRW(port, (u8)g_MemCardObjReadPayloadByteFn(port, mode));
        if (result < 0)
            return result;
        setRC2wait(60);
        {
            int ready = MemCard_WaitReadyForTransfer();
            if (!ready) {
                result = -3;
                return result;
            }
        }
    }
    MemCard_WaitStatusBit2();
    port->response_3c[port->response_index++] = *g_PadSioDataPtr;
    g_PadDmaCompleteFn(0);
    result = 0;
done:
    return result;
}

// cc: maspsx
void LIBPAD_PADPORTD_text_388(CardObj *port) {
    register int limit, i, j, mask asm("$7"), active asm("$6");
    register int count;
    register int offset;
    register int one;
    register u8 *map, *data;
    bzero(port->actuatorEnabled, 6);
    if (port->currentExtendedId && port->payload_28) {
        limit = 6;
        if (port->payload_28_len < 7) {
            asm("" ::: "memory");
            limit = port->payload_28_len;
        }
        i = 0;
        if (port->actuatorCount) {
            one = 1;
            offset = 0;
            do {
                CardObjAddress capability;
                active = 0;
                mask = 1;
                capability.capability = port->capabilities;
                capability.word = offset + capability.word;
                if (capability.capability->payloadBytes)
                    mask = 255;
                map = port->actuatorMap;
                data = port->payload_28;
                j = 0;
                if (limit) {
                    while (1) {
                        if (*map != i || !(*data & mask)) {
                            map++;
                            j++;
                            data++;
                            if (j < limit)
                                continue;
                        } else
                            goto selected;
                        break;
                    }
                }
            search_done:
                if (active) {
                    CardObjAddress costRecord;
                    int total;
                    costRecord.capability = port->capabilities;
                    costRecord.word = offset + costRecord.word;
                    total = g_PadActuatorCostTotal + costRecord.capability->activationCost;
                    if (total < 61)
                        g_PadActuatorCostTotal = total;
                    else {
                        goto deny;
                    selected:
                        active = 1;
                        goto search_done;
                    deny:
                        active = 0;
                    }
                    if (active) {
                        map = port->actuatorMap;
                        data = port->actuatorEnabled;
                        j = 0;
                        if (limit)
                            do {
                                int same = *map == i;
                                map++;
                                if (same)
                                    *data = one;
                                j++;
                                data++;
                            } while (j < limit);
                    }
                }
                count = port->actuatorCount;
                asm("" : "=r"(i) : "0"(i), "r"(count));
                i++;
                offset += 5;
            } while (i < count);
        }
    } else {
        if (((unsigned)(port->currentId - 4) < 2 || port->currentId == 7) &&
            !port->currentExtendedId && port->payload_28_len >= 2) {
            if ((port->payload_28[0] & 192) == 64 && (port->payload_28[1] & 1) &&
                g_PadActuatorCostTotal + 10 < 61) {
                port->actuatorEnabled[1] = 1;
                port->actuatorEnabled[0] = 1;
                g_PadActuatorCostTotal += 10;
            }
        } else {
            asm("" ::: "memory");
            if (port->currentId == 3)
                port->actuatorEnabled[0] = 1;
            else if (!port->currentExtendedId) {
                register int value = 1;
                register int k asm("$3") = 5;
                /* Byte cursor over the object, offset by the flag index. */
                register CardObjAddress cursor;
                cursor.obj = port;
                cursor.word += 5;
                do {
                    cursor.bytes[PE1_OFFSETOF(CardObj, actuatorEnabled)] = value;
                    k--;
                    cursor.bytes--;
                } while (k >= 0);
            }
        }
    }
}

// cc: maspsx
void LIBPAD_PADSEQD_text_108(CardObj *port) {
    int old = port->currentId;
    int i;
    int mode = port->response_3c[0] >> 4;
    port->currentId = mode;
    if (mode == 15)
        port->currentId = old;
    else {
        port->output_30[0] = 0;
        port->output_30[1] = port->response_3c[0];
        for (i = 2; i < port->response_index; i++)
            port->output_30[i] = port->response_3c[i];
    }
    if ((port->response_3c[1] == 0 && (port->sequenceStep != 1 || port->fn_14 != 0) &&
        port->pad_50[0] == 0) ||
        (!CardObj_IsTransferActive(port) && !port->saved_command && !port->retryCount &&
        port->currentId != old))
        g_MemCardObjResetFn(port);
    port->retryCount = 0;
    if ((u8)(port->sequenceStep - 2) < 252 && port->response_3c[0] != 0xf3)
        g_MemCardObjResetFn(port);
    {
        register int state = port->sequenceStep;
        register int one;
        register int value asm("$2");
        if (state != 0 && state != 255 && !port->command)
            return;
        one = 1;
        if (state != one) {
        if (state < 2) {
            value = 254;
            asm("" : : "r"(value));
            if (state == 0)
                goto idle;
            goto advance;
        }
        value = 254;
        if (state == value)
            goto terminal;
        if (state == 255)
            return;
        goto advance;
    idle:
        if (!port->currentId)
            return;
        value = port->sequenceStep;
        port->communicationState = one;
        value++;
        port->sequenceStep = value;
        return;
        }
    initial:
        value = port->sequenceStep;
        port->infoRecordIndex = 0;
    increment:
        value++;
        port->sequenceStep = value;
        return;
    terminal:
        value = 255;
        port->sequenceStep = value;
        return;
    advance:
        if (port->fn_18)
            value = port->fn_18(port);
        else
            value = _padRecvAtLoadInfo(port);
        port->sequenceStep += value;
    }
}

// cc: maspsx
int LIBPAD_PADSEQD_text_34(CardObj *obj) {
    register int compare asm("$2");
    int state;

    compare = 0xF3;
    if (obj->response_3c[0] == compare) {
        compare = obj->currentId;
        if (compare == 0) {
            goto emit_zero;
        }
    }

    state = obj->sequenceStep;
    compare = 1;
    if (state != compare) {
    compare = state < 2;
    if (compare != 0) {
    if (state == 0) {
        return 0;
    }
    goto dispatch;

    }
high_state:
    compare = 0xFE;
    if (state == compare) {
        goto emit_zero;
    }
    compare = 0xFF;
    if (state == compare) {
        return 0;
    }

    }
    else
    {
emit_one:
    asm volatile("" : : "r"(compare));
    _padCmdParaMode(obj, 1);
    return 0;

emit_zero:
    asm volatile("" : : "r"(compare));
    _padCmdParaMode(obj, 0);
    return 0;

    }
dispatch:
    if (obj->fn_14 != 0) {
        obj->fn_14(obj);
    } else {
        _padSendAtLoadInfo(obj);
    }

done:
    return 0;
}

// cc: maspsx
int MemCard_DmaCompleteCallback(int result) {
    register int callbackResult asm("$5") = result;
    CardObj *objects;
    int ignoredResult;
    int *channelResults;
    CardObj *obj;
    int index;
    MemCardSioRegisters *control;
    int limit;
    int offset;
    int nextResult;
    int cleared;

    objects = &g_MemCardObjs[0];
    ignoredResult = -9;
    channelResults = &g_MemCardChannelCounts[0];

    do {
        index = g_PadActivePortIndex;
        offset = index * sizeof(CardObj);
        obj = (CardObj *)(offset + (int)objects);

        if (callbackResult != ignoredResult) {
            cleared = callbackResult == 0;
            if (cleared) {
                channelResults[index] = 0;
            } else {
                _dirFailAuto(obj);
                CardObj_SwapByteField(obj);
            }
        }

        asm("" : "=r"(control), "=r"(index) : "0"(g_CardSioRegsPtr), "1"(g_PadActivePortIndex));
        g_MemCardCommandStep = 0;
        asm volatile("" : : : "memory");
        control->control = 0;
        limit = g_MemCardPort2Present;
        index += 1;
        g_PadActivePortIndex = index;
        asm volatile("" : : : "memory");
        if (limit >= index) {
            nextResult = _padInitSioMode(
                (CardObj *)((((index << 4) - index) << 4) + (int)objects));
        } else {
            nextResult = 1;
        }
        callbackResult = 0xFFFF;
        asm("" : "=r"(callbackResult) : "0"(callbackResult));
    } while (nextResult == 0);

    return nextResult;
}

// cc: maspsx
int MemCard_ReadByteWithCallbackValue(CardObj *port) {
    g_MemCardDispatchResult = g_MemCardStateDispatchFn(port);
    return _padSioRW(port, -2);
}

// cc: maspsx
void MemCard_RunCommandStep(CardObj *port) {
    register int *index asm("$5") = &g_MemCardCommandStep;
    register int count;
    register int result;
    register int (*next)(void) asm("$2");
    count = *index;
    next = g_MemCardCommandStepHandlers[count];
    *index = count + 1;
    result = next();
    if (result >= 0) {
        if (g_MemCardCommandStep) {
            setRC2wait(60);
            if (!MemCard_WaitReadyForTransfer())
                g_PadDmaCompleteFn(-3);
        }
        if (g_MemCardCommandStep >= 5)
            g_MemCardCommandStep--;
    } else
        g_PadDmaCompleteFn(result);
}

// cc: maspsx
int MemCard_TimerCallback(void) {
    int index;
    int limit;
    int *timer;
    void *obj;
    int active;
    int one;

    active = g_MemCardPort1Present;
    one = 1;
    g_MemCardCallbackPending = one;
    if (active != 0) {
        timer = &g_PadPortIdleFrames[0];
        active = *timer;
        if (active < 0x96) {
            one = active + 1;
            *timer = one;
        }
    }

    if (g_MemCardPort2Present == 0) {
        timer = &g_PadPortIdleFrames[1];
        active = *timer;
        if (active < 0x96) {
            one = active + 1;
            *timer = one;
        }
    }

    if (g_MemCardServiceReady != 0) {
        index = g_MemCardPort1Present;
        limit = g_MemCardPort2Present;
        if (limit >= index) {
            obj = (void *)((int)g_MemCardObjArray + (((index << 4) - index) << 4));
            g_MemCardCommandStep = 0;
            g_PadActivePortIndex = index;
            if (_padInitSioMode(obj) == 0) {
                g_PadDmaCompleteFn(0xFFFF);
            }

            g_PadActuatorCostTotal = 0;
            while (g_MemCardPort2Present >= g_PadActivePortIndex) {
                index = g_PadActivePortIndex;
                obj = (void *)((int)g_MemCardObjArray + (((index << 4) - index) << 4));
                MemCard_RunCommandStep(obj);
            }
            g_MemCardSioRegs->baud = 0x88;
        }
    }

    return 0;
}

// cc: maspsx
int MemCard_TimerReadyCallback(void) {
    MemCardInterruptRegisters *state = g_MemCardState;

    if ((state->mask & 1) == 0) {
        return 0;
    }
    if ((state->status & 1) == 0) {
        return 0;
    }
    if (g_PadMainHook != 0) {
        g_PadMainHook();
    }
    return 1;
}

// cc: maspsx
int MemCard_WaitReadyForTransfer(void)
{
  register MemCardInterruptRegisters *state;
  MemCardSioRegisters *regs;
  MemCardSioRegisters *check_regs;
  int value;
  unsigned char status;
  state = g_MemCardState;
  regs = g_MemCardSioRegs;
  value = -0x81;
  state->status = value;
  status = regs->status;
  status &= 0x80;
  while (status != 0)
  {
    if (chkRC2wait() != 0)
    {
      return 0;
    }
    check_regs = g_MemCardSioRegs;
    status = check_regs->status;
    status &= 0x80;
  }
  regs = g_MemCardSioRegs;

  regs->control |= 0x10;
  return 1;
}

// cc: maspsx
void MemCard_WaitStatusBit2(void) {
    MemCardSioRegisters *ptr = g_MemCardSioRegs;

    /* Keep the poll loop target on the lhu, not the load-delay nop. */
    while ((ptr->status & 2) == 0) {
    }
}

// cc: maspsx
int MemCard_WriteByte(CardObj *obj, int value)
{
    MemCardSioRegisters *sio;
    MemCardInterruptRegisters *irq;
    volatile u16 *counter;
    volatile u16 *target;
    volatile u16 *mode;
    u32 start;
    u32 limit;
    u32 ticks;
    u32 wrap;
    int baud;
    int received;
    int first_byte;
    u16 poll_status;

    first_byte = obj->response_3c[0];
    baud = 0x88;
    if ((first_byte >> 4) == 8 && obj->response_index >= 9)
        baud = 0x22;

    {
        MemCardSioRegisters *ready_sio = D_8009B250;
        do {
            poll_status = ready_sio->status;
        } while ((poll_status & 2) == 0);
    }
    setRC2wait(400);

    sio = D_8009B250;
    received = sio->data;
    if (obj->response_index != 0 || (received >> 4) != 8) {
    sio->baud = baud;
    } else {
    sio->baud = 0x22;
    }

    irq = D_8009B24C;
    if (!(irq->status & 0x80)) {
        register MemCardInterruptRegisters *poll_irq;
        counter = (volatile u16 *)0x1F801120;
        target = (volatile u16 *)0x1F801128;
        wrap = 0x10000;
        mode = (volatile u16 *)0x1F801124;
        poll_irq = irq;
        start = g_TimerTimeoutStart;
        limit = g_TimerTimeoutLimit;
        do {
            ticks = *counter;
            if (ticks < start) {
                if (*target != 0)
                    ticks += *target;
                else
                    ticks += wrap;
            }
            if (*mode & 0x200) {
                if (ticks - start >= limit)
                    return -2;
            }
            if (((ticks - start) >> 3) >= limit)
                return -2;
        } while (!(poll_irq->status & 0x80));
    }

    if (obj->currentId != 8 && g_MemCardCommandStep == 2) {
        setRC2wait(60);
        while (!chkRC2wait()) { }
    }

    D_8009B250->data = value;
    obj->payload_index++;
    if (obj->response_index != 0xFF) {
        /* The response cursor is read again after the payload update. */
        asm volatile("" ::: "memory");
        obj->response_3c[obj->response_index] = received;
    }
    obj->response_index++;
    return received;
}

// cc: maspsx
int MemCard_WriteByteWithAckCheck(CardObj *obj) {
    register CardObj *card asm("$16");
    CardObj *call_obj;
    int needs_ack;
    int value;
    register int result asm("$3");
    int ret;
    register u32 zero asm("$0");
    card = obj;
    needs_ack = 0;
    if ((card->response_3c[0] >> 4) == 8) {
        needs_ack = card->command < 1;
    }

    asm volatile("" : : : "$4");
    call_obj = card;
    value = g_MemCardObjReadPayloadByteFn(call_obj, needs_ack);
    call_obj = card;
    result = MemCard_WriteByte(call_obj, value & 0xFF);
    /* Match debt: architectural zero keeps the result copy in the first
     * branch delay slot; the barriers preserve the shared return path. */
        ret = 90;
    asm volatile("" : "=r"(ret) : "0"(ret));
    if (result == ret) {
        ret = result + zero;
        return ret;
    }
    ret = result + zero;
    asm volatile("" : "=r"(result), "=r"(ret) : "0"(result), "1"(ret));
    if (result != 0) {
    /* Retail returns -9 for positive values other than 90, and preserves
     * negative values. The BGEZ delay slot assigns -9 before branching. */
    ret = -9;
    if (result < 0) {
    ret = result;
    }
    }
done:
    return ret;
}

// cc: maspsx
int MemCard_WriteDataAndGetSize(CardObj *obj) {
    int result;
    int blockCount;
    int value;

    if (g_MemCardDispatchResult != 0) {
        g_MemCardStateDispatchFn(obj->subPorts + 2);
        g_MemCardStateDispatchFn(obj->subPorts + 3);
    }

    value = 0;
    if (obj->command == 0) {
        value = g_MemCardCommandByte;
    }

    result = MemCard_WriteByte(obj, value);
    if (result < 0) {
        return result;
    }
    if ((result & 0xF0) == 0) {
        return -9;
    }

    blockCount = (result & 0xF) << 1;
    g_MemCardWriteBlockCount = blockCount;
    if (blockCount == 0) {
        g_MemCardWriteBlockCount = 0x20;
    }
    return 0;
}

// cc: GCC 2.7.
int PadInfoAct(int port, int actno, int term)
{
    _PadDev *d = _padFuncPort2Info(port);
    if (actno < 0)
        return d->nact;
    if (actno < (int)d->nact) {
        unsigned char *e = d->act_tbl + actno * 5;
        switch (term) {
        case 1: return e[0];
        case 2: return e[1];
        case 3: return e[2];
        case 4: return e[3];
        case 5: return e[4];
        }
    }
    return 0;
}

// cc: maspsx
s32 Render_CheckParticleBounds(CardObj *arg0) {
    s32 i;
    s32 ff;
    u8 *cursor;
    s32 matched;
    s32 remaining;
    s32 written;
    s32 needed;
    register u8 *out asm("$6");
    register s32 limit;

    i = 0;
    if (arg0->actuatorCount != 0) {
        ff = 0xFF;
        do {
            cursor = arg0->requestedActuatorMap;
            matched = 0;
            remaining = 5;
            do {
                if (*cursor++ == i) {
                    matched += 1;
                }
                remaining -= 1;
            } while (remaining >= 0);
            needed = arg0->capabilities[i].payloadBytes;
            cursor = arg0->requestedActuatorMap;
            written = 0;
            if (needed == 0) {
                needed = 1;
            }
            out = (u8 *)arg0;
            do {
                if (*cursor++ == i) {
                    if (matched < needed) {
                        out[PE1_OFFSETOF(CardObj, actuatorMap)] = ff;
                        matched -= 1;
                    } else {
                        out[PE1_OFFSETOF(CardObj, actuatorMap)] = i;
                    }
                }
                written += 1;
                out += 1;
            } while (written < 6);
            limit = arg0->actuatorCount;
            i += 1;
        } while (i < limit);
    }
    arg0->sequenceStep = 0xFE;
    return 0;
}

// cc: GCC 2.7.
extern int _dirCheck(unsigned char *info)
{
    int r;

    if ((*(unsigned short *)(info + 0xe6) == 0) ||
        (info[0x46] != 0xff)) {
        r = 1;
    } else {
        r = 0;
    }
    __asm__("" : "=r"(r) : "0"(r));
    return r;
}

// cc: GCC 2.7.
extern int _dirFailAuto(unsigned char *info)
{
    unsigned char st;
    unsigned cnt;
    int r;
    unsigned char *padbuf;

    *(int *)(info + 0x4c) = *(int *)(info + 0x4c) + 1;

    st = info[0x46];
    if (st != 0) {
        if (st == 1) {
            cnt = info[0x4a];
            if (1 < cnt) {
                info[0x49] = 2;
                r = 0xff;
                /* identity launder: keeps ONE pseudo serving the sb AND the
                   return (13B) -- unlaundered this is 16 diffs, see the note */
                __asm__("" : "=r"(r) : "0"(r));
                info[0x46] = r;
                return r;
            }
            r = cnt + 1;
            info[0x4a] = (unsigned char)r;
            return r;
        }
        cnt = info[0x4a];
        if (cnt < 4) {
            r = cnt + 1;
            info[0x4a] = (unsigned char)r;
            return r;
        }
        if (info[0x49] != 0)
            _padFuncClrInfo(info);
    }
    if ((*(unsigned char **)(info + 0x3c))[0] == (unsigned char)0xf3)
        return 0xf3;
    (*(unsigned char **)(info + 0x30))[0] = 0xff;
    padbuf = *(unsigned char **)(info + 0x30);
    padbuf[1] = 0;
    info[0xe8] = 0;
    return (int)padbuf;
}

// cc: GCC 2.7.
extern unsigned _dirRecvAuto(unsigned char *info)
{
    int            prev_e8 = info[0xe8];
    unsigned char  mode    = (*(unsigned char **)(info + 0x3c))[0] >> 4;
    int            st;   /* MATCH: signed -- the oracle's bound test is `slti ,2`, not sltiu */
    unsigned       r;

    /* MATCH (w51-a5): the rx (+0x3c) and padbuf (+0x30) pointers are RE-READ AT EVERY USE --
     * the oracle reloads BOTH inside the copy loop, once per iteration (the `sb` into padbuf
     * may-alias the pointer fields, so cse cannot keep them).  Caching them in locals was the
     * 9-instruction shortfall. */
    info[0xe8] = mode;
    if (mode == 0xf) {
        info[0xe8] = (unsigned char)prev_e8;     /* no controller: keep last type */
    } else {
        int i;
        (*(unsigned char **)(info + 0x30))[0] = 0;
        (*(unsigned char **)(info + 0x30))[1] = (*(unsigned char **)(info + 0x3c))[0];
        for (i = 2; i < (int)info[0x44]; i++)
            (*(unsigned char **)(info + 0x30))[i] = (*(unsigned char **)(info + 0x3c))[i];
    }

    if (((*(unsigned char **)(info + 0x3c))[1] == 0 &&
         ((info[0x46] != 1 || *(int *)(info + 0x14) != 0) && info[0x50] == 0)) ||
        (_dirCheck(info) == 0 && info[0x37] == 0 && info[0x4a] == 0 &&
         info[0xe8] != prev_e8)) {
        _padFuncClrInfo(info);
    }
    info[0x4a] = 0;

    if (info[0x46] == 0xff)
        return 0xff;
    if ((unsigned char)(info[0x46] - 2) < 0xfc &&
        (*(unsigned char **)(info + 0x3c))[0] != (unsigned char)0xf3)
        _padFuncClrInfo(info);
    if (info[0x46] != 0 && info[0x36] == 0)
        return info[0x36];   /* MATCH (w62-a4): RETURN THE TESTED BYTE, not a literal 0 -- see
                              * the header note.  cse's record_jump_equiv knows the compared
                              * register holds 0 on this edge, so the value costs NOTHING and
                              * retail's `nop` delay slot is restored.  `return 0;` made reorg
                              * eager-steal an `addu $v0,$zero,$zero` into that slot. */

    st = info[0x46];
    switch (st) {
    case 0:
        info[0x49] = 1;
        r = info[0x46] + 1;                      /* MATCH: the oracle RE-READS +0x46 for the bump
                                                  * (`lbu; addiu ,1; sb`) in both arms, sharing one
                                                  * increment block -- not `st + 1` */
        info[0x46] = (unsigned char)r;
        return r;
    case 1:
        info[0x47] = 0;
        r = info[0x46] + 1;
        info[0x46] = (unsigned char)r;
        return r;
    case 0xfe:
        r = 0xff;
        info[0x46] = (unsigned char)r;
        return r;
    default:
        break;
    }
    if (*(void **)(info + 0x18) != 0)
        r = (*(unsigned (**)(unsigned char *))(info + 0x18))(info);
    else
        r = _padRecvAtLoadInfo(info);
    info[0x46] = info[0x46] + (unsigned char)r;
    return r;
}

// cc: GCC 2.7.
extern int _dirSendAuto(unsigned char *info)
{
    unsigned char st;
    /* MATCH (strict target): assigning the shared call argument on BOTH incoming edges
     * keeps the case-0xfe `addu a0,s0,zero` in its predecessor block.  The earlier
     * unconfigured edge can then branch directly to the `jal`, as retail does.  Using
     * `info` directly normalized PASS but targeted the preceding `addu` (one word short). */
    unsigned char *arg;
    unsigned char *rx = *(unsigned char **)(info + 0x3c);

    if (rx[0] == (unsigned char)0xf3) {          /* controller present */
        if (info[0xe8] == 0) {                   /* unconfigured: shares the st==0xfe call site */
            arg = info;
            goto reenter_cfgmode;
        }
        if (info[0x49] == 2) {
            /* MATCH: keeps retail's redundant `addu $a0,$s0,$zero` in the jalr delay slot */
            _padFuncClrInfo(info);
        }
    }

    st = info[0x46];
    switch (st) {
    case 1:
        _padCmdParaMode(info, 1);
        return 0;
    case 0:
        return 0;
    case 0xfe:
        arg = info;
    reenter_cfgmode:
        _padCmdParaMode(arg, 0);
        return 0;
    case 0xff:
        return 0;
    default:
        break;
    }
    if (*(void **)(info + 0x14) != 0)
        (*(int (**)(unsigned char *))(info + 0x14))(info);
    else
        _padSendAtLoadInfo(info);
    return 0;
}

// cc: MASPSX
s32 _padActAlignComplete(void *raw)
{
    PadChannel *state=raw;
    s32 group, minimum, remaining, i;
    u8 *slots;

    /* Groups with fewer slots than their minimum are marked unassigned. */
    group = 0;
    if (state->entry_countE9 != 0) {
        do {
            slots = state->layout20;
            remaining = 0;
            for (i = 5; i >= 0; i--) {
                if (*slots++ == group) remaining++;
            }
            minimum = state->entries04[group].all_bits02;
            slots = state->layout20;
            if (minimum == 0) minimum = 1;
            i = 0;
            do {
                if (*slots++ == group) {
                    if (remaining < minimum) {
                        state->output54.fields.payload[i] = 0xFF;
                        remaining--;
                    } else {
                        state->output54.fields.payload[i] = group;
                    }
                }
                i++;
            } while (i < 6);
            group++;
        } while (group < state->entry_countE9);
    }
    state->phase = 0xFE;
    return 0;
}

// cc: MASPSX
void _padActAlignUpdate(void *raw) {
    PadChannel *channel=raw;
    channel->command37=0x4D;
    channel->length36=6;
    channel->data2C=channel->layout20;
}

// cc: MASPSX
void _padAdvanceChannel(s32 command)
{
    /* ASM_BARRIER: retain the incoming command in a1 until first-pass dispatch. */
    register s32 mode __asm__("$5") = command;
    enum { SKIP_CLEANUP = -9 };
    s32 current;
    /* ASM_BARRIER: retain the control pointer in v0 until its halfword store. */
    register SerialPortRegisters *control __asm__("$2");
    s32 status;
    PadChannel *channel;
    do {
        channel = &PadChannelRecordArray[PadActiveChannel];
        if (mode != SKIP_CLEANUP) {
            if (mode == 0) {
                s32 *slot = &PadMultitapSlotIndex[PadActiveChannel];
                /* ASM_BARRIER: preserve a literal zero store after command dispatch. */
                __asm__("" : "+r"(mode));
                *slot = 0;
            } else {
                _dirFailAuto((u8 *)channel);
                _padSaveCommand(channel);
            }
        }
        control = D_800ABD00;
        current = PadActiveChannel;
        PadRecvStage = 0;
        control->control = 0;
        /* ASM_BARRIER: finish control publication before reading the live bound. */
        __asm__("" : : : "memory");
        {
            s32 bound = PadLastChannel;
            current++;
            PadActiveChannel = current;
            if (bound >= current) {
                status = _padInitSioMode(&PadChannelRecordArray[current]);
                mode = 0xFFFF;
            } else {
                status = 1;
                mode = 0xFFFF;
            }
        }
    } while (!status);
}

// cc: MASPSX
void _padAllocGates(void *argument) {
    PadChannel *record=argument;
    s32 i,j,found,mask;
    s32 value;
    s32 one;
    s32 length;
    /* ASM_BARRIER: keep the gate cursor in A0 across both write loops. */
    register u8 *mapping,*data,*gates asm("$4");
    PsyqBzero((record->output54.fields.gates+3),6);
    if(record->pending && record->data28) {
        length=6;
        if(record->length34<7)length=record->length34;
        i=0;
        if(record->entry_countE9) {
            one=1;
            do {
                found=0;
                mask=1;
                if(record->entries04[i].all_bits02)mask=255;
                mapping=record->output54.fields.payload;
                data=record->data28;
                j=0;
                if(length) {
scan:
                    if(*mapping==i) {
                        if(!(*data&mask))goto miss;
                        goto matched;
                    } else {
miss:
                        mapping++;j++;data++;
                        if(j<length)goto scan;
                    }
                }
scan_done:
                if(found) {
                    value=((u32)PadTotalGateCost+record->entries04[i].cost03);
                    if(value<61) {
                        PadTotalGateCost=value;
                        goto reserved;
matched:
                        found=1;goto scan_done;
                    } else found=0;
reserved:
                    if(found) {
                        mapping=record->output54.fields.payload;
                        gates=(u8 *)record;
                        gates+=RR_FIELD_OFFSET(PadChannel,output54.fields.gates[3]);
                        j=0;
                        if(length) {
                            do {
                                s32 selected=*mapping;
                                mapping++;
                                if(selected==i)*gates=one;
                                j++;gates++;
                            } while(j<length);
                        }
                    }
                }
                i++;
            } while(i<record->entry_countE9);
        }
        goto out;
    }
    value=record->responseE8;
    if((value-4U)<2U || value==7) {
        if(!record->pending && record->length34>=2) {
            data=record->data28;
            if((data[0]&0xC0)==0x40 && (data[1]&1) && (s32)(PadTotalGateCost+10U)<61) {
                s32 enable=1;
                (record->output54.fields.gates+3)[1]=enable;
                (record->output54.fields.gates+3)[0]=enable;
                PadTotalGateCost=PadTotalGateCost+10U;
            }
            goto out;
        }
    }
    if(((volatile PadChannel *)record)->responseE8==3) {(record->output54.fields.gates+3)[0]=1;goto out;}
    if(!record->pending) {
        s32 fill=1;
        j=5;
        gates=(u8 *)record+5;
        do {gates[RR_FIELD_OFFSET(PadChannel,output54.fields.gates[3])]=fill;j--;gates--;}while(j>=0);
    }
out:
    ;
}

// cc: MASPSX
s32 _padChannelBusy(void *channel) {
    const PadChannel *state = channel;
    if (state->pending == 0 || state->phase != 0xFF) return 1;
    return 0;
}

// cc: MASPSX
s32 _padChannelDispatch(void *a0) {
    PadChannel *state=a0;
    /* ASM_BARRIER: Separate the saved channel from the early-call argument. */
    __asm__("" : "+r"(state));
    if(*state->packet==0xF3) {
        if(!state->responseE8)goto Y;
        if(state->phase==0xFF)goto zero;
        if(state->state49==2)PadResetChannelFn(state);
    }
    switch(state->phase) {
    case 1:
        _padCmdParaMode(state,1);
        return 0;
    case 0xFE:goto zero;
    case 0:case 0xFF:return 0;
    default:goto other;
    }
zero:
    a0=state;
Y:
    _padCmdParaMode(a0,0);
    return 0;
other:
    if(!state->update14)goto fallback;
    state->update14(state);
    goto out;
fallback:
    _padSendAtLoadInfo((unsigned char *)state);
out:
    return 0;
}

// cc: MASPSX
s32 _padChannelToPort(void *channel) {
    s32 i = 0;
    s32 port = 0x10;
    PadChannel *record = PadChannelRecordArray;

    for (; i < 2; i++) {
        if (channel == record) return port;
        port += 0x10;
        record++;
    }
    return 0xFF;
}

// cc: GCC 2.7.
extern int _padChkVsync(void)
{
    int ran = _padVbExec;

    _padVbExec = 0;
    return ran;
}

// cc: GCC 2.7.
extern int _padClrIntSio0(void)
{
    unsigned char *ir = _padIntRegs;
    unsigned char *sio = _padSioRegs;

    *(volatile unsigned int *)(ir + 0x00) = 0xffffff7f;
    if ((*(volatile unsigned short *)(sio + 0x04) & 0x80) != 0) {
        do {
            if (chkRC2wait() != 0)
                return 0;
        } while ((JOY_STAT & 0x80) != 0);
    }
    JOY_CTRL = JOY_CTRL | 0x10;
    return 1;
}

// cc: MASPSX
void _padCmd45(void *channel) {
    PadChannel *state=channel;
    state->command37=0x45;
    state->data2C=0;
    state->length36=0;
}

// cc: MASPSX
void _padCmd46(void *channel, s32 value) {
    PadChannel *state=channel;
    state->command37=0x46;
    state->data2C=&state->argument24;
    state->argument24=value;
    state->length36=1;
}

// cc: MASPSX
void _padCmd47(void *channel, s32 value) {
    PadChannel *state=channel;
    state->command37=0x47;
    state->data2C=&state->argument24;
    state->argument24=value;
    state->length36=1;
}

// cc: GCC 2.7.
extern int _padCmd4B(unsigned char *info)
{
    int r = 0x4b;                       /* one li v0,0x4b reused for the 0x36 store AND the return */
    info[0x36] = (unsigned char)r;
    *(int *)(info + 0x2c) = 0;
    info[0x35] = 0;
    return r;
}

// cc: MASPSX
void _padCmd4C(void *channel, s32 value) {
    PadChannel *state=channel;
    state->command37=0x4C;
    state->data2C=&state->argument24;
    state->argument24=value;
    state->length36=1;
}

// cc: GCC 2.7.
extern int _padCmdGetDescR0(unsigned char *info, int idx)
{
    int r;
    info[0x36] = 0x46;
    *(unsigned char **)(info + 0x2c) = info + 0x24;
    r = 1;
    info[0x24] = (unsigned char)idx;
    info[0x35] = (unsigned char)r;
    return r;
}

// cc: GCC 2.7.
extern int _padCmdGetDescR1(unsigned char *info, int idx)
{
    int r;
    info[0x36] = 0x47;
    *(unsigned char **)(info + 0x2c) = info + 0x24;
    r = 1;
    info[0x24] = (unsigned char)idx;
    info[0x35] = (unsigned char)r;
    return r;
}

// cc: GCC 2.7.
extern int _padCmdGetStatus(unsigned char *info)
{
    int r = 0x45;                       /* one li v0,0x45 reused for the 0x36 store AND the return */
    info[0x36] = (unsigned char)r;
    *(int *)(info + 0x2c) = 0;
    info[0x35] = 0;
    return r;
}

// cc: GCC 2.7.
extern int _padCmdParaMode(unsigned char *info, int para)
{
    int r;
    info[0x36] = 0x43;
    *(unsigned char **)(info + 0x2c) = info + 0x24;
    r = 1;
    info[0x24] = (unsigned char)para;
    info[0x35] = (unsigned char)r;
    return r;
}

// cc: GCC 2.7.
extern int _padCmdSetMap(unsigned char *info, int idx)
{
    int r;
    info[0x36] = 0x4c;
    *(unsigned char **)(info + 0x2c) = info + 0x24;
    r = 1;
    info[0x24] = (unsigned char)idx;
    info[0x35] = (unsigned char)r;
    return r;
}

// cc: GCC 2.7.
extern int _padGetActSize(unsigned char *info)
{
    int nmode = info[0xe3];
    int nact  = info[0xe9];
    int accum = *(int *)(info + 0xec);
    int a = ((nmode + 1) >> 1) << 2;
    int b = ((nact * 5 + 3) & 0xffc) + 4;
    return a + b + accum;
}

// cc: MASPSX
u32 _padGetTxByte(const PadChannel *channel, s32 transferMode) {
    u32 phase=channel->b45;
    s32 index;
    u32 command=channel->command37;
    const u8 *p;
    u32 result;
    index=phase-3;
    switch(command) {
    case 0:
        if(index<6 && channel->output54.fields.gates[index+3]==0) {result=0;goto out;}
        if(index>=channel->length34) {result=0;goto out;}
        p=channel->data28+index;
load:
        result=*p;
        /* ASM_BARRIER: Retain the separate shared-load return for command zero and M. */
        __asm__ volatile("" : : "r"(result) : "memory");
        goto out;
    case 0x4D:
        if(index>=channel->length36) {result=255;goto out;}
        p=channel->data2C+index;
        goto load;
    default:
        if(index>=channel->length36) {result=0;goto out;}
        result=channel->data2C[index];
    }
out:
    return result;
}

// cc: GCC 2.7.
extern void _padInitDirSeq(void)
{
    _padFuncSendAuto = _dirSendAuto;
    _padFuncChkEng   = _dirCheck;
    _padFuncRecvAuto = _dirRecvAuto;
}

// cc: MASPSX
void _padInitMtapSeq(void) {
    D_80063F80 = func_80017B78;
    D_80063F84 = func_8001851C;
    D_80063F88 = func_80017DE8;
}

// cc: GCC 2.7.
extern int _padInitSioMode(unsigned char *info)
{
    int ix;              /* MATCH (W72-A17): the fix-table BYTE index, computed INSIDE the
                          * do{}while(0) wrapper -- see the wrapper comment below. */

    JOY_CTRL = 0x40;
    JOY_CTRL = 0;
    JOY_MODE = 0xd;
    JOY_BAUD = 0x88;
    setRC2wait(info[0xe8] == 8 ? 0x50 : 0x91);
    /* MATCH (w64-a7): do{}while(0) DEPTH WRAPPER -- ZERO instructions (loop.c strips the
       phony loop) but flow.c weights refs by loop depth, which lifts the HImode ctrl
       constant's allocno over the _padSioRegs value's and hands it retail's $v1.  Both
       pseudos tie at pri .5000 without it and the tie is broken by allocno NUMBER.  DO NOT
       unwrap: it is worth 11 diff lines.  See the header note (5).
       MATCH (A14/w71): the channel read is HOISTED OUT of the wrapper into `ch`.  The wrapper is
       a sched barrier, so a `lw _padSioChan` inside it cannot pair with the `lw _padSioRegs`
       that follows; outside, the two loads issue in retail's order and fill each other's
       load-delay slots (13B "hoist every load the fence must not block above it").  Keep BOTH
       the wrapper and the hoist -- either alone measures 25. */
    /* MATCH (W72-A17): the fix-table index `ch << 2` is computed INSIDE the wrapper.  The
       wrapper's LOOP_BEG/END notes are a sched1 BARRIER, so a `sll` written after it can never
       rise above the `sh $v1,0xA($a0)` that sits inside -- retail issues the `sll` FIRST.  This
       is the same "hoist what the barrier must not block" move the w71 `ch` hoist made, in the
       other direction: the SHIFT belongs inside, the LOAD outside.  9 -> 7. */
    {
        int ch = _padSioChan;
        do {
            JOY_CTRL = (ch != 0) ? 0x3003 : 0x1003;
            ix = ch << 2;
        } while (0);
    }

    /* drain any queued auto-mode recv fix-ups for this channel */
    {
        /* MATCH (w64-a7): the `<< 2` CAST form, NOT `_padFixResult[_padSioChan]`.  The
           subscript form expands an address into its own pseudo that cse2 then folds into
           the MEM, orphaning it; gcc-2.7.2 never recomputes reg usage after combine, so the
           orphan keeps refs=2, regclass ties it to ST_REGS and reload gives it a 4-byte
           stack slot -> the phantom `vars= 8` frame (8 diff lines).  See header (2)/(3). */
        int fix = *(int *)(ix + (int)_padFixResult);
        int *fb = _padFixResult;   /* MATCH (W74-A20): declared AFTER `fix` -- see below. */
        /* MATCH (W74-A20, 7 -> PASS 205/205): the TWO-PSEUDO device that closes cluster [7].
           Retail materializes `&_padFixResult` in BLOCK 0 (its `la` halves scheduled into the
           `lw`'s load-delay slot and the `bltz`'s branch slot, so they cost NOTHING) and the loop
           preheader only COPIES it (`addu $s1,$v1,$zero`); ours had one pseudo and let loop.c
           mint `lui $s1; addiu $s1` in the preheader (+1 insn).  Two independent halves, both
           required, both zero-instruction:
             (a) the named pointer `fb` gives block 0 a symbol pseudo.  cse2
                 (rerun-cse-after-loop) then finds the symbol ALREADY AVAILABLE in `fb`'s reg at
                 the preheader -- block 0, the bltz fall-through and the preheader are ONE cse
                 extended block (cse blocks end only at CODE_LABELs, 22A-8) -- and rewrites
                 loop.c's hoisted `(set Q (symbol_ref))` into `(set Q (reg fb))`.  That IS
                 retail's copy.  The read-only fence `__asm__("" : : "r"(fb))` (21A-1) is what
                 keeps the pseudo alive: cse1 folds fb's only real use into the at-macro address,
                 so without the fence flow deletes the `la` and the whole device evaporates.
             (b) DECLARATION ORDER: `fb` MUST be declared AFTER `fix`.  cc1 emits `la
                 $3,_padFixResult` as a single assembler MACRO line where the initializer sits;
                 declared first it lands BEFORE `lw $2,_padFixResult($2)` and GNU-as (reorder)
                 has nothing to split into the two delay slots -> the pair costs 2 real words
                 (6 @207).  Declared after the load, GNU-as splits the macro exactly like retail
                 (`lui` into the lw's load-delay slot, `addiu` into the bltz's slot).  Same
                 assembler-macro-split family as PADSEQD's _padInitDirSeq receipt.
           MEASURED CONTROLS (all at this basin): no fence 7 (la deleted as dead) | 21A-3 identity
           launder instead of the fence 7 (no later use -> deleted) | fence on the global itself
           `"r"(_padFixResult)` 7 | `fb` declared BEFORE the read 6 @207 (the macro-order half) |
           the fence given a `"$2"` clobber 18 | `int *volatile fb` 19.  Fence PLACEMENT is free
           within the block-0..preheader span: after the decls, inside `if (fix >= 0)`, or in the
           preheader all PASS; inside/after the loop 14 @209 (fb then lives across the call). */
        __asm__("" : : "r"(fb));
        if (fix >= 0) {
            if (fix > 0) {
                do {
                    --_padFixResult[_padSioChan];
                    _padFuncRecvAuto(*(unsigned char **)(info + 0xc) +
                                     _padFixResult[_padSioChan] * 0xf0);
                } while (_padFixResult[_padSioChan] > 0);
            }
            if (_padFixResult[_padSioChan] == 0) {
                _padFixResult[_padSioChan] = -1;
                _padFuncRecvAuto(info);
                _padFuncClrCmdNo(info);
            }
        }
    }

    if ((JOY_STAT & 0x200) != 0) {
        JOY_CTRL = JOY_CTRL | 0x10;
        if ((JOY_STAT & 0x200) != 0) {
            while (chkRC2wait() == 0)
                ;
            JOY_DATA8 = 1;                       /* 0x01 : select controller */
            setRC2wait(100);
            if (_padClrIntSio0() == 0)
                return 0;
            _padWaitRXready();
            (void)JOY_DATA8;
            setRC2wait(0x1ae);
            while ((I_STAT & 0x80) == 0) {
                if (chkRC2wait() != 0)
                    return 0;
            }
            JOY_DATA8 = 0x42;                    /* 0x42 : poll */
            setRC2wait(0x3c);
            if (_padClrIntSio0() == 0)
                return 0;
            _padWaitRXready();
            (void)JOY_DATA8;
            setRC2wait(0x1ae);
            while ((I_STAT & 0x80) == 0) {
                if (chkRC2wait() != 0)
                    return 0;
            }
            JOY_DATA8 = 1;
            setRC2wait(0x3c);
            if (_padClrIntSio0() == 0)
                return 0;
            _padWaitRXready();
            (void)JOY_DATA8;
            return 0;
        }
        I_STAT = 0xffffff7f;
    }
    if (info[0x50] == 0)
        return 1;
    /* MATCH (W72-A17): §21A-1 READ-ONLY FENCE + HARD-REG DENIAL, the ZERO-INSTRUCTION form of
       the 20B preference-killer.  Retail keeps the `li $v0,1` staged in the first guard's delay
       slot LIVE across the second load, so the byte pseudo must take $v1 (`lbu $v1,54($s0)`);
       ours took $v0.  The w71 receipt found the 20B identity LAUNDER on a named byte temp does
       move it but pays 2 insns (15 @208).  A read-only fence carries the same `regs_explicitly_
       used` denial of $2 with NO output operand to materialize, and `info` is already resident
       in $s0, so it costs nothing at all: 15 -> 9, count unchanged.  The operand is only a
       carrier -- a named byte temp as the operand measures the same 9. */
    __asm__("" : : "r"(info) : "$2");
    if (info[0x36] != 0)
        return 0;
    {
        /* MATCH (w62-a5 device, LANDED w64-a7): laundering the result constant breaks
           jump.c's store-flag transform, which otherwise folds both constant exits into
           `sltiu $v0,$v0,1` and DELETES a branch (brdist: BRANCH COUNT 20 vs 21). */
        int one = 1;
        __asm__("" : "=r"(one) : "0"(one));
        return one;
    }
}

// cc: GCC 2.7.
extern int _padIntInit(unsigned char *info)
{
    int flag = _padFuncSendAuto(info);
    unsigned char *rx = *(unsigned char **)(info + 0x3c);

    _padMtapFlag = flag;
    *rx = 0;
    return (int)_padSioRW(info, 0xfffffffe);
}

// cc: MASPSX
int _padIntPad(void) {
    s32 first,condition,enabled;
    u32 shifted;
    SerialPortRegisters *port=PadSio0Base;
    if(port->control&2) {*(u16 *)&port->control=0;goto out;}
    condition=PadFirstChannel;
    enabled=1;
    {
        s32 *page=(s32 *)0x800B0000U;
        page[-0x4330/4]=enabled;
    }
    if(condition) {
        s32 *counter=PadPortTimeoutCounts;
        s32 value=*counter;
        if(value<150)*counter=value+1;
    }
    if(!PadLastChannel) {
        s32 *counter=PadPortTimeoutCounts+1;
        s32 value=*counter;
        if(value<150)*counter=value+1;
    }
    if(!PadComActive)goto out;
    first=PadFirstChannel;
    /* Stage 15 times the index; quotient/remainder preserve native record sizes. */
    shifted=(u32)first<<4;
    if(PadLastChannel<first)goto out;
    PadRecvStage=0;
    PadActiveChannel=first;
    if(!_padInitSioMode((PadChannel *)((u8 *)PadChannelRecords+((s32)(shifted-first)*(sizeof(PadChannel)/15)+first*(sizeof(PadChannel)%15)))))PadAdvanceChannelFn(65535);
    PadTotalGateCost=0;
    while(PadActiveChannel<=PadLastChannel)_padSioStageStep(PadChannelRecords+PadActiveChannel);
    PadSio0Base->baud=0x88;
out:
    return 0;
}

// cc: GCC 2.7.
extern unsigned _padIntQuery(unsigned char *info)
{
    if (_padSioChan == _padChanStart) {
        if (_padGunExec != 0) {
            _padFuncGetGunPos();
            _padFuncSetGunPort();
        }
    }
    if (_padMtapFlag != 0) {
        _padFuncSendAuto(*(unsigned char **)(info + 0xc));
        _padFuncSendAuto(*(unsigned char **)(info + 0xc) + 0xf0);
    }
    if (*(volatile unsigned char *)(info + 0x36) != 0)
        return _padSioRW2(info, info[0x36]);
    return _padSioRW2(info, 0x42);
}

// cc: GCC 2.7.
extern unsigned _padIntRecvData(unsigned char *info)
{
    int align = 0;

    _padFuncCurrLimit(info);
    if (_padModeMtap != 0) {
        int hdr = **(unsigned char **)(info + 0x3c);
        if (hdr >> 4 == 8)
            align = (info[0x36] == 0);
    }

    /* multitap: drive the per-sub-port command bytes */
    if (align != 0) {
        int idx = -1;
        int off = -0xf0;

    drive_mtap:
        {
            _padMtapCount = _padMtapCount - 1;
            if (_padMtapCount < 1)
                goto drive_done;
            if (idx >= 0)
                _padFuncCurrLimit(*(unsigned char **)(info + 0xc) + off);
            {
                int st = _padSioRW2(info, _padFuncGetTxd(info, 1) & 0xff);
                if (st < 0)
                    return (unsigned)st;
            }
            {
                setRC2wait(0x3c);
                if (_padClrIntSio0() == 0)
                    goto clr_fail;
                idx = idx + 1;
            }
            off = off + 0xf0;
            if (idx < 4)
                goto drive_mtap;
        }
    }

drive_done:

    /* dispatch the auto-recv of the other ports' queued replies */
    {
        int other = (_padSioChan == 0);

        if (1 < _padMtapCount) {
            int *fixBase = _padFixResult;
            int *fix = &fixBase[other];
            int base = other * 0xf0;
            int three = 3;
            unsigned char *cur;

        recv_auto:
        {
            int initial = *fix;
            int v;
            int next;
            if (initial < 0)
                goto stream_count;
            if (0 < initial) {
                cur = *(unsigned char **)((unsigned)base + (unsigned)_padInfoDir + 0xc)
                    + initial * 0xf0 - 0xf0;
                _padFuncRecvAuto(cur);
            }
            v = *fix;
            if (v == three)
                goto fix_is_3;
            if (v >= 4)
                goto fix_at_least_4;
            if (v >= 2)
                goto send_byte;
            if (v < 0)
                goto send_byte;
            goto fix_is_0_or_1;

        fix_at_least_4:
            if (v != 4)
                goto send_byte;
            *fix = three;
            goto send_byte;

        fix_is_3:
            _padFuncRecvAuto(cur - 0xf0);
            next = 1;
            goto store_fix;

        fix_is_0_or_1:
            cur = _padInfoDir + base;
            _padFuncRecvAuto(cur);
            _padFuncClrCmdNo(cur);
            next = -1;

        store_fix:
            *fix = next;

        send_byte:
            {
                int st = _padSioRW(info, _padFuncGetTxd(info, align) & 0xff);
                if (st < 0)
                    return (unsigned)st;
            }
            setRC2wait(0x3c);
            if (_padClrIntSio0() != 0)
                goto clr_ok;
        clr_fail:
            return 0xfffffffd;
        clr_ok:
            _padMtapCount = _padMtapCount - 1;
            if (1 < _padMtapCount)
                goto recv_auto;
        }
        }
    }
    goto stream_count;

    /* stream the remaining payload bytes into the receive buffer.
     * MATCH (W81-A9): a REAL exit-in-the-middle loop, not the `goto` form --
     * this is retail's emitted topology (entered at the decrement, `bgtz`
     * back-edge) AND it is what gives the loop a NOTE_INSN_LOOP_BEG, so the two
     * in-loop `info` references weigh 2 each (catalog 26A-2 / 27A-1). */
    while (1) {
        {
            int st = _padSioRW(info, _padFuncGetTxd(info, align) & 0xff);
            if (st < 0)
                return (unsigned)st;
        }
        setRC2wait(0x3c);
        if (_padClrIntSio0() == 0)
            goto clr_fail;
stream_count:
        _padMtapCount = _padMtapCount - 1;
        if (_padMtapCount <= 0)
            break;
    }
    {
        /* MATCH (W80-A9): `int`, not `unsigned char` -- a u_char local
         * costs a 2.8-only `andi v1,v1,255` promotion re-mask here. */
        int len;

        _padWaitRXready();
        /* MATCH (W81-A9): the two degenerate do{}while(0) wrappers are a
         * ZERO-INSTRUCTION REG_N_REFS weight dial (catalog 27A-2).  flow.c:425
         * weighs REG_N_REFS by basic_block_loop_depth, so these three `info`
         * references count 3 each: `info`'s allocno reaches 22 refs / priority
         * 3211, which overtakes the multitap walker `off` (4 refs / live 27 /
         * 2962) in global.c's allocno_compare -- and THAT ordering is the whole
         * $s1<->$s2 handout (info -> $s1, off/base -> $s2 = retail).  Delete
         * either level and the function goes back to 58 diffs. */
        do {
            do {
                len = info[0x44];
                info[0x44] = len + 1;
                /* index-term-FIRST address (catalog 5.0c commutative-addu /
                 * W60-A6): retail's `addu $v1,$v1,$a0` has `len` as operand 1
                 * AND as the destination; `buf[len]` spells it the other way
                 * round and rotates the whole tail block (18 diffs). */
                *(unsigned char *)(len + (int)*(unsigned char **)(info + 0x3c))
                    = (*(volatile unsigned char *)_padMtapDataReg)   /* retail reads the multitap data base @0x8013c30c here, not _padSioRegs */;
            } while (0);
        } while (0);
        _padFuncNextPort(0);
        return 0;
    }
}

// cc: GCC 2.7.
extern unsigned _padIntRecvHdr(unsigned char *info)
{
    int align = 0;
    unsigned tx, r;
    if ((unsigned)(**(unsigned char **)(info + 0x3c) >> 4) == 8)
        align = (info[0x36] == 0);
    tx = (unsigned)_padFuncGetTxd(info, align);
    r = _padSioRW2(info, tx & 0xff);
    /* MATCH (w55-a6, 6 @37/35 -> 2 @35/35): the INNER test's POLARITY is `< 0`, not `>= 0`.
     * Under the 2.7.2 rung the `if ((int)r >= 0) return 0xfffffff7; return r;` spelling emits
     * `bltz` + an extra `j` + a `nop` (two instructions over) because the `return r` arm becomes
     * the branch target; writing it as `if ((int)r < 0) return r; return 0xfffffff7;` makes the
     * -9 arm the taken/merged one, so reorg puts `li $v0,-9` in the `bgez` delay slot and the
     * `addu $v0,$v1,$zero` falls through -- the oracle's exact tail.  (The old note below was
     * measured in the 2.8 basin; the TU moved to cc1_alt 2.7.2 in w53-a8, which re-opened it.)
     * Falsified at the 2.7.2 basin (w55-a6): 3-term `&&` with the sign test folded in (14 diffs,
     * count-exact but the whole compare web rotates to $a0/$v1); flat 4-way `if (r == K) return r;`
     * chain (10 @37/35); `res = r;` pre-set default before the tests (2, byte-identical).
     * RESIDUAL 2 (1 line, count-exact 35/35): reorg DUPLICATES the shared tail's `addu $v0,$v1,$zero`
     * return copy into a delay slot; the oracle puts the duplicate in the FIRST branch's slot
     * (beq slot = addu, beqz slot = nop), ours in the SECOND (beq slot = nop, beqz slot = addu).
     * Everything else is byte-identical.  w48-a4 re-swept the whole spelling space at this basin:
     * `&&`-guard block (base), two flat early `return r`s, `||` early-out, goto-out funnel,
     * fully nested ifs, 3-term `&&` with the sign test folded in, opacity fence on r before the
     * chain, use fence BETWEEN the two tests, use fence after them -- ALL NINE compile to the
     * BYTE-IDENTICAL 35 instructions.  jump.c canonicalizes the tail before reorg runs, so no
     * source spelling reaches the fill ORDER; this is the reorg-duplicate-placement class, not a
     * structural or coloring miss.  NEXT ANGLE: reorg processes branches in order and fills the
     * second only after failing the first -- find why the first steal is rejected (`-dR`/reorg
     * trace), or route to the permuter.
     * w61-a6 RTL-LEVEL DIAGNOSIS (the named angle answered as far as C can see it).  Dumped
     * `-dJ`/`-dd` on the real 2.7.2 rung: our jump2 stream is
     *   59: beq v1,v0 -> L80 | 61: beq v1,0 -> L80 | 94: v0=-9 | 65: bgez v1 -> L93
     *   L80: 83: v0=v1 | L93: 92: (use v0) | epilogue
     * i.e. jump.c ALREADY cross-jumped the two `return r` blocks and hoisted the -9, so the
     * pre-reorg layout is byte-for-byte what retail must have had.  Retail's extra
     * `addu $v0,$v1,$zero` is therefore reorg's fill_eager_delay_slots COPYING insn 83 out of
     * the (un-owned, 2-ref) target thread into insn 59's slot and redirecting it past the copy
     * to L93; the beqz then hits `redundant_insn` (the slot already performed the copy), gets
     * redirected to L93 too, and keeps an empty slot -- which is exactly the oracle's
     * `beq/addu`, `beqz/nop`, `bgez/li -9`, fall-through `addu`.  Our reorg refuses the FIRST
     * steal.  MINIMAL REPRO built (`pbuild/w61a6/t1.c`, 12 lines, same 4-block tail) and swept:
     *   * compiler ladder 2.6.0 / 2.6.3 / 2.7.2 / PsyQ CC1PSX 4.0: all refuse the steal
     *     (identical `beq/beq/bgez+li -9/L2: move` output); 2.7.2-970404 / 2.8.0 / 2.8.1 /
     *     2.95.2 fill the SECOND branch instead (`beq $3,$0,$L4 / move $2,$3`) -- no rung on
     *     disk emits retail's shape from this source;
     *   * flags inert: -fno-schedule-insns, -fno-schedule-insns2, -fno-thread-jumps,
     *     -fno-cse-follow-jumps, -fomit-frame-pointer;
     *   * 16 source shapes swept (flat 3x `return r`, if/else-if value chain, goto-out funnel,
     *     `res` pre-set variable, `||` pair + inner `if` with the label INSIDE the block,
     *     fully nested ifs both arm orders, do{}while(0)+break, `&&`-folded sign test,
     *     distinct-arm store to force non-merge): every one either reproduces the base output
     *     byte-identically or adds instructions.  The `ret_r:`-inside-the-if form
     *     (`if (r==0x5a||r==0) goto ret_r; if ((int)r<0) { ret_r: return r; } return -9;`) is
     *     BYTE-IDENTICAL to the current spelling -- jump.c canonicalises them all.
     * MECHANISM READ (gcc-2.8.1 reorg.c, the only surviving discriminator): the steal is gated
     * on `! insn_sets_resource_p (trial, &opposite_needed, 1)`, and `opposite_needed` comes from
     * `mark_target_live_regs`, which reads `basic_block_live_at_start[]` -- an array that reorg
     * NEVER recomputes and that was last filled by sched2's `find_basic_blocks`, BEFORE the
     * post-sched2 `jump_optimize (insns, 1, 1, 0)` cross-jumped these very blocks.  So the
     * liveness reorg consults is CFG-stale, and whether $v0 looks live at the opposite thread
     * depends on the pre-cross-jump block numbering of the WHOLE function, not on this tail.
     * => NOT reachable from a local spelling; the lever, if any, is a whole-function change
     * that alters the pre-jump2 block layout (or a build.py TEXT_MOVES relocation of the one
     * line).  Same class as _padIntRecvData's 4-diff residual.
     * MATCH (w62-a5, 2 -> PASS 35/35) -- IT IS THE ASSEMBLER'S INSN, NOT gcc's (11B mostly_true_jump
     * EQ rule).  `beq $3,$2,$L19` is an EQ FORWARD branch, which mostly_true_jump scores 0, so
     * gcc does NO eager target-thread fill on it and leaves the slot empty BY CONSTRUCTION -- the
     * w61-a6 CFG-stale-liveness read explains why our reorg refuses, but retail's duplicate was
     * never gcc's to begin with: ASPSX COPIED the merge-point `addu $v0,$v1,$zero` into the slot
     * and kept the copy at $L19 (libpad = Sony vendor-prebuilt; this is the VENDOR-TOOLCHAIN
     * residual class, cf. _padInitDirSeq @e471bfa9).  Expressed with ONE `copy`+`slot`
     * PER_FN_TEXT_MOVES row (spec in scratchpad/w62a5/RECEIPTS.md); zero collateral, the other
     * four PADIF fns stay byte-identical.
     * SOURCE-ONLY STRICT IMPROVEMENT (2026-08-26): separate physical labels for the first
     * `r == 0x5a` return and the shared zero/negative return kept the normalized residual at
     * 2/35 with one wrong branch word.
     * MATCH (W82-A9, PASS 35/35): merge block FIRST, -9 block LAST, both as branch
     * targets.  Both filled slots become reorg target-thread copies retargeted past
     * themselves and branch #2 falls out through redundant_insn with an empty slot --
     * the liveness budget is never consulted.  Writing the -9 as the fall-through (the
     * old shape) is what put `li v0,-9` where fill_simple steals it.  Coupled with the
     * per-fn "2.8.0 -mno-split-addresses" splice (source alone 2, lane alone 4,
     * together PASS); kills the pre-existing gate-blind wrong beqz word.
     * Receipt: scratchpad/w82/A9_receipt.md. */
    if (r == 0x5a)
        goto merge;
    if (r == 0)
        goto merge;
    if ((int)r >= 0)
        goto neg9;
merge:
    return r;
neg9:
    return 0xfffffff7;
}

// cc: GCC 2.7.
extern int _padIntRecvId(unsigned char *info)
{
    int r;
    unsigned lo;

    if (_padMtapFlag != 0) {
        _padFuncSendAuto(*(unsigned char **)(info + 0xc) + 0x1e0);
        _padFuncSendAuto(*(unsigned char **)(info + 0xc) + 0x2d0);
    }
    r = (int)_padSioRW2(info, (info[0x36] == 0) ? _padModeMtap : 0);
    if (r < 0)
        return r;
    if ((r & 0xf0) == 0)
        return 0xfffffff7;
    lo = (unsigned)(r & 0xf) << 1;
    _padMtapCount = lo;
    if (lo != 0)
        return 0;
    _padMtapCount = 0x20;
    return 0;
}

// cc: MASPSX
s32 _padIsVsync(void) {
    InterruptRegisters *r = I_STAT_Pad;
    if (!(r->mask & 1)) return 0;
    if (!(r->pending & 1)) return 0;
    if (PadVsyncHook) PadVsyncHook();
    return 1;
}

// cc: GCC 2.7.
extern int _padLoadActInfo(unsigned char *info, unsigned char *buf)
{
    int aw;
    unsigned char *a;

    if (buf == 0 || *(int *)(info + 4) != 0 || _padFuncChkEng(info) != 0)
        return 0;
    /* w59-a7: 38 -> 26 (source) -> PASS 53/53 with the wiring below.  The w55-a6 residual was
     * NOT the PER_FN_PROLOGUE_FILL class at all -- it was the GUARD SHAPE.
     *
     * ** THE `||`-CHAIN LAW.  Retail's three guards are ONE `||` expression, not three separate
     * `if (..) return 0;` statements.  In a `||` chain gcc emits each leading condition as a
     * branch TO the shared then-block and the LAST condition as the INVERTED branch that skips
     * it -- which reproduces, in one edit, ALL of:
     *   (a) `beqz $s1,.L8010584C` with `sw $ra,0x18($sp)` IN ITS DELAY SLOT (reorg has no
     *       `v0=0` left to steal for that slot -- guard1 now branches to a real block whose
     *       first insn is the shared `v0=0`, and reorg cannot steal-and-redirect past the
     *       block's own `j`, so it reaches BACKWARD into the prologue instead).  The
     *       "prologue store in a delay slot" was a CONSEQUENCE, never an independent mechanism.
     *   (b) the SHARED ret0 block `.L8010584C: j <epilogue>; addu $v0,$zero,$zero` sitting
     *       BETWEEN the ChkEng test and the body, with guard2 (`bnez`) steal-redirected
     *       straight to the epilogue -- retail's exact two-route layout.
     *   (c) `beqz $v0,.L80105854` (branch to the BODY) with `addiu $v0,$zero,1` pre-set in
     *       its slot.
     *   (d) the jalr's `nop`: with the guards in ONE expression the whole entry..call region
     *       is a single extended basic block, so cse propagates $a0 and delete_noop_moves
     *       kills the `addu $a0,$s0,$zero` our three-statement form emitted.
     * FALSIFIED (w55-a6, kept): hoisting the body into `if (ChkEng(info)==0){...} return 0;`
     * (43 @54/53).  FALSIFIED (w59-a7): void-tail fence `__asm__("":: "i"(0))` before the
     * body (inert, 26); named `nmode`/`nact` locals for the two lbu's (inert, 26); moving the
     * `aw` statement below the byte stores (inert, 26) -- the body residual is a sched1
     * ready-list decision, not a source-order one.
     *
     * ORCHESTRATOR WIRING (probe-validated on a scratchpad build.py copy, this fn only):
     *   PER_FN_CC1_VER_SPLICE_272["recon/syslib/psx/libpad/PADCMD.c"] = {"2.7.2": {"_padLoadActInfo"}}
     *   PER_FN_TEXT_MOVES["recon/syslib/psx/libpad/PADCMD.c"]["_padLoadActInfo"] =
     *       [{"take": r"\tli\t\$3,0x00000004[^\n]*\n", "after": r" #NO_APP\n"}]
     * WHY the rung: 2.7.2 has NO -msplit-addresses, so it emits `la $3,sym` MACROS where the
     * wired 2.7.2-970404 rung pre-splits `lui/addiu` and sched1 then scatters the rcv pair
     * across the two `lbu`s (costing a 3rd temp, $a2).  On the 2.7.2 rung this fn is 2 diffs;
     * the whole-TU flip is net-negative (4 cmd builders 0->4 each, _padRecvAtLoadInfo 6->24)
     * => per-fn splice.  The single text move restores retail's `li $3,4`-before-the-aw-round-up
     * (sched1-only; source order is provably inert per the falsifications above).
     * >>> w61-a6 RE-VALIDATION (the w59-a7 spec was never wired; re-measured from a clean object
     * on the CURRENT basin, unchanged source, probe harness scratchpad/w61a6/vprobe6.py):
     * ver-splice alone 26 -> 2 (@53/53, the residual is exactly the `li $3,4` position);
     * ver-splice + the one text move -> PASS 53/53.  WHOLE-TU A/B over all 19 fns: PASS 14 -> 15
     * with this pair alone, ZERO PASS->FAIL.  Both remain ORCHESTRATOR actions, verbatim above. */
    {
        int r = 1;
        int four = 4;
        __asm__("" : "=r"(r) : "0"(r));      /* MATCH: opacity fence -- same device as the sibling
                                              * _padSetActAlign; stops cse copy-substituting the
                                              * return constant into the info[0x46] store */
        aw = ((int)buf + 3) >> 2;            /* MATCH (w51-a5): the oracle rounds up with a SIGNED
                                              * `addiu ,3 / sra ,2` ... `sll ,2` PAIR (word index
                                              * materialized early, scaled back late), not the
                                              * `& ~3` mask a single expression emits */
        /* MATCH (W78, 2 -> PASS 53/53 on the historical 2.7.2 per-fn rung;
         * also a strict source-only reduction 26 -> 24): the opaque named 4
         * gives sched1 the retail constant's earlier position. */
        __asm__("" : "=r"(four) : "0"(four));
        info[0x49] = four;
        info[0x46] = 1;
        *(void (**)(unsigned char *))(info + 0x14) = _padLoadActInfo_snd;
        *(void (**)(unsigned char *))(info + 0x18) =
            (void (*)(unsigned char *))_padLoadActInfo_rcv;
        a = (unsigned char *)(aw << 2);
        *(unsigned char **)(info + 0) = a;
        info[0x47] = 0;
        a += ((info[0xe3] + 1) >> 1) << 2;
        *(unsigned char **)(info + 4) = a;
        *(unsigned char **)(info + 8) = a + ((info[0xe9] * 5 + 3) & 0xffc);
        return r;
    }
}

// cc: GCC 2.7.
extern int _padLoadActInfo_rcv(unsigned char *info)
{
    switch (info[0x46]) {
    case 2: {                                        /* mode-id list (set-map) */
        unsigned char n;
        *(unsigned short *)(*(unsigned char **)(info + 0) + info[0x47] * 2) =
            (unsigned short)(*(unsigned char **)(info + 0x3c))[5] +
            (unsigned short)(*(unsigned char **)(info + 0x3c))[4] * 0x100;
        n = info[0x47] + 1;
        info[0x47] = n;
        if (n < info[0xe3])
            return 0;
        info[0x47] = 0;
        goto return_one;
    }
    case 3: {                                        /* mode descriptor R0 */
        unsigned char *d = *(unsigned char **)(info + 4) + info[0x47] * 5;
        unsigned char n;
        d[0] = (*(unsigned char **)(info + 0x3c))[4];
        d[1] = (*(unsigned char **)(info + 0x3c))[5] & 0x7f;
        d[2] = (*(unsigned char **)(info + 0x3c))[6];
        d[3] = (*(unsigned char **)(info + 0x3c))[7];
        {
            int hi = (*(unsigned char **)(info + 0x3c))[5];
            d[4] = (unsigned char)(hi >> 7);
        }
        n = info[0x47] + 1;
        info[0x47] = n;
        if (n < info[0xe9])
            return 0;
        info[0x47] = 0;
        info[0x48] = 0;
        goto return_one;
    }
    case 4: {                                        /* actuator descriptor R1 (variable length) */
        unsigned char *d = *(unsigned char **)(info + 8) + info[0x47] * 8;
        unsigned char *src;
        unsigned char **ac;
        unsigned char n;
        int cnt;
        if (info[0x48] == 0) {
            unsigned char v = (*(unsigned char **)(info + 0x3c))[4];
            unsigned char *base;
            unsigned woff;
            unsigned char *cur;
            /* MATCH (W72-A17): a VOID BARRIER here, and the `cnt` opacity fence that used to
             * sit after `cnt = 3;` is GONE -- 04Z basin-relativity, the old fence is now
             * HARMFUL (6 -> 2 by dropping it and adding this).  The barrier's job: ours filled
             * the `lw $v0,0x3C($a1)` load-delay slot with `li $a0,3` and then needed a `nop`
             * after the `lbu`; retail nops the `lw` slot and spends the `li` on the LBU's slot.
             * An asm stops reorg/sched from lifting the `li` above the byte read, so the `li`
             * lands where retail has it.  MEASURED at this basin: with the old cnt fence kept
             * as well = 6; the cnt fence alone (no barrier) = 6; `cnt = 3;` moved below
             * `info[0x48] = v;` = 6. */
            cnt = 3;
            info[0x48] = v;
            d[0] = v;
            src = (*(unsigned char **)(info + 0x3c)) + 5;
            if (info[0x47] == 0) {
                base = *(unsigned char **)(info + 8);
                woff = (unsigned)info[0xea] << 3;
            } else {
                base = *(unsigned char **)(d - 4);
                woff = (d[-8] + 3) & 0x1fc;
            }
            cur = base + woff;
            /* MATCH (W72-A17): §21A-1 READ-ONLY FENCE + HARD-REG DENIAL, zero insns.  Retail
             * runs the whole `base + woff` store pair through $v1 (`addu $v1,$v1,$v0;
             * sw $v1,4($a3); sw $v1,0($at)`); ours took $v0.  Denying $2 to `cur`'s allocno via
             * the clobber list is the entire mechanism -- the `"r"(cur)` operand is only a
             * carrier and `cur` is already register-resident, so nothing is emitted.  A `"$3"`
             * clobber instead measures the un-fenced number, i.e. this is not a generic
             * perturbation.  Worth 6 diffs. */
            __asm__("" : : "r"(cur) : "$2");
            *(unsigned char **)(d + 4) = cur;
            _actcur = cur;
        } else {
            src = (*(unsigned char **)(info + 0x3c)) + 2;
            cnt = 6;
        }
        /* MATCH: pointer local -- the oracle keeps `la $a3,_actcur` live across the loop and
         * the body does ONE `lw 0($a3)` / `sw 0($a3)` per iteration (a direct `_actcur`
         * re-reads twice).  MATCH (w62-a5): the loop is a ZERO-TRIP-GUARDED do/while and the
         * anchor is assigned INSIDE the guard -- that is what puts `la $a3,_actcur` AFTER the
         * `beq $a0,$v0` guard (ours hoisted it 2 insns early) and gives the back-edge its OWN
         * `li $t0,-1` instead of a cse copy of the guard's `li $v0,-1`.
         * MATCH (W74-A20, 2 -> PASS 157/157): the cse CONSTANT-SHARING residual (`addu $t0,$v0,
         * $zero` where retail materializes `li $t0,-1` fresh) closes with the §21E-5 instrument
         * once TWO placement laws are obeyed -- neither is a new device, both are position:
         *   (1) FENCE THE FIRST OCCURRENCE, AND THAT IS THE GUARD'S -1, NOT THE LOOP'S.  The
         *       launder protects USES, so a sentinel DEFINED where -1 is already live is copied
         *       anyway (the FontPrint law, recon/syslib/psx/libgpu/FONT.c:505).  Making the
         *       GUARD's -1 an opaque pseudo `g` means cse has NO -1 in any register at the loop
         *       sentinel's def, so the plain literal `neg1 = -1;` inside the guard emits a fresh
         *       `li` -- and, being inside the guard, it lands after `la $a3,_actcur` exactly like
         *       retail.  `g` still costs nothing: the launder is identity and tied to its input,
         *       so it is retail's own `li $v0,-1` in front of the `beq`.
         *   (2) PEEL THE DECREMENT OUT OF THE GUARD TEST (`--cnt; if (cnt != g)`).  reorg fills
         *       the preceding arm-join `j`'s delay slot by STEALING the first insn of the target
         *       block and duplicating it; retail's stolen insn is the peeled `addiu $a0,$a0,-1`.
         *       With the decrement still inside the `if`, whatever we put before it becomes the
         *       block's first insn and gets stolen instead (measured: the sentinel's `li $t0,-1`
         *       duplicated into the slot, 4 diffs).
         * MEASURED at this basin, all 157/157 count-exact: the pair above PASS | `neg1 = -1`
         * BEFORE `ac = &_actcur;` 2 (the `li` then precedes the `la`) | a read-only fence on `g`
         * instead of the launder 2 | additionally laundering `neg1` 12, with a `"$7"` clobber 8 |
         * no peel-split, sentinel laundered before the guard + `"$7"` clobber 4 (the register
         * pair is right, the `li` is stolen) | the same without the clobber 14 ($a3/$t0 swapped:
         * the sentinel allocates first and takes the lower reg) | 22B-3 tied multi-output launder
         * on (cnt, neg1) 30 | void barrier at the anchor 2 (inert). */
        --cnt;
        {
            int g = -1;
            __asm__("" : "=r"(g) : "0"(g));   /* 21E-5 first-occurrence opacity fence */
            if (cnt != g) {
                int neg1;
                ac = &_actcur;
                neg1 = -1;                    /* fresh `li $t0,-1` -- no live -1 to share */
                do {
                    if (info[0x48] == 0) goto tail;
                    *(*ac)++ = *src++;
                    info[0x48] = info[0x48] - 1;
                } while (--cnt != neg1);
            }
        }
        if (info[0x48] == 0) goto tail;
return_zero:
        return 0;
tail:
        n = info[0x47] + 1;
        info[0x47] = n;
        if (n >= info[0xea]) {
            info[0x49] = 6;
            info[0x46] = 0xfe;
            return 0;
        }
        info[0x48] = 0;
        goto return_zero;
    }
    }
return_one:
    return 1;
}

// cc: GCC 2.7.
extern void _padLoadActInfo_snd(unsigned char *info)
{
    switch (info[0x46]) {                            /* MATCH (w51-a5): balance_case_nodes switch */
    case 2:
        _padCmdSetMap(info, info[0x47]);
        break;
    case 3:
        _padCmdGetDescR0(info, info[0x47]);
        break;
    case 4:
        if (info[0x48] == 0)
            _padCmdGetDescR1(info, info[0x47]);
        else
            _padCmd4B(info);
        break;
    }
}

// cc: MASPSX
s32 _padMainModeComplete(void *raw) {
    PadChannel *arg0=raw;
    if (arg0->modeEqual53 != 0) {
        if (arg0->phase == 2) {
            return 1;
        }
        arg0->phase = 0xFEU;
        goto block_5;
    }
    PadResetChannelFn(raw);
block_5:
    return 0;
}

// cc: MASPSX
void _padMainModeUpdate(void *raw) {
    PadChannel *a0=raw;
    int t = a0->phase;
    switch (t) {
    case 2:
        a0->command37 = 0x44;
        a0->data2C = &a0->modeArgs51[0];
        a0->length36 = t;
        break;
    case 3:
        a0->command37 = 0x4D;
        a0->data2C = a0->output54.bytes+9;
        a0->length36 = 6;
        break;
    }
}

// cc: MASPSX
void _padPacketDone(void *raw) {
    PadChannel *a0=raw;
    unsigned int t;
    int a1;
    unsigned char b;
    int i;
    t = a0->packet[0];
    if ((t & 0xF0) == 0) {
        a0->input30[0] = 0xFF;
        a0->input30[1] = 0;
        a0->responseE8 = 0;
        a0->pad35 = 0;
        PadResetChannelFn(a0);
        return;
    }
    a1 = a0->responseE8;
    a0->responseE8 = t >> 4;
    if ((t >> 4) == 0xF) {
        a0->responseE8 = a1;
    } else {
        a0->input30[0] = 0;
        a0->input30[1] = a0->packet[0];
        a0->pad35 = *(volatile unsigned char *)&a0->b44;
        for (i = 2; i < a0->b44; i++) a0->input30[i] = a0->packet[i];
    }
    if (a0->packet[1] == 0) {
        if (a0->phase == 1 && a0->update14 == 0) goto l10;
        if (a0->b50 != 0) goto l10;
        goto l11;
    }
l10:
    if (a0->responseE8 != a1) {
l11:
        PadResetChannelFn(a0);
    }
    b = a0->phase;
    a0->retry4A = 0;
    if (b != 0xFF) {
        if (b != 0 && a0->command37 == 0) return;
        if ((unsigned char)(b - 2) < 0xFC) {
            if (a0->packet[0] != 0xF3) { PadResetChannelFn(a0); return; }
        }
        {
            unsigned char sw;
            int one;
            switch (sw = a0->phase, one = 1, sw) {
            case 0:
                a0->state49 = one;
                a0->phase += 1;
                break;
            case 1:
                a0->state47 = 0;
                a0->phase += 1;
                break;
            case 0xFE:
                a0->phase = 0xFF;
                break;
            default: {
                if (a0->complete18 != 0) a0->phase += a0->complete18(a0);
                else a0->phase += _padRecvAtLoadInfo(a0);
                break;
            }
            }
        }
    }
}

// cc: MASPSX
void *_padPortToChannel(s32 selector) {
    PadChannel *record = PadChannelRecordArray;

    if (selector & 0xF0) record++;
    return record;
}

// cc: MASPSX
s32 _padRecvActInfoReply(void *raw) {
    PadChannel *s=raw;
    u8 *q;
    ChannelGateEntry5 *p5;
    ChannelCombEntry8 *e8;
    unsigned char *src;
    int i;
    int t;

    switch (s->phase) {
    case 2:
        if (s->packet[2] != 0) return 0;
        if (s->packet[3] != 0) return 0;
        s->modes00[s->state47] = s->packet[5] + (s->packet[4] << 8);
        if (s->scanSeenEE != s->modes00[s->state47]) {
            s->scanSeenEE = s->modes00[s->state47];
            return 0;
        }
        s->scanSeenEE = 0;
        s->scanIndexEB = 0;
        if (++s->state47 < s->modeCountE3) return 0;
        s->state47 = 0;
        break;

    case 3:
        q = s->packet;
        if (q[2] != 0) return 0;
        if (q[3] != 0) return 0;
        p5 = &s->entries04[s->state47];
        if (p5->opaque00[0] == q[4] && p5->opaque00[1] == (*(unsigned char *)&q[5] & 0x7F) && p5->all_bits02 == q[6] && p5->cost03 == q[7] && p5->opaque04 == ((t = q[5]) >> 7)) {
            s->scanSeenEE = 0;
        } else {
            s->scanSeenEE = 0xFFFF;
        }
        p5->opaque00[0] = s->packet[4];
        p5->opaque00[1] = s->packet[5] & 0x7F;
        p5->all_bits02 = s->packet[6];
        p5->cost03 = s->packet[7];
        t = s->packet[5];
        p5->opaque04 = t >> 7;
        if (s->scanSeenEE != 0) return 0;
        s->scanIndexEB = 0;
        if (++s->state47 < s->entry_countE9) return 0;
        s->state47 = 0;
        s->flag48 = 0;
        break;

    case 4:
        q = s->packet;
        if (q[2] != 0) {
            s->flag48 = 0;
            return 0;
        }
        e8 = &s->combs08[s->state47];
        if (s->flag48 == 0) {
            i = 3;
            e8->count00 = s->flag48 = q[4];
            src = &s->packet[5];
            if (s->state47 == 0) {
                PadPatchScanPtr = e8->buttons04 = (unsigned char *)(s->combs08 + s->combCountEA);
            } else {
                PadPatchScanPtr = e8->buttons04 = e8[-1].buttons04 + ((e8[-1].count00 + 3) & 0x1FC);
            }
        } else {
            i = 5;
            src = &q[3];
        }
        while (i-- != 0) {
            if (s->flag48 == 0) break;
            if (PadPatchScanPtr >= PadActInfoLimit(s)) {
                s->state47 = 0;
                s->flag48 = 0;
                return 0;
            }
            if (*PadPatchScanPtr != *src) {
                s->scanSeenEE = 0xFFFF;
            }
            {
                unsigned char **pp = &PadPatchScanPtr;
                unsigned char *p = *pp;
                *p = *src++;
                *pp = p + 1;
            }
            s->flag48--;
        }
        if (s->flag48 == 0) {
            if (s->scanSeenEE != 0) {
                s->scanSeenEE = 0;
                s->flag48 = 0;
                return 0;
            }
            if (++s->state47 >= s->combCountEA) {
                s->state49 = 6;
                s->phase = 0xFE;
                s->scanIndexEB = 0;
                return 0;
            }
            s->flag48 = 0;
            s->scanIndexEB = 0;
            return 0;
        }
        return 0;

    default:
        return 1;
    }
    return 1;
}

// cc: GCC 2.7.
extern int _padRecvAtLoadInfo(unsigned char *info)
{
    switch (info[0x46]) {
    case 2:
        info[0xe3] = (*(unsigned char **)(info + 0x3c))[3];
        info[0xe4] = (*(unsigned char **)(info + 0x3c))[4];
        *(unsigned short *)(info + 0xe6) = 0;
        info[0xe9] = (*(unsigned char * volatile *)(info + 0x3c))[5];  /* KEEP (W85-S6): the ONLY
                                       * load-bearing one of the four -- the oracle RELOADS the rx
                                       * pointer here (`lw v1,60(s0)` at 0x80105Dxx) across the
                                       * `sh zero,230(s0)` store; without the volatile provenance
                                       * cse folds the reload away (82 vs 83).  The other three
                                       * (+0xe3/+0xe4/+0xea) and the +0xec accumulator read were
                                       * measured inert on this basin and are now plain. */
        info[0xea] = (*(unsigned char **)(info + 0x3c))[6];
        *(int *)(info + 0xec) = 0;
        goto return_one;
    case 3: {
        unsigned char *rx = *(unsigned char **)(info + 0x3c);
        unsigned hi = rx[4];
        unsigned lo = rx[5];
        info[0x47] = 0;
        *(unsigned short *)(info + 0xe6) =
            (unsigned short)lo + (unsigned short)hi * 0x100;
        goto return_one;
    }
    case 4: {
        /* MATCH (2026-08-26, source-only 4 -> PASS 83/83): retaining `acc + 8`
         * as the named `acc8` value changes sched1's equal-priority ready-list tie
         * to retail's idx++ / rx[4] / acc+8 order.  The former idx, rx-cell and
         * chunk volatile reads were retested on this final basin, proved
         * unnecessary, and removed.
         * W85-S6: the accumulator read's `volatile` (once worth 2 diffs) is ALSO
         * inert on this basin and is now removed -- re-measured, whole TU 19/19. */
        int acc = *(int *)(info + 0xec);
        int acc8;
        unsigned char idx = info[0x47];
        unsigned char *rx = *(unsigned char **)(info + 0x3c);
        unsigned chunk;
        idx++;
        chunk = rx[4];
        acc8 = acc + 8;
        info[0x47] = idx;
        acc = acc8 + ((chunk + 3) & 0x1fc);
        *(int *)(info + 0xec) = acc;
        if (!(idx < info[0xea]))
            goto finish_load_info;
return_zero:
        return 0;
finish_load_info:
        if (_padGetActSize(info) >= 0x81) {       /* MATCH: oracle `slti 0x81; bnez` -- the
                                                   * >= arm is the FALL-THROUGH */
            info[0x46] = 0xfe;
            info[0x49] = 2;
            goto return_zero;
        }
        info[0x46] = 0xff;
        _padLoadActInfo(info, info + 0x63);
        info[0x46] = 2;
        goto return_zero;
    }
    }
return_one:
    return 1;
}

// cc: MASPSX
s32 _padRecvStage0(PadChannel *a0) {
    int r = PadChannelDispatchFn(a0);
    u8 *p = a0->packet;
    PadMultitapActive = r;
    *p = 0;
    return _padSioRW(a0, -2);
}

// cc: MASPSX
s32 _padRecvStage1(PadChannel *o) {
    s32 result;
    if (PadActiveChannel == PadFirstChannel) {
        if (D_800ABCA4 != 0) {
            D_800ABC98();
            D_800ABC94();
        }
    }
    if (PadMultitapActive != 0) {
        PadChannelDispatchFn(o->children0C);
        PadChannelDispatchFn(o->children0C + 1);
    }
    if (o->command37 == 0) result = _padSioRW2(o, 0x42);
    else result = _padSioRW2(o, o->command37);
    return result;
}

// cc: MASPSX
s32 _padRecvStage2(PadChannel *a0) {
  int a1, v, t;
  if (PadMultitapActive != 0) {
    PadChannelDispatchFn(a0->children0C + 2);
    PadChannelDispatchFn(a0->children0C + 3);
  }
  a1 = 0;
  if (a0->command37 == 0) a1 = PadMultitapEnabled;
  v = _padSioRW2(a0, a1);
  if (v < 0) return v;
  t = (v & 0xF) * 2;
  PadPacketBytesLeft = t;
  if (t == 0) PadPacketBytesLeft = 0x20;
  return 0;
}

// cc: MASPSX
s32 _padRecvStage3(PadChannel *state) {
    s32 mode = 0;
    s32 result;

    if ((state->packet[0] >> 4) == 8) {
        mode = state->command37 == 0;
    }
    result = _padSioRW2(state, (u8)PadTxByteCallback(state, mode));
    if (result == 0x5A || result == 0 || result < 0) return result;
    return -4;
}

// cc: MASPSX
void _padResetChannel(void *raw) {
    PadChannel *channel=raw;
    s32 i;
    u8 *payload;
    u8 unassigned;
    if (channel->state49 != 0) {
        payload=channel->output54.fields.payload;
        unassigned=0xFF;
        i=5;
        channel->state49=0;
        channel->phase=0;
        channel->pending=0;
        channel->update14=0;
        channel->complete18=0;
        channel->modeCountE3=0;
        channel->argumentE4=0;
        channel->pending=0;
        channel->entry_countE9=0;
        channel->combCountEA=0;
        channel->modes00=0;
        channel->entries04=0;
        channel->combs08=0;
        do {
            *payload=unassigned;
            i--;
            payload++;
        } while (i >= 0);
    }
}

// cc: MASPSX
void _padSaveCommand(PadChannel *channel) {
    u8 command=channel->command37;
    channel->command37=0;
    channel->previous38=command;
}

// cc: MASPSX
void _padSendActInfoCmd(void *raw) {
    PadChannel *s=raw;
    switch (s->phase) {
    case 2: _padCmd4C(s, s->state47); break;
    case 3: _padCmd46(s, s->state47); break;
    case 4:
        if (s->flag48 == 0) _padCmd47(s, s->state47);
        else _padCmd4B(s);
        break;
    }
}

// cc: GCC 2.7.
extern void _padSendAtLoadInfo(unsigned char *info)
{
    switch (info[0x46]) {                            /* MATCH (w51-a5): a real `switch` -- the
                                                      * oracle carries gcc-2.8's balance_case_nodes
                                                      * fingerprint (median-pivot `beq` on 3 with
                                                      * `slti ,4` in its delay slot, case bodies
                                                      * out-of-line in SOURCE order 2/3/4, `j`
                                                      * default).  Also VOID: no $v0 is staged at
                                                      * any exit. */
    case 2:
        _padCmdGetStatus(info);
        break;
    case 3:
        _padCmdSetMap(info, info[0xe4]);
        break;
    case 4:
        _padCmdGetDescR1(info, info[0x47]);
        break;
    }
}

// cc: GCC 2.7.
extern void _padSetAct(unsigned char *info, int data, int len)
{
    *(int *)(info + 0x28) = data;
    info[0x34] = (unsigned char)len;
}

// cc: GCC 2.7.
extern int _padSetActAlign(unsigned char *info, unsigned char *data)
{
    if (_padFuncChkEng(info) == 0) {
        int r = 1;
        __asm__("" : "=r"(r) : "0"(r));   /* MATCH: opacity fence, 0 insns -- see header */
        info[0x46] = 1;
        *(void (**)(unsigned char *))(info + 0x14) = _padSetActAlign_snd;
        *(unsigned char **)(info + 0x20) = data;
        *(void (**)(unsigned char *))(info + 0x18) =
            (void (*)(unsigned char *))_padSetActAlign_rcv;
        return r;
    }
    return 0;
}

// cc: GCC 2.7.
extern int _padSetActAlign_rcv(unsigned char *info)
{
    unsigned mode = 0;
    if (info[0xe9] != 0) {
        do {
            int matchcount;
            int j;
            int k;
            unsigned char *p;


            p = *(unsigned char **)(info + 0x20);
            matchcount = 0;
            j = 5;
            do {
                unsigned v = *p++;   /* MATCH (w53-a8): BASIN-RELATIVE -- this same widening
                                      * measured 40 BEFORE the second loop's local was widened
                                      * and 28 -> 27 after it (w45 lever-order law).  Re-probe
                                      * parked spellings after every landing. */
                if (v == mode) matchcount++;
                j--;
            } while (j > -1);

            {
                unsigned thresh = *(unsigned char *)(mode * 5 + *(int *)(info + 4) + 2);
                p = *(unsigned char **)(info + 0x20);
                k = 0;
                if (thresh == 0) thresh = 1;
                do {
                    unsigned v = *p++;   /* MATCH (w53-a8): `unsigned`, not `unsigned char` --
                                          * the byte-typed local re-masks with `andi $v0,$v0,255`
                                          * on every use; `lbu` already zero-extends (29 -> 28,
                                          * -1 insn).  The SAME change on the match-count loop
                                          * above regresses (40) -- per-site, measure both. */
                    if (v == mode) {
                        if (matchcount < (int)thresh) { info[k + 0x5d] = 0xff; matchcount--; }
                        else                          info[k + 0x5d] = (unsigned char)mode;
                    }
                    __asm__("" : : "r"(k), "r"(k));
                    k++;
                } while (k < 6);
            }
            mode++;
        } while ((int)mode < (int)info[0xe9]);
    }
    info[0x46] = 0xfe;
    return 0;
}

// cc: GCC 2.7.
extern void _padSetActAlign_snd(unsigned char *info)
{
    info[0x36] = 0x4d;
    info[0x35] = 6;
    *(unsigned char **)(info + 0x2c) = *(unsigned char **)(info + 0x20);
}

// cc: GCC 2.7.
extern void _padSetCmd(unsigned char *info, int cmd, int data, int len)
{
    info[0x36] = cmd;
    *(int *)(info + 0x2c) = data;
    info[0x35] = len;
}

// cc: GCC 2.7.
extern int _padSetMainMode(unsigned char *info, int offs, int lock)
{
    int m = offs;                                  /* MATCH: retail's 2nd callee-saved home for offs */
    if (_padFuncChkEng(info) == 0) {
        int r = 1;
        int cur = info[0xe4];                      /* MATCH: decl-init -> sched1 hoists the lbu */
        __asm__("" : "=r"(r) : "0"(r));            /* MATCH: opacity fence, 0 insns -- see header */
        __asm__("" : "=r"(offs) : "0"(offs));      /* MATCH: keeps m's copy alive (post-call) */
        __asm__("" : "=r"(lock) : "0"(lock));      /* MATCH: ref inflator, wins $s2 for lock */
        /* MATCH (w53-a8, 2 -> PASS 38/38): USE FENCE ON `cur` = a sched1 issue-position fixpoint.
         * The only residual was POSITION: retail issues `lbu $a0,228($s0)` immediately after the
         * `li $v0,1`, ours let sched1 sink it 5 slots down into the second address-materialize's
         * latency gap.  A zero-insn read-only fence on cur pins it (insns before a fence cannot
         * sink past it -- w45 law).  Falsified at this basin: splitting the decl-init into
         * decl + assignment (2, identical). */
        __asm__("" : : "r"(cur));
        info[0x46] = 1;
        *(void (**)(unsigned char *))(info + 0x14) = _padSetMainMode_snd;
        *(void (**)(unsigned char *))(info + 0x18) =
            (void (*)(unsigned char *))_padSetMainMode_rcv;
        info[0x51] = (unsigned char)offs;
        info[0x52] = (unsigned char)lock;
        info[0x53] = (unsigned char)((m & 0xff) == cur);
        return r;
    }
    return 0;
}

// cc: GCC 2.7.
extern int _padSetMainMode_rcv(unsigned char *info)
{
    if (info[0x53] != 0) {
        if (info[0x46] == 2)
            return 1;
        info[0x46] = 0xfe;
        return 0;
    }
    _padFuncClrInfo(info);
    return 0;
}

// cc: GCC 2.7.
extern void _padSetMainMode_snd(unsigned char *info)
{
    int st = info[0x46];    /* lbu; int avoids andi 0xff promotion */
    if (st == 2) goto case2;
    if (st == 3) goto case3;
    goto end;
case2:
    info[0x36] = 0x44;
    *(unsigned char **)(info + 0x2c) = info + 0x51;
    info[0x35] = st;
    goto end;
case3:
    info[0x36] = 0x4d;
    *(unsigned char **)(info + 0x2c) = info + 0x5d;
    info[0x35] = 6;
end: ;
}

// cc: GCC 2.7.
extern void _padSetVsyncParam(void)
{
    void (**p)() = &_padVbCb.handler;         /* MATCH: retail's +4 base anchor */
    __asm__("" : "=r"(p) : "0"(p));           /* MATCH: 0 insns; completes the addiu %lo here */
    p[0] = (void (*)())_padVbCallback0;       /* +0x04 handler  */
    p[1] = (void (*)())_padVbCallback1;       /* +0x08 verifier */
    p[-1] = 0;                                /* +0x00 next     */
    p[2] = 0;                                 /* +0x0c _pad0c   */
}

// cc: GCC 2.7.
extern void _padSioMain(unsigned char *info)
{
    int (*fn)(unsigned char *);
    int r;
    int *st = &_padSioState;
    int s;

    s = *st;
    fn = (int (*)(unsigned char *))padIntFunc[s];
    __asm__("" : : "r"(fn));                     /* ref dial -- see (3) above */
    *st = s + 1;
    r = fn(info);
    if (r >= 0) {
        if (_padSioState != 0) {
            setRC2wait(0x3c);
            if (_padClrIntSio0() == 0)
                _padFuncNextPort(0xfffffffd);
        }
        if (_padSioState > 4)
            _padSioState = _padSioState - 1;
    } else {
        _padFuncNextPort(r);
    }
}

// cc: GCC 2.7.
extern int _padSioRW(unsigned char *dev, int tx)
{
    int rx;

    if (tx < 0) {
        unsigned char *out = *(unsigned char **)(dev + 0x40);
        rx = JOY_DATA8;
        dev[0x44] = 0xff;
        dev[0x45] = 1;
        *out = (unsigned char)~tx;
        while ((JOY_STAT & 1) == 0)
            ;
        while (chkRC2wait() == 0)
            ;
        {
            unsigned char value = (unsigned char)~tx;
            volatile unsigned char *data = _padSioRegs;
            *data = value;
        }
        goto return_rx;
    } else {
        unsigned short baud = 0x88;
        int hdr = **(unsigned char **)(dev + 0x3c);
        if (hdr >> 4 == 8 && dev[0x44] > 8)
            baud = 0x22;
        {
            unsigned short start = T2_VALUE;
            unsigned char *sio = _padSioRegs;
            unsigned short stat;
            stat = *(volatile unsigned short *)(sio + 4);
            _waitTime  = 0x1ae;
            _startTime = start;
            if ((stat & 2) == 0) {
                do {
                } while ((JOY_STAT & 2) == 0);
            }
        }
        {
            unsigned char *sio = _padSioRegs;
            unsigned char *ir = _padIntRegs;
            rx = *(volatile unsigned char *)sio;
            *(volatile unsigned short *)(sio + 0xe) = baud;
            if ((*(volatile unsigned int *)ir & 0x80) == 0) {
                do {
                    if (chkRC2wait() != 0)
                        return -0x14;
                } while ((I_STAT & 0x80) == 0);
            }
        }
        JOY_DATA8 = (unsigned char)tx;
        dev[0x45] = dev[0x45] + 1;
        *(*(unsigned char **)(dev + 0x3c) + dev[0x44]) = rx;
        dev[0x44] = dev[0x44] + 1;
return_rx:
        return rx;
    }
}

// cc: GCC 2.7.
extern int _padSioRW2(unsigned char *dev, int tx)
{
    unsigned short baud = 0x88;
    int rx;
    int hdr = **(unsigned char **)(dev + 0x3c);

    if (hdr >> 4 == 8 && dev[0x44] > 8)
        baud = 0x22;

    while ((JOY_STAT & 2) == 0)
        ;
    setRC2wait(0x190);
    rx = JOY_DATA8 & 0xff;
    if (*(volatile unsigned char *)(dev + 0x44) != 0 ||
        rx >> 4 != 8)
        JOY_BAUD = baud;
    else
        JOY_BAUD = 0x22;
    __asm__("" : : "r"(baud));   /* MATCH w62-a5: +1 baud ref, 0 insns */

    while ((I_STAT & 0x80) == 0) {
        unsigned cur = T2_VALUE & 0xffff;
        if (cur < (unsigned)_startTime) {
            if (T2_TARGET != 0)
                cur += T2_TARGET;
            else
                cur += 0x10000;
        }
        if ((T2_MODE & 0x200) != 0) {
            if (cur - (unsigned)_startTime >= (unsigned)_waitTime)
                return -2;
        } else {
            if ((cur - (unsigned)_startTime) >> 3 >= (unsigned)_waitTime)
                return -2;
        }
    }
    if (dev[0xe8] != 8 && _padSioState == 2) {
        setRC2wait(0x3c);
        while (chkRC2wait() == 0)
            ;
    }
    JOY_DATA8 = (unsigned char)tx;
    {
        int idx = dev[0x44];
        dev[0x45] = dev[0x45] + 1;
        if (idx != 0xff) {
            idx = dev[0x44];
            *(*(unsigned char **)(dev + 0x3c) + idx) = rx;
        }
    }
    dev[0x44] = dev[0x44] + 1;
    return rx;
}

// cc: MASPSX
void _padSioStageStep(PadChannel *channel) {
    s32 *stage=&PadRecvStage;
    ChannelStageCallback callback=PadRecvStageTable[*stage];
    s32 result,value;
    *stage+=1;
    result=callback(channel);
    if(result<0)goto error;
    value=PadRecvStage;
    if(value) {
        if(value==3 && channel->packet[0]==0x80)goto reload;
        setRC2wait(60);
        if(!_padClrIntSio0())PadAdvanceChannelFn(-3);
reload:
        value=PadRecvStage;
        RR_NOP_DEP_ON(value);
    }
    if(value>=5) {
        s32 decremented=value-1;
        {
            s32 *page=(s32 *)0x800B0000U;
            page[-0x4354/4]=decremented;
        }
    }
    goto out;
error:
    PadAdvanceChannelFn(result);
out:;
}

// cc: GCC 2.7.
extern void _padStartCom(void)
{
    unsigned char *ir;
    int *f;

    _padIntExec = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &_padVbCb);
    SysEnqIntRP(2, &_padVbCb);
    ir = _padIntRegs;
    *(volatile unsigned int *)(ir + 0x00) = 0xfffffffe;
    *(volatile unsigned int *)(ir + 0x04) = *(volatile unsigned int *)(ir + 0x04) | 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    _padFuncClrInfo(_padInfoDir);
    _padFuncClrInfo(_padInfoDir + 0xf0);
    f = _padFrames;
    __asm__("" : "=r"(f) : "0"(f));
    f[1] = 0;                                /* _padFramesSinceStop  */
    f[0] = 0;                                /* _padFramesSinceStart */
    _padIntExec = 1;
}

// cc: GCC 2.7.
extern void _padStopCom(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &_padVbCb);
    ExitCriticalSection();
}

// cc: MASPSX
s32 _padTransferPacket(PadChannel *arg0) {
    s32 i;
    s32 res;
    s32 idx;
    PadChannel *ptr;
    s32 mode;
    s32 b;

    PadAllocGatesFn(arg0);
    mode = 0;
    if (PadMultitapEnabled != 0 && ((b = arg0->packet[0]) >> 4) == 8) {
        mode = (arg0->command37 == 0);
    }

    if (mode != 0) {
        for (i = -1; i < 4; i++) {
            if (--PadPacketBytesLeft <= 0) {
                break;
            }
            if (i >= 0) {
                PadAllocGatesFn(&arg0->children0C[i]);
            }
            res = _padSioRW2(arg0, (u8)PadTxByteCallback(arg0, 1));
            if (res < 0) {
                return res;
            }
            setRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                return -3;
            }
        }
    }

    ptr = 0;
    idx = (PadActiveChannel == 0);
    while (PadPacketBytesLeft >= 2) {
        if (PadMultitapSlotIndex[idx] < 0) {
            break;
        }
        if (PadMultitapSlotIndex[idx] > 0) {
            ptr = &PadChannelRecords[idx].children0C[PadMultitapSlotIndex[idx]] - 1;
            PadPacketDoneCallback(ptr);
        }
        switch (PadMultitapSlotIndex[idx]) {
        case 4:
            PadMultitapSlotIndex[idx] = 3;
            break;
        case 3:
            PadPacketDoneCallback(ptr - 1);
            PadMultitapSlotIndex[idx] = 1;
            break;
        case 0:
        case 1:
            ptr = &PadChannelRecords[idx];
            PadPacketDoneCallback(ptr);
            PadSaveCommandCallback(ptr);
            PadMultitapSlotIndex[idx] = -1;
            break;
        }
        res = _padSioRW(arg0, (u8)PadTxByteCallback(arg0, mode));
        if (res < 0) {
            return res;
        }
        setRC2wait(0x3C);
        if (_padClrIntSio0() == 0) {
            return -3;
        }
        PadPacketBytesLeft--;
    }

    while (--PadPacketBytesLeft > 0) {
        res = _padSioRW(arg0, (u8)PadTxByteCallback(arg0, mode));
        if (res < 0) {
            return res;
        }
        if (JOY_DATA->baud != 0x22) {
            setRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                res = -3;
                goto end;
            }
        }
    }

    _padWaitRXready();
    arg0->packet[arg0->b44++] = JOY_DATA->data;
    PadAdvanceChannelFn(0);
    res = 0;
end:
    return res;
}

// cc: GCC 2.7.
extern int _padVbCallback0(void)
{
    _padVbExec = 1;                              /* MATCH (w51-a5): the oracle's store sits in the
                                                  * `beqz $v1,.L80104AF0` DELAY SLOT, so it is
                                                  * UNCONDITIONAL -- it was wrongly inside the
                                                  * `if` (a real runtime bug: the verifier flag
                                                  * never set when _padChanStart == 0). */
    if (_padChanStart != 0) {
        int *n = &_padFramesSinceStart;      /* MATCH: retail holds the counter's ADDRESS in one
                                              * reg (`lui;addiu` then `lw 0(a0)`/`sw 0(a0)`); a
                                              * bare global gives two fused `lui;lw`/`lui;sw` */
        if (*n < 0x96)
            *n = *n + 1;
    }
    if (_padChanStop == 0) {
        int *n = &_padFramesSinceStop;
        if (*n < 0x96)
            *n = *n + 1;
    }
    /* MATCH (w53-a8, 4 -> PASS 91/91): COMPARE-OPERAND ORDER IS LOAD ORDER.  The oracle loads
     * `_padChanStart` into $v1 BEFORE `_padChanStop` into $v0 and then tests `slt $v0,$v0,$v1`;
     * writing the guard as `_padChanStop >= _padChanStart` emits the two macro loads in the
     * opposite order (4 diffs, count-exact).  `!(_padChanStop < _padChanStart)` is canonicalized
     * back to the wrong order (4) -- only the left-operand spelling reaches it. */
    if (_padIntExec != 0 && _padChanStart <= _padChanStop) {
        _padSioState = 0;
        _padSioChan  = _padChanStart;
        if (_padInitSioMode(_padInfoDir + _padChanStart * 0xf0) == 0)
            _padFuncNextPort(0xffff);
        _padTotalCurr = 0;
        while (_padChanStop >= _padSioChan)
            _padSioMain(_padInfoDir + _padSioChan * 0xf0);
        JOY_BAUD = 0x88;
    }
    return 0;                                    /* MATCH: the oracle stages `addu $v0,$zero,$zero`
                                                  * in the epilogue -- it is an int IRP handler */
}

// cc: GCC 2.7.
extern int _padVbCallback1(void)
{
    if ((I_MASK & 1) != 0 && (I_STAT & 1) != 0) {
        if (_padFuncIntGun != 0)
            _padFuncIntGun();
        return 1;
    }
    return 0;
}

// cc: GCC 2.7.
extern void _padWaitRXready(void)
{
    do {
    } while ((JOY_STAT & 2) == 0);
}

// cc: GCC 2.7.
extern unsigned char *_pad_failall(int flag)
{
    unsigned char *ret;
    int noport;
    int chan;
    int c0;              /* MATCH: single-set home for the _padSioChan load, see (b'') */
    unsigned char *sio;  /* MATCH: single-set home for the _padSioRegs load, see (b'') */

    /* MATCH (A14/w71): 20B preference-killer -- identity launder + a HARD-REG CLOBBER of $a0.
     * The launder's `"0"` tie drops the implicit volatility (so this is NOT a sched barrier and
     * costs ZERO instructions); the `"$4"` clobber enters regs_explicitly_used and denies $a0 to
     * `flag`, which is what mints retail's entry copy `addu $a1,$a0,$zero` and moves both tests
     * and both `li $a1,65535` onto $a1.  Do NOT drop either half: launder alone = 17 (the w64
     * falsification), and the clobber is what the five-wave "quantified hardness certificate"
     * above was missing.  17 -> 8, count-exact 61/61. */
    __asm__("" : "=r"(flag) : "0"(flag) : "$4");
    do {
        unsigned char *info = _pad_info + _padSioChan * 0xf0;
        /* MATCH (W72-A17): `noport` is BORN IN THE LOOP so loop.c enters it as a movable, and
         * the zero-insn fence below buys the ONE luid of lifetime that move_movables' :1640
         * budget is short of (life 1 -> 2).  The hoist then lands BETWEEN the two address
         * hoists, in appearance order = retail's prologue.  Do not hoist the assignment out,
         * do not delete the fence -- see the (a'') block above. */
        noport = -9;
        __asm__("" : : "i"(0));
        if (flag != noport) {
            if (flag == 0)
                _padFixResult[_padSioChan] = 0;
            else {
                _dirFailAuto(info);
                _pad_shift(info);
            }
        }
        /* MATCH (W72-A17): one SINGLE-SET local per load -- see (b'') above.  `sio` is
         * JOY_CTRL's own base (`JOY_CTRL` == `*(volatile u_short *)(_padSioRegs + 0x0a)`);
         * spelling the store through it is what keeps the pointer load a single-set birth. */
        sio = _padSioRegs;
        c0 = _padSioChan;
        _padSioState = 0;
        *(volatile unsigned short *)(sio + 0x0a) = 0;   /* JOY_CTRL = 0 */
        chan = c0 + 1;
        _padSioChan = chan;
        if (chan <= _padChanStop)
            ret = (unsigned char *)(unsigned long)
                  _padInitSioMode(_pad_info + chan * 0xf0);
        else
            ret = (unsigned char *)1;
        flag = 0xffff;
        __asm__("" : : "i"(0));
    } while (ret == 0);
    return ret;
}

// cc: GCC 2.7.
extern void _pad_filter(unsigned char *info)
{
    bzero(info + 0x57, 6);

    if (*(unsigned short *)(info + 0xe6) != 0 && *(int *)(info + 0x28) != 0) {
        int nmask = *(volatile unsigned char *)(info + 0x34) < 7 ? info[0x34] : 6;
        int mode = 0;
        if (info[0xe9] != 0) {
            unsigned char one = 1;
            int row = 0;
            do {
                int matched = 0;
                unsigned char mask = 1;
                unsigned char *map;
                unsigned char *dat;
                int i;
                if (*(char *)(row + *(int *)(info + 4) + 2) != 0)
                    mask = 0xff;
                map = info + 0x5d;
                dat = *(unsigned char **)(info + 0x28);
                /* MATCH (w64-a7): the early exit is a `goto` OUT of the loop,
                   NOT a `break` -- see the class-(a) note above.  With `break`
                   the exit jump targets the loop's own exit label, so jump.c's
                   duplicate_loop_exit_test copies the bound test ahead of the
                   loop (43 @162); a `goto` to a label the loop machinery does
                   not own leaves the guarded do-while intact and retail's
                   `beqz $t1` guard + `slt $v0,$v1,$t1; bnez` back-edge come out
                   verbatim.  Same shape the SECOND search loop below uses. */
                i = 0;
                if (nmask != 0) {
                    do {
                        if (*map == mode && (mask & *dat) != 0) { matched = 1; goto found; }
                        map++; dat++;
                        i++;
                    } while (i < nmask);
                }
                found:
                if (matched) {
                    int t = _padTotalCurr + *(unsigned char *)(row + *(int *)(info + 4) + 3);
                    if (t < 0x3d)
                        _padTotalCurr = t;
                    else
                        matched = 0;
                }
                if (matched) {
                    unsigned char *m2 = info + 0x5d;
                    unsigned char *flag = info + 0x57;
                    int k;
                    k = 0;
                    if (nmask != 0) {
                        do {
                            if (*m2++ == mode) *flag = one;
                            flag++;
                            k++;
                        } while (k < nmask);
                    }
                }
                row += 5;
                mode++;
            } while (mode < info[0xe9]);
        }
    } else {
        int e8 = info[0xe8];
        if (((unsigned char)(e8 - 4) < 2 || e8 == 7) &&
            (*(unsigned short *)(info + 0xe6) == 0 && info[0x34] > 1)) {
            if ((**(unsigned char **)(info + 0x28) & 0xc0) == 0x40 &&
                ((*(unsigned char **)(info + 0x28))[1] & 1) != 0 &&
                _padTotalCurr + 10 < 0x3d) {
                info[0x58] = 1;
                info[0x57] = 1;
                _padTotalCurr = _padTotalCurr + 10;
            }
        } else {
            /* MATCH (w63-a7): opacity fence on `info` -- with the `int e8`
               local above (which kills the andi remask) cse otherwise SHARES
               that load with this arm's test and we land 1 short; laundering
               the base makes this MEM a different rtx so the load is real.
               Zero instructions.  4 -> 3, and class (b) is gone. */
            __asm__("" : "=r"(info) : "0"(info));
            if (info[0xe8] == 3) {
                info[0x57] = 1;
            } else if (*(unsigned short *)(info + 0xe6) == 0) {
                unsigned char fill = 1;
                int n = 5;
                unsigned char *f = info + 5;
                do {
                    f[0x57] = fill;
                    /* MATCH (w62-a4): 4-operand read-only fence = the PRICED
                     * ref dial that hands `fill` retail's $v0 (see the residual
                     * (c) note above).  ZERO instructions (159/159 either way).
                     * DO NOT trim the operand list -- 3 operands measures 14,
                     * 4 measures 4; the count IS the lever. */
                    __asm__("" : : "r"(fill), "r"(fill), "r"(fill), "r"(fill));
                    f--;
                } while (--n >= 0);
            }
        }
    }
}

// cc: GCC 2.7.
extern unsigned char *_pad_get_port(int slot)
{
    unsigned char *p = _pad_info;
    if ((slot & 0xf0) != 0)
        p = p + 0xf0;
    return p;
}

// cc: GCC 2.7.
extern int _pad_getbyte(unsigned char *info, int align)
{
    int idx = info[0x45] - 3;
    unsigned char *buf;
    (void)align;

    switch (info[0x36]) {
    case 0:                                  /* poll: stream the actuator data */
        if (idx < 6 && *(info + idx + 0x57) == 0)
            return 0;
        if (info[0x34] <= idx)
            return 0;
        buf = *(unsigned char **)(info + 0x28);
    common:
        {
            int r0 = buf[idx];
            __asm__("" : : "r"(r0));
            return r0;
        }
    case 'M':                              /* 0x4D align: pad with 0xff */
        if (info[0x35] <= idx)
            return 0xff;
        buf = *(unsigned char **)(info + 0x2c);
        goto common;
    default:                                 /* fixed command param block */
        if (info[0x35] <= idx)
            return 0;
        return (*(unsigned char **)(info + 0x2c))[idx];
    }
}

// cc: GCC 2.7.
extern int _pad_port_to_slot(unsigned char *p)
{
    int i = 0;
    int slot = 0x10;
    int r;
    unsigned char *info = _pad_info;

    do {
        if (p == info) {
            r = slot;
            goto out;
        }
        slot += 0x10;
        i++;
        info += 0xf0;
    } while (i < 2);
    r = 0xff;
out:
    return r;
}

// cc: GCC 2.7.
extern void _pad_reset_state(unsigned char *info)
{
    if (info[0x49] != 0) {
        unsigned char *p = info + 0x5d;
        unsigned char fill = 0xff;
        int n = 5;
        info[0x49] = 0;
        info[0x46] = 0;
        *(unsigned short *)(info + 0xe6) = 0;
        *(int *)(info + 0x14) = 0;
        *(int *)(info + 0x18) = 0;
        info[0xe3] = 0;
        info[0xe4] = 0;
        *(unsigned short *)(info + 0xe6) = 0;
        info[0xe9] = 0;
        info[0xea] = 0;
        *(int *)(info + 0x00) = 0;
        *(int *)(info + 0x04) = 0;
        *(int *)(info + 0x08) = 0;
        do { *p++ = (unsigned char)fill; } while (--n >= 0);
    }
}

// cc: GCC 2.7.
extern unsigned _pad_shift(unsigned char *info)
{
    unsigned b = info[0x36];
    info[0x36] = 0;
    info[0x37] = (unsigned char)b;
    return b;
}

// cc: GCC 2.7.
extern int chkRC2wait(void)
{
    unsigned cur = T2_VALUE & 0xffff;
    unsigned elapsed;

    elapsed = cur < (unsigned)_startTime;           /* w59-a17: wrap test through the dead-here
                                                       elapsed local -- flips cur onto $a0 (34->32) */
    if (elapsed) {                                    /* counter wrapped past _startTime */
        if (T2_TARGET != 0)
            cur += T2_TARGET;
        else
            cur += 0x10000;
    }
    if ((T2_MODE & 0x200) != 0)
        return (cur - (unsigned)_startTime) < (unsigned)_waitTime ? 0 : 1;
    return ((cur - (unsigned)_startTime) >> 3) < (unsigned)_waitTime ? 0 : 1;
}

// cc: MASPSX
void func_80014F80(u8 *p) {
    switch (p[0x46]) {
    case 2:
        func_800156EC_f(p, p[0x47]);
        break;
    case 3:
        func_8001570C_f(p, p[0x47]);
        break;
    case 4:
        if (p[0x48] == 0) {
            func_8001572C_f(p, p[0x47]);
        } else {
            func_8001574C_f(p);
        }
        break;
    }
}

// cc: MASPSX
void func_80015488(u8 *p) {
    p[0x37] = 0x4D;
    p[0x36] = 6;
    *(s32 *)(p + 0x2C) = *(s32 *)(p + 0x20);
}

// cc: MASPSX
s32 func_80015658(u8 *p) {
    if (p[0x53] != 0) {
        if (p[0x46] == 2) {
            return 1;
        }
        p[0x46] = 0xFE;
    } else {
        D_80063F6C_p();
    }
    return 0;
}

// cc: MASPSX
void func_800156D8(u8 *p) {
    p[0x37] = 0x45;
    *(s32 *)(p + 0x2C) = 0;
    p[0x36] = 0;
}

// cc: MASPSX
void func_800156EC(u8 *p, s32 mode) {
    p[0x37] = 0x4C;
    *(u8 **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

// cc: MASPSX
void func_8001570C(u8 *p, s32 mode) {
    p[0x37] = 0x46;
    *(u8 **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

// cc: MASPSX
void func_8001572C(u8 *p, s32 mode) {
    p[0x37] = 0x47;
    *(u8 **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

// cc: MASPSX
void func_8001574C(u8 *p) {
    p[0x37] = 0x4B;
    *(s32 *)(p + 0x2C) = 0;
    p[0x36] = 0;
}

// cc: MASPSX
void func_80015C24(u8 *p) {
    s32 r = D_80063F80_r(p);
    u8 *q = *(u8 **)(p + 0x3C);
    D_80063F38 = r;
    *q = 0;
    func_80016AD8_r(p, -2);
}

// cc: MASPSX
s32 func_80015D44(u8 *p) {
    s32 r;
    s32 t;
    if (D_80063F38 != 0) {
        D_80063F80_d(*(u8 **)(p + 0xC) + 0x1E0);
        D_80063F80_d(*(u8 **)(p + 0xC) + 0x2D0);
    }
    r = func_80016CE8_d(p, p[0x37] == 0 ? D_80063FB4_d : 0);
    if (r < 0) {
        return r;
    }
    t = (r & 0xF) * 2;
    D_80063F30_d = t;
    if (t == 0) {
        D_80063F30_d = 0x20;
    }
    return 0;
}

// cc: MASPSX
s32 func_80016398(void) {
    volatile u32 *r = D_80063FC8_p;
    if (!(r[1] & 1)) {
        return 0;
    }
    if (!(r[0] & 1)) {
        return 0;
    }
    if (D_80063F90_p != 0) {
        D_80063F90_p();
    }
    return 1;
}

// cc: MASPSX
void func_80016670(void) {
    func_80022964_p();
    ChangeClearRCnt_p(3, 1);
    SysDeqIntRP_p(2, D_8006E7D0);
    func_80022974_p();
}

// cc: MASPSX
void func_800172E0(u8 *p) {
    u8 v = p[0x37];
    p[0x37] = 0;
    p[0x38] = v;
}

// cc: MASPSX
s32 func_80017628(u8 *p) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (p == D_8006E880 + i * 0xF0) {
            return (i + 1) * 0x10;
        }
    }
    return 0xFF;
}

// cc: MASPSX
u8 *func_80017660(s32 port) {
    u8 *p = D_8006E880;
    if (port & 0xF0) {
        p += 0xF0;
    }
    return p;
}

// cc: MASPSX
void func_80017A2C(u8 *p) {
    (*(s32 *)(p + 0x4C))++;
    if (p[0x46] != 0) {
        if (p[0x46] == 1) {
            if (p[0x4A] < 0xB) {
                p[0x4A]++;
                return;
            }
            p[0x49] = 2;
            p[0x46] = 0xFF;
            return;
        }
        if (p[0x4A] < 0xB) {
            p[0x4A]++;
            return;
        }
        if (p[0x49] != 0) {
            D_80063F6C_s(p);
        }
    }
    if (**(u8 **)(p + 0x3C) != 0xF3) {
        (*(u8 **)(p + 0x30))[0] = 0xFF;
        (*(u8 **)(p + 0x30))[1] = 0;
        p[0xE8] = 0;
        p[0x35] = 0;
    }
}

// cc: MASPSX
s32 func_80017B0C(u8 *p) {
    if (*(u16 *)(p + 0xE6) == 0 || p[0x46] != 0xFF) {
        return 1;
    }
    return 0;
}

// cc: MASPSX
s32 func_800185F4(void) {
    u32 v = *(volatile u16 *)0x1F801120;
    if (v < D_8006EA60_w) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            v += *(volatile u16 *)0x1F801128;
        } else {
            v += 0x10000;
        }
    }
    if (*(volatile u16 *)0x1F801124 & 0x200) {
        return !((v - D_8006EA60_w) < D_8006EA64_w);
    }
    return !(((v - D_8006EA60_w) >> 3) < D_8006EA64_w);
}

// cc: gcc-2.7.2-psx
int func_80068FF0(void)
{
    if (!(padmain_istat->mask & 1) || !(padmain_istat->stat & 1)) {
        return 0;
    }

    if (_padFuncIntGun != NULL) {
        _padFuncIntGun();
    }

    return 1;
}

// cc: gcc-2.7.2-psx
int func_80069058(void)
{
    int idx;
    int last;
    int* frames;
    padPort* port;
    int cur;
    int next;

    cur = _padChanStart;
    next = 1;
    D_80097578 = next;
    if (cur != 0) {
        frames = &D_8009B2F0[0];
        cur = *frames;
        if (cur < 150) {
            next = cur + 1;
            *frames = next;
        }
    }

    if (_padChanStop == 0) {
        frames = &D_8009B2F0[1];
        cur = *frames;
        if (cur < 150) {
            next = cur + 1;
            *frames = next;
        }
    }

    if (_padIntExec != 0) {
        idx = _padChanStart;
        last = _padChanStop;
        if (last >= idx) {
            port = (padPort*)((int)_padInfoDir + (((idx << 4) - idx) << 4));
            _padSioState = 0;
            _padSioChan = idx;
            if (_padInitSioMode(port) == 0) {
                _padFuncNextPort(0xFFFF);
            }

            _padTotalCurr = 0;
            while (_padChanStop >= _padSioChan) {
                idx = _padSioChan;
                port = (padPort*)((int)_padInfoDir + (((idx << 4) - idx) << 4));
                func_800694FC(port);
            }

            padmain_sio->baud = 0x88;
        }
    }

    return 0;
}

// cc: gcc-2.7.2-psx
void func_800694FC(padPort* port)
{
    register int* index asm("$5") = &_padSioState;
    register int count;
    register int result;
    register int (*next)(void) asm("$2");
    count = *index;
    next = padIntFunc[count];
    *index = count + 1;
    result = next();
    if (result >= 0) {
        if (_padSioState) {
            setRC2wait(60);
            if (!_padClrIntSio0()) {
                _padFuncNextPort(-3);
            }
        }
        if (_padSioState >= 5) {
            _padSioState--;
        }
    } else {
        _padFuncNextPort(result);
    }
}

// cc: gcc-2.7.2-psx
int func_8006979C(padPort* obj, int value)
{
    padSio* sio;
    padIntr* irq;
    volatile u_short* counter;
    volatile u_short* target;
    volatile u_short* mode;
    u_long start;
    u_long limit;
    u_long ticks;
    u_long wrap;
    int baud;
    int received;
    int first_byte;
    u_short poll_status;

    first_byte = obj->response_3c[0];
    baud = 0x88;
    if ((first_byte >> 4) == 8 && obj->response_index >= 9) {
        baud = 0x22;
    }

    {
        padSio* ready_sio = padmain_sio;
        do {
            poll_status = ready_sio->stat;
        } while ((poll_status & 2) == 0);
    }
    setRC2wait(400);

    sio = padmain_sio;
    received = sio->data;
    if (obj->response_index != 0 || (received >> 4) != 8) {
        sio->baud = baud;
    } else {
        sio->baud = 0x22;
    }

    irq = padmain_istat;
    if (!(irq->stat & 0x80)) {
        register padIntr* poll_irq;
        counter = (volatile u_short*)0x1F801120;
        target = (volatile u_short*)0x1F801128;
        wrap = 0x10000;
        mode = (volatile u_short*)0x1F801124;
        poll_irq = irq;
        start = D_8009B6A4;
        limit = D_8009FD80;
        do {
            ticks = *counter;
            if (ticks < start) {
                if (*target != 0) {
                    ticks += *target;
                } else {
                    ticks += wrap;
                }
            }
            if (*mode & 0x200) {
                if (ticks - start >= limit) {
                    return -2;
                }
            }
            if (((ticks - start) >> 3) >= limit) {
                return -2;
            }
        } while (!(poll_irq->stat & 0x80));
    }

    if (obj->currentId != 8 && _padSioState == 2) {
        setRC2wait(60);
        while (!chkRC2wait()) {
        }
    }

    padmain_sio->data = value;
    obj->payload_index++;
    if (obj->response_index != 0xFF) {
        /* The response cursor is read again after the payload update. */
        asm volatile("" ::: "memory");
        obj->response_3c[obj->response_index] = received;
    }
    obj->response_index++;
    return received;
}

// cc: gcc-2.7.2-psx
void func_80069A60(void)
{
    while (!(padmain_sio->stat & 2)) {
    }
}

// cc: gcc-2.7.2-psx
void func_80069DA4(padPort *arg0) {
    int state = arg0->sequenceStep;

    switch (state) {
    case 2:
        func_8006A38C(arg0, arg0->infoRecordIndex);
        break;
    case 3:
        func_8006A3AC(arg0, arg0->infoRecordIndex);
        break;
    case 4:
        if (arg0->combinationBytesRemaining == 0) {
            func_8006A3CC(arg0, arg0->infoRecordIndex);
        } else {
            func_8006A3EC(arg0);
        }
        break;
    }
}

// cc: gcc-2.7.2-psx
int func_80069E4C(padPort *inPort) {
    register padPort *port = inPort;
    switch (port->sequenceStep) {
    case 2:
        port->modeTable[port->infoRecordIndex] =
            port->response_3c[5] + (port->response_3c[4] << 8);
        port->infoRecordIndex++;
        if (port->infoRecordIndex >= port->modeCount) {
            port->infoRecordIndex = 0;
            break;
        }
        return 0;
    case 3: {
        PadCapabilityRecord *record =
            port->capabilities + port->infoRecordIndex;
        record->protocol[0] = port->response_3c[4];
        record->protocol[1] = port->response_3c[5] & 127;
        record->payloadBytes = port->response_3c[6];
        record->activationCost = port->response_3c[7];
        {
            register int high = port->response_3c[5];
            record->high_bit = high >> 7;
        }
        port->infoRecordIndex++;
        if (port->infoRecordIndex >= port->actuatorCount) {
            port->infoRecordIndex = 0;
            port->combinationBytesRemaining = 0;
            break;
        }
        return 0;
    }
    case 4: {
        PadCombinationRecord *record = port->combinations + port->infoRecordIndex;
        register u8 *source, *base;
        register int bytes asm("$4");
        unsigned offset;
        if (port->combinationBytesRemaining == 0) {
            {
                register int length = port->response_3c[4];
                bytes = 3;
                port->combinationBytesRemaining = length;
            }
            record->length = port->combinationBytesRemaining;
            {
                register u8 *response = port->response_3c;
                register int index = port->infoRecordIndex;
                source = response + 5;
                if (index == 0) {
                    base = (u8 *)port->combinations;
                    offset = port->combinationCount * 8;
                } else {
                    base = record[-1].data;
                    offset = (record[-1].length + 3) & 0x1fc;
                }
            }
            base = base + offset;
            record->data = base;
            D_8009B300 = base;
        } else {
            register u8 *response = port->response_3c;
            bytes = 6;
            source = response + 2;
        }
        bytes--;
        if (bytes != -1) {
            register u8 **destination = &D_8009B300;
            do {
                register int remaining = port->combinationBytesRemaining;
                bytes--;
                if (!remaining)
                    goto exhausted;
                {
                    register u8 *dst = *destination;
                    register int value = *source++;
                    asm("" : "=r"(source) : "0"(source));
                    *dst = value;
                    *destination = dst + 1;
                }
                port->combinationBytesRemaining--;
            } while (bytes != -1);
        }

        if (port->combinationBytesRemaining != 0) {
    zero:
        return 0;
        }
    exhausted:
        {
            port->infoRecordIndex++;
            if (port->infoRecordIndex >= port->combinationCount) {
                port->communicationState = 6;
                port->sequenceStep = 254;
                return 0;
            }
            port->combinationBytesRemaining = 0;
        }
        goto zero;
    }
    default:
        return 1;
    }
complete:
    return 1;
}

// cc: gcc-2.7.2-psx
void func_8006A128(padPort *arg0) {
    u8 *value = arg0->requestedActuatorMap;

    arg0->command = 0x4D;
    arg0->payload_2c_len = 6;
    arg0->payload_2c = value;
}

// cc: gcc-2.7.2-psx
s32 func_8006A144(padPort *arg0) {
    s32 i;
    s32 ff;
    u8 *cursor;
    s32 matched;
    s32 remaining;
    s32 written;
    s32 needed;
    register u8 *out asm("$6");
    register s32 limit;

    i = 0;
    if (arg0->actuatorCount != 0) {
        ff = 0xFF;
        do {
            cursor = arg0->requestedActuatorMap;
            matched = 0;
            remaining = 5;
            do {
                if (*cursor++ == i) {
                    matched += 1;
                }
                remaining -= 1;
            } while (remaining >= 0);
            needed = arg0->capabilities[i].payloadBytes;
            cursor = arg0->requestedActuatorMap;
            written = 0;
            if (needed == 0) {
                needed = 1;
            }
            out = (u8 *)arg0;
            do {
                if (*cursor++ == i) {
                    if (matched < needed) {
                        out[OFFSETOF(padPort, actuatorMap)] = ff;
                        matched -= 1;
                    } else {
                        out[OFFSETOF(padPort, actuatorMap)] = i;
                    }
                }
                written += 1;
                out += 1;
            } while (written < 6);
            limit = arg0->actuatorCount;
            i += 1;
        } while (i < limit);
    }
    arg0->sequenceStep = 0xFE;
    return 0;
}

// cc: gcc-2.7.2-psx
void func_8006A2A4(padPort *arg0) {
    int state = arg0->sequenceStep;

    switch (state) {
    case 2:
        arg0->command = 0x44;
        arg0->payload_2c = (unsigned char *)arg0 + 0x51;
        arg0->payload_2c_len = state;
        break;
    case 3:
        arg0->command = 0x4D;
        arg0->payload_2c = arg0->actuatorMap;
        arg0->payload_2c_len = 6;
        break;
    }
}

// cc: gcc-2.7.2-psx
int func_8006A2F8(padPort *arg0) {
    if (arg0->modeAlreadySelected != 0) {
        if (arg0->sequenceStep == 2) {
            return 1;
        }

        arg0->sequenceStep = 0xFE;
        return 0;
    }

    _padFuncClrInfo(arg0);
    return 0;
}

// cc: gcc-2.7.2-psx
void func_8006A378(padPort *obj) {
    obj->command = 0x45;
    obj->payload_2c = 0;
    obj->payload_2c_len = 0;
}

// cc: gcc-2.7.2-psx
void func_8006A38C(padPort *obj, unsigned char value) {
    obj->command = 0x4C;
    obj->payload_2c = (unsigned char *)obj + 0x24;
    obj->pad_24[0] = value;
    obj->payload_2c_len = 1;
}

// cc: gcc-2.7.2-psx
void func_8006A3AC(padPort *obj, unsigned char value) {
    obj->command = 0x46;
    obj->payload_2c = (unsigned char *)obj + 0x24;
    obj->pad_24[0] = value;
    obj->payload_2c_len = 1;
}

// cc: gcc-2.7.2-psx
void func_8006A3CC(padPort *obj, unsigned char value) {
    obj->command = 0x47;
    obj->payload_2c = (unsigned char *)obj + 0x24;
    obj->pad_24[0] = value;
    obj->payload_2c_len = 1;
}

// cc: gcc-2.7.2-psx
void func_8006A3EC(padPort *obj) {
    obj->command = 0x4B;
    obj->payload_2c = 0;
    obj->payload_2c_len = 0;
}

// cc: gcc-2.7.2-psx
int func_8006A40C(padPort *port) {
    D_80097590 = _padFuncSendAuto(port);
    return _padSioRW(port, -2);
}

// cc: gcc-2.7.2-psx
void func_8006A44C(padPort *obj) {
    if (_padSioChan == _padChanStart && _padGunExec != 0) {
        _padFuncGetGunPos();
        _padFuncSetGunPort();
    }

    if (D_80097590 != 0) {
        _padFuncSendAuto(obj->subPorts);
        _padFuncSendAuto(obj->subPorts + 1);
    }

    /* Read again for the argument: the original reloads the byte. */
    if (*(volatile u8*)&obj->command == 0) {
        func_8006979C(obj, 0x42);
    } else {
        func_8006979C(obj, obj->command);
    }
}

// cc: gcc-2.7.2-psx
int func_8006A524(padPort *obj) {
    int result;
    int blockCount;
    int value;

    if (D_80097590 != 0) {
        _padFuncSendAuto(obj->subPorts + 2);
        _padFuncSendAuto(obj->subPorts + 3);
    }

    value = 0;
    if (obj->command == 0) {
        value = _padModeMtap;
    }

    result = func_8006979C(obj, value);
    if (result < 0) {
        return result;
    }
    if ((result & 0xF0) == 0) {
        return -9;
    }

    blockCount = (result & 0xF) << 1;
    D_80097588 = blockCount;
    if (blockCount == 0) {
        D_80097588 = 0x20;
    }
    return 0;
}

// cc: gcc-2.7.2-psx
int func_8006A5E4(padPort *obj) {
    register padPort *card asm("$16");
    padPort *call_obj;
    int needs_ack;
    int value;
    register int result asm("$3");
    int ret;
    register u32 zero asm("$0");
    card = obj;
    needs_ack = 0;
    if ((card->response_3c[0] >> 4) == 8) {
        needs_ack = card->command < 1;
    }

    asm volatile("" : : : "$4");
    call_obj = card;
    value = _padFuncGetTxd(call_obj, needs_ack);
    call_obj = card;
    result = func_8006979C(call_obj, value & 0xFF);
    /* Match debt: architectural zero keeps the result copy in the first
     * branch delay slot; the barriers preserve the shared return path. */
        ret = 90;
    asm volatile("" : "=r"(ret) : "0"(ret));
    if (result == ret) {
        ret = result + zero;
        return ret;
    }
    ret = result + zero;
    asm volatile("" : "=r"(result), "=r"(ret) : "0"(result), "1"(ret));
    if (result != 0) {
    /* Retail returns -9 for positive values other than 90, and preserves
     * negative values. The BGEZ delay slot assigns -9 before branching. */
    ret = -9;
    if (result < 0) {
    ret = result;
    }
    }
done:
    return ret;
}

// cc: gcc-2.7.2-psx
int func_8006A670(padPort *inPort) {
    register padPort *port = inPort;
    register int mode;
    register int index;
    register int offset;
    register padPort *other asm("$19");
    register int three;
    register int result;
    register padPort *arg;
    _padFuncCurrLimit(inPort);
    mode = 0;
    if (_padModeMtap) {
        register int id = port->response_3c[0];
        {
            register int eight = 8;
            if (id >> 4 == eight) {
                register int command = port->command;
                mode = command == 0;
            }
        }
    }
    if (mode) {
        index = -1;
        offset = -240;
        while (1) {
            if (--D_80097588 <= 0)
                break;
        /* Keep the incremented byte cursor: typed indexing changes scheduling. */
        if (index >= 0)
        {
            padAddr at;
            at.obj = port->subPorts;
            at.word += offset;
            _padFuncCurrLimit(at.obj);
        }
        result = func_8006979C(port, (u8)_padFuncGetTxd(port, 1));
        if (result < 0)
            return result;
        setRC2wait(60);
        if (!_padClrIntSio0())
            goto timeout;
        index++;
        offset += 240;
        if (index < 4)
                continue;
            break;
        }
    }
setup:
    {
        register int original = _padSioChan;
        register int opposite;
        opposite = !original;
        if (D_80097588 >= 2) {
            register int *count;
            register padAddr table;
            register int scaled;
            table.count = _padFixResult;
            scaled = opposite * 4;
            table.word = scaled + table.word;
            count = table.count;
            {
                register int product = opposite * 15;
                offset = product * 16;
            }
            three = 3;
            do {
                int remaining = *count;
                if (remaining < 0)
                    break;
                if (remaining > 0) {
                    /* Preserve the retail multiply and interior byte cursor. */
                    register int scaled;
                    register padAddr child asm("$3");
                    scaled = remaining * sizeof(padPort);
                    child.obj = _padInfoDir;
                    child.word = offset + child.word;
                    child.obj = child.obj->subPorts;
                    child.word += scaled;
                    other = child.obj - 1;
                    _padFuncRecvAuto(other);
                }
                {
                    register int value = *count;
                    if (value != three) {
                    if (value < 4) {
                        arg = port;
                        if (value >= 2)
                            goto call_transfer;
                        if (value < 0)
                            goto call_transfer;
                        goto primary;
                    }
                    arg = port;
                    if (value != 4)
                        goto call_transfer;
                    *count = three;
                    }
                    else
                    {
                paired:
                    do {
                    _padFuncRecvAuto(other - 1);
                    result = 1;
                    break;
                primary:
                    {
                        register padAddr base asm("$2");
                        base.obj = _padInfoDir;
                        other = (padPort *)(base.bytes + offset);
                    }
                    _padFuncRecvAuto(other);
                    _padFuncClrCmdNo(other);
                    result = -1;
                    } while (0);
                    *count = result;
                }
            transfer:
                arg = port;
                    }
            call_transfer:
                result = _padSioRW(port, (u8)_padFuncGetTxd(arg, mode));
                if (result < 0)
                    return result;
                setRC2wait(60);
                if (!_padClrIntSio0()) {
                timeout:
                    result = -3;
                    goto done;
                }
                --D_80097588;
            } while (D_80097588 >= 2);
        }
    }
    while (--D_80097588 > 0) {
        result = _padSioRW(port, (u8)_padFuncGetTxd(port, mode));
        if (result < 0)
            return result;
        setRC2wait(60);
        {
            int ready = _padClrIntSio0();
            if (!ready) {
                result = -3;
                return result;
            }
        }
    }
    func_80069A60();
    port->response_3c[port->response_index++] = *padif_sio;
    _padFuncNextPort(0);
    result = 0;
done:
    return result;
}

// cc: gcc-2.7.2-psx
void func_8006AB4C(padPort *arg0) {
    int count;
    int value;
    char *ptr;

    if (arg0->communicationState != 0) {
        ptr = (char *)arg0->actuatorMap;
        value = 0xFF;
        count = 5;
        arg0->communicationState = 0;
        arg0->sequenceStep = 0;
        arg0->currentExtendedId = 0;
        arg0->fn_14 = 0;
        arg0->fn_18 = 0;
        arg0->modeCount = 0;
        arg0->currentModeIndex = 0;
        arg0->currentExtendedId = 0;
        arg0->actuatorCount = 0;
        arg0->combinationCount = 0;
        arg0->modeTable = 0;
        arg0->capabilities = 0;
        arg0->combinations = 0;

        do {
            *ptr = value;
            count -= 1;
            ptr += 1;
        } while (count >= 0);
    }
}

// cc: gcc-2.7.2-psx
int func_8006ABB4(int result) {
    register int callbackResult asm("$5") = result;
    padPort *objects;
    int ignoredResult;
    int *channelResults;
    padPort *obj;
    int index;
    padSio *control;
    int limit;
    int offset;
    int nextResult;
    int cleared;

    objects = &D_8009B3A0[0];
    ignoredResult = -9;
    channelResults = &_padFixResult[0];

    do {
        index = _padSioChan;
        offset = index * sizeof(padPort);
        obj = (padPort *)(offset + (int)objects);

        if (callbackResult != ignoredResult) {
            cleared = callbackResult == 0;
            if (cleared) {
                channelResults[index] = 0;
            } else {
                _dirFailAuto(obj);
                func_8006ACA8(obj);
            }
        }

        asm("" : "=r"(control), "=r"(index) : "0"(padportd_sio), "1"(_padSioChan));
        _padSioState = 0;
        asm volatile("" : : : "memory");
        control->ctrl = 0;
        limit = _padChanStop;
        index += 1;
        _padSioChan = index;
        asm volatile("" : : : "memory");
        if (limit >= index) {
            nextResult = _padInitSioMode(
                (padPort *)((((index << 4) - index) << 4) + (int)objects));
        } else {
            nextResult = 1;
        }
        callbackResult = 0xFFFF;
        asm("" : "=r"(callbackResult) : "0"(callbackResult));
    } while (nextResult == 0);

    return nextResult;
}

// cc: gcc-2.7.2-psx
void func_8006ACA8(padPort *obj) {
    u8 command;

    command = obj->command;
    obj->command = 0;
    obj->saved_command = command;
}

// cc: gcc-2.7.2-psx
int func_8006ACB8(padPort *arg0, int needsAck) {
    int index;
    int mode;
    u8 *ptr;

    index = arg0->payload_index - 3;
    mode = arg0->command;
    if (mode != 0) {
        if (mode == 0x4D) {
            goto mode4D;
        }

    }
    else
    {
mode0:
    if (index < 6) {
        if (arg0->actuatorEnabled[index] == 0) {
            return 0;
        }
    }

    if (index >= arg0->payload_28_len) {
        return 0;
    }
    ptr = arg0->payload_28 + index;

load:
    asm volatile("" : "=r"(ptr) : "0"(ptr));
    return *ptr;

mode4D:
    if (index < arg0->payload_2c_len) {
        ptr = arg0->payload_2c + index;
        goto load;
    }
    return 0xFF;

    }
other:
    if (index >= arg0->payload_2c_len) {
        return 0;
    }
    return arg0->payload_2c[index];
}

// cc: gcc-2.7.2-psx
void func_8006AD74(padPort *port) {
    register int limit, i, j, mask asm("$7"), active asm("$6");
    register int count;
    register int offset;
    register int one;
    register u8 *map, *data;
    bzero(port->actuatorEnabled, 6);
    if (port->currentExtendedId && port->payload_28) {
        limit = 6;
        if (port->payload_28_len < 7) {
            asm("" ::: "memory");
            limit = port->payload_28_len;
        }
        i = 0;
        if (port->actuatorCount) {
            one = 1;
            offset = 0;
            do {
                padAddr capability;
                active = 0;
                mask = 1;
                capability.capability = port->capabilities;
                capability.word = offset + capability.word;
                if (capability.capability->payloadBytes)
                    mask = 255;
                map = port->actuatorMap;
                data = port->payload_28;
                j = 0;
                if (limit) {
                    while (1) {
                        if (*map != i || !(*data & mask)) {
                            map++;
                            j++;
                            data++;
                            if (j < limit)
                                continue;
                        } else
                            goto selected;
                        break;
                    }
                }
            search_done:
                if (active) {
                    padAddr costRecord;
                    int total;
                    costRecord.capability = port->capabilities;
                    costRecord.word = offset + costRecord.word;
                    total = _padTotalCurr + costRecord.capability->activationCost;
                    if (total < 61)
                        _padTotalCurr = total;
                    else {
                        goto deny;
                    selected:
                        active = 1;
                        goto search_done;
                    deny:
                        active = 0;
                    }
                    if (active) {
                        map = port->actuatorMap;
                        data = port->actuatorEnabled;
                        j = 0;
                        if (limit)
                            do {
                                int same = *map == i;
                                map++;
                                if (same)
                                    *data = one;
                                j++;
                                data++;
                            } while (j < limit);
                    }
                }
                count = port->actuatorCount;
                asm("" : "=r"(i) : "0"(i), "r"(count));
                i++;
                offset += 5;
            } while (i < count);
        }
    } else {
        if (((unsigned)(port->currentId - 4) < 2 || port->currentId == 7) &&
            !port->currentExtendedId && port->payload_28_len >= 2) {
            if ((port->payload_28[0] & 192) == 64 && (port->payload_28[1] & 1) &&
                _padTotalCurr + 10 < 61) {
                port->actuatorEnabled[1] = 1;
                port->actuatorEnabled[0] = 1;
                _padTotalCurr += 10;
            }
        } else {
            asm("" ::: "memory");
            if (port->currentId == 3)
                port->actuatorEnabled[0] = 1;
            else if (!port->currentExtendedId) {
                register int value = 1;
                register int k asm("$3") = 5;
                /* Byte cursor over the object, offset by the flag index. */
                register padAddr cursor;
                cursor.obj = port;
                cursor.word += 5;
                do {
                    cursor.bytes[OFFSETOF(padPort, actuatorEnabled)] = value;
                    k--;
                    cursor.bytes--;
                } while (k >= 0);
            }
        }
    }
}

// cc: gcc-2.7.2-psx
int func_8006AFF0(padPort *entry) {
    padPort *candidate;
    int index;
    int value;

    index = 0;
    value = 0x10;
    candidate = D_8009B3A0;
    for (; index < 2; index++) {
        if (entry == candidate) {
            return value;
        }
        value += 0x10;
        candidate += 1;
    }

    return 0xFF;
}

// cc: gcc-2.7.2-psx
padPort *func_8006B028(int value) {
    padPort *entry = D_8009B3A0;

    if ((value & 0xF0) != 0) {
        entry += 1;
    }
    return entry;
}

// cc: gcc-2.7.2-psx
int func_8006B080(padPort *obj) {
    register int compare asm("$2");
    int state;

    compare = 0xF3;
    if (obj->response_3c[0] == compare) {
        compare = obj->currentId;
        if (compare == 0) {
            goto emit_zero;
        }
    }

    state = obj->sequenceStep;
    compare = 1;
    if (state != compare) {
    compare = state < 2;
    if (compare != 0) {
    if (state == 0) {
        return 0;
    }
    goto dispatch;

    }
high_state:
    compare = 0xFE;
    if (state == compare) {
        goto emit_zero;
    }
    compare = 0xFF;
    if (state == compare) {
        return 0;
    }

    }
    else
    {
emit_one:
    asm volatile("" : : "r"(compare));
    _padCmdParaMode(obj, 1);
    return 0;

emit_zero:
    asm volatile("" : : "r"(compare));
    _padCmdParaMode(obj, 0);
    return 0;

    }
dispatch:
    if (obj->fn_14 != 0) {
        obj->fn_14(obj);
    } else {
        _padSendAtLoadInfo(obj);
    }

done:
    return 0;
}

// cc: gcc-2.7.2-psx
void func_8006B154(padPort *port) {
    int old = port->currentId;
    int i;
    int mode = port->response_3c[0] >> 4;
    port->currentId = mode;
    if (mode == 15)
        port->currentId = old;
    else {
        port->output_30[0] = 0;
        port->output_30[1] = port->response_3c[0];
        for (i = 2; i < port->response_index; i++)
            port->output_30[i] = port->response_3c[i];
    }
    if ((port->response_3c[1] == 0 && (port->sequenceStep != 1 || port->fn_14 != 0) &&
        port->pad_50[0] == 0) ||
        (!func_8006B494(port) && !port->saved_command && !port->retryCount &&
        port->currentId != old))
        _padFuncClrInfo(port);
    port->retryCount = 0;
    if ((u8)(port->sequenceStep - 2) < 252 && port->response_3c[0] != 0xf3)
        _padFuncClrInfo(port);
    {
        register int state = port->sequenceStep;
        register int one;
        register int value asm("$2");
        if (state != 0 && state != 255 && !port->command)
            return;
        one = 1;
        if (state != one) {
        if (state < 2) {
            value = 254;
            asm("" : : "r"(value));
            if (state == 0)
                goto idle;
            goto advance;
        }
        value = 254;
        if (state == value)
            goto terminal;
        if (state == 255)
            return;
        goto advance;
    idle:
        if (!port->currentId)
            return;
        value = port->sequenceStep;
        port->communicationState = one;
        value++;
        port->sequenceStep = value;
        return;
        }
    initial:
        value = port->sequenceStep;
        port->infoRecordIndex = 0;
    increment:
        value++;
        port->sequenceStep = value;
        return;
    terminal:
        value = 255;
        port->sequenceStep = value;
        return;
    advance:
        if (port->fn_18)
            value = port->fn_18(port);
        else
            value = _padRecvAtLoadInfo(port);
        port->sequenceStep += value;
    }
}

// cc: gcc-2.7.2-psx
int func_8006B494(padPort *obj) {
    int value;
    int field;

    if (obj->currentExtendedId != 0) {
        value = 0xFF;
        field = obj->sequenceStep;
        if (field == value) {
            goto ret_zero;
        }
    }

    return 1;

ret_zero:
    return 0;
}

// cc: GCC 2.7.
extern void setRC2wait(int ticks)
{
    _waitTime  = ticks;
    _startTime = T2_VALUE;
}
