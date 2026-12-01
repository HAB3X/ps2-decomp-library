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

// cc: gcc-2.8.1-psx
int PadChkMtap(int port) {
    if (_padModeMtap) {
        return _padInfoDir[port >> 4].unknownE5[3] == 8;
    }
    return 0;
}

// cc: gcc-2.8.1-psx
int PadChkVsync(void) { return _padChkVsync(); }

// cc: maspsx
int PadEnableCom(int portMask) {
    int currentMask;
    register int timerValue asm("$2");
    register int *timer1 asm("$18");
    int *timer2;
    currentMask = (g_MemCardPort2Present << 1)
        | (g_MemCardPort1Present == 0);
    if (currentMask != portMask) {
        g_MemCardServiceReady = 0;

        if (portMask & 1) {
            timer1 = &g_PadPortIdleFrames[0];
            timerValue = *timer1;
            g_MemCardPort1Present = 0;
            if (timerValue >= 150) {
                g_MemCardObjResetFn(g_MemCardObjArray);
            }
            *timer1 = 0;
        } else {
            g_MemCardPort1Present = 1;
        }

        if (portMask & 2) {
            timer2 = &g_PadPortIdleFrames[1];
            timerValue = *timer2;
            g_MemCardPort2Present = 1;
            if (timerValue >= 150) {
                g_MemCardObjResetFn(g_MemCardObjArray + 1);
            }
            *timer2 = 0;
        } else {
            g_MemCardPort2Present = 0;
        }

        g_MemCardServiceReady = 1;
    }
    return currentMask;
}

// cc: gcc-2.8.1-psx
int PadGetState(int port) {
    PadCommand *p = _padFuncPort2Info(port);
    if ((*(u32 *)((u8 *)p + 0x34) & 0xffff0000) ||
        ((p != *(PadCommand **)((u8 *)p + 0x10) && *((u8 *)p + 0x38)) ||
         **(u8 **)((u8 *)p + 0x30))) {
        switch (p->unknown49[0]) {
        case 2: return 1;
        case 3: return 1;
        case 6: return 4;
        }
    }
    return p->unknown49[0];
}

// cc: gcc-2.8.1-psx
int PadInfoAct(int port, int index, int request) {
    PadCommand *p = _padFuncPort2Info(port);
    PadActuatorInfo *a;
    if (index < 0) return p->actuator_count;
    if (index < p->actuator_count) {
        a = &p->actuator_info[index];
        switch (request) {
        case 1: return a->data[0];
        case 2: return a->data[1];
        case 3: return a->data[2];
        case 4: return a->data[3];
        case 5: return a->data[4];
        }
    }
    return 0;
}

// cc: gcc-2.8.1-psx
int PadInfoComb(int port, int index, int entry) {
    PadCommand *p = _padFuncPort2Info(port);
    PadComb *comb;
    if (index < 0)
        return p->unknownEA[0];
    if (index < p->unknownEA[0]) {
        comb = &((PadComb **)((u8 *)p + 8))[0][index];
        if (entry < 0)
            return comb->count;
        if (entry < comb->count)
            return comb->items[entry];
        return 0;
    } else {
        return 0;
    }
}

// cc: gcc-2.8.1-psx
int PadInfoMode(int port, int mode, int index) {
    PadCommand *p = _padFuncPort2Info(port);
    switch (mode) {
    case 1: return *((u8 *)p + 0xe8);
    case 2: return *(u16 *)((u8 *)p + 0xe6);
    case 3: return p->mode_index;
    case 4:
        if (index < 0) return p->mode_count;
        if (index < p->mode_count) return (*(u16 **)p)[index];
        else return 0;
    case 100: return *(int *)((u8 *)p + 0x4c);
    default: return 0;
    }
}

