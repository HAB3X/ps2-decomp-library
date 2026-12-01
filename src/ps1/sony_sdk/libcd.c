/* libcd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
s32 CD_cw(u8 command, const u8* parameter, u8* result, s32 asynchronous) {
    s32 index;
    if (CD_debug > 1)
        printf(g_psyq_cd_command_trace_format, CD_comstr[command]);
    if (g_psyq_cd_command_attributes.parameter_counts[command] && !parameter) {
        if (CD_debug > 0)
            printf(g_psyq_cd_missing_parameters_format, CD_comstr[command]);
        return -2;
    }
    CD_sync(0, 0);
    if (command == CdlSetloc) {
        /* Cache the serialized CdlLOC bytes; separate member stores change the original loop. */
        for (index = 0; index < 4; index++)
            ((u8*)&CD_pos)[index] = parameter[index];
    }
    g_psyq_cd_irq_state.sync = 0;
    if (g_psyq_cd_command_attributes.resets_ready[command])
        g_psyq_cd_irq_state.ready = 0;
    *g_psyq_cd_index_status_register = 0;
    for (index = 0; index < g_psyq_cd_command_attributes.parameter_counts[command]; index++)
        *g_psyq_cd_parameter_data_register = parameter[index];
    CD_com = command;
    *g_psyq_cd_command_response_register = command;
    if (asynchronous)
        return 0;
    psyq_cd_set_timeout(g_psyq_cd_command_timeout_name);
    while (g_psyq_cd_irq_state.sync == 0) {
        if (psyq_cd_check_timeout())
            return -1;
        if (CheckCallback())
            psyq_cd_dispatch_callbacks();
    }
    if (g_psyq_cd_irq_state.sync == CdlComplete && command == CdlSetmode)
        g_psyq_cd_mode = *parameter;
    psyq_cd_copy_result(result, g_psyq_cd_sync_result, sizeof(g_psyq_cd_sync_result));
    return -(g_psyq_cd_irq_state.sync == CdlDiskError);
}

// cc: GCC 2.6.3
s32 CD_datasync(s32 mode) {
    s32 result;
    psyq_cd_set_timeout(g_psyq_cd_data_sync_timeout_name);
    while (1) {
        if (psyq_cd_check_timeout()) {
            result = -1;
            break;
        }
        if (!(*g_psyq_cd_dma_control_register & 0x01000000)) {
            result = 0;
            break;
        }
        if (mode) {
            result = 1;
            break;
        }
    }
    return result;
}

// cc: GCC 2.6.3
void CD_flush(void) {
    *g_psyq_cd_index_status_register = 1;
    while (*g_psyq_cd_request_interrupt_register & 7) {
        *g_psyq_cd_index_status_register = 1;
        *g_psyq_cd_request_interrupt_register = 7;
        *g_psyq_cd_parameter_data_register = 7;
    }
    g_psyq_cd_irq_state.ready = g_psyq_cd_irq_state.second_ready = 0;
    g_psyq_cd_irq_state.sync = CdlComplete;
    *g_psyq_cd_index_status_register = 0;
    *g_psyq_cd_request_interrupt_register = 0;
    *g_psyq_cd_common_delay_register = 0x1325;
}

// cc: GCC 2.6.3
s32 CD_getsector(void* destination, s32 words) {
    *g_psyq_cd_index_status_register = 0;
    *g_psyq_cd_request_interrupt_register = 0x80;
    *g_psyq_cd_access_delay_register = 0x20943;
    *g_psyq_cd_common_delay_register = 0x1323;
    *g_psyq_cd_dma_priority_register |= 0x8000;
    *g_psyq_cd_dma_address_register = (u32)destination;
    *g_psyq_cd_dma_block_register = words | 0x10000;
    while (!(*g_psyq_cd_index_status_register & 0x40)) { }
    *g_psyq_cd_dma_control_register = 0x11000000;
    while (*g_psyq_cd_dma_control_register & 0x01000000) { }
    *g_psyq_cd_common_delay_register = 0x1325;
    return 0;
}

// cc: GCC 2.6.3
s32 CD_init(void) {
    puts(g_psyq_cd_init_message);
    printf(g_psyq_cd_init_address_format, &g_psyq_cd_init_irq_state_pointer);
    CD_com = 0;
    g_psyq_cd_mode = 0;
    CD_cbready = 0;
    CD_cbsync = 0;
    CD_status1 = 0;
    CD_status = 0;
    /* Retail resets all four status bytes with a 32-bit store. */
    ResetCallback();
    InterruptCallback(2, callback);
    *g_psyq_cd_index_status_register = 1;
    while (*g_psyq_cd_request_interrupt_register & 7) {
        *g_psyq_cd_index_status_register = 1;
        *g_psyq_cd_request_interrupt_register = 7;
        *g_psyq_cd_parameter_data_register = 7;
    }
    g_psyq_cd_irq_state.ready = g_psyq_cd_irq_state.second_ready = 0;
    g_psyq_cd_irq_state.sync = CdlComplete;
    *g_psyq_cd_index_status_register = 0;
    *g_psyq_cd_request_interrupt_register = 0;
    *g_psyq_cd_common_delay_register = 0x1325;
    CD_cw(CdlNop, 0, 0, 0);
    if (CD_status & CdlStatShellOpen)
        CD_cw(CdlNop, 0, 0, 0);
    if (CD_cw(CdlReset, 0, 0, 0))
        return -1;
    if (CD_cw(CdlDemute, 0, 0, 0))
        return -1;
    return CD_sync(0, 0) == CdlComplete ? 0 : -1;
}

