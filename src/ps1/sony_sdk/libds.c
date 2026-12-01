/* libds: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
void CQ_add_result(u32 value, u8 command, u8 *payload) {
    int *cursor;
    u8 *payloadBase;

    cursor = &g_DsReadCallbackCursor;
    asm volatile("" : "=r"(cursor) : "0"(cursor));

    g_DsReadCallbackSlots[*cursor].value = value;
    g_DsReadCallbackSlots[*cursor].command = command;

    payloadBase = (u8 *)cursor - 123;
    rescpy((u8 *)((*cursor << 4) + (int)payloadBase), payload);

    (*cursor)++;
    if (*cursor >= 8) {
        *cursor = 0;
    }
}

// cc: maspsx
void CQ_clear_queue(void *arg0) {
    int i;
    char *ptr;
    char *bytes = arg0;
    int *words = arg0;

    words[0] = 0;
    i = 3;
    ptr = bytes + 3;
    bytes[4] = 0;
    for (; i >= 0; i--) {
        ptr[5] = 0;
        ptr--;
    }
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
}

// cc: maspsx
void CQ_delete_command(void) {
    int *state;
    int *initial;
    int *end;
    int *count;
    CdDsReadQueueEntry *entries;
    CdDsReadQueueEntry *entry;
    unsigned int active;
    int i;
    int index;
    unsigned char *ptr;

    initial = &g_CdDsReadQueueState;
    count = initial + 2;
    entries = (CdDsReadQueueEntry *)((char *)initial -
        PE1_OFFSETOF(CdDsReadQueueWindow, queue_state));
    {
        int index = initial[0];
        state = initial;
        active = g_CdDsReadQueue[index].active;
    }
    while (1) {
    if (*count <= 0) break;
    index = g_CdDsReadQueueState;
    i = 3;
    entry = (CdDsReadQueueEntry *)
        ((index * sizeof(CdDsReadQueueEntry)) + (int)entries);
    entry->active = 0;
    ptr = (unsigned char *)entry + 3;
    entry->command = 0;
    do {
        ptr[5] = 0;
        i--;
        ptr--;
    } while (i >= 0);
    entry->parameter = 0;
    entry->callback = 0;
    entry->count = 0;
    state[0]++;
    if (state[0] >= 8) state[0] = 0;
    state[2]--;
    if (g_CdDsReadQueue[state[0]].active == active) continue;
    break;
    }
    end = &g_CdDsReadIndex;
    state = end - 1;
    *end = *state;
}

// cc: maspsx
void CQ_error_flush(int event, u8 *data) {
    DsQueueCallback callbacks[8];
    register u8 *result = data;
    register int savedEvent asm("$22") = event;
    register int i;
    register int last;
    register int index;

    register u32 id;
    u32 previous;
    {
        DsQueueCallback *init;
        i = 0;
        init = callbacks;
        for (; i < 8; i++, init++) {
            init->id = 0;
            init->callback = 0;
            asm("" : : "m"(*init));
        }
    }
    {
        register DsQueueIndices *indices asm("$3") = (DsQueueIndices *)&g_CdDsReadQueueState;
        asm("" : "=r"(indices) : "0"(indices));
        previous = 0;
        last = -1;
        index = indices->start;
        i = 0;
        if (indices->count > 0)
            do {
                DsEventCallback callback;
                id = g_CdDsReadQueue[index].active;
                if (id != previous) {
                    CQ_add_result(id, savedEvent, result);
                    previous = id;
                }
                callback = g_CdDsReadQueue[index].callback;
                if (callback) {
                    {
                        register int sentinel asm("$7") = -1;
                        if (last == sentinel) {
                            last = 0;
                            callbacks[0].id = id;
                        } else if (callbacks[last].id != id) {
                            last++;
                            callbacks[last].id = id;
                        } else {
                            goto skipCallback;
                        }
                        callbacks[last].callback = callback;
                    skipCallback:;
                    }
                }
                index++;
                if (index >= 8)
                    index = 0;
                i++;
            } while (i < g_CdPendingReadCount);
    }
    g_CdPendingReadCount = 0;
    g_CdDsReadIndex = 0;
    g_CdDsReadQueueState = 0;
    {
        register int n;
        register int j;
        register CdDsReadQueueEntry *entry;
        n = 0;
        entry = g_CdDsReadQueue;
        for (; n < 8; n++, entry++) {
            asm("" : "=r"(entry) : "0"(entry));
            entry->active = 0;
            entry->command = 0;
            {
                register u8 *clear;
                j = 3;
                asm("" : : "r"(j));
                /* Reverse byte traversal retains the queue-entry base. */
                {
                    CdDsQueueEntryAddress at;
                    at.entry = entry;
                    at.word += 3;
                    clear = at.bytes;
                }
                for (; j >= 0; j--, clear--)
                    clear[PE1_OFFSETOF(CdDsReadQueueEntry, payload)] = 0;
            }
            entry->parameter = 0;
            entry->callback = 0;
            entry->count = 0;
            asm("" : : "m"(*entry));
        }
    }
    {
        i = 0;
        if (last >= 0) {
            DsQueueCallback *call = callbacks;
            do {
                register int eventArg asm("$4") = (u8)savedEvent;
                register u8 *dataArg asm("$5") = result;
                register DsEventCallback cb;
                asm("" : : "r"(eventArg), "r"(dataArg));
                cb = call->callback;
                call++;
                i++;
                cb(eventArg, dataArg);
            } while (i <= last);
        }
    }
}

// cc: maspsx
int CQ_execute(void) {
    int *current;
    CdDsQueueEntryAddress at;
    CdDsReadQueueEntry *entry;
    if (DS_system_status(0) != 1) {
        return 0;
    }

    current = &g_CdDsReadIndex;
    at.entry = QUEUE_FROM_CURRENT(current)->entries;
    at.word = *current * sizeof(CdDsReadQueueEntry) + at.word;
    entry = at.entry;

    if (entry->active != 0) {
        return DS_cw(entry->command, entry->parameter) != 0;
    }
    return 0;
}

// cc: maspsx
CdDsReadQueueEntry *CQ_last_queue(void) {
    volatile int *base;
    int count;
    int index;
    int delta;
    int scaled;
    int byte_offset;
    unsigned char *entry_base;

    base = &g_CdPendingReadCount;
    asm volatile("" : "=r"(base) : "0"(base));
    count = base[0];
    if (count >= 8) {
        return 0;
    }

    delta = ((volatile CdDsReadQueueWindow *)CD_DS_QUEUE_FROM_PENDING(base))->queue_state;
    index = delta + count;
    if (index >= 8) {
        index -= 8;
    }

    scaled = (index << 1) + index;
    byte_offset = scaled << 3;
    entry_base = (unsigned char *)CD_DS_QUEUE_FROM_PENDING(base)->entries;
    return (CdDsReadQueueEntry *)(byte_offset + (int)entry_base);
}

// cc: maspsx
int CQ_ready_system(int command, u8 *payload) {
    register int (*callbackFn)(u8, u8 *) asm("$2");
    register CdQueuedCmdSlot *slot;
    u8 *copy_destination;
    u8 command_byte;

    command_byte = command;
    if (command_byte == 5 && (payload[0] & 0x10)) {
        CQ_error_flush(5);
    }

    switch (command_byte) {
    case 1:
    case 5:
                slot = &g_CdQueuedCmdSlots[1];
                copy_destination = slot->payload;
        break;
    case 4:
        slot = &g_CdQueuedCmdSlots[2];
        copy_destination = slot->payload;
        break;
    default:
        callbackFn = (int (*)(u8, u8 *))g_DsReadCallbackState.ready;
        if (callbackFn != 0)
            return callbackFn(command_byte, payload);
        return 0;
    }

    slot->state = 1;
    slot->result = command_byte;
    rescpy(copy_destination, payload);

callback:
    callbackFn = (int (*)(u8, u8 *))g_DsReadCallbackState.ready;
    if (callbackFn != 0)
        return callbackFn(command_byte, payload);
    return 0;
}

// cc: maspsx
void CQ_sync_system(int inEvent, u8 *inResult) {
    register int event = inEvent;
    register u8 *result = inResult;
    register int *current;
    register CdDsReadQueueEntry *base asm("$19");
    register CdDsReadQueueEntry *entry;
    register int savedEvent asm("$20");
    current = &g_CdDsReadIndex;
    {
        int index = *current;
        asm("" : : "r"(index));
        base = QUEUE_FROM_CURRENT(current)->entries;
        asm("" : "=r"(base) : "0"(base));
        {
            int offset = index * sizeof(CdDsReadQueueEntry);
            CdDsQueueEntryAddress at;
            at.entry = base;
            at.word = offset + at.word;
            entry = at.entry;
        }
    }
    savedEvent = event;
    if (entry->active) {
        {
            register CdQueuedCmdSlot *slot = &g_CdQueuedCmdSlots[0];
            asm("" : "=r"(slot) : "0"(slot));
            slot->state = entry->active;
            slot->result = event;
            rescpy(slot->payload, result);
        }
        switch ((u8)savedEvent) {
        case 2: {
            register int indexValue = *current;
            register int next = indexValue + 1;
            register int valid = next < 8;
            int index = next;
            if (!valid)
                index = 0;
            if (base[index].active != entry->active) {
                CQ_add_result(entry->active, 2, result);
                {
                    register DslCB cb = entry->callback;
                    if (cb)
                        cb(2, result);
                }
                CQ_delete_command();
            } else {
                *current = next;
                if (!valid) {
                    *current = 0;
                }
            }
            break;
        }
        case 5: {
            int retries = entry->count;
            if (retries > 0 || retries == -1) {
                *current = ((CdDsReadQueueWindow *)base)->queue_state;
                if (entry->count != -1)
                    entry->count--;
            } else {
                CQ_add_result(entry->active, 5, result);
                {
                    register DslCB cb = entry->callback;
                    if (cb)
                        cb(5, result);
                }
                CQ_delete_command();
            }
            break;
        }
        }
    }
    if (g_DsReadCallbackState.sync)
        g_DsReadCallbackState.sync(savedEvent, result);
    {
        int ready = DS_system_status(0);
        if (ready == 1) {
            int *pending = &g_CdPendingReadCount;
            if (*pending > 0 && DS_system_status(0) == ready) {
                register int index = g_CdDsReadIndex;
                register CdDsReadQueueEntry *item;
                {
                    int offset = index * sizeof(CdDsReadQueueEntry);
                    register u8 *queue;
                    queue = (u8 *)pending -
                            PE1_OFFSETOF(CdDsReadQueueWindow, pending_count);
                    item = (CdDsReadQueueEntry *)(offset + queue);
                }
                if (item->active)
                    DS_cw(item->command, item->parameter);
            }
        }
    }
}

