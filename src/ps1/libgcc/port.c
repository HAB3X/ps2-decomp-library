/* port: PS1 libgcc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PsyQ 4.0
u64 __umoddi3(u64 dividend, u64 divisor) {
    u64 left = 0;
    s32 bit;

    if (divisor == 0) {
        return 0;
    }
    for (bit = (s32)(sizeof(dividend) * BITS_PER_BYTE) - 1; bit >= 0; bit--) {
        left = (left << 1) | ((dividend >> bit) & 1);
        if (left >= divisor) {
            left -= divisor;
        }
    }
    return left;
}
