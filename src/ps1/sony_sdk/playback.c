/* playback: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
void configure_decoder_command_flags(s32 *command, s32 flags)
{
    if (flags & 1) {
        *command &= ~0x08000000;
    } else {
        *command |= 0x08000000;
    }

    if (flags & 2) {
        *command |= 0x02000000;
    } else {
        *command &= ~0x02000000;
    }

    start_decoder_input_dma(command, *(u16 *)command);
}

// cc: ASPSX
s8 *copy_decoder_blocks_to_globals(s8 *data) {
    s8 *data_start;
    s8 *src;
    u32 *dst;
    s32 word;
    s32 word_index;

    data_start = data;
    src = data;
    dst = &ovm_press_iq[1];
    word_index = 0xF;
    do {
        word = ((S_80040F9C_0 *)src)->unk_00;
        src += 4;
        word_index -= 1;
        *dst = word;
        dst++;
    } while (word_index != -1);

    dst = &ovm_press_iq[17];
    src = data_start + 0x40;
    word_index = 0xF;
    do {
        word = ((S_80040F9C_0 *)src)->unk_00;
        src += 4;
        word_index -= 1;
        *dst = word;
        dst++;
    } while (word_index != -1);

    start_decoder_input_dma((s32 *)ovm_press_iq, 0x20);
    start_decoder_input_dma((s32 *)ovm_press_coefficient, 0x20);
    return data_start;
}

// cc: ASPSX
s32 *copy_decoder_tables_to_buffer(s8 *buffer) {
    u32 *first_src;
    u32 *second_src;
    u32 *third_src;
    s8 *first_dst;
    s8 *second_dst;
    s8 *third_dst;
    s32 first_word;
    s32 second_word;
    s32 third_word;
    s32 first_countdown;
    s32 second_countdown;
    s32 third_countdown;

    first_dst = buffer;
    first_src = &ovm_press_iq[1];
    first_countdown = 0xF;
    do {
        first_word = *first_src;
        first_src++;
        first_countdown -= 1;
        ((S_80040F10_1 *)first_dst)->unk_00 = first_word;
        first_dst += 4;
    } while (first_countdown != -1);
    second_dst = buffer + 0x40;
    second_src = &ovm_press_iq[17];
    second_countdown = 0xF;
    do {
        second_word = *second_src;
        second_src++;
        second_countdown -= 1;
        ((S_80040F10_3 *)second_dst)->unk_00 = second_word;
        second_dst += 4;
    } while (second_countdown != -1);
    third_dst = buffer + 0x80;
    third_src = &ovm_press_coefficient[1];
    third_countdown = 0x1F;
    do {
        third_word = *third_src;
        third_src++;
        third_countdown -= 1;
        ((S_80040F10_5 *)third_dst)->unk_00 = third_word;
        third_dst += 4;
    } while (third_countdown != -1);
    return buffer;
}

// cc: ASPSX
s32 read_decoder_input_dma_status(s32 read_status_bit) {
    if (read_status_bit != 0) {
        return (read_decoder_status_register() >> 0x1D) & 1;
    }
    return wait_for_decoder_input_dma();
}

// cc: ASPSX
s32 read_decoder_output_dma_status(s32 read_status_bit) {
    if (read_status_bit != 0) {
        return (read_decoder_status_register() >> 0x18) & 1;
    }
    return wait_for_decoder_output_dma();
}

// cc: ASPSX
static u32 read_decoder_status_register(void) {
    return *(s32 *)movie_mdec_status_register;
}

// cc: ASPSX
s32 read_decoder_word_count(u16 *command) {
    return *command;
}

// cc: ASPSX
s32 register_mode_one_callback(void (*callback)(void)) {
    return func_8006005C(1, callback);
}

// cc: ASPSX
s32 register_mode_zero_callback(void (*callback)(void)) {
    return func_8006005C(0, callback);
}

// cc: ASPSX
static s32 report_decoder_error_and_reset(const char *diagnostic_value) {
    u32 decoder_status;
    u32 input_dma_busy;
    u32 output_dma_busy;
    s32 result;

    printf(&movie_decoder_timeout_format, diagnostic_value);
    decoder_status = *(volatile u32 *) movie_mdec_status_register;
    input_dma_busy = (*(volatile u32 *)movie_mdec_input_dma_control >> 0x18) & 1;
    output_dma_busy = (*(volatile u32 *) movie_mdec_output_dma_control >> 0x18) & 1;
    printf(&movie_decoder_dma_format, input_dma_busy, output_dma_busy, *movie_mdec_input_dma_address, *movie_mdec_output_dma_address);
    printf(&movie_decoder_fifo_format, (u32) ~decoder_status >> 0x1F, (decoder_status >> 0x1E) & 1, (decoder_status >> 0x1D) & 1,
           (decoder_status >> 0x1C) & 1, (decoder_status >> 0x1B) & 1, (decoder_status >> 0x19) & 1,
           (decoder_status >> 0x17) & 1);
    *movie_mdec_status_register = 0x80000000;
    *movie_mdec_input_dma_control = 0;
    *movie_mdec_output_dma_control = 0;
    result = 0;
    (void) *(volatile u32 *) movie_mdec_output_dma_control;
    *movie_mdec_status_register = 0x60000000;
    return result;
}

// cc: ASPSX
void request_decoder_output_dma(s32 destination, u32 words) { start_decoder_output_dma(destination, words); }

// cc: ASPSX
static void reset_decoder_and_load_tables(s32 mode) {
    switch (mode) {
    case 0:
        *(volatile u32 *)movie_mdec_status_register = 0x80000000;
        *(volatile u32 *)movie_mdec_input_dma_control = 0;
        *(volatile u32 *)movie_mdec_output_dma_control = 0;
        *(volatile u32 *)movie_mdec_status_register = 0x60000000;
        start_decoder_input_dma((s32 *)ovm_press_iq, 0x20);
        start_decoder_input_dma((s32 *)ovm_press_coefficient, 0x20);
        return;
    case 1:
        *(volatile u32 *)movie_mdec_status_register = 0x80000000;
        *(volatile u32 *)movie_mdec_input_dma_control = 0;
        *(volatile u32 *)movie_mdec_output_dma_control = 0;
        (void)*(volatile s32 *)movie_mdec_output_dma_control;
        *(volatile u32 *)movie_mdec_status_register = 0x60000000;
        return;
    default:
        printf(&movie_decoder_option_format, mode);
        return;
    }
}

// cc: ASPSX
void set_movie_decode_mode(s32 mode) {
    if (mode == 0) {
        func_8005FFFC();
    }
    reset_decoder_and_load_tables(mode);
}

// cc: ASPSX
static void start_decoder_input_dma(s32 *input_data, u32 word_count) {
    wait_for_decoder_input_dma();
    *movie_dma_priority_register |= 0x88;
    *movie_mdec_input_dma_address = input_data + 1;
    *movie_mdec_input_dma_blocks = ((word_count >> 5) << 0x10) | 0x20;
    *movie_mdec_data_register = *input_data;
    *movie_mdec_input_dma_control = 0x01000201;
}

// cc: ASPSX
static void start_decoder_output_dma(s32 dest_addr, u32 word_count) {
    wait_for_decoder_output_dma();
    *movie_dma_priority_register |= 0x88;
    *movie_mdec_output_dma_control = 0;
    *movie_mdec_output_dma_address = dest_addr;
    *movie_mdec_output_dma_blocks = ((word_count >> 5) << 0x10) | 0x20;
    *movie_mdec_output_dma_control = 0x01000200;
}

// cc: ASPSX
static s32 wait_for_decoder_input_dma(void) {
    volatile s32 polls_left = 0x100000;
    if (*movie_mdec_status_register & 0x20000000) {
        do {
            if (--polls_left == -1) {
                report_decoder_error_and_reset((const char *)&movie_decoder_input_sync_label);
                return -1;
            }
        } while (*movie_mdec_status_register & 0x20000000);
    }
    return 0;
}

// cc: ASPSX
static s32 wait_for_decoder_output_dma(void) {
    volatile s32 polls_left = 0x100000;
    if (*movie_mdec_output_dma_control & 0x01000000) {
        do {
            if (--polls_left == -1) {
                report_decoder_error_and_reset((const char *)&movie_decoder_output_sync_label);
                return -1;
            }
        } while (*movie_mdec_output_dma_control & 0x01000000);
    }
    return 0;
}