// cc: GCC 2.6.3
void CD_initintr(void) {
    CD_cbready = 0;
    CD_cbsync = 0;
    CD_status1 = 0;
    CD_status = 0;
    /* Retail resets all four status bytes with a 32-bit store. */
    ResetCallback();
    InterruptCallback(2, callback);
}

// cc: GCC 2.6.3
s32 CD_initvol(void) {
    CdlATV volume;
    if (g_psyq_cd_spu_registers->current_main_volume_left == 0
        && g_psyq_cd_spu_registers->current_main_volume_right == 0) {
        g_psyq_cd_spu_registers->main_volume_left = 0x3fff;
        g_psyq_cd_spu_registers->main_volume_right = 0x3fff;
    }
    g_psyq_cd_spu_registers->cd_volume_left = 0x3fff;
    g_psyq_cd_spu_registers->cd_volume_right = 0x3fff;
    g_psyq_cd_spu_registers->control = 0xc001;
    volume.val0 = volume.val2 = 0x80;
    volume.val1 = volume.val3 = 0;
    psyq_cd_apply_volume(&volume);
    return 0;
}

// cc: GCC 2.6.3
s32 CD_ready(s32 mode, u8* result) {
    s32 event;
    psyq_cd_set_timeout(g_psyq_cd_ready_timeout_name);
    while (1) {
        if (psyq_cd_check_timeout())
            return -1;
        if (CheckCallback())
            psyq_cd_dispatch_callbacks();
        event = g_psyq_cd_irq_state.second_ready;
        if (event) {
            g_psyq_cd_irq_state.second_ready = 0;
            psyq_cd_copy_result(result, g_psyq_cd_second_ready_result, 8);
            return event;
        }
        event = g_psyq_cd_irq_state.ready;
        if (event) {
            g_psyq_cd_irq_state.ready = 0;
            psyq_cd_copy_result(result, g_psyq_cd_ready_result, 8);
            return event;
        }
        if (mode)
            return 0;
    }
}

// cc: GCC 2.6.3
void CD_set_test_parmnum(s32 parameter_count) {
    g_psyq_cd_command_attributes.parameter_counts[PSYQ_CD_COMMAND_TEST] = parameter_count;
}

// cc: GCC 2.6.3
s32 CD_sync(s32 mode, u8* result) {
    s32 event;
    psyq_cd_set_timeout(g_psyq_cd_sync_timeout_name);
    while (1) {
        if (psyq_cd_check_timeout())
            return -1;
        if (CheckCallback())
            psyq_cd_dispatch_callbacks();
        event = g_psyq_cd_irq_state.sync;
        if (event == CdlComplete || event == CdlDiskError) {
            g_psyq_cd_irq_state.sync = CdlComplete;
            psyq_cd_copy_result(result, g_psyq_cd_sync_result, 8);
            return event;
        }
        if (mode)
            return 0;
    }
}

// cc: GCC 2.6.3
s32 CD_vol(CdlATV* volume) {
    psyq_cd_apply_volume(volume);
    return 0;
}

// cc: GCC 2.6.3
char* CdComstr(u8 command) {
    return command < 28 ? CD_comstr[command] : g_psyq_cd_unknown_name;
}

// cc: GCC 2.6.3
s32 CdControlB(u8 command, u8* parameter, u8* result) {
    if (psyq_cd_issue_with_retry(command, parameter, result, 0) != 0) {
        return 0;
    }
    return CD_sync(0, result) == CdlComplete;
}

// cc: GCC 2.6.3
s32 CdControlF(u8 command, u8* parameter) {
    return psyq_cd_issue_with_retry(command, parameter, 0, 1) == 0;
}

// cc: GCC 2.6.3
psyq_interrupt_callback_t CdDataCallback(psyq_interrupt_callback_t callback) {
    return DMACallback(PSYQ_CD_DMA_CHANNEL, callback);
}

// cc: GCC 2.6.3
s32 CdInit(void) {
    s32 retry = 4;
    s32 initialized;
retry_reset:
    if (CdReset(1) == 1) {
        CdSyncCallback(def_cbsync);
        CdReadyCallback(def_cbready);
        CdReadCallback(def_cbread);
        initialized = 1;
        goto init_done;
    }
    if (--retry != -1)
        goto retry_reset;
    printf(g_psyq_cd_init_failure_message);
    initialized = 0;
init_done:
    return initialized;
}

// cc: GCC 2.6.3
char* CdIntstr(u8 interrupt) {
    return interrupt < 7 ? CD_intstr[interrupt] : g_psyq_cd_unknown_name;
}

// cc: GCC 2.6.3
s32 CdPosToInt(CdlLOC* position) {
    u32 minute_bcd = position->minute;
    u32 second_bcd = position->second;
    u32 sector_bcd;
    u32 elapsed;
    u32 frames;
    elapsed = btoi(minute_bcd) * PSYQ_CD_SECONDS_PER_MINUTE;
    elapsed += btoi(second_bcd);
    frames = elapsed * PSYQ_CD_SECTORS_PER_SECOND;
    sector_bcd = position->sector;
    return frames + btoi(sector_bcd) - PSYQ_CD_LEAD_IN_SECTORS;
}