// cc: maspsx
void CQ_vsync_system(void) {
    int status;
    union {
        s32 *count;
        s32 address;
    } pending;
    s32 *workAddress;
    s32 work;
    unsigned int result;

    status = DS_system_status(0);
    if (status == 1) {
        pending.count = &g_CdPendingReadCount;
        if (*pending.count > 0) {
            result = DS_system_status(0);
            if (result == status) {
                workAddress = &g_CdDsReadIndex;
                work = *workAddress;
                result = work * 3;
                result <<= 3;
                work = pending.address - PE1_OFFSETOF(CdDsReadQueueWindow, pending_count);
                work = result + work;
                {
                    CdDsQueueEntryAddress at;
                    at.word = work;
                    if (at.entry->active != 0) {
                        DS_cw(at.entry->command,
                                          at.entry->parameter);
                    }
                }
            }
        }
    }
}

// cc: maspsx
int DS_cachefile(int directory) {
    IsoDirectoryRecord *cursor;
    int sector;
    int count;

    if (directory == g_DsCachedDirectory) return 1;
    if (ds_read(1, (g_DslDirectoryCache + directory)[-1].sector,
                g_DsFileSectorBuffer) != 1) {
        if (CD_debug > 0) puts(g_DsCacheFileDirNotFoundText);
        return -1;
    }
    if (CD_debug > 1) puts(g_DsCacheFileSearchingText);
    cursor = (IsoDirectoryRecord *)g_DsFileSectorBuffer;
    for (count = 0; cursor < (IsoDirectoryRecord *)&g_DsFileSectorBuffer[2048];) {
        if (cursor->recordLength == 0) break;
        memcpy(&sector, cursor->sectorLE, 4);
        DsIntToPos(sector, &g_DslFileCache[count].pos);
        memcpy(&g_DslFileCache[count].size, cursor->sizeLE, 4);
        switch (count) {
        case 0:
            memcpy(g_DslFileCache[0].name, g_DsDotName, 2);
            break;
        case 1:
            memcpy(g_DslFileCache[1].name, g_DsDotDotName, 3);
            break;
        default:
            memcpy(g_DslFileCache[count].name, cursor->name, cursor->nameLength);
            g_DslFileCache[count].name[cursor->nameLength] = 0;
        }
        if (CD_debug > 1)
            printf(g_DsCacheEntryFormat, g_DslFileCache[count].pos.minute,
                   g_DslFileCache[count].pos.second,
                   g_DslFileCache[count].pos.sector,
                   g_DslFileCache[count].size, g_DslFileCache[count].name);
        cursor = ISO_NEXT_DIRECTORY_RECORD(cursor);
        if (++count >= DSL_MAX_FILE) break;
    }
    g_DsCachedDirectory = directory;
    if (count < DSL_MAX_FILE) g_DslFileCache[count].name[0] = 0;
    if (CD_debug > 1) printf(g_DsCacheCountFormat, count);
    return 1;
}

// cc: maspsx
void DS_close(void) {
    g_DsReadSysEnabled.enabled = 0;
    CD_flush();
    g_CdSyncCallback = 0;
    g_CdReadyCallback = 0;
    VSyncCallbacks(0, 0);
}

// cc: maspsx
int DS_cw(u8 command, void *parameter) {
    register int *base;
    register int *prev;

    base = &g_CdRomCmdTimeout;
    asm volatile("" : "=r"(base) : "0"(base));
    if (base[0] > 0) {
        return 0;
    }
    if (base[-0x11] == 0) {
        prev = base - 0x11;
        return 0;
    }
    prev = base - 0x11;
    asm volatile("" : "=r"(prev) : "0"(prev));
    if (base[-9] != 1) {
        return 0;
    }
    prev[7] = 0x1F;
    base[-9] = 2;
    return LIBDS_DSSYS_1_text_368((prev[9] = 0xB, command), parameter);
}

// cc: maspsx
int DS_cw_system(int arg0, void *parameter) {
    volatile int *ptr;
    ptr = &g_CdRomCmdTimeout;
    if (*ptr > 0) {
        return 0;
    }
    asm volatile("" : "=r"(ptr) : "0"(ptr));
    {
        volatile CdRomCommandState *command =
            (volatile CdRomCommandState *)((char *)ptr -
                PE1_OFFSETOF(CdRomCommandState, read.readyResult));
        command->eventValue = 0x20;
    }
    return LIBDS_DSSYS_1_text_368(arg0, parameter);
}

// cc: maspsx
void DS_init(void) {
    CD_init();
    CD_initvol();

    g_DsReadyCallback = 0;
    g_DsSyncCallback = g_DsReadyCallback;
    g_DsPollCallback = 0;
    DS_reset_members();
    DsReadMode(0);

    g_CdSyncCallback = (CdlCB)LIBDS_DSSYS_1_text_7FC;
    g_CdReadyCallback = (CdlCB)LIBDS_DSSYS_1_text_E10;
    VSyncCallbacks(0, LIBDS_DSSYS_1_text_4A4);

    g_CdDsActive = 1;
    g_DsReadSysEnabled.enabled = 1;
}

// cc: maspsx
int DS_lastcom(void) {
    return g_CdLastCmd;
}

// cc: maspsx
int DS_lastmode(void) {
    return g_CdCmdMode;
}

// cc: maspsx
CdlLOC *DS_lastpos(void) {
    return &g_CdCurPosPtr;
}

// cc: maspsx
int DS_lastread(void) {
    return g_CdCmdParam;
}

// cc: maspsx
int DS_lastseek(void) {
    return g_CdRetryCount;
}

// cc: maspsx
int DS_newmedia(void) {
    u8 *cursor;
    u8 *end;
    char *name;
    int sector;
    int count;
    int read_status;
    IsoPathRecord *record;
    u8 *limit;
    char *sectors;
    char *names;

    read_status = ds_read(1, 16, g_DsFileSectorBuffer);
    if (read_status != 1) {
        if (CD_debug > 0) puts(g_DsNewMediaPvdReadErrorText);
        return 0;
    }
    if (strncmp(((IsoVolumePathTable *)g_DsFileSectorBuffer)->identifier,
                g_DsIso9660Magic, 5) != 0) {
        if (CD_debug > 0) puts(g_DsNewMediaPvdFormatErrorText);
        return 0;
    }
    end = ((IsoVolumePathTable *)g_DsFileSectorBuffer)->pathTableSectorLE;
    memcpy(&sector, end, 4);
    if (ds_read(1, sector, g_DsFileSectorBuffer) != read_status) {
        if (CD_debug > 0) printf(g_DsNewMediaPtReadErrorFormat, sector);
        return 0;
    }
    if (CD_debug > 1) puts(g_DsNewMediaSearchingDirText);
    cursor = g_DsFileSectorBuffer;
    end = cursor + 2048;
    count = 0;
    if (cursor < end) {
        sectors = (char *)&g_DslDirectoryCache[0].sector;
        names = sectors + 4;
        limit = end;
        while (1) {
            record = (IsoPathRecord *)cursor;
            if (record->nameLength == 0) break;
            memcpy(count * sizeof(DslDirectoryCacheEntry) + sectors,
                   record->sectorLE, 4);
            {
                DslNameAddress at;
                at.text = names;
                at.word = count * sizeof(DslDirectoryCacheEntry) + at.word;
                name = at.text;
            }
            g_DslDirectoryCache[count].parentDirectoryId =
                record->parentDirectoryLE[0];
            g_DslDirectoryCache[count].directoryId = count + 1;
            memcpy(name, record->name, record->nameLength);
            name[record->nameLength] = 0;
            cursor += record->nameLength + 8 + (record->nameLength & 1);
            if (CD_debug > 1)
                printf(g_DsDirectoryEntryFormat, g_DslDirectoryCache[count].sector,
                       g_DslDirectoryCache[count].directoryId,
                       g_DslDirectoryCache[count].parentDirectoryId, name);
            if (++count >= DSL_MAX_DIR) break;
            if (cursor < limit) continue;
            break;
        }
    }
finished:
    if (count < DSL_MAX_DIR) g_DslDirectoryCache[count].parentDirectoryId = 0;
    g_DsCachedDirectory = 0;
    if (CD_debug > 1) printf(g_DsDirectoryCountFormat, count);
    return 1;
}

// cc: maspsx
void DS_read_cbdata(void) {
    int *state = &g_CdReadProgress.destination;
    int query;
    query = -1;
    /* Keep the clock query independent of the sector decrement. */
    asm("" : "+r"(query));
    state[0] += state[-1] * 4;
    state[1]--;
    if (VSync(query) > state[5] + 1200) state[1] = -1;
    if (!state[1] || VSync(-1) > state[5] + 1200) {
        DsReadBreak();
        if (g_CdReadCompleteCallback)
            g_CdReadCompleteCallback(state[1] < 0 ? 5 : 2, (void *)state[3]);
    }
}