// cc: maspsx
int PadInitDirect(u8 *output0, u8 *output1) {
    u8 *savedOutput0 = output0;
    u8 *savedOutput1 = output1;
    register CardObj *obj asm("$16");
    u8 *table3c;
    u8 *table40;
    int i;
    int fill;
    register u8 **field40 asm("$4");
    u8 *cursor;
    void (*swapCommand)(CardObj *);
    CardObj *clearObj;
    int count;

    g_MemCardServiceReady = 0;
    g_MemCardCommandByte = 0;
    _padInitDirSeq();

    obj = &g_MemCardObjs[0];
    g_PadDmaCompleteFn = MemCard_DmaCompleteCallback;
    g_MemCardObjResetFn = CardObj_ResetFields;
    g_MemCardObjReadPayloadByteFn = CardObj_ReadPayloadByte;
    g_PadPortActuatorMapFn = LIBPAD_PADPORTD_text_388;
    g_CardGetChannelIdFn = CardObj_GetChannelId;
    g_MemCardObjLookupFn = CardObj_LookupByChannelId;
    swapCommand = CardObj_SwapByteField;
    asm volatile("" : "=r"(clearObj) : "0"(obj));
    g_MemCardObjArray = obj;
    g_CardSwapByteFieldFn = swapCommand;

    bzero(clearObj, sizeof(CardObj) * 2);
    i = 0;
    fill = 0xFF;
    field40 = &obj->statusBuffer;
    table40 = g_MemCardObjStatusBuffers;
    table3c = g_MemCardObjResponseBuffers;
    cursor = (u8 *)&obj[0].output_30;
    *(u8 **)cursor = savedOutput0;
    cursor = (u8 *)&obj[1].output_30;
    *(u8 **)cursor = savedOutput1;
    do {
        CARD_OBJ_FROM_STATUS_BUFFER(field40)->subPorts = 0;
        CARD_OBJ_FROM_STATUS_BUFFER(field40)->ownerPort = obj;
        CARD_OBJ_FROM_STATUS_BUFFER(field40)->output_30[0] = fill;
        CARD_OBJ_FROM_STATUS_BUFFER(field40)->output_30[1] = 0;
        CARD_OBJ_FROM_STATUS_BUFFER(field40)->response_3c = table3c;
        *field40 = table40;
        cursor = obj->actuatorMap;
        count = 5;
        do {
            *cursor = fill;
            count--;
            cursor++;
        } while (count >= 0);
        table40 += 0x23;
        table3c += 0x23;
        i++;
        field40 = &CARD_OBJ_FROM_STATUS_BUFFER(field40)[1].statusBuffer;
        obj++;
    } while (i < 2);

    _padSetVsyncParam();
    g_MemCardServiceReady = 1;
    return 1;
}

// cc: gcc-2.8.1-psx
void PadSetAct(int port, u8 *data, int size) {
    _padSetAct(_padFuncPort2Info(port), data, size);
}

// cc: gcc-2.8.1-psx
int PadSetActAlign(int port, u8 *data) {
    return _padSetActAlign(_padFuncPort2Info(port), data);
}

// cc: gcc-2.8.1-psx
int PadSetMainMode(int port, int mode, int lock) {
    return _padSetMainMode(_padFuncPort2Info(port), mode, lock);
}

// cc: gcc-2.8.1-psx
void PadStartCom(void) { _padStartCom(); }

// cc: gcc-2.8.1-psx
void PadStopCom(void) { _padStopCom(); }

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

// cc: maspsx
void _dirFailAuto(CardObj *port) {
    port->frameCounter++;
    switch (port->sequenceStep) {
    case 0:
        break;
    case 1:
        if (port->retryCount < 2)
            port->retryCount++;
        else {
            port->communicationState = 2;
            port->sequenceStep = 255;
        }
        return;
    default:
        if (port->retryCount < 4) {
            port->retryCount++;
            return;
        }
        if (port->communicationState)
            g_MemCardObjResetFn(port);
    }
    if (*port->response_3c != 0xf3) {
        port->output_30[0] = 255;
        port->output_30[1] = 0;
        port->currentId = 0;
    }
}

// cc: maspsx
int _padChkVsync(void) {
    int old = g_MemCardCallbackPending;

    g_MemCardCallbackPending = 0;
    return old;
}

// cc: maspsx
void _padCmdParaMode(CardObj *obj, unsigned char value) {
    obj->command = 0x43;
    obj->payload_2c = (unsigned char *)obj + 0x24;
    obj->pad_24[0] = value;
    obj->payload_2c_len = 1;
}