// cc: GCC 2.6.3
s32 CdRead(s32 sectors, u32* buffer, s32 mode) {
    g_psyq_cd_read_state.mode = mode;
    switch (g_psyq_cd_read_state.mode & (CdlModeSize0 | CdlModeSize1)) {
    case 0:
        g_psyq_cd_read_state.words = PSYQ_CD_DATA_WORDS;
        break;
    case CdlModeSize1:
        g_psyq_cd_read_state.words = PSYQ_CD_SECTOR_2340_WORDS;
        break;
    default:
        g_psyq_cd_read_state.words = PSYQ_CD_SECTOR_2328_WORDS;
        break;
    }
    g_psyq_cd_read_state.mode |= CdlModeSize1;
    g_psyq_cd_read_state.first_buffer = buffer;
    g_psyq_cd_read_state.sectors = sectors;
    g_psyq_cd_read_state.sync_callback = CdSyncCallback(0);
    g_psyq_cd_read_state.ready_callback = CdReadyCallback(0);
    g_psyq_cd_read_state.start_clock = VSync(-1);
    if (CdStatus() & (CdlStatPlay | CdlStatSeek | CdlStatRead))
        CdControlB(CdlPause, 0, 0);
    return cd_read_retry(0) > 0;
}

// cc: GCC 2.6.3
CdlCB CdReadCallback(CdlCB callback) {
    CdlCB previous = g_psyq_cd_read_callback;
    g_psyq_cd_read_callback = callback;
    return previous;
}

// cc: GCC 2.6.3
s32 CdReadSync(s32 mode, u8* result) {
    s32 remaining;
    while (1) {
        remaining = -1;
        if (VSync(-1) <= g_psyq_cd_read_state.start_clock + PSYQ_CD_READ_TIMEOUT_VBLANKS) {
            if (g_psyq_cd_read_state.remaining < 0
                || VSync(-1) > g_psyq_cd_read_state.sector_clock + PSYQ_CD_SECTOR_TIMEOUT_VBLANKS) {
                cd_read_retry(1);
                remaining = g_psyq_cd_read_state.sectors;
            } else {
                remaining = g_psyq_cd_read_state.remaining;
            }
        }
        if (mode || remaining <= 0)
            break;
    }
    CdReady(1, result);
    return remaining;
}

// cc: GCC 2.6.3
CdlCB CdReadyCallback(CdlCB callback) {
    CdlCB previous = CD_cbready;
    CD_cbready = callback;
    return previous;
}

// cc: GCC 2.6.3
s32 CdSetDebug(s32 level) {
    s32 previous = CD_debug;
    CD_debug = level;
    return previous;
}

// cc: GCC 2.6.3
CdlCB CdSyncCallback(CdlCB callback) {
    CdlCB previous = CD_cbsync;
    CD_cbsync = callback;
    return previous;
}