// cc: maspsx
void DS_read_cbready(int status, void *data, void *detail) {
    int savedStatus = status;
    int *state = &g_CdReadCurrentVsync;
    CD_READ_FIELD(state, currentVsync) = VSync(-1);
    if (CD_READ_FIELD(state, flags) & 1) {
        if (CD_READ_FIELD(state, remainingSectors) > 0) {
            DsGetSector2(CD_READ_FIELD(state, destination),
                          CD_READ_FIELD(state, sectorSize));
            CD_READ_FIELD(state, eventData) = (int)data;
        } else {
            DsReadBreak();
            if (g_CdReadCompleteCallback) {
                if (CD_READ_FIELD(state, remainingSectors) < 0) savedStatus = 5;
                g_CdReadCompleteCallback((u8)savedStatus, data);
            }
        }
    } else {
        if (CD_READ_FIELD(state, remainingSectors) > 0) {
            DsGetSector(CD_READ_FIELD(state, destination),
                         CD_READ_FIELD(state, sectorSize));
            CD_READ_FIELD(state, destination) +=
                CD_READ_FIELD(state, sectorSize) * 4;
            CD_READ_FIELD(state, remainingSectors)--;
        }
        if (VSync(-1) > CD_READ_FIELD(state, startVsync) + 1200)
            CD_READ_FIELD(state, remainingSectors) = -1;
        if (CD_READ_FIELD(state, remainingSectors) == 0 ||
            VSync(-1) > CD_READ_FIELD(state, startVsync) + 1200) {
            DsReadBreak();
            if (g_CdReadCompleteCallback) {
                savedStatus =
                    CD_READ_FIELD(state, remainingSectors) < 0 ? 5 : 2;
                g_CdReadCompleteCallback((u8)savedStatus, data);
            }
        }
    }
}

// cc: maspsx
void DS_read_cbsync(unsigned char arg0) {
    if (arg0 == 2) {
        DsStartReadySystem(DS_read_cbready, -1);
    }
}

// cc: maspsx
void DS_ready(u8 *result) {
    CD_ready(1, result);
}

// cc: maspsx
void DS_ready_callback(DsEventCallback callback) {
    g_DsReadyCallback = callback;
}

// cc: maspsx
void DS_reset_members(void) {
    CdRomSystemState *state;
    u_char *preSeek;
    CdRomCommandState *command;
    CdRomEventCommandState *eventState;
    u_char *cursor;
    int i;
    i = 3;
    state = &g_DsReadSysEnabled;
    /* Clear pendingMode and the first three reserved bytes backwards. */
    cursor = (u_char *)state + 8;
    state->enabled = 0;
    state->view.system.pendingCommand = 0;
    do {
        *cursor = 0;
        i--;
        cursor--;
    } while (i >= 0);

    preSeek = (u_char *)&g_CdRomEventCommandState.pendingParams;
    eventState = (CdRomEventCommandState *)(preSeek -
        PE1_OFFSETOF(CdRomEventCommandState, pendingParams));
    eventState->pendingParams = 0;
    i = 7;
    preSeek = eventState->eventResult + 7;
    do {
        *preSeek = 0;
        i--;
        preSeek--;
    } while (i >= 0);

    command = &g_CdSeekState;
    command->read.status = 2;
    command->read.command = 14;
    command->eventStatus = 0;
    command->eventValue = 0;
    command->read.sector = 21;
    command->read.lastCommand = 0;
    command->read.commandMode = 0;
    DsIntToPos(0, &command->read.currentPos);
    command->read.retryCount = 0;
    command->read.commandParam = 0;
    command->read.eventFlags.bit7 = 0;
    command->read.eventFlags.bit6 = 0;
    command->read.eventFlags.bit5 = 0;
    command->read.eventFlags.bit1 = 0;
    command->read.reserved18 = 0;
    command->read.discType = 1;
    command->read.syncResult = 0;
    command->retryAttempts = 0;
    command->read.readyResult = 0;
    command->reserved34 = 0;
}

// cc: maspsx
void DS_restart(void) {
    int enabled;
    enabled = 1;
    g_DsReadSysEnabled.enabled = enabled;
}

// cc: maspsx
int DS_searchdir(int parent, char *name) {
    int i;

    for (i = 0; i < DSL_MAX_DIR; i++) {
        if (!g_DslDirectoryCache[i].parentDirectoryId) {
            break;
        }
        if (g_DslDirectoryCache[i].parentDirectoryId != parent) {
            continue;
        }
        if (strcmp(name, g_DslDirectoryCache[i].name) == 0) {
            return i + 1;
        }
    }
    return -1;
}

// cc: maspsx
int DS_shell_open(void) {
    return g_CdDiscType;
}

// cc: maspsx
void DS_start_callback(DsEventCallback callback) {
    g_DsDispatchCallback = callback;
}

// cc: maspsx
int DS_status(void) {
    return g_CdSeekState.eventStatus;
}

// cc: maspsx
void DS_stop(void)
{
    CdRomSystemState *state;
    u32 kind;
    u32 cmp;

    state = &g_DsReadSysEnabled;
    state->enabled = 0;
    CD_flush();

    if (state->view.system.command.read.status == 2) {
        kind = state->view.system.command.read.command;
        cmp = 0xB;
        if (kind == cmp || ((cmp = 0x11), kind == cmp) || ((cmp = 0x10), kind == cmp)) {
            DsReadStatusBlock *slot;
            u32 value;

            slot = &g_DsReadStatusBlock;
            value = 1;
            slot->status = value;
            slot->command = 0xB;
        }
    }
}

// cc: maspsx
void DS_sync(u8 *result) {
    CD_sync(1, result);
}

// cc: maspsx
void DS_sync_callback(DsEventCallback callback) {
    g_DsSyncCallback = callback;
}

// cc: maspsx
int DS_system_active(void) {
    int scratch;
    int enabled;

    /* Keep $at live so the load uses $v0 as both base and destination. */
    enabled = g_DsReadSysEnabled.enabled;
    return enabled;
}

// cc: maspsx
u32 DS_system_status(u32 mode) {
    return ((u32 *)&g_DsReadStatusBlock)[mode];
}

// cc: maspsx
void DS_vsync_callback(DsCallback callback) {
    g_DsPollCallback = callback;
}

// cc: maspsx
void DsClose(void) {
    DS_close();
}

// cc: maspsx
int DsCommand(int inCommand, void *inParameter, DslCB inCallback,
                             int inCount) {
    register void *parameter = inParameter;
    register DslCB callback = inCallback;
    register int command = inCommand;
    register int count = inCount;
    unsigned previous;
    register unsigned serial;
    register unsigned result;
    register unsigned ticket;
    register CdDsReadQueueEntry *entry;
    asm(""
        : "=r"(parameter), "=r"(callback), "=r"(command)
        : "0"(parameter), "1"(callback), "2"(command));
    if (g_DsCommandHasParam[command & 255] && parameter) {

        if (g_CdPendingReadCount < 8) {
            previous = g_DsCommandSerial;
            serial = previous + 1;
            g_DsCommandSerial = serial;
            if (!serial) {
                serial = previous + 2;
                g_DsCommandSerial = serial;
            }
            ticket = serial;
            entry = CQ_last_queue();
            entry->active = ticket;
            entry->command = 2;
            asm("" : "=r"(parameter) : "0"(parameter));
            if (parameter) {
                parcpy(entry->payload, parameter);
                entry->parameter = parameter;
            } else {
                entry->parameter = 0;
            }
            entry->callback = 0;
            entry->count = 0;
            asm("" ::: "memory");
            g_CdPendingReadCount++;
            if (DS_system_status(0) == 1 && g_CdDsReadQueue[g_CdDsReadIndex].active == ticket)
                CQ_execute();
            result = ticket;
        } else
            result = 0;

        if (!result) {
            return 0;
        }
    }

    if (g_CdPendingReadCount < 8) {
        previous = g_DsCommandSerial;
        serial = previous + 1;
        g_DsCommandSerial = serial;
        if (!serial) {
            serial = previous + 2;
            g_DsCommandSerial = serial;
        }
        ticket = serial;
        entry = CQ_last_queue();
        entry->active = ticket;
        entry->command = command;
        if (parameter) {
            parcpy(entry->payload, parameter);
            entry->parameter = parameter;
        } else {
            entry->parameter = 0;
        }
        entry->callback = callback;
        entry->count = count;
        asm("" ::: "memory");
        g_CdPendingReadCount++;
        if (DS_system_status(0) == 1 && g_CdDsReadQueue[g_CdDsReadIndex].active == ticket)
            CQ_execute();
        result = ticket;
    } else
        result = 0;
    return result;
}

// cc: maspsx
int DsControl(unsigned char command, void *param, void *result) {
    int request;
    DslCB callback = 0;
    unsigned char status;
    request = DsCommand(command, param, callback, 0);
    if (!request) return 0;
    do {
        status = DsSync(request, result);
    } while (!status);
    return status == 2;
}

// cc: maspsx
int DsControlB(unsigned char command, void *param, void *result) {
    int request;
    DslCB callback = 0;
    unsigned char status;
    request = DsCommand(command, param, callback, 0);
    if (!request) return 0;
    do {
        status = DsSync(request, result);
    } while (!status);
    return status == 2;
}

// cc: maspsx
int DsControlF(u_char command, u_char *parameter) {
    return DsCommand(command, parameter, 0, 0);
}

// cc: maspsx
DsCallback DsDataCallback(DsCallback callback) {
    return DMACallback(3, callback);
}

// cc: maspsx
int DsDataSync(int mode) {
    return CD_datasync(mode);
}

// cc: maspsx
void DsEndReadySystem(void) {
    int *state;
    int particleType;
    void *zeroArg1;
    DslCB callback;
    state = &g_DsReadBusy;
    if (DS_ASYNC_READ_FIELD(state, active) == 1) {
        DsReadyCallback(DS_ASYNC_READ_FIELD(state, savedReadyCallback));
        DsStartCallback(DS_ASYNC_READ_FIELD(state, savedStartCallback));
        particleType = 9;
        zeroArg1 = 0;
        asm volatile("" : "+r"(particleType), "+r"(zeroArg1));
        callback = 0;
        DsCommand(particleType, zeroArg1, callback, -1);
    }
    DS_ASYNC_READ_FIELD(state, active) = 0;
}

// cc: maspsx
void DsFlush(void) {
    int i;
    register CdDsReadQueueEntry *p asm("$4");
    int j;
    unsigned char *q;

    DS_stop();

    i = 0;
    g_CdPendingReadCount = 0;
    g_CdDsReadIndex = 0;
    g_CdDsReadQueueState = 0;
    p = g_CdDsReadQueue;

    while (i < 8) {
        j = 3;
        q = (unsigned char *)p + 3;
        p->active = 0;
        p->command = 0;
        for (; j >= 0; j--, q--) {
            q[5] = 0;
        }
        p->parameter = 0;
        p->callback = 0;
        p->count = 0;
        p++;
        i++;
    }

    DsEndReadySystem();
    DS_restart();
}

