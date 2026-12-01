/* libapi: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
void ChangeClearPAD(s32 mode) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_CHANGE_CLEAR_PAD);
}

// cc: GCC 2.6.3
s32 ChangeClearRCnt(s32 counter, s32 mode) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_C, PSYQ_BIOS_C_CHANGE_CLEAR_RCNT);
}

// cc: GCC 2.6.3
s32 CloseEvent(s32 event) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_CLOSE_EVENT);
}

// cc: GCC 2.6.3
void DeliverEvent(u32 desc, u32 spec) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_DELIVER_EVENT);
}

// cc: GCC 2.6.3
s32 DisableEvent(s32 event) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_DISABLE_EVENT);
}

// cc: GCC 2.6.3
s32 EnableEvent(s32 event) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_ENABLE_EVENT);
}

// cc: GCC 2.6.3
void EnterCriticalSection(void) {
    PSYQ_BIOS_SYSCALL(PSYQ_BIOS_SYSCALL_ENTER_CRITICAL_SECTION);
}

// cc: GCC 2.6.3
void ExitCriticalSection(void) {
    PSYQ_BIOS_SYSCALL(PSYQ_BIOS_SYSCALL_EXIT_CRITICAL_SECTION);
}

// cc: GCC 2.6.3
void FlushCache(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_FLUSH_CACHE);
}

// cc: GCC 2.6.3
void GPU_cw(u32 command) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_GPU_CW);
}

// cc: GCC 2.6.3
s32 GetRCnt(u32 spec) {
    s32 counter = spec & PSYQ_RCNT_SPEC_MASK;
    if (counter >= PSYQ_RCNT_HARDWARE_COUNT) {
        return 0;
    }
    return g_psyq_api_root_counters[counter].count;
}

// cc: GCC 2.6.3
void HookEntryInt(jmp_buf jump_buffer) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_HOOK_ENTRY_INT);
}

// cc: GCC 2.6.3
void InitCARD2(s32 pad_enable) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_INIT_CARD2);
}

// cc: GCC 2.6.3
void InitHeap(u32* arena, u32 size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_INIT_HEAP);
}

// cc: GCC 2.6.3
s32 OpenEvent(u32 desc, s32 spec, s32 mode, psyq_api_event_callback_t callback) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_OPEN_EVENT);
}

// cc: GCC 2.6.3
void PAD_dr(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_PAD_DR);
}

// cc: GCC 2.6.3
s32 PAD_init2(s32 type, u32* buttons) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_PAD_INIT2);
}

// cc: GCC 2.6.3
void ResetEntryInt(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_RESET_ENTRY_INT);
}

// cc: GCC 2.6.3
s32 ResetRCnt(u32 spec) {
    s32 counter = spec & PSYQ_RCNT_SPEC_MASK;
    if (counter >= PSYQ_RCNT_HARDWARE_COUNT) {
        return 0;
    }
    g_psyq_api_root_counters[counter].count = 0;
    return 1;
}

// cc: GCC 2.6.3
void ReturnFromException(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_RETURN_FROM_EXCEPTION);
}

// cc: GCC 2.6.3
void SetMem(s32 mode) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_SET_MEM);
}

// cc: GCC 2.6.3
s32 SetRCnt(u32 spec, u16 target, s32 mode) {
    s32 counter = spec & PSYQ_RCNT_SPEC_MASK;
    u16 hardware_mode = PSYQ_RCNT_BASE_MODE;
    if (counter >= PSYQ_RCNT_HARDWARE_COUNT) {
        return 0;
    }
    g_psyq_api_root_counters[counter].mode = 0;
    g_psyq_api_root_counters[counter].target = target;
    if (counter == 0 || counter == 1) {
        if (mode & PSYQ_RCNT_API_SYNC_ENABLE) {
            hardware_mode |= PSYQ_RCNT_SYNC_ENABLE;
        }
        if (!(mode & PSYQ_RCNT_API_SYSTEM_CLOCK)) {
            hardware_mode |= PSYQ_RCNT_CLOCK_ALTERNATE;
        }
    } else if (counter == 2) {
        if (!(mode & PSYQ_RCNT_API_SYSTEM_CLOCK)) {
            hardware_mode |= PSYQ_RCNT_CLOCK_DIV8;
        }
    }
    if (mode & PSYQ_RCNT_API_IRQ_ENABLE) {
        hardware_mode |= PSYQ_RCNT_IRQ_ON_TARGET;
    }
    g_psyq_api_root_counters[counter].mode = hardware_mode;
    return 1;
}

// cc: GCC 2.6.3
s32 StartCARD2(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_START_CARD2);
}

// cc: GCC 2.6.3
s32 StartRCnt(u32 spec) {
    s32 counter = spec & PSYQ_RCNT_SPEC_MASK;
    g_psyq_api_interrupt_controller->mask |= g_psyq_api_root_counter_irq_masks[counter];
    return counter < PSYQ_RCNT_HARDWARE_COUNT;
}

// cc: GCC 2.6.3
s32 StopCARD2(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_STOP_CARD2);
}

// cc: GCC 2.6.3
void StopPAD(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_STOP_PAD);
}

// cc: GCC 2.6.3
s32 StopRCnt(u32 spec) {
    s32 counter = spec & PSYQ_RCNT_SPEC_MASK;
    g_psyq_api_interrupt_controller->mask &= ~g_psyq_api_root_counter_irq_masks[counter];
    return 1;
}

// cc: GCC 2.6.3
s32 TestEvent(s32 event) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_TEST_EVENT);
}

// cc: GCC 2.6.3
s32 WaitEvent(s32 event) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_WAIT_EVENT);
}

// cc: GCC 2.6.3
void _96_remove(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_96_REMOVE);
}

// cc: GCC 2.6.3
void _bu_init(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_BU_INIT);
}

// cc: GCC 2.6.3
s32 _card_auto(s32 mode) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_CARD_AUTO);
}

// cc: GCC 2.6.3
s32 _card_info(s32 port) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_CARD_INFO);
}

// cc: GCC 2.6.3
s32 _card_load(s32 port) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_CARD_LOAD);
}

// cc: GCC 2.6.3
s32 _card_status(s32 slot) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_CARD_STATUS);
}

// cc: GCC 2.6.3
s32 _card_write(s32 port, s32 sector, const u8* data) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_CARD_WRITE);
}

// cc: GCC 2.6.3
s32 _get_error(s32 fd) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_GET_ERROR);
}

// cc: GCC 2.6.3
void _new_card(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_NEW_CARD);
}

// cc: GCC 2.6.3
void* bcopy(const void* source, void* destination, int size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_BCOPY);
}

// cc: GCC 2.6.3
void* bzero(void* destination, s32 size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_BZERO);
}

// cc: GCC 2.6.3
s32 close(s32 fd) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_CLOSE);
}

// cc: GCC 2.6.3
s32 erase(const char* path) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_DELETE);
}

// cc: GCC 2.6.3
DIRENTRY* firstfile(char* pattern, DIRENTRY* entry) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FIRSTFILE);
}

// cc: GCC 2.6.3
s32 format(const char* path) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_FORMAT);
}

// cc: GCC 2.6.3
s32 lseek(s32 fd, s32 offset, s32 origin) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_SEEK);
}

// cc: GCC 2.6.3
void* memcpy(void* destination, const void* source, unsigned int size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_MEMCPY);
}

// cc: GCC 2.6.3
void* memset(void* destination, u8 value, int size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_MEMSET);
}

// cc: GCC 2.6.3
DIRENTRY* nextfile(DIRENTRY* entry) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_NEXTFILE);
}

// cc: GCC 2.6.3
s32 open(const char* path, u32 mode) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_OPEN);
}

// cc: GCC 2.6.3
int printf() {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_PRINTF);
}

// cc: GCC 2.6.3
void puts(const char* text) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_PUTS);
}

// cc: GCC 2.6.3
int rand(void) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_RAND);
}

// cc: GCC 2.6.3
s32 read(s32 fd, void* destination, s32 size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_READ);
}

// cc: GCC 2.6.3
s32 setjmp(jmp_buf jump_buffer) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_SETJMP);
}

// cc: GCC 2.6.3
void srand(unsigned int seed) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_SRAND);
}

// cc: GCC 2.6.3
char* strcat(char* destination, const char* source) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_STRCAT);
}

// cc: GCC 2.6.3
s32 strcmp(const char* left, const char* right) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_STRCMP);
}

// cc: GCC 2.6.3
char* strcpy(char* destination, const char* source) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_A, PSYQ_BIOS_A_STRCPY);
}

// cc: GCC 2.6.3
s32 write(s32 fd, const void* source, s32 size) {
    PSYQ_BIOS_TAIL_CALL(PSYQ_BIOS_TABLE_B, PSYQ_BIOS_B_FILE_WRITE);
}