// cc: GCC 2.6.3
void StCdInterrupt(void) {
    /* Volatile preserves the native 16-bit stack stores and first-response reload. */
    volatile u16 response_status[3];
    CdlLOC sector_position;
    u8 response[8];
    u8* position_byte;
    u32 index;
    u16 frame_count;
    s16 ring_status;
    u32 dma_control;
    s32 emulation_base;
    if (g_psyq_cd_stream_frame_dma_pending == 1)
        return;
    if (g_psyq_cd_stream_mode && (*g_psyq_cd_stream_mdec_out_dma_control_register & 0x01000000)) {
        g_psyq_cd_stream_interrupt_pending = 1;
        if (g_psyq_cd_stream_emulation_base)
            g_psyq_cd_stream_emulation_sector_index++;
        g_psyq_cd_stream_diagnostic_code = 1;
        return;
    }
    if (CdReady(1, response) == CdlDiskError)
        return;
    response_status[1] = response[0];
    response_status[2] = response[1];
    if (response_status[1] & 4) {
        g_psyq_cd_stream_diagnostic_code = 3;
        return;
    }
    g_psyq_cd_stream_current_header = &g_psyq_cd_stream_ring[g_psyq_cd_stream_write_index];
    /* The addressed 16-bit field preserves the status load's native delay-slot scheduling. */
    if (*&g_psyq_cd_stream_current_header->id) {
        if (g_psyq_cd_stream_emulation_base)
            g_psyq_cd_stream_emulation_sector_index++;
        g_psyq_cd_stream_diagnostic_code = 4;
        return;
    }
    *g_psyq_cd_stream_index_register = 0;
    *g_psyq_cd_stream_request_register = 0;
    *g_psyq_cd_stream_index_register = 0;
    *g_psyq_cd_stream_request_register = 0x80;
    *g_psyq_cd_stream_access_delay_register = 0x20943;
    *g_psyq_cd_stream_common_delay_register = 0x1323;
    if (!g_psyq_cd_stream_skip_sector_position) {
        position_byte = (u8*)&sector_position;
        do {
            *position_byte++ = *g_psyq_cd_stream_data_register;
        } while (position_byte < (u8*)(&sector_position + 1));
        for (index = 0; index < PSYQ_CD_STREAM_HEADER_WORDS; index++)
            *g_psyq_cd_stream_data_register;
    }
    dma_control = 0x11000000;
    if ((emulation_base = g_psyq_cd_stream_emulation_base) != 0)
        mem2mem((u32*)g_psyq_cd_stream_current_header,
            (u32*)((g_psyq_cd_stream_emulation_sector_index << 11) + emulation_base), PSYQ_CD_STREAM_HEADER_WORDS, 0);
    else
        dma_execute(PSYQ_CD_DMA_CHANNEL, (u32*)g_psyq_cd_stream_current_header, 0, PSYQ_CD_STREAM_HEADER_WORDS,
            dma_control, 0, 0);
    while (*g_psyq_cd_stream_dma_control_register & 0x01000000) { }
    g_psyq_cd_stream_current_header->loc = sector_position;
    *g_psyq_cd_stream_access_delay_register = 0x20843;
    *g_psyq_cd_stream_common_delay_register = 0x1325;
    if (g_psyq_cd_stream_start_mask == 1) {
        u32 required_frame = g_psyq_cd_stream_start_frame;
        if (required_frame) {
            /* The original comparison reads the low 16 bits of the 32-bit frame field. */
            frame_count = g_psyq_cd_stream_current_header->frameCount;
            if (required_frame != frame_count) {
                *(s16*)&g_psyq_cd_stream_current_header->id = StFREE;
                if (g_psyq_cd_stream_emulation_base)
                    g_psyq_cd_stream_emulation_sector_index++;
                return;
            }
            g_psyq_cd_stream_start_mask = 0;
        }
    }
    if (*(volatile u16*)&g_psyq_cd_stream_current_header->id != PSYQ_CD_STREAM_HEADER_MAGIC
        || ((g_psyq_cd_stream_current_header->type >> 10) & 0x1f) != g_psyq_cd_stream_current_channel) {
        if (g_psyq_cd_stream_emulation_base)
            g_psyq_cd_stream_emulation_sector_index = 0;
        else
            *(volatile u16*)&g_psyq_cd_stream_current_header->id;
        g_psyq_cd_stream_diagnostic_code = 5;
        *(volatile s16*)&g_psyq_cd_stream_current_header->id = StFREE;
        return;
    }
    if (g_psyq_cd_stream_expected_sector_index != g_psyq_cd_stream_current_header->secCount
        || (g_psyq_cd_stream_frame_count
            && g_psyq_cd_stream_frame_count != (frame_count = g_psyq_cd_stream_current_header->frameCount))) {
        g_psyq_cd_stream_frame_count = 0;
        g_psyq_cd_stream_expected_sector_index = 0;
        init_ring_status(
            g_psyq_cd_stream_frame_start_index, g_psyq_cd_stream_write_index - g_psyq_cd_stream_frame_start_index);
        g_psyq_cd_stream_write_index = g_psyq_cd_stream_frame_start_index;
        *(s16*)&g_psyq_cd_stream_current_header->id = StFREE;
        if (g_psyq_cd_stream_emulation_base)
            g_psyq_cd_stream_emulation_sector_index++;
        g_psyq_cd_stream_diagnostic_code = 6;
        return;
    }
    if (g_psyq_cd_stream_current_header->secCount == 0) {
        frame_count = g_psyq_cd_stream_current_header->frameCount;
        g_psyq_cd_stream_expected_sector_index = 0;
        g_psyq_cd_stream_frame_count = frame_count;
        if (g_psyq_cd_stream_end_frame && g_psyq_cd_stream_frame_count >= g_psyq_cd_stream_end_frame) {
            g_psyq_cd_stream_frame_count = 0;
            g_psyq_cd_stream_expected_sector_index = 0;
            init_ring_status(
                g_psyq_cd_stream_frame_start_index, g_psyq_cd_stream_write_index - g_psyq_cd_stream_frame_start_index);
            g_psyq_cd_stream_write_index = g_psyq_cd_stream_frame_start_index;
            *(s16*)&g_psyq_cd_stream_current_header->id = StFREE;
            g_psyq_cd_stream_start_mask = 1;
            if (g_psyq_cd_stream_end_callback)
                g_psyq_cd_stream_end_callback();
            if (g_psyq_cd_stream_emulation_base)
                g_psyq_cd_stream_emulation_sector_index++;
            g_psyq_cd_stream_diagnostic_code = 7;
            return;
        }
        if ((g_psyq_cd_stream_ring_sectors - g_psyq_cd_stream_write_index - 1)
            < g_psyq_cd_stream_current_header->nSectors) {
            if (!g_psyq_cd_stream_end_frame) {
                *(s16*)&g_psyq_cd_stream_current_header->id = StREWIND;
                g_psyq_cd_stream_start_mask = 1;
                if (g_psyq_cd_stream_end_callback)
                    g_psyq_cd_stream_end_callback();
                if (g_psyq_cd_stream_emulation_base)
                    g_psyq_cd_stream_emulation_sector_index++;
                g_psyq_cd_stream_diagnostic_code = 8;
                return;
            }
            ring_status = g_psyq_cd_stream_ring[0].id;
            if (ring_status) {
                *(s16*)&g_psyq_cd_stream_current_header->id = StFREE;
                if (g_psyq_cd_stream_emulation_base)
                    g_psyq_cd_stream_emulation_sector_index++;
                g_psyq_cd_stream_diagnostic_code = 9;
                return;
            }
            *(s16*)&g_psyq_cd_stream_current_header->id = StREWIND;
            {
                u32* destination = (u32*)g_psyq_cd_stream_ring;
                u32* source = (u32*)g_psyq_cd_stream_current_header;
                g_psyq_cd_stream_write_index = 0;
                for (index = 0; index < PSYQ_CD_STREAM_HEADER_WORDS; index++)
                    *destination++ = *source++;
            }
            g_psyq_cd_stream_current_header = g_psyq_cd_stream_ring;
        }
        g_psyq_cd_stream_frame_start_index = g_psyq_cd_stream_write_index;
    }
    g_psyq_cd_stream_diagnostic_code = 10;
    g_psyq_cd_stream_expected_sector_index++;
    g_psyq_cd_stream_payload = (u32*)((u8*)(g_psyq_cd_stream_ring + g_psyq_cd_stream_ring_sectors)
        + g_psyq_cd_stream_write_index * PSYQ_CD_STREAM_PAYLOAD_BYTES);
    dma_control = 0x11000000;
    if (g_psyq_cd_stream_mode) {
        *g_psyq_cd_stream_access_delay_register = 0x20943;
        *g_psyq_cd_stream_common_delay_register = 0x1323;
    } else {
        *g_psyq_cd_stream_access_delay_register = 0x21020843;
        dma_control = 0x11400100;
    }
    if (g_psyq_cd_stream_current_header->nSectors - 1 == g_psyq_cd_stream_current_header->secCount) {
        g_psyq_cd_stream_frame_dma_pending = 1;
        if ((emulation_base = g_psyq_cd_stream_emulation_base) != 0) {
            mem2mem(g_psyq_cd_stream_payload,
                (u32*)((g_psyq_cd_stream_emulation_sector_index << 11) + emulation_base + 32),
                PSYQ_CD_STREAM_PAYLOAD_WORDS, 1);
            g_psyq_cd_stream_emulation_sector_index++;
        } else {
            dma_execute(
                PSYQ_CD_DMA_CHANNEL, g_psyq_cd_stream_payload, 0, PSYQ_CD_STREAM_PAYLOAD_WORDS, dma_control, 1, 0);
        }
        g_psyq_cd_stream_expected_sector_index = 0;
        g_psyq_cd_stream_frame_count = 0;
        g_psyq_cd_stream_current_channel = g_psyq_cd_stream_requested_channel;
    } else {
        if ((emulation_base = g_psyq_cd_stream_emulation_base) != 0) {
            mem2mem(g_psyq_cd_stream_payload,
                (u32*)((g_psyq_cd_stream_emulation_sector_index << 11) + emulation_base + 32),
                PSYQ_CD_STREAM_PAYLOAD_WORDS, 0);
            g_psyq_cd_stream_emulation_sector_index++;
        } else {
            dma_execute(
                PSYQ_CD_DMA_CHANNEL, g_psyq_cd_stream_payload, 0, PSYQ_CD_STREAM_PAYLOAD_WORDS, dma_control, 0, 0);
        }
    }
    *g_psyq_cd_stream_common_delay_register = 0x1325;
    g_psyq_cd_stream_current_header->id = StBUSY;
    g_psyq_cd_stream_write_index++;
    if (g_psyq_cd_stream_emulation_base && g_psyq_cd_stream_frame_dma_pending)
        data_ready_callback();
}