// cc: maspsx
int DsGetDiskType(void) {
    CdlLOC pos;

    if (DS_system_status(0) == 2 && DS_system_status(1) == 16) {
        return 16;
    }
    while (DsSystemStatus() != 1) {
        if (DsSystemStatus() == 3) {
            return 1;
        }
    }
    if (ER_active()) {
        DsEndReadySystem();
    }
    DsIntToPos(16, &pos);
    g_DsDiskType = 0;
    if (!DsPacket(32, &pos, 27, (DslCB)GD_cbsync, 0)) {
        return 2;
    }
    while (!g_DsDiskType) {
    }
    return g_DsDiskType;
}

// cc: maspsx
int DsGetSector(void *address, int size) {
    return CD_getsector(address, size) == 0;
}

// cc: maspsx
int DsGetSector2(void *address, int size) {
    return CD_getsector2(address, size) == 0;
}

// cc: maspsx
int DsInit(void) {
    int i, j, k, offset;
    CdQueuedCmdSlot *state;
    DsCallbackRegistry *callbacks;
    if (DS_system_active()) return 0;
    i = 0;
    callbacks = &g_DsReadCallbackState;
    callbacks->sync = 0;
    callbacks->ready = 0;
    callbacks->start = 0;
    state = g_CdQueuedCmdSlots;
    state[2].state = 0;
    state[1].state = 0;
    state[0].state = 0;
    state[2].result = 0;
    state[1].result = 0;
    state[0].result = 0;
    for (; i < 8; ++i) {
        g_CdQueuedCmdSlots[0].payload[i] = 0;
        g_CdQueuedCmdSlots[1].payload[i] = 0;
        g_CdQueuedCmdSlots[2].payload[i] = 0;
    }
    for (j = 0; j < 8; ++j) CQ_clear_queue(&g_CdDsReadQueue[j]);
    g_CdDsReadIndex = 0;
    g_CdDsReadQueueState = 0;
    g_CdPendingReadCount = 0;
    for (k = 7, offset = 112; k >= 0; --k, offset -= 16)
        ((DsReadCallbackSlot *)((unsigned char *)g_DsReadCallbackSlots + offset))->value = 0;
    g_DsReadCallbackCursor = 0;
    DS_init();
    DS_sync_callback((DsEventCallback)CQ_sync_system);
    DS_ready_callback((DsEventCallback)CQ_ready_system);
    DS_start_callback((DsEventCallback)LIBDS_DSSYS_2_text_13CC);
    DS_vsync_callback(CQ_vsync_system);
    ER_clear();
    DsReadySystemMode(0);
    return 1;
}

// cc: maspsx
CdlLOC *DsIntToPos(int i, CdlLOC *p) {
    i += 150;
    p->sector = ENCODE_BCD(i % 75);
    p->second = ENCODE_BCD(i / 75 % 60);
    p->minute = ENCODE_BCD(i / 75 / 60);
    return p;
}

// cc: maspsx
int DsLastCom(void) {
    return DS_lastcom() & 0xFF;
}

// cc: maspsx
CdlLOC *DsLastPos(CdlLOC *dst) {
    if (dst != 0) {
        *dst = *DS_lastpos();
        return dst;
    }

    return DS_lastpos();
}

// cc: maspsx
int DsMix(CdlATV *volume) {
    CD_vol(volume);
    return 1;
}

// cc: maspsx
int DsPacket(int inMode, DslLOC *inPosition, int inCommand,
                              DslCB inCallback, int inCount) {
    DsPacketCommand commands[5];
    register CdlLOC *position = inPosition;
    register CdlLOC *callPosition asm("$4");
    register DslCB callback = inCallback;
    register int mode = inMode;
    register int command asm("$17") = inCommand;
    register unsigned count = inCount;
    register int n;
    register int i, total;
    register DsPacketCommand *ptr asm("$3"), *list, *item;
    register CdDsReadQueueEntry *entry;
    register DslCB *field asm("$18");
    register unsigned previous, next;
    register unsigned ticket asm("$21");
    register unsigned result;
    register unsigned char *payload;
    n = 0;
    ptr = commands;
    do {
        ptr->command = 0;
        ptr->parameter = 0;
        ptr->callback = 0;
        asm("" : "=r"(n) : "0"(n) : "memory");
        n++;
        ptr++;
    } while (n < 5);
    n = 2;
    callPosition = position;
    commands[0].command = 9;
    asm("" ::: "$3", "memory");
    next = 14;
    ptr = &commands[1];
    asm("" : "=r"(ptr) : "0"(ptr));
    commands[1].command = next;
    ptr->payload.minute = mode;
    ptr->parameter = &commands[1].payload;
    if (DsPosToInt(callPosition) < 0) {
        result = 0; return result;
    }
    commands[2].command = n;
    commands[2].payload = *position;
    commands[2].parameter = &commands[2].payload;
    n = 3;
    switch (command & 255) {
    case 21:
    case 22:

        item = commands;
        asm("" : "=r"(item) : "0"(item));
        list = item;
        item = &list[n];
        item->command = command;
        item->callback = callback;
        asm("" ::: "memory");
        total = n + 1;
        if (g_CdPendingReadCount + total >= 9) {
            result = 0; return result;
        }
        previous = g_DsCommandSerial;
        next = previous + 1;
        g_DsCommandSerial = next;
        ticket = next;
        if (!next) {
            next = previous + 2;
            g_DsCommandSerial = next;
            ticket = next;
        }
        i = 0;
        if (total > 0) {
            field = &list->callback;
            do {
                entry = CQ_last_queue();
                asm("" : "=r"(entry) : "0"(entry));
                if (!entry) {
                    result = 0; return result;
                }
                entry->active = ticket;
                entry->command = list->command;
                payload = entry->payload;
                if (field[-1]) {
                    parcpy(payload, &list->payload);
                    entry->parameter = payload;
                } else
                    entry->parameter = 0;
                entry->callback = *field;
                field += 4;
                entry->count = count;
                asm("" : "=r"(i), "=r"(list) : "0"(i), "1"(list) : "memory");
                next = g_CdPendingReadCount;
                asm("" : "=r"(next), "=r"(i) : "0"(next), "1"(i));
                i++;
                g_CdPendingReadCount = next + 1;
                list++;
            } while (i < total);
        }
        break;
    case 3:
    case 6:
    case 27:

        item = commands;
        asm("" : "=r"(item) : "0"(item));
        list = item;
        item = &list[n];
        item->command = command;
        item->callback = callback;
        asm("" ::: "memory");
        total = n + 1;
        if (g_CdPendingReadCount + total >= 9) {
            result = 0; return result;
        }
        previous = g_DsCommandSerial;
        next = previous + 1;
        g_DsCommandSerial = next;
        ticket = next;
        if (!next) {
            next = previous + 2;
            g_DsCommandSerial = next;
            ticket = next;
        }
        i = 0;
        if (total > 0) {
            field = &list->callback;
            do {
                entry = CQ_last_queue();
                asm("" : "=r"(entry) : "0"(entry));
                if (!entry) {
                    result = 0; return result;
                }
                entry->active = ticket;
                entry->command = list->command;
                payload = entry->payload;
                if (field[-1]) {
                    parcpy(payload, &list->payload);
                    entry->parameter = payload;
                } else
                    entry->parameter = 0;
                entry->callback = *field;
                field += 4;
                entry->count = count;
                asm("" : "=r"(i), "=r"(list) : "0"(i), "1"(list) : "memory");
                next = g_CdPendingReadCount;
                asm("" : "=r"(next), "=r"(i) : "0"(next), "1"(i));
                i++;
                g_CdPendingReadCount = next + 1;
                list++;
            } while (i < total);
        }
        break;
    default:
        goto failure;
    }
dispatch:
    if (DS_system_status(0) == 1 && g_CdDsReadQueue[g_CdDsReadIndex].active == ticket)
        CQ_execute();
    result = ticket;
    return result;
failure:
    result = 0;
done:
    return result;
}

// cc: maspsx
int DsPosToInt(CdlLOC *p) {
#define DECODE_BCD(x) (((x) >> 4) * 10 + ((x) & 0xF))
    u_char sector = p->sector;
    u_char second = p->second;
    u_char minute = p->minute;

    return (DECODE_BCD(minute) * 60 + DECODE_BCD(second)) * 75 +
           DECODE_BCD(sector) - 150;
}

// cc: maspsx
int DsQueueLen(void) {
    return g_CdPendingReadCount;
}

// cc: maspsx
int DsRead(CdlLOC *position, int sectors, void *destination, int incomingMode) {
    register int incoming asm("$7") = incomingMode;
    int mode;
    CdlLOC location;
    int *state;
    register int result asm("$2");
    /* Empty constraints preserve the retail saves and incoming a3 lifetime. */
    asm("" : "=r"(incoming) : "0"(incoming) : "$17", "$16");
    state = &g_CdReadInProgress;
    asm volatile("" : "=r"(state), "=r"(incoming) : "0"(state), "1"(incoming));
    mode = incoming;
    if (*state == 1 || ER_active()) {
        result = 0;
        return result;
    }
    READ_STATE(state, inProgress)->sectorSize = 512;
    READ_STATE(state, inProgress)->destination = (int)destination;
    READ_STATE(state, inProgress)->remainingSectors = sectors;
    /* GCC merges these calls after scheduling the two position copies. */
    if (!position) {
        location = *DsLastPos(0);
        mode |= 0x20;
        mode = DsPacket((u8)mode, &location, 6,
                                         (DslCB)DS_read_cbsync, -1);
    } else {
        location = *position;
        mode |= 0x20;
        mode = DsPacket((u8)mode, &location, 6,
                                         (DslCB)DS_read_cbsync, -1);
    }
    result = 0;
    if (!mode) return result;
    result = VSync(-1);
    state = &g_CdReadStartVsync;
    asm volatile("" : "=r"(state) : "0"(state));
    *state = result;
    if (READ_STATE(state, startVsync)->flags & 1)
        READ_STATE(state, startVsync)->dataCallback = DsDataCallback(DS_read_cbdata);
    READ_STATE(state, startVsync)->inProgress = 1;
    result = mode;
done:
    return result;
}

