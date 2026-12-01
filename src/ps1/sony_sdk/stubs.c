/* stubs: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PsyQ 4.0
static u32 libgte_Root(u64 value) {
    u32 root = 0;
    u32 bit;

    for (bit = 0x200000; bit != 0; bit >>= 1) {
        if ((u64)(root + bit) * (root + bit) <= value) {
            root += bit;
        }
    }
    return root;
}

// cc: PsyQ 4.0
static s32 libgte_Saturate16(s32 value) {
    if (value > 0x7FFF) {
        return 0x7FFF;
    }
    if (value < -0x8000) {
        return -0x8000;
    }
    return value;
}