// cc: GCC 2.6.3
void StClearRing(void) {
    g_psyq_cd_stream_read_index = 0;
    g_psyq_cd_stream_frame_start_index = 0;
    g_psyq_cd_stream_write_index = 0;
    g_psyq_cd_stream_frame_dma_pending = 0;
    init_ring_status(0, g_psyq_cd_stream_ring_sectors);
    g_psyq_cd_stream_interrupt_pending = 0;
    g_psyq_cd_stream_expected_sector_index = 0;
    g_psyq_cd_stream_frame_count = 0;
}

// cc: GCC 2.6.3
u32 StFreeRing(u32* frame_data) {
    s32 ring_sectors = g_psyq_cd_stream_ring_sectors;
    StHEADER* ring = g_psyq_cd_stream_ring;
    /* Integer address sums preserve operand order; typed pointer additions swap it. */
    s32 first_sector = (frame_data - (u32*)((ring_sectors * sizeof(*ring)) + (u32)ring)) / PSYQ_CD_STREAM_PAYLOAD_WORDS;
    StHEADER* record = (StHEADER*)((first_sector * sizeof(*ring)) + (u32)ring);
    s16 frame_sectors = record->nSectors;
    s32 sector_index;
    s16 status = record->id;
    if (status != StLOCK)
        return 1;
    /* Signed status stores keep the ring-base reload in each iteration. */
    for (sector_index = 0; sector_index < frame_sectors; sector_index++) {
        *(s16*)&g_psyq_cd_stream_ring[sector_index + first_sector].id = StFREE;
    }
    g_psyq_cd_stream_read_index = sector_index + first_sector;
    return 0;
}