// cc: maspsx
int _padGetActSize(CardObj *arg0) {
    int first;
    int second;
    int responseBytes;
    int base;
    int raw_first;
    int raw_second;

    raw_first = arg0->modeCount;
    raw_second = arg0->actuatorCount;
    base = arg0->combinationStorageBytes;

    first = raw_first + 1;
    first >>= 1;
    first <<= 2;

    responseBytes = (raw_second << 2) + raw_second;
    second = (responseBytes + 3) & 0xFFC;
    second += 4;

    first += second;
    return first + base;
}

// cc: maspsx
void _padInitDirSeq(void) {
    void (*response_handler)(CardObj *);

    g_MemCardStateDispatchFn = LIBPAD_PADSEQD_text_34;
    g_MemCardIsTransferActiveFn = CardObj_IsTransferActive;
    response_handler = LIBPAD_PADSEQD_text_108;
    g_MemCardResponseHandler = response_handler;
}

// cc: maspsx
int _padInitSioMode(CardObj *port) {
    register MemCardSioRegisters *sio = D_8009B250;
    sio->control = 64;
    sio->control = 0;
    sio->mode = 13;
    sio->baud = 136;
    setRC2wait(port->currentId == 8 ? 80 : 145);
    {
        int index = g_PadActivePortIndex;
        {
            register MemCardSioRegisters *regs = D_8009B250;
            register int control = 0x1003;
            if (index)
                control = 0x3003;
            regs->control = control;
        }
        {
            register int *address asm("$1") = g_MemCardChannelCounts + index;
            register int remaining asm("$2") = *address;
            if (remaining >= 0) {
                if (remaining > 0) {
                    register int *counts = g_MemCardChannelCounts;
                    do {
                        CardObjAddress count;
                        count.count = counts;
                        count.word = (g_PadActivePortIndex * 4) + count.word;
                        (*count.count)--;
                        g_MemCardResponseHandler(port->subPorts + *count.count);
                    } while (counts[g_PadActivePortIndex] > 0);
                }
                {
                    register int index = g_PadActivePortIndex;
                    register int *table asm("$3");
                    register int *count;
                    table = g_MemCardChannelCounts;
                    count = &table[index];
                    if (*count == 0) {
                        register int value asm("$3") = -1;
                        register CardObj *arg asm("$4") = port;
                        void (*callback)(CardObj *);
                        asm("" : : "r"(arg));
                        callback = g_MemCardResponseHandler;
                        *count = value;
                        callback(arg);
                        g_CardSwapByteFieldFn(port);
                    }
                }
            }
        }
    }
    sio = D_8009B250;
    if (sio->status & 0x200) {
        {
            register int control = sio->control;
            sio->control = control | 16;
        }
        if (sio->status & 0x200) {
            sio->data = 1;
            MemCard_WaitStatusBit2();
            (void)D_8009B250->data;
            return 0;
        }
        D_8009B24C->status = ~128;
    }
    if (port->pad_50[0] && port->command)
        return 0;
    *port->response_3c = 0;
    return 1;
}

// cc: maspsx
int _padLoadActInfo(CardObj *obj, unsigned char *buffer) {
    int cursor;
    int result;
    int state;
    register int (*processFn)(CardObj *);
    int rowCount;
    int columnCount;

    if (buffer == 0) {
        goto return_zero;
    }
    if (obj->capabilities != 0) {
        return 0;
    }
    if (g_MemCardIsTransferActiveFn() != 0) {

return_zero:
    return 0;

    }
initialize:
    result = 1;
    asm volatile("" : "=r"(result) : "0"(result));
    state = 4;
    cursor = ((int)buffer + 3) >> 2;
    obj->communicationState = state;
    state = 1;
    obj->sequenceStep = state;
    obj->fn_14 = (void (*)(void *))CardObj_EmitReadTransferCommand;
    asm volatile("" ::: "memory");
    rowCount = obj->modeCount;
        processFn = LIBPAD_PADCMD_text_3A0;
    obj->fn_18 = processFn;
    asm volatile("" ::: "memory");
    columnCount = obj->actuatorCount;
    asm volatile("" : "=r"(rowCount), "=r"(columnCount), "=r"(result) : "0"(rowCount), "1"(columnCount), "2"(result));

    cursor <<= 2;
    obj->modeTable = (u16 *)cursor;
    obj->infoRecordIndex = 0;
    asm volatile("" ::: "memory");
    cursor += ((rowCount + 1) >> 1) * 4;
    obj->capabilities = (PadCapabilityRecord *)cursor;
    cursor += (columnCount * 5 + 3) & 0xFFC;
    obj->combinations = (PadCombinationRecord *)cursor;
    return result;
}

