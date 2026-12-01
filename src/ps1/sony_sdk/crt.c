/* crt: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
void __SN_ENTRY_POINT(void) {
    /* Pins preserve the original scratch registers and call ABI. */
    u32* cursor;
    u32* end;
    register u32 ram_top __asm__("$2");
    register u32 stack_size __asm__("$3");
    register u32 cached_segment __asm__("$8");
    u32 heap_address;
    register u32 heap_size __asm__("$5");
    register s32 more __asm__("$1");
    cursor = &g_psyq_crt_saved_ra;
    end = (u32*)g_psyq_crt_bss_end;
clear_bss:
    *cursor = 0;
    cursor++;
    more = (u32)cursor < (u32)end;
    if (more != 0)
        goto clear_bss;
    ram_top = _ramsize;
    PSYQ_CPU_LOAD_WAIT();
    PSYQ_CPU_TRAP_ADDI(ram_top, ram_top, -8);
    cached_segment = PSYQ_CRT_CACHED_SEGMENT;
    psyq_crt_stack_pointer = ram_top | cached_segment;
    heap_address = (u32)g_psyq_crt_bss_end;
    heap_address <<= 3;
    heap_address >>= 3;
    stack_size = _stacksize;
    PSYQ_CPU_LOAD_WAIT();
    heap_size = ram_top - stack_size;
    heap_size -= heap_address;
    g_psyq_crt_heap_size = heap_size;
    __asm__ volatile("" : : : "memory"); /* Store the physical heap size before restoring the cached address bit. */
    heap_address |= cached_segment;
    g_psyq_crt_heap_base = (void*)heap_address;
    PSYQ_CPU_GLOBAL_SAVE_RA(g_psyq_crt_saved_ra);
    psyq_crt_global_pointer = (u32)&g_psyq_crt_saved_ra;
    psyq_crt_frame_pointer = psyq_crt_stack_pointer;
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_crt_saved_ra);
    PSYQ_CRT_ENTER_GAME(main);
    goto* psyq_crt_return_address;
}

// cc: GCC 2.6.3
void __do_global_dtors(void) {
    /* Pins preserve the original scratch registers and call ABI. */
    register s32 initialized __asm__("$8");
    psyq_crt_handler_t handler;
    initialized = g_psyq_crt_constructors_ran;
    psyq_crt_stack--;
    psyq_crt_stack->saved_s0 = psyq_crt_s0;
    psyq_crt_stack->saved_s1 = psyq_crt_s1;
    psyq_crt_stack->saved_ra = psyq_crt_return_address;
    __asm__ volatile("" : : : "memory"); /* Keep all private frame saves ahead of the guard branch. */
    if (initialized == 0)
        goto dispatch_done;
    psyq_crt_s0 = (u32)g_psyq_crt_destructor_table;
    psyq_crt_s1 = (u32)g_psyq_crt_destructor_count;
    if (psyq_crt_s1 == 0)
        goto dispatch_done;
dispatch_next:
    handler = *(psyq_crt_handler_t*)psyq_crt_s0;
    psyq_crt_s0 += sizeof(psyq_crt_handler_t);
    PSYQ_CRT_DISPATCH_CALL(handler);
    psyq_crt_s1--;
    PSYQ_CPU_SHARED_DELAY_END();
    if (psyq_crt_s1 != 0)
        goto dispatch_next;
dispatch_done:
    psyq_crt_return_address = psyq_crt_stack->saved_ra;
    psyq_crt_s1 = psyq_crt_stack->saved_s1;
    psyq_crt_s0 = psyq_crt_stack->saved_s0;
    psyq_crt_stack++;
    __asm__("" : "=r"(psyq_crt_stack) : "0"(psyq_crt_stack)); /* The private frame is popped before the return jump. */
    goto* psyq_crt_return_address;
}

// cc: GCC 2.6.3
void __main(void) {
    /* Pins preserve the original scratch registers and call ABI. */
    register s32 initialized __asm__("$8");
    psyq_crt_handler_t handler;
    initialized = g_psyq_crt_constructors_ran;
    psyq_crt_stack--;
    psyq_crt_stack->saved_s0 = psyq_crt_s0;
    psyq_crt_stack->saved_s1 = psyq_crt_s1;
    psyq_crt_stack->saved_ra = psyq_crt_return_address;
    __asm__ volatile("" : : : "memory"); /* Keep all private frame saves ahead of the guard branch. */
    if (initialized != 0)
        goto dispatch_done;
    initialized = 1;
    g_psyq_crt_constructors_ran = initialized;
    psyq_crt_s0 = (u32)g_psyq_crt_constructor_table;
    psyq_crt_s1 = (u32)g_psyq_crt_constructor_count;
    if (psyq_crt_s1 == 0)
        goto dispatch_done;
dispatch_next:
    handler = *(psyq_crt_handler_t*)psyq_crt_s0;
    psyq_crt_s0 += sizeof(psyq_crt_handler_t);
    PSYQ_CRT_DISPATCH_CALL(handler);
    psyq_crt_s1--;
    PSYQ_CPU_SHARED_DELAY_END();
    if (psyq_crt_s1 != 0)
        goto dispatch_next;
dispatch_done:
    psyq_crt_return_address = psyq_crt_stack->saved_ra;
    psyq_crt_s1 = psyq_crt_stack->saved_s1;
    psyq_crt_s0 = psyq_crt_stack->saved_s0;
    psyq_crt_stack++;
    __asm__("" : "=r"(psyq_crt_stack) : "0"(psyq_crt_stack)); /* The private frame is popped before the return jump. */
    goto* psyq_crt_return_address;
}