// cc: GCC 2.6.3
s32 StGetBackloc(CdlLOC* position) {
    s32 frame_count;
    if (g_psyq_cd_stream_skip_sector_position == 0) {
        CdIntToPos(CdPosToInt(&g_psyq_cd_backloc_position) + 1, position);
        frame_count = g_psyq_cd_backloc_frame;
    } else {
        frame_count = -1;
    }
    return frame_count;
}

// cc: GCC 2.6.3
u32 StGetNext(u32** frame_data, u32** header) {
    StHEADER* record = &g_psyq_cd_stream_ring[g_psyq_cd_stream_read_index];
    if (*(volatile u16*)&record->id == StREWIND) {
        g_psyq_cd_stream_read_index = 0;
        if (g_psyq_cd_stream_end_frame)
            record->id = StFREE;
        record = &g_psyq_cd_stream_ring[g_psyq_cd_stream_read_index];
    }
    /* CD callbacks can change the frame status between these two reads. */
    if (*(volatile u16*)&record->id != StCOMPLETE)
        return 1;
    /* The addressed 16-bit field keeps the lock store before the payload address calculation. */
    *&record->id = StLOCK;
    *frame_data = (u32*)(g_psyq_cd_stream_ring + g_psyq_cd_stream_ring_sectors)
        + g_psyq_cd_stream_read_index * PSYQ_CD_STREAM_PAYLOAD_WORDS;
    *header = (u32*)record;
    return 0;
}

// cc: GCC 2.6.3
void StRingStatus(s16* free_sectors, s16* read_sectors) {
    s32 index = g_psyq_cd_stream_ring_sectors;
    StHEADER* record;
    *free_sectors = 0;
    *read_sectors = g_psyq_cd_stream_write_index - g_psyq_cd_stream_read_index;
    if (*read_sectors < 0) {
        for (index--; index >= 0; index--) {
            record = &g_psyq_cd_stream_ring[index];
            if (record->id == StREWIND)
                break;
        }
        index++;
        *read_sectors += index;
    }
    for (index--; index >= 0; index--) {
        record = &g_psyq_cd_stream_ring[index];
        if (record->id == StFREE) {
            (*free_sectors)++;
        }
    }
}

// cc: GCC 2.6.3
void StSetMask(u32 mask, u32 start_frame, u32 end_frame) {
    g_psyq_cd_stream_start_mask = mask;
    g_psyq_cd_stream_start_frame = start_frame;
    g_psyq_cd_stream_end_frame = end_frame;
}

// cc: GCC 2.6.3
void StSetRing(u32* buffer, u32 sectors) {
    g_psyq_cd_stream_ring = (StHEADER*)buffer;
    g_psyq_cd_stream_ring_sectors = sectors;
    StClearRing();
}

// cc: GCC 2.6.3
void StSetStream(u32 mode, u32 start_frame, u32 end_frame, psyq_interrupt_callback_t frame_callback,
    psyq_interrupt_callback_t end_callback) {
    StSetMask(1, start_frame, end_frame);
    g_psyq_cd_stream_emulation_base = 0;
    g_psyq_cd_stream_frame_callback = frame_callback;
    g_psyq_cd_stream_mode = mode & 1;
    g_psyq_cd_stream_current_channel = 0;
    g_psyq_cd_stream_requested_channel = 0;
    g_psyq_cd_stream_expected_sector_index = 0;
    g_psyq_cd_stream_frame_count = 0;
    g_psyq_cd_stream_end_callback = end_callback;
}

// cc: GCC 2.6.3
void StUnSetRing(void) {
    EnterCriticalSection();
    CdDataCallback(0);
    CdReadyCallback(0);
    *g_psyq_cd_unset_index_register = 0;
    *g_psyq_cd_unset_request_register = 0;
    ExitCriticalSection();
}

// cc: GCC 2.6.3
void callback(void) {
    psyq_cd_dispatch_callbacks();
}

// cc: GCC 2.6.3
void cb_read(u8 event, u8* result) {
    u32 sector_header[3];
    if (event == CdlDataReady) {
        if (g_psyq_cd_read_state.remaining > 0) {
            if (g_psyq_cd_read_state.words == PSYQ_CD_DATA_WORDS) {
                CdGetSector(sector_header, 3);
                if (CdPosToInt((CdlLOC*)sector_header) != g_psyq_cd_read_state.expected_sector) {
                    puts(g_psyq_cd_sector_error_message);
                    g_psyq_cd_read_state.remaining = -1;
                }
            }
            CdGetSector(g_psyq_cd_read_state.next_buffer, g_psyq_cd_read_state.words);
            g_psyq_cd_read_state.next_buffer += g_psyq_cd_read_state.words;
            g_psyq_cd_read_state.remaining--;
            /* The volatile view preserves the native unused reload after the increment. */
            g_psyq_cd_read_state.expected_sector++;
        }
    } else {
        g_psyq_cd_read_state.remaining = -1;
    }
    g_psyq_cd_read_state.sector_clock = VSync(-1);
    if (g_psyq_cd_read_state.remaining < 0)
        cd_read_retry(1);
    if (VSync(-1) > g_psyq_cd_read_state.start_clock + PSYQ_CD_READ_TIMEOUT_VBLANKS)
        g_psyq_cd_read_state.remaining = -1;
    if (g_psyq_cd_read_state.remaining && VSync(-1) <= g_psyq_cd_read_state.start_clock + PSYQ_CD_READ_TIMEOUT_VBLANKS)
        return;
    CdSyncCallback(g_psyq_cd_read_state.sync_callback);
    CdReadyCallback(g_psyq_cd_read_state.ready_callback);
    CdControl(CdlPause, 0, 0);
    if (g_psyq_cd_read_callback)
        g_psyq_cd_read_callback(g_psyq_cd_read_state.remaining == 0 ? CdlComplete : CdlDiskError, result);
}

