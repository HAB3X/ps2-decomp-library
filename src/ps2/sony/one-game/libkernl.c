/* libkernl: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.95.3-107 -O2
// CreateThread - PS2 Kernel Thread Creation Function
// Address: 0x001140e0
// Status: Work in Progress
// Assembly Pattern: Simple syscall wrapper

s32 CreateThread(void* thread_param) {
    // Assembly shows this pattern:
    // addiu $v1, $zero, 0x20  ; syscall number for CreateThread
    // syscall                 ; 0x0000000C instruction
    // jr $ra                  ; return
    // nop                     ; delay slot
    
    // This is a direct syscall to PS2 kernel
    // The actual implementation would be inline assembly
    // or compiler intrinsic for syscall 0x20
    
    register s32 v1 asm("v1") = 0x20;
    register void* a0 asm("a0") = thread_param;
    register s32 v0 asm("v0");

    __asm__ volatile (
        "syscall\n"
        : "=r"(v0)
        : "r"(v1), "r"(a0)
        : "memory"
    );

    return v0;
}

// cc: ee-gcc2.95.3-107 -O2 -G0
s32 DeleteSema(ee_sema_t sema_id) {
    // addiu $v1, $zero, 65   ; syscall number for DeleteSema
    // syscall
    // jr $ra
    // nop

    register s32 v1 asm("v1") = 65;
    register ee_sema_t a0 asm("a0") = sema_id;
    register s32 v0 asm("v0");

    __asm__ volatile (
        "syscall\n"
        : "=r"(v0)
        : "r"(v1), "r"(a0)
        : "memory"
    );

    return v0;
}

// cc: ee-gcc2.95.3-107 -O2 -G0
s32 DeleteThread(ee_thread_t thread_id) {
    // addiu $v1, $zero, 33   ; syscall number for DeleteThread
    // syscall
    // jr $ra
    // nop

    register s32 v1 asm("v1") = 33;
    register ee_thread_t a0 asm("a0") = thread_id;
    register s32 v0 asm("v0");

    __asm__ volatile (
        "syscall\n"
        : "=r"(v0)
        : "r"(v1), "r"(a0)
        : "memory"
    );

    return v0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int GsPutIMR(int imr)
{
    __asm__ volatile("addiu $3, $0, 0x71\n\tsyscall");
}