// cc: maspsx
int DsRead2(CdlLOC *pos, int mode) {
    DsCallback saved_data;
    DsEventCallback saved_sync;
    int ret;

    if (mode & 0x100) {
        {
            int one;
            int mask = mode & 0x20;

            if (mask) {
                g_DsStreamNoLocFlag = 0;
            } else {
                one = 1;
                g_DsStreamNoLocFlag = one;
            }
        }
        saved_data = DsDataCallback(data_ready_callback);
        saved_sync = DsReadyCallback(StCdInterrupt2);
        ret = DsPacket(mode & 0xFF, pos, 0x1B, 0, -1);
        if (ret == 0) {
            DsDataCallback(saved_data);
            DsReadyCallback(saved_sync);
            return 0;
        }
        return ret;
    }

    return DsPacket(mode & 0xFF, pos, 0x1B, 0, -1);
}

// cc: maspsx
void DsReadBreak(void) {
    int *readInProgress;
    int particleType;
    void *zeroArg1;
    DslCB callback;

    readInProgress = &g_CdReadInProgress;

    if (*readInProgress == 1) {
        DsFlush();
        ER_clear();
        if (((CdReadProgressState *)((char *)readInProgress -
            PE1_OFFSETOF(CdReadProgressState, inProgress)))->flags & 1) {
            DsDataCallback(((CdReadProgressState *)((char *)readInProgress -
            PE1_OFFSETOF(CdReadProgressState, inProgress)))->dataCallback);
        }
        DS_cw_system(1, 0);
        particleType = 9;
        zeroArg1 = 0;
        asm volatile("" : "+r"(particleType), "+r"(zeroArg1));
        callback = 0;
        DsCommand(particleType, zeroArg1, callback, -1);
    }

    g_CdReadInProgress = 0;
    asm volatile("" : : : "memory");
}

// cc: maspsx
CdReadCompleteCallback DsReadCallback(CdReadCompleteCallback callback) {
    CdReadCompleteCallback old;

    old = g_CdReadCompleteCallback;
    g_CdReadCompleteCallback = callback;
    return old;
}

// cc: maspsx
void DsReadMode(unsigned int mode) {
    if (mode < 2) {
        g_DsReadMode = mode;
    }
}

// cc: maspsx
int DsReadSync(void *argument) {
    int v0;
    int s0;
    int *state;

    v0 = VSync(-1);
    state = &g_CdReadStartVsync;
    
    if ((state[0] + 0x4B0) < v0) {
        DsReadBreak();
        s0 = -1;
    } else {
        s0 = state[-4];
    }

    DsReady(argument);
    return s0;
}

// cc: maspsx
int DsReady(u8 *destination) {
    CdQueuedCmdSlot *slot;
    u8 *copyDestination;
    int selector;

    slot = (CdQueuedCmdSlot *)destination;
    DS_ready(0);
    if (g_CdQueuedCmdSlots[2].state == 1) {
        selector = 4;
    } else {
        selector = g_CdQueuedCmdSlots[1].state == 1;
    }

    if (selector == 4) {
        copyDestination = (u8 *)slot;
        slot = &g_CdQueuedCmdSlots[2];
    } else if (selector == 1) {
        copyDestination = (u8 *)slot;
        slot = &g_CdQueuedCmdSlots[1];
    } else {
        return 0;
    }

    slot->state = 0;
    rescpy(copyDestination, slot->payload);
    return slot->result;
}

// cc: maspsx
DsEventCallback DsReadyCallback(DsEventCallback callback) {
    DsEventCallback *slot;
    DsEventCallback old;

    slot = &g_DsReadCallbackState.ready;
    old = *slot;
    *slot = callback;
    return old;
}

// cc: maspsx
DsCallback DsReadySystemMode(DsCallback callback) {
    DsCallback *slot;
    DsCallback old;

    slot = &g_DsReadySystemCallback;
    old = *slot;
    *slot = callback;
    return old;
}

// cc: maspsx
int DsReset(void) {
    int i, j, k, offset;
    CdQueuedCmdSlot *state;
    DsCallbackRegistry *callbacks;
    DS_stop();
    i = 0;
    callbacks = &g_DsReadCallbackState;
    callbacks->sync = 0;
    callbacks->ready = 0;
    callbacks->start = 0;
    state = g_CdQueuedCmdSlots;
    state[2].state = 0;
    state[1].state = 0;
    state[0].state = 0;
    state[2].result = 0;
    state[1].result = 0;
    state[0].result = 0;
    for (; i < 8; ++i) {
        g_CdQueuedCmdSlots[0].payload[i] = 0;
        g_CdQueuedCmdSlots[1].payload[i] = 0;
        g_CdQueuedCmdSlots[2].payload[i] = 0;
    }
    for (j = 0; j < 8; ++j) CQ_clear_queue(&g_CdDsReadQueue[j]);
    g_CdDsReadIndex = 0;
    g_CdDsReadQueueState = 0;
    g_CdPendingReadCount = 0;
    for (k = 7, offset = 112; k >= 0; --k, offset -= 16)
        *(int *)((unsigned char *)g_DsReadCallbackSlots + offset) = 0;
    g_DsReadCallbackCursor = 0;
    ER_clear();
    DsReadySystemMode(0);
    DS_restart();
    return 1;
}

// cc: maspsx
DslFILE *DsSearchFile(DslFILE *output, char *input_name) {
    register DslFILE *out asm("$22") = output;
    char *name = input_name;
    char component[32];
    signed char *path;
    int separator;
    char *cursor;
    int depth, directory;
    int not_found;
    register DslFILE *entry asm("$16");
    register int offset;
    char *base;
    register int zero asm("$0");
    register char *entry_name;
    /* $zero supplies the independent cache offset without a redundant move. */
        if (g_DsCachedDiskType < DsShellOpen()) {
        if (!DS_newmedia()) return 0;
        g_DsCachedDiskType = DsShellOpen();
    }
    if (*(signed char *)name != '\\') return 0;
    component[0] = 0;
    directory = 1;
    path = (signed char *)name;
    for (depth = 0; depth < 8; depth++) {
        separator = '\\';
        cursor = component;
        not_found = -1;
        if (*path != separator) {
            while (*path != '\\' && *path) *cursor++ = *path++;
        }
        if (!*path) break;
        path++;
        *cursor = 0;
        directory = DS_searchdir(directory, component);
        if (directory == not_found) { component[0] = 0; break; }
    }
    if (depth >= 8) {
        if (CD_debug > 0) printf(g_DsPathLevelErrorFormat, name, depth);
        return 0;
    }
    if (!*(signed char *)component) {
        if (CD_debug > 0) printf(g_DsDirNotFoundFormat, name);
        return 0;
    }
    *cursor = 0;
    if (!DS_cachefile(directory)) {
        if (CD_debug > 0) puts(g_DsSearchFileDiscErrorText);
        return 0;
    }
    if (CD_debug > 1) printf(g_DsSearchComponentFormat, component);
    depth = 0;
    base = g_DslFileCache[0].name;
    entry = (DslFILE *)(base - 8);
    entry_name = base;
    for (offset = zero; depth < DSL_MAX_FILE;
         entry++, entry_name += sizeof(DslFILE), depth++, offset += sizeof(DslFILE)) {
        if (!((signed char *)g_DslFileCache[0].name)[offset]) break;
        if (_cmp(entry_name, component)) {
            if (CD_debug > 1) printf(g_DsComponentFoundFormat, component);
            /* Copy the aligned 24-byte record in the retail four-word/two-word order. */
            {
                u32 word0 = ((u32 *)entry)[0];
                register u32 word1 = ((u32 *)entry)[1];
                register u32 word2 asm("$4") = ((u32 *)entry)[2];
                register u32 word3 asm("$5") = ((u32 *)entry)[3];
                ((u32 *)out)[0] = word0;
                ((u32 *)out)[1] = word1;
                ((u32 *)out)[2] = word2;
                ((u32 *)out)[3] = word3;
                word0 = ((u32 *)entry)[4];
                word1 = ((u32 *)entry)[5];
                ((u32 *)out)[4] = word0;
                ((u32 *)out)[5] = word1;
            }
            asm volatile("" : : "m"(*out));
            return entry;
        }
        asm volatile("" : : "r"(depth));
    }
    if (CD_debug > 0) printf(g_DsComponentNotFoundFormat, component);
    return 0;
}

// cc: maspsx
int DsSetDebug(int level) {
    int old = CD_debug;
    CD_debug = level;
    return old;
}

// cc: maspsx
int DsShellOpen(void) {
    return DS_shell_open();
}

// cc: maspsx
DsEventCallback DsStartCallback(DsEventCallback callback) {
    DsEventCallback *slot;
    DsEventCallback old;

    slot = &g_DsReadCallbackState.start;
    old = *slot;
    *slot = callback;
    return old;
}

// cc: maspsx
int DsStartReadySystem(DsAsyncReadCallback callback, int callbackArg) {
    int *state;
    int active;

    state = &g_DsReadBusy;
    active = 1;
    if (DS_ASYNC_READ_FIELD(state, active) == active) {
        return 0;
    }

    DS_ASYNC_READ_FIELD(state, nextSector) = -1;
    DS_ASYNC_READ_FIELD(state, lastDeliveredSector) = 0;
    DS_ASYNC_READ_FIELD(state, retryPending) = 0;
    DS_ASYNC_READ_FIELD(state, callback) = callback;
    DS_ASYNC_READ_FIELD(state, retriesRemaining) = callbackArg;
    DS_ASYNC_READ_FIELD(state, savedReadyCallback) = DsReadyCallback((DsEventCallback)ER_cbready);
    DS_ASYNC_READ_FIELD(state, savedStartCallback) = DsStartCallback(LIBDS_DSREADY_text_3D8);
    asm volatile("" : "+r"(active));
    DS_ASYNC_READ_FIELD(state, active) = active;
    return 1;
}

// cc: maspsx
int DsStatus(void) {
    return DS_status() & 0xFF;
}