// cc: GCC 2.6.3
static __inline__ void cd_copy_result(u8* destination, const volatile u8* source, u32 size) {
    u8* output = destination;
    const volatile u8* input = source;
    if (!output)
        return;
    while (size--)
        *output++ = *input++;
}

// cc: GCC 2.6.3
s32 cd_read_retry(s32 retry) {
    u8 mode;
    u8 saved_mode;
    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & CdlStatShellOpen) {
        if ((VSync(-1) & 0x3f) == 0)
            puts(g_psyq_cd_shell_open_message);
        CdControlF(CdlNop, 0);
        g_psyq_cd_read_state.start_clock = VSync(-1);
        g_psyq_cd_read_state.remaining = -1;
        return g_psyq_cd_read_state.remaining;
    }
    if (retry) {
        puts(g_psyq_cd_read_retry_message);
        CdControl(CdlPause, 0, 0);
        if (!CdControl(CdlSetloc, (u8*)CdLastPos(), 0)) {
            return g_psyq_cd_read_state.remaining = -1;
        }
    }
    CdFlush();
    saved_mode = g_psyq_cd_read_state.mode;
    mode = saved_mode;
    if (saved_mode != CdMode() || retry) {
        if (!CdControl(CdlSetmode, &mode, 0)) {
            g_psyq_cd_read_state.remaining = -1;
            return g_psyq_cd_read_state.remaining;
        }
    }
    g_psyq_cd_read_state.expected_sector = CdPosToInt(CdLastPos());
    CdReadyCallback(cb_read);
    g_psyq_cd_read_state.next_buffer = g_psyq_cd_read_state.first_buffer;
    CdControlF(CdlReadN, 0);
    g_psyq_cd_read_state.remaining = g_psyq_cd_read_state.sectors;
    g_psyq_cd_read_state.sector_clock = VSync(-1);
    return g_psyq_cd_read_state.remaining;
}

// cc: GCC 2.6.3
void data_ready_callback(void) {
    StHEADER* record = &g_psyq_cd_stream_ring[g_psyq_cd_stream_frame_start_index];
    /* This status view keeps the frame load ahead of the write-index load. */
    *(s16*)&record->id = StCOMPLETE;
    g_psyq_cd_backloc.position = record->loc;
    g_psyq_cd_backloc.frame = record->frameCount;
    g_psyq_cd_stream_frame_start_index = g_psyq_cd_stream_write_index;
    if (g_psyq_cd_stream_frame_callback)
        g_psyq_cd_stream_frame_callback();
    g_psyq_cd_stream_frame_dma_pending = 0;
}

// cc: GCC 2.6.3
void def_cbread(u8 unused_event, u8* unused_result) {
    DeliverEvent(HwCdRom, EvSpDR);
}

// cc: GCC 2.6.3
void def_cbready(u8 unused_event, u8* unused_result) {
    DeliverEvent(HwCdRom, EvSpDR);
}

// cc: GCC 2.6.3
void def_cbsync(u8 unused_event, u8* unused_result) {
    DeliverEvent(HwCdRom, EvSpCOMP);
}

// cc: GCC 2.6.3
void dma_execute(s32 channel, u32* destination, u32 blocks, u32 words, u32 control, u8 enable_irq, s32 unused) {
    s32 polls = 0;
    /* Volatile retains the native stack stores of both register readbacks. */
    volatile u32 observed_register;
    volatile u32* dma;
    u8 enabled;
    u32 value; /* shift count, then the 32-bit priority value */
    u32 bit;
    u32 mask;
    while (CD_DMA_CHANNELS[channel].channel_control & CD_DMA_TRANSFER_ACTIVE) {
        if (polls == CD_DMA_BUSY_POLL_LIMIT) {
            printf(g_psyq_cd_dma_timeout_format, CD_DMA_CHANNELS[channel].channel_control);
            break;
        }
        polls++;
    }
    if (enable_irq == CD_DMA_IRQ_ENABLE_REQUEST) {
        bit = 1 << channel;
        enabled = g_psyq_cd_stream_dma_interrupt_register->bytes[CD_DMA_IRQ_ENABLE_BYTE];
        /* Retail schedules the shift ahead of the register read; without this tie it lands after it. */
        __asm__("" : "=r"(bit) : "0"(bit));
        enabled |= bit;
        g_psyq_cd_stream_dma_interrupt_register->bytes[CD_DMA_IRQ_ENABLE_BYTE] = enabled;
        observed_register = g_psyq_cd_stream_dma_interrupt_register->word;
    } else {
        enabled = g_psyq_cd_stream_dma_interrupt_register->bytes[CD_DMA_IRQ_ENABLE_BYTE];
        enabled &= ~(1 << channel);
        g_psyq_cd_stream_dma_interrupt_register->bytes[CD_DMA_IRQ_ENABLE_BYTE] = enabled;
        observed_register = g_psyq_cd_stream_dma_interrupt_register->word;
    }
    value = channel << 2;
    value += CD_DMA_PRIORITY_ENABLE_BIT;
    mask = 1;
    mask <<= value;
    /* Named register stores add a move and change the retail allocation. */
    dma = &CD_DMA_CHANNELS[channel].address;
    value = *g_psyq_cd_stream_dma_priority_register;
    value |= mask;
    *g_psyq_cd_stream_dma_priority_register = value;
    *dma++ = (u32)destination;
    *dma++ = (blocks << 16) | words;
    while (!(*g_psyq_cd_stream_index_register & CD_STATUS_DATA_READY)) { }
    *dma = control;
    observed_register = *dma;
}