// cc: maspsx
int _padRecvAtLoadInfo(CardObj *obj) {
    unsigned int chunk;
    register unsigned int next asm("$2");
    unsigned int responseValue;
    switch (obj->sequenceStep) {
    case 2:
        obj->modeCount = CARD_RESPONSE(obj)[3];
        obj->currentModeIndex = CARD_RESPONSE(obj)[4];
        obj->currentExtendedId = 0;
        obj->actuatorCount = CARD_RESPONSE(obj)[5];
        obj->combinationCount = CARD_RESPONSE(obj)[6];
        obj->combinationStorageBytes = 0;
        break;

    case 3:
        responseValue = obj->response_3c[4];
        next = obj->response_3c[5];
        obj->infoRecordIndex = 0;
        obj->currentExtendedId = (responseValue << 8) + next;
        break;

    case 4:
        chunk = obj->combinationStorageBytes;
        next = obj->infoRecordIndex;
        responseValue = obj->response_3c[4];
        next++;
        obj->infoRecordIndex = next;
        chunk += 8;
        chunk += (responseValue + 3) & 0x1FC;
        obj->combinationStorageBytes = chunk;
        if ((next & 0xFF) < obj->combinationCount) {
return_zero:
            return 0;
        }

        if (_padGetActSize(obj) >= 0x81) {
            obj->sequenceStep = 0xFE;
            obj->communicationState = 2;
            goto return_zero;
        }

        obj->sequenceStep = 0xFF;
        _padLoadActInfo(obj, (unsigned char *)obj + 0x63);
        obj->sequenceStep = 2;
        goto return_zero;
    }

    return 1;
}

// cc: maspsx
void _padSendAtLoadInfo(CardObj *arg0)
{
    int state = arg0->sequenceStep;

    switch (state) {
    case 2:
        CardObj_EmitCommand45(arg0);
        break;
    case 3:
        CardObj_EmitCommand4C(arg0, arg0->currentModeIndex);
        break;
    case 4:
        CardObj_EmitCommand47(arg0, arg0->infoRecordIndex);
        break;
    }
}

// cc: maspsx
void _padSetAct(CardObj *arg0, u8 *arg1, int arg2)
{
    arg0->payload_28 = arg1;
    arg0->payload_28_len = arg2;
}

// cc: maspsx
int _padSetActAlign(CardObj *obj, u8 *command) {
    int result;
    int active;

    result = g_MemCardIsTransferActiveFn(obj);
    if (result != 0) {
        return 0;
    } else {
        active = 1;
        obj->sequenceStep = active;
        obj->fn_14 = (void (*)(void *))CardObj_EmitCommand4D;
        obj->requestedActuatorMap = command;
        obj->fn_18 = Render_CheckParticleBounds;
        result = 1;
    }
    return result;
}

// cc: maspsx
void _padSetCmd(CardObj *arg0, unsigned char arg1, u8 *arg2, unsigned char arg3)
{
    arg0->command = arg1;
    arg0->payload_2c = arg2;
    arg0->payload_2c_len = arg3;
}

// cc: maspsx
int _padSetMainMode(CardObj *obj, int byte1, int byte2) {
    register int compareByte asm("$19");
    register int flag asm("$3");
    register int result;

    compareByte = byte1;
    result = g_MemCardIsTransferActiveFn(obj);
    if (result != 0) {
        return 0;
    }

    result = 1;
    asm("" : "=r"(result) : "0"(result));
    flag = 1;
    obj->sequenceStep = flag;
    obj->fn_14 = (void (*)(void *))CardObj_EmitReadIdCommand;
    obj->fn_18 = CardObj_CheckAbortOrDispatch;
    obj->requestedModeIndex = byte1;
    obj->requestedModeLock = byte2;
    flag = (compareByte & 0xFF) ^ obj->currentModeIndex;
    flag = (unsigned int)flag < 1;
    obj->modeAlreadySelected = flag;
    return result;
}

