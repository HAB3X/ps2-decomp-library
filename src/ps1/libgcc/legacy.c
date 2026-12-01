/* legacy: PS1 libgcc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
u64 __floatsidf(s32 a0)
{
    unsigned s3 = 0;
    int s2;
    union { u64 bits; Wide64 s; } r;
    Wide64 t;
    /* ASM_BARRIER: Keep the sign accumulator distinct from literal zero results. */
    __asm__("" : "+r"(s3));
    s2 = 0x41D;
    if (a0 == 0) {
        r.s.lo = 0;
        /* ASM_BARRIER: Keep the two literal zero words independent during result construction. */
        __asm__("" : "+r"(r.s.lo));
        r.s.hi = 0;
    } else if (a0 == (-2147483647 - 1)) {
        r.s.hi = 0xC1E00000;
        r.s.lo = 0;
    } else {
        if (a0 < 0) {
            s3 = 0x80000000;
            a0 = -a0;
        }
        while (a0 <= 0xFFFFFF) {
            a0 = (s32)((u32)a0 << 4);
            s2 -= 4;
        }
        while (a0 <= 0x3FFFFFFF) {
            a0 = (s32)((u32)a0 << 1);
            s2 -= 1;
        }
        t.hi = a0;
        t.lo = 0;
        _dbl_shift_us(&t, 1, t, 10);
        t.hi &= 0xFFEFFFFF;
        r.s.hi = t.hi | s3;
        r.s.hi |= (u32)s2 << 20;
        r.s.lo = t.lo;
    }
    return r.bits;
}

// cc: MASPSX
u64 __negdf2(u64 value) {
    register u64 result=value;
    /* ASM_BARRIER: Retain the working words separately from the return pair. */
    register u64 bits __asm__("$6");
    union { u64 bits; Wide64 words; } work;
    bits=result;
    /* ASM_BARRIER: Keep the working pair before testing either word. */
    __asm__("" : "+r"(bits));
    work.bits=bits;
    if(work.words.hi || work.words.lo) {
        work.words.hi=(u32)work.words.hi ^ 0x80000000U;
        bits=work.bits;
        result=bits;
    }
    return result;
}