// cc: maspsx
s32 DsSync(s32 inId, void *inResult) {
    register s32 id = inId;
    register void *result = inResult;
    register DsResult *selected asm("$16");
    register s32 cursor;
    register s32 scanned;
    register s32 searched;
    register s32 offset;
    register s32 status;
    register s32 entryIdOrOffset;
    register s32 forward;
    register s32 readiness;
    register s32 backward;

    if (id != 0) {
        DS_sync(0);
        forward = g_DsReadCallbackCursor;
        scanned = 0;
        entryIdOrOffset = forward * 0x10;
    scanForward:
        {
            DsSlotAddress at;
            at.slot = g_DsReadCallbackSlots;
            at.word += entryIdOrOffset;
            entryIdOrOffset = *at.words;
        }
        forward += 1;
        if (entryIdOrOffset != id) {
            if (forward >= 8) {
                forward = 0;
            }
            scanned += 1;
            if (scanned >= 8) {
                readiness = 0;
                {
                    DsSlotAddress at;
                    at.slot = g_DsReadCallbackSlots;
                    at.word += g_DsReadCallbackCursor * 0x10;
                    if (id < *at.words) {
                        goto completed;
                    }
                }
            } else {
                entryIdOrOffset = forward * 0x10;
                goto scanForward;
            }
        } else {
        completed:
            readiness = 7;
        }
        if (readiness != 7) {
            status = 0;
            return status;
        }
        {
            cursor = g_DsReadCallbackCursor;
            backward = cursor - 1;
            if (backward < 0) {
                backward = 7;
            }
            searched = 0;
            if (id != 0) {
                offset = backward * 0x10;
                while (1) {
                    DsSlotAddress at;
                    backward -= 1;
                    at.slot = g_DsReadCallbackSlots;
                    at.word += offset;
                    if (*at.words != id) {
                        if (backward < 0) {
                            backward = 7;
                        }
                        searched += 1;
                        offset = backward * 0x10;
                        if (searched >= 8) {
                            selected = 0;
                        } else {
                            continue;
                        }
                    } else {
                        goto publishResult;
                    }
                    break;
                }
            } else {
                DsSlotAddress at;
                offset = backward * 0x10;
                selected = 0;
                at.slot = g_DsReadCallbackSlots;
                at.word += offset;
                if (*at.words == 0) {

                } else {
                    goto publishResult;
                }
            }
            goto copyResult;
        }
    }
    cursor = g_DsReadCallbackCursor - 1;
    offset = cursor * 0x10;
    if (cursor < 0) {
        cursor = 7;
        asm("" : "=r"(cursor) : "0"(cursor));
        offset = cursor * 0x10;
    }
    selected = 0;
    {
    DsSlotAddress at;
    at.slot = g_DsReadCallbackSlots;
    at.word += offset;
    if (*at.words != 0) {
    publishResult:
        {
            register int *dst = g_DsSlotResultCopy.words;
            register int first asm("$2");
            register int second asm("$3");
            register int third asm("$4");
            asm("" : "=r"(dst) : "0"(dst) : "memory");
            {
                DsSlotAddress word0, word1, word2;
                word0.slot = g_DsReadCallbackSlots;
                word0.word += offset;
                first = *word0.words;
                word1.words = (int *)g_DsReadCallbackSlots + 1;
                word1.word += offset;
                second = *word1.words;
                word2.words = (int *)g_DsReadCallbackSlots + 2;
                word2.word += offset;
                third = *word2.words;
            }
            asm(""
                : "=r"(first), "=r"(second), "=r"(third)
                : "0"(first), "1"(second), "2"(third));
            dst[0] = first;
            dst[1] = second;
            dst[2] = third;
            {
                DsSlotAddress word3;
                word3.words = (int *)g_DsReadCallbackSlots + 3;
                word3.word += offset;
                dst[3] = *word3.words;
            }
        }
        asm("" ::: "$16", "memory");
        selected = &g_DsSlotResultCopy;
    }
    }
copyResult:
    if (selected != 0) {
        rescpy(result, selected->slot.payload);
        status = selected->slot.command;
    } else {
        status = 6;
    }
done:
    return status;
}

// cc: maspsx
DsEventCallback DsSyncCallback(DsEventCallback callback) {
    DsEventCallback *slot;
    DsEventCallback old;

    slot = &g_DsReadCallbackState.sync;
    old = *slot;
    *slot = callback;
    return old;
}

// cc: maspsx
int DsSystemStatus(void) {
    int status = DS_system_status(0);

    if (status == 1 && DsQueueLen() > 0) {
        status = 2;
    }

    return status;
}

// cc: maspsx
int ER_active(void) {
    return g_DsReadBusy;
}

// cc: maspsx
void ER_cbready(int inEvent, u8 *inResult) {
    u8 detail[12];
    register int event;
    register u8 *result = inResult;
    register DsAsyncReadState *state asm("$17");
    register int one;
    /* Order prologue saves. This temporary output is used only by the next
     * empty constraint, then replaced with the incoming event. */
    asm("" : "=r"(event));
    state = &g_DsAsyncReadState;
    asm("" : "=r"(state) : "0"(state), "r"(event));
    event = inEvent;
    if (state->nextSector == -1)
        state->nextSector = DsPosToInt(DS_lastpos());
    event = (u8)event;
    one = 1;
    if (event == one) {
        if (DS_lastmode() & 32) {
            {
                register DsCallback cb = DsDataCallback(0);
                register void *dest asm("$4") = detail;
                register int count asm("$5") = 3;
                asm("" : : "r"(dest), "r"(count));
                event = (int)cb;
                DsGetSector(dest, count);
            }
            DsDataCallback((DsCallback)event);
            event = DsPosToInt((CdlLOC *)detail);
            if (event != state->nextSector)
                goto retry;
            if (state->callback && state->lastDeliveredSector < event) {
                state->callback(1, result, detail);
                state->lastDeliveredSector = event;
            }
        } else {
            if (state->callback) {
                register int sector = state->nextSector;
                if (state->lastDeliveredSector < sector) {
                    state->callback(1, result, detail);
                    state->lastDeliveredSector = state->nextSector;
                }
            }
        }
        {
            register DsAsyncReadState *current = &g_DsAsyncReadState;
            current->nextSector++;
        }
    } else if (event == 4) {
        if (state->callback)
            state->callback(4, result, detail);
    } else {
        if (*result & 16) {
            if (state->reserved1C == one) {
                DsReadyCallback(0);
                return;
            }
            DsReadyCallback(state->savedReadyCallback);
            DsStartCallback(state->savedStartCallback);
            state->active = 0;
            if (state->callback)
                state->callback(event, result, detail);
            return;
        } else if (!DsQueueLen() && !(*result & 160)) {
        retry:
            state->retryPending = one;
        }
    }
    {
        register int *pending asm("$16") = &g_DsAsyncReadRetryPending;
        asm("" : "=r"(pending) : "0"(pending));
        if (*pending == 1) {
            if (ASYNC_FROM_RETRY(pending)->retriesRemaining > 0 ||
                ASYNC_FROM_RETRY(pending)->retriesRemaining == -1) {
                ER_retry();
                if (ASYNC_FROM_RETRY(pending)->retriesRemaining > 0)
                    --ASYNC_FROM_RETRY(pending)->retriesRemaining;
            } else {
                if (g_DsReadBusy == *pending) {
                    DsReadyCallback(g_DsAsyncReadSavedReadyCallback);
                    DsStartCallback(g_DsAsyncReadSavedStartCallback);
                    DsCommand(9, 0, 0, -1);
                }
                g_DsReadBusy = 0;
                if (ASYNC_FROM_RETRY(pending)->callback)
                    ASYNC_FROM_RETRY(pending)->callback(5, result, detail);
            }
            g_DsAsyncReadRetryPending = 0;
        }
    }
done:;
}

// cc: maspsx
void ER_cbsync(u_char event) {
    if (event == 2) {
        DsReadyCallback((DsEventCallback)ER_cbready);
    }
}

// cc: maspsx
void ER_clear(void) {
    int *state;

    state = &g_DsReadBusy;
    asm volatile("" : "=r"(state) : "0"(state));
    if (DS_ASYNC_READ_FIELD(state, active) == 1) {
        DsReadyCallback(DS_ASYNC_READ_FIELD(state, savedReadyCallback));
        DsStartCallback(DS_ASYNC_READ_FIELD(state, savedStartCallback));
    }
    DS_ASYNC_READ_FIELD(state, active) = 0;
}

// cc: maspsx
int ER_retry(void) {
    int mode;
    CdlLOC *position;
    int command;
    int argumentMode;
    int limit;

    DsReadyCallback(0);
    g_DsAsyncReadState.nextSector = DsPosToInt(DS_lastpos());
    mode = DS_lastmode() & 0xFF;
    position = DS_lastpos();
    command = DS_lastread();
    argumentMode = mode;
    limit = -1;
    return DsPacket(argumentMode, position,
        (unsigned char)command, (DslCB)ER_cbsync, limit);
}

// cc: maspsx
void GD_cbready(int event, void *data, void *detail) {
    u8 arg0 = event;
    u8 buffer[8];
    int disk_type;

    if (arg0 == 1) {
        DsGetSector(buffer, 2);
        disk_type = strncmp((char *)&buffer[1], g_DsIso9660Id, 5);
        if (disk_type != 0) {
            disk_type = 2;
        }
        if (disk_type == 0) {
            disk_type = 4;
        }
    } else {
        disk_type = 2;
    }

    g_DsDiskType = disk_type;
    DsEndReadySystem();
}

// cc: maspsx
void GD_cbsync(unsigned char arg0) {
    if (arg0 == 2) {
        DsStartReadySystem(GD_cbready, 0);
    } else {
        g_DsDiskType = 2;
    }
}

// cc: maspsx
void LIBDS_DSREADY_text_3D8(unsigned char arg0, unsigned char *arg1) {
    DsCallback *state;
    int status;
    DsCallback *active;
    void *data;
    DsAsyncReadCallback callback;

    state = &g_DsReadySystemCallback;
    active = state + 1;
    data = arg1;
    if (state[0] == 0) {
        return;
    }
    /* The loop ends cse's jump-following path here, so GCC 2.7.2 keeps
     * the state address in $s0 for the field reads below. */
    do {
        if (state[1] == 0) {
            return;
        }
    } while (0);

    status = arg0;
    if (status == 2) {
        if (DsQueueLen() == 0) {
            ER_retry();
        }
        return;
    }

    DsReadyCallback(DS_ASYNC_READ_FIELD(active, savedReadyCallback));
    DsStartCallback(DS_ASYNC_READ_FIELD(active, savedStartCallback));
    callback = DS_ASYNC_READ_FIELD(active, callback);
    state[1] = 0;
    if (callback != 0) {
        callback(status, data, 0);
    }
}