// cc: maspsx
void _padSetVsyncParam(void) {
    void **table;

    table = g_PadVsyncIntQueueNode.handlers;
    asm volatile("" : "=r"(table) : "0"(table));
    table[0] = MemCard_TimerCallback;
    table[1] = MemCard_TimerReadyCallback;
    table[-1] = 0;
    table[2] = 0;
}

// cc: maspsx
s32 _padSioRW(CardObj *inObj, s32 inByte) {
    register CardObj *port = inObj;
    register s32 outgoing = inByte;
    u8 received;
    register s32 deviceId;
    register u32 baud;
    s32 replyByte;
    register s32 result asm("$2");

    if (outgoing < 0) {
        received = D_8009B250->data;
        port->response_index = 0xFF;
        port->payload_index = 1;
        *port->statusBuffer = ~outgoing;
        replyByte = received;
        if (!(D_8009B250->status & 1)) {
            do {

            } while (!(D_8009B250->status & 1));
        }
        do {

        } while (chkRC2wait() == 0);
        result = ~outgoing;
        D_8009B250->data = result;
        result = replyByte;
        return result;
    }
    {
        register int expected;
        {
            register u8 *response = port->response_3c;
            deviceId = *response;
        }
        expected = 8;
        baud = 0x88;
        if ((deviceId >> 4) == expected) {
            if ((u8)port->response_index >= 9U) {
                baud = 0x22;
            }
        }
    }
    {
        register MemCardSioRegisters *registers = D_8009B250;
        register u32 timer = *(volatile u16 *)0x1F801120;
        register u32 ready = registers->status;
        register MemCardSioRegisters *cursor;
        g_TimerTimeoutLimit = 0x1AE;
        g_TimerTimeoutStart = timer;
        if (!(ready & 2)) {
            cursor = registers;
            do {
            } while (!(cursor->status & 2));
        } else
            cursor = registers;
    }
    {
        register MemCardSioRegisters *sio = D_8009B250;
        register MemCardInterruptRegisters *irq = D_8009B24C;
        received = sio->data;
        replyByte = received;
        sio->baud = baud;
        if (!(irq->status & 0x80)) {
            do {
                if (chkRC2wait() != 0) {
                    result = -20;
                    return result;
                }
            } while ((D_8009B24C->status & 0x80) == 0);
        }
        D_8009B250->data = (u8)outgoing;
        port->payload_index += 1;
        port->response_3c[port->response_index] = replyByte;
        result = port->response_index;
        result++;
        port->response_index = result;
        result = replyByte;
    }
done:
    return result;
}

// cc: maspsx
void _padStartCom(void) {
    g_MemCardServiceReady = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &g_PadVsyncIntQueueNode);
    SysEnqIntRP(2, &g_PadVsyncIntQueueNode);
    D_8009B24C->status = -2;
    D_8009B24C->mask |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    g_MemCardObjResetFn(g_MemCardObjArray);
    g_MemCardObjResetFn(g_MemCardObjArray + 1);
    {
        register int *clear = g_PadPortIdleFrames;
        asm("" : "=r"(clear) : "0"(clear));
        clear[1] = 0;
        clear[0] = 0;
    }
    g_MemCardServiceReady = 1;
    return;
}

// cc: maspsx
void _padStopCom(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &g_PadVsyncIntQueueNode);
    ExitCriticalSection();
}

// cc: maspsx
int chkRC2wait(void) {
    register u32 current asm("$4");
    register u32 raw asm("$3");
    u32 base;
    u32 limit;

    raw = *(volatile u16 *)0x1F801120;
    base = g_TimerTimeoutStart;
    asm volatile("" : "=r"(raw) : "0"(raw));
    current = raw & 0xFFFF;
    if (current < base) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            current += *(volatile u16 *)0x1F801128;
        } else {
            current += 0x10000;
        }
    }

    if ((*(volatile u16 *)0x1F801124 & 0x200) != 0) {
        limit = g_TimerTimeoutLimit;
        return !((current - g_TimerTimeoutStart) < limit);
    } else {
        limit = g_TimerTimeoutLimit;
        return !(((current - g_TimerTimeoutStart) >> 3) < limit);
    }
}

// cc: maspsx
void setRC2wait(int limit) {
    int start = *(volatile u16 *)0x1F801120;
    g_TimerTimeoutLimit = limit;
    g_TimerTimeoutStart = start;
}
