/* libcard: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
void InitCARD(s32 mode) {
    ChangeClearPAD(0);
    EnterCriticalSection();
    InitCARD2(mode);
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

// cc: GCC 2.6.3
s32 StartCARD(void) {
    EnterCriticalSection();
    StartCARD2();
    /* Retail selects mode 0; SDK 4.7 documentation describes mode 1. */
    ChangeClearPAD(0);
    ExitCriticalSection();
}

// cc: GCC 2.6.3
s32 StopCARD(void) {
    StopCARD2();
    _patch_card2();
    psyq_card_restore_exception_prefix();
}

// cc: GCC 2.6.3
s32 _card_clear(s32 port) {
    _new_card();
    return _card_write(port, PSYQ_CARD_CLEAR_SYSTEM_SECTOR, 0);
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