// cc: maspsx
int LIBDS_DSSYS_1_text_368(unsigned char command, void *param) {
    CdRomEventCommandState *state;
    int *timeout;
    CD_flush();
    state = &g_CdRomEventCommandState;
    state->pendingCommand = command;
    if (param) {
        unsigned char *copy = state->pendingParamBytes;
        parcpy(copy, param);
        state->pendingParams = copy;
    } else state->pendingParams = 0;
    timeout = &g_CdRomCmdTimeout;
    CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.read.readyResult = g_CdRomCmdLongTimeoutTable[CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->pendingCommand] ? 960 : 30;
    CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.retryAttempts = 0;
    switch (CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->pendingCommand) {
    case 7:
        if (CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.read.eventFlags.bit1 == 1) {
            CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->pendingCommand = 1;
            CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->pendingParams = 0;
        }
        break;
    case 8:
        if (CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.read.eventFlags.bit1 != 1) {
            CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->pendingCommand = 1;
            CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->pendingParams = 0;
        }
        break;
    }
    {
        CdRomEventCommandState *current = &g_CdRomEventCommandState;
        if (CD_cw(current->pendingCommand, current->pendingParams, 0, 1)) {
            current->command.retryAttempts = 0;
            current->command.read.readyResult = 0;
            return 0;
        } else {
            current->command.read.lastCommand = current->pendingCommand;
            return 1;
        }
    }
}

// cc: maspsx
void LIBDS_DSSYS_1_text_4A4(void) {
    u8 parameter;
    register int pending;
    register int one;
    register int *timer;
    register int *retry = &g_CdRomCmdTimeout;
    if (*retry > 0 && --*retry == 0) {
        LIBDS_DSSYS_1_text_774();
        return;
    }
    timer = &g_DsSyncResultCountdown;
        if (*timer > 0)
        --*timer;
    if ((int)CMD(timer)->reserved34 > 0)
        --CMD(timer)->reserved34;
    one = 1;
    if (READ(timer)->status != one && READ(timer)->status == 2) {
        register int state = READ(timer)->command;
        register int eleven = 11;
        if (state != eleven) {
        if (state == 12) {
            if (g_CdReadCommandPollToggle) {
                register u8 *arg = &parameter;
                parameter = 0;
                if (g_CdRomCmdTimeout <= 0) {
                    CMD(timer)->eventValue = 32;
                    LIBDS_DSSYS_1_text_368(14, arg);
                }
                g_CdReadCommandPollToggle = 0;
            } else {
                if (g_CdRomCmdTimeout <= 0) {
                    CMD(timer)->eventValue = 32;
                    LIBDS_DSSYS_1_text_368(1, 0);
                }
                g_CdReadCommandPollToggle = one;
            }
        } else if (state == 13) {
            pending = g_CdRomCmdTimeout;
            g_CdReadCommandPollToggle = 0;
            if (pending <= 0) {
                CMD(timer)->eventValue = 32;
                LIBDS_DSSYS_1_text_368(1, 0);
            }
        } else if (state == 14) {
            int step = READ(timer)->sector;
            if (step == 21) {
                pending = g_CdRomCmdTimeout;
                if (pending <= 0) {
                    CMD(timer)->eventValue = 32;
                    LIBDS_DSSYS_1_text_368(1, 0);
                }
            } else if (step == 22) {
                READ(timer)->reserved18++;
                if (g_CdRomCmdTimeout <= 0) {
                    CMD(timer)->eventValue = 32;
                    LIBDS_DSSYS_1_text_368(1, 0);
                }
            } else if (step == 23) {
                if (g_CdRomCmdTimeout <= 0) {
                    CMD(timer)->eventValue = 32;
                    LIBDS_DSSYS_1_text_368(19, 0);
                }
            } else if (step == 24) {
                pending = g_CdRomCmdTimeout;
                if (pending <= 0) {
                    CMD(timer)->eventValue = 32;
                    LIBDS_DSSYS_1_text_368(1, 0);
                }
            }
        } else if (state == 15) {
            if (!*timer) {
                READ(timer)->status = one;
                READ(timer)->command = eleven;
            }
        } else if (state == 16) {
            if (!READ(timer)->eventFlags.bit7) {
                pending = g_CdRomCmdTimeout;
                if (pending <= 0) {
                    CMD(timer)->eventValue = 32;
                    LIBDS_DSSYS_1_text_368(1, 0);
                }
            } else {
                asm("" ::: "memory");
                READ(timer)->status = one;
                READ(timer)->command = eleven;
            }
        } else if (state == 17) {
            if (!READ(timer)->eventFlags.bit5)
                goto poll;
            READ(timer)->status = one;
        complete:
            READ(timer)->command = eleven;
        }
        goto callbacks;
    poll:
        pending = g_CdRomCmdTimeout;
    check_timeout:
        if (pending <= 0) {
    send_status:
        CMD(timer)->eventValue = 32;
        LIBDS_DSSYS_1_text_368(1, 0);
        }
    }
        }
callbacks:
    if (g_DsPollCallback && g_DsReadSysEnabled.enabled)
        g_DsPollCallback();
    {
        DsReadStatusBlock *read = &g_DsReadStatusBlock;
                if ((read->status == 1 && !read->eventFlags.bit1) || read->status == 3) {
            if (g_CdRomCmdTimeout <= 0) {
                g_CdRomCommandEventValue = 33;
                LIBDS_DSSYS_1_text_368(1, 0);
            }
        }
    }
done:;
}

// cc: maspsx
s32 LIBDS_DSSYS_1_text_774(void) {
    int *retry;
    s32 value;
    register s32 idx;

    CD_flush();
    retry = &g_CdRomCmdRetryState;
    value = *retry;
    idx = CDROM_EVENT_STATE_FROM_RETRY(retry)->pendingCommand;
    value += 1;
    idx <<= 2;
    *retry = value;
    {
        CdTimeoutFlagAddress at;
        at.flag = g_CdRomCmdLongTimeoutTable;
        at.word += idx;
        value = *at.flag;
    }
    idx = 30;
    if (value != 0) {
        idx = 960;
    }
    CDROM_EVENT_STATE_FROM_RETRY(retry)->command.read.readyResult = idx;
    value = CDROM_EVENT_STATE_FROM_RETRY(retry)->pendingCommand;
    CD_cw(value, CDROM_EVENT_STATE_FROM_RETRY(retry)->pendingParams, 0, 1);
    return 0;
}

// cc: maspsx
void LIBDS_DSSYS_1_text_7FC(int inputEvent, void *inputResult) {
    void *result = inputResult;
    int event = inputEvent;
    int *timeout;

    LIBDS_DSSYS_1_text_EA4((unsigned char)event, result);
    /* The timeout word anchors the surrounding CD command state. */
    timeout = &g_CdRomCmdTimeout;
    CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.retryAttempts = 0;
    *timeout = 0;
    if (CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.eventStatus & 0x10) event = 5;
    switch (CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.eventValue) {
    case 0x1F:
        LIBDS_DSSYS_1_text_8B8((unsigned char)event, result);
        break;
    case 0x20:
        LIBDS_DSSYS_1_text_A9C((unsigned char)event, result);
        break;
    default:
        LIBDS_DSSYS_1_text_D24((unsigned char)event, result);
        break;
    }
    timeout = &g_CdRomCmdTimeout;
    if (!*timeout) CDROM_EVENT_STATE_FROM_TIMEOUT(timeout)->command.eventValue = 0x21;
}

// cc: maspsx
void LIBDS_DSSYS_1_text_8B8(int inEvent, u8 *inResult) {
    u8 *commandByte;
    register int event = inEvent;
    register u8 *result = inResult;
    register int masked = (u8)event;
    register int two;
    two = 2;
    if (masked == two) {
        register CdRomEventCommandState *state = &g_CdRomEventCommandState;
        register int pending;
        register int command;
        register int value;
        asm("" : "=r"(state) : "0"(state) : "$2");
        pending = state->pendingCommand;
        value = 14;
        asm("" : "=r"(pending) : "0"(pending) : "memory");
        command = (u8)pending;
        if (command == value) {
            if ((state->command.read.commandMode ^ state->pendingParamBytes[0]) & 128) {
                state->command.read.command = 15;
                state->command.read.status = two;
                state->command.read.syncResult = 3;
            } else {
                state->command.read.status = 1;
                state->command.read.command = 11;
            }
            {
                commandByte = &g_CdRomEventCommandState.command.read.commandMode;
                asm("" : "=r"(commandByte) : "0"(commandByte));
                *commandByte = STATE_FROM_MODE(commandByte)->pendingParamBytes[0];
            }
            goto dispatch;
        }
        if (command == 3) {
            state->command.read.command = 16;
            state->command.read.status = two;
            state->command.read.commandParam = pending;
            state->command.reserved34 = 1200;
            goto dispatch;
        } else if (command == 6 || command == 27) {
            state->command.read.command = 17;
            state->command.read.status = two;
            state->command.read.commandParam = pending;
            state->command.reserved34 = 1200;
            goto dispatch;
        }
        switch (state->pendingCommand) {
        case 2:
            g_CdCurPosPtr = *(CdlLOC *)g_CdRomEventCommandState.pendingParamBytes;
            break;
        case 21:
        case 22: {
            commandByte = &g_CdRomEventCommandState.command.read.retryCount;
            asm("" : "=r"(commandByte) : "0"(commandByte));
            *commandByte = STATE_FROM_RETRY(commandByte)->pendingCommand;
            break;
        }
        case 3:
        case 6:
        case 27: {
            commandByte = &g_CdRomEventCommandState.command.read.commandParam;
            asm("" : "=r"(commandByte) : "0"(commandByte));
            *commandByte = STATE_FROM_PARAM(commandByte)->pendingCommand;
            break;
        }
        }
        {
            register DsReadStatusBlock *read = &g_DsReadStatusBlock;
            asm("" : "=r"(read) : "0"(read));
            read->status = 1;
            read->command = 11;
        }
    } else {
        register CdRomCommandState *state = &g_CdSeekState;
        asm("" : "=r"(state) : "0"(state));
        if (state->eventStatus & 16) {
            state->read.status = two;
            state->read.command = 12;
        } else {
            state->read.status = 1;
            state->read.command = 11;
        }
    }
dispatch:
    if (g_DsSyncCallback && g_DsReadSysEnabled.enabled) {
        register DsEventCallback cb = g_DsSyncCallback;
        cb(event, result);
    }
}