// cc: GCC 2.6.3
s32 getintr(void) {
    /* Volatile keeps the stack interrupt byte and separate status-mask calculation. */
    volatile u8 interrupt;
    volatile u8 response[8];
    s32 length;
    s32 error_flags = 0;
    *g_psyq_cd_index_status_register = 1;
    interrupt = *g_psyq_cd_request_interrupt_register & 7;
    if (!interrupt)
        return 0;
    while (interrupt != (*g_psyq_cd_request_interrupt_register & 7))
        interrupt = *g_psyq_cd_request_interrupt_register & 7;
    for (length = 0; length < 8; length++) {
        if (!(*g_psyq_cd_index_status_register & 0x20))
            break;
        response[length] = *g_psyq_cd_command_response_register;
    }
    {
        s32 padding;
        for (padding = length; padding < 8; padding++)
            response[padding] = 0;
    }
    *g_psyq_cd_index_status_register = 1;
    *g_psyq_cd_request_interrupt_register = 7;
    *g_psyq_cd_parameter_data_register = 7;
    if (interrupt != CdlAcknowledge || g_psyq_cd_command_attributes.ack_updates_status[CD_com]) {
        if (!(CD_status & CdlStatShellOpen) && (response[0] & CdlStatShellOpen))
            CD_nopen++;
        CD_status = response[0];
        CD_status1 = response[1];
        error_flags = CD_status;
        error_flags &= 0x1d;
    }
    if (interrupt == CdlDiskError) {
        puts(g_psyq_cd_disk_error_message);
        if (CD_debug > 0)
            printf(g_psyq_cd_disk_error_format, CD_comstr[CD_com], CD_status, CD_status1);
    }
    switch (interrupt) {
    case CdlAcknowledge:
        if (error_flags) {
            g_psyq_cd_irq_state.sync = CdlDiskError;
            cd_copy_result(g_psyq_cd_sync_result, response, 8);
            return 2;
        }
        if (g_psyq_cd_command_attributes.waits_for_complete[CD_com]) {
            g_psyq_cd_irq_state.sync = CdlAcknowledge;
            cd_copy_result(g_psyq_cd_sync_result, response, 8);
            return 1;
        }
        g_psyq_cd_irq_state.sync = CdlComplete;
        cd_copy_result(g_psyq_cd_sync_result, response, 8);
        return 2;
    case CdlComplete:
        g_psyq_cd_irq_state.sync = error_flags ? CdlDiskError : CdlComplete;
        cd_copy_result(g_psyq_cd_sync_result, response, 8);
        return 2;
    case CdlDataReady:
        if (error_flags && length == 1)
            error_flags = 0;
        g_psyq_cd_irq_state.ready = error_flags ? CdlDiskError : CdlDataReady;
        cd_copy_result(g_psyq_cd_ready_result, response, 8);
        *g_psyq_cd_index_status_register = 0;
        *g_psyq_cd_request_interrupt_register = 0;
        return 4;
    case CdlDataEnd:
        g_psyq_cd_irq_state.ready = g_psyq_cd_irq_state.second_ready = CdlDataEnd;
        cd_copy_result(g_psyq_cd_second_ready_result, response, 8);
        cd_copy_result(g_psyq_cd_ready_result, response, 8);
        return 4;
    case CdlDiskError:
        g_psyq_cd_irq_state.sync = g_psyq_cd_irq_state.ready = CdlDiskError;
        cd_copy_result(g_psyq_cd_sync_result, response, 8);
        cd_copy_result(g_psyq_cd_ready_result, response, 8);
        return 6;
    default:
        puts(g_psyq_cd_unknown_interrupt_message);
        printf(g_psyq_cd_unknown_interrupt_format, interrupt);
        return 0;
    }
}

// cc: GCC 2.6.3
s32 init_ring_status(u32 first_sector, u32 sector_count) {
    u32 sector_index;
    for (sector_index = 0; sector_index < sector_count; sector_index++) {
        /* The 32-bit store clears both id and type. */
        *(u32*)&g_psyq_cd_stream_ring[sector_index + first_sector].id = 0;
    }
}

// cc: GCC 2.6.3
void mem2mem(u32* destination, u32* source, u32 words, s32 unused_frame_complete) {
    u32 word_index;
    for (word_index = 0; word_index < words; word_index++)
        destination[word_index] = source[word_index];
}

// cc: GCC 2.6.3
void psyq_cd_stream_ready_callback(u8 unused_event, u8* unused_result) {
    StCdInterrupt();
}