// cc: maspsx
void LIBDS_DSSYS_1_text_A9C(int event, u8 *inResult) {
    u8 *result = inResult;
    register u32 *command = &g_DsReadStatusBlock.command;
    register int twelve;
    register int old;
    register int two;
    register DsEventCallback callback;
    register int callbackEvent;
    asm("" : "=r"(command) : "0"(command));
    old = *command;
    twelve = 12;
    if (old == twelve)
        *command = 13;
    {
        register int masked = (u8)event;
        two = 2;
        if (masked == two) {
            register int current = *command;
            register u32 range;
            if (current == 13) {
                if (!(STATE(command)->eventStatus & 16)) {
                    *command = 14;
                    STATE(command)->read.status = two;
                    STATE(command)->read.sector = 21;
                    STATE(command)->read.discType++;
                }
                return;
            } else {
                if (current == 14) {
                    register int step = STATE(command)->read.sector;
                    register int next;
                    if (step == 21) {
                        if (!(STATE(command)->eventStatus & 16)) {
                            STATE(command)->read.status = two;
                            *command = current;
                            STATE(command)->read.sector = 22;
                            STATE(command)->read.reserved18 = 0;
                        }
                    } else if (step == 22) {
                        if (STATE(command)->eventStatus & 2) {
                            next = 23;
                            goto advance;
                        }
                        if ((int)STATE(command)->read.reserved18 >= 301) {
                            STATE(command)->read.status = 3;
                            if (g_DsDispatchCallback) {
                                callbackEvent = 5;
                                callback = g_DsDispatchCallback;
                                goto notify;
                            }
                        }
                    } else if (step == 23) {
                        next = 24;
                    advance:
                        STATE(command)->read.status = two;
                        *command = current;
                        STATE(command)->read.sector = next;
                    } else if (step == 24) {
                        if (STATE(command)->eventStatus == two) {
                            register DsEventCallback available = g_DsDispatchCallback;
                            register int value asm("$2") = 1;
                            STATE(command)->read.status = value;
                            value = 11;
                            *command = value;
                            STATE(command)->read.sector = 0;
                            if (available) {
                                callbackEvent = 2;
                                callback = g_DsDispatchCallback;
                                goto notify;
                            }
                        }
                    }
                    return;
                } else {
                    range = current - 16;
                    if (range < 2) {
                        if (STATE(command)->reserved34 == 0 &&
                            !(STATE(command)->eventStatus & 2)) {
                            {
                                register DsEventCallback available = g_DsReadyCallback;
                                register int value asm("$2") = 1;
                                STATE(command)->read.status = value;
                                value = 11;
                                *command = value;
                                if (available && SYSTEM(command)->enabled)
                                    g_DsReadyCallback(5, result);
                            }
                            if (g_DsSyncCallback && g_DsReadSysEnabled.enabled) {
                                callbackEvent = 5;
                                callback = g_DsSyncCallback;
                            notify:
                                callback(callbackEvent, result);
                            }
                        }
                        return;
                    }
                }
            }
        } else {
            if (STATE(command)->eventStatus & 16) {
                STATE(command)->read.status = two;
                *command = twelve;
            } else if ((*command - 16) < 2) {
                STATE(command)->read.status = 1;
                *command = 11;
            }
        }
    }
done:;
}

// cc: maspsx
void LIBDS_DSSYS_1_text_D24(int event, u8 *result) {
    u32 event_reg;
    register CdRomEventCommandState *cmd_state asm("$6");
    int value;
    int status;
    CdRomCommandState *ready;

    event_reg = event & 0xFF;
    if (event_reg == 2) {
        cmd_state = &g_CdRomEventCommandState;
        asm volatile("" : "=r"(cmd_state) : "0"(cmd_state));
        status = cmd_state->pendingCommand;
        value = 0xE;
        if (status == value) {
            value = cmd_state->command.read.commandMode;
            status = cmd_state->pendingParamBytes[0];
            if (((value ^ status) & 0x80) != 0) {
                cmd_state->command.read.command = 0xF;
                cmd_state->command.read.status = event_reg;
                cmd_state->command.read.syncResult = 3;
            }
            cmd_state->command.read.commandMode = status;
        }
    }

    status = event & 0xFF;
    if (status == 5) {
        ready = &g_CdSeekState;
        asm volatile("" : "=r"(ready) : "0"(ready));
        if (ready->eventStatus & 0x10) {
            ready->read.status = 2;
            ready->read.command = 12;
            if (g_DsSyncCallback &&
                ((CdRomSystemState *)((char *)ready -
                    CDROM_SYSTEM_COMMAND_OFFSET))->enabled) {
                g_DsSyncCallback(5, result);
            }
        } else {
            ready->read.status = 1;
            ready->read.command = 11;
        }
    }
}

// cc: maspsx
void LIBDS_DSSYS_1_text_E10(int event, u8 *data) {
    int event_reg;
    u8 event_arg;
    u8 *data_reg;
    CdRomCommandState *state;
    u32 pending;
    data_reg = data;
    event_reg = event & 0xFF;
    LIBDS_DSSYS_1_text_EA4(event_reg, data_reg);

    state = &g_CdSeekState;
    if (state->eventStatus & 0x10) {
        state->read.status = 2;
        state->read.command = 0xC;
    }

    if (g_DsReadyCallback != 0) {
        pending = ((CdRomSystemState *)((char *)state -
            CDROM_SYSTEM_COMMAND_OFFSET))->enabled;
        event_arg = event_reg;
        if (pending != 0) {
            g_DsReadyCallback(event_arg, data_reg);
        }
    }
}

// cc: maspsx
void LIBDS_DSSYS_1_text_EA4(int event, u8 *data) {
    u8 *data_reg;
    DsDecodedEventFlags *state;
    CdRomEventCommandState *eventState;
    u8 value;
    u8 *src;
    int index;

    data_reg = data;
    event &= 0xFF;
    if (event != 5) {

    index = g_DsCommandStatusByteIndex[g_CdRomEventCommandState.pendingCommand] - 1;
    if (index < 0) {
        return;
    }

    } else {
    index = 0;
    }
    src = data_reg + index;
    value = src[0];
    asm volatile("" : : "r"(value));
    state = &g_CdRomEventCommandState.command.read.eventFlags;
    asm volatile("" : "=r"(state) : "0"(state));
    state->bit7 = value >> 7;
    state->bit6 = (value >> 6) & 1;
    state->bit5 = (value >> 5) & 1;
    state->bit1 = (value >> 1) & 1;
    eventState = (CdRomEventCommandState *)((u8 *)state -
        (PE1_OFFSETOF(CdRomEventCommandState, command) +
         PE1_OFFSETOF(CdRomCommandState, read) +
         PE1_OFFSETOF(DsReadStatusBlock, eventFlags)));
    eventState->command.eventStatus = value;
    rescpy(eventState->eventResult, data_reg);
}

// cc: maspsx
void LIBDS_DSSYS_2_text_13CC(int arg0) {
    if (g_DsStartCallback != 0) {
        g_DsStartCallback((unsigned char)arg0);
    }
}

// cc: maspsx
int ds_read(int count, int sector, void *destination) {
    CdlLOC position;
    int status;

    DsIntToPos(sector, &position);
    DsRead(&position, count, destination, 0x80);
    do {
        status = DsReadSync(0);
    } while (status > 0);

    return status == 0;
}

// cc: maspsx
void parcpy(unsigned char *dst, unsigned char *src) {
    int i;

    if (src) {
        if (dst) {
            for (i = 0; i < 4; i++) {
                *dst++ = *src++;
            }
        }
    } else if (dst) {
        *dst = 0;
    }
}

// cc: maspsx
void rescpy(unsigned char *dst, unsigned char *src) {
    int i;

    if (src) {
        if (dst) {
            for (i = 0; i < 8; i++) {
                *dst++ = *src++;
            }
        }
    } else if (dst) {
        *dst = 0;
    }
}

// cc: maspsx
void tipDsSystem(void) {
    enum {
        PARAM_OFFSET = PE1_OFFSETOF(CdRomEventCommandState, pendingParamBytes) -
                       PE1_OFFSETOF(CdRomEventCommandState, command.read)
    };
    DsReadStatusBlock *state;
    CdRomEventCommandState *command;
    int b0;
    int b1;
    int b2;
    int b3;
    int b4;
    char *busy;

    printf(g_DsStatusHeaderText);

    state = &g_DsReadStatusBlock;
    printf(g_DsCommandStatusFormat, state->status, state->command, state->sector);
    command = (CdRomEventCommandState *)((char *)state -
        PE1_OFFSETOF(CdRomEventCommandState, command.read));
    b0 = command->pendingCommand;
    b1 = ((u_char *)state)[PARAM_OFFSET + 0];
    b2 = ((u_char *)state)[PARAM_OFFSET + 1];
    b3 = ((u_char *)state)[PARAM_OFFSET + 2];
    b4 = ((u_char *)state)[PARAM_OFFSET + 3];
    printf(g_DsLastCommandFormat, b0, b1, b2, b3, b4);
    printf(g_DsCommandRemainFormat, state->readyResult);
    printf(g_DsSystemTimerFormat, state->syncResult);
    {
        DsCallbackValue poll, sync, ready;
        poll.poll = g_DsPollCallback;
        sync.event = g_DsSyncCallback;
        ready.event = g_DsReadyCallback;
        printf(g_DsCallbacksFormat, poll.word, sync.word, ready.word);
    }

    {
        int active = ER_active();
        busy = g_DsNoneText;
        if (active != 0) busy = g_DsActiveText;
    }
    printf(g_DsReadySystemFormat, busy);
}
