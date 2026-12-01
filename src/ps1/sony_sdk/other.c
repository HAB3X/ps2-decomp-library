/* other: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
s32 __gtdf2(u64 left, u64 right) {
    /* ASM_BARRIER: Keep the left and right word pairs in their original registers. */
    register union {u64 bits; Wide64 words;} a __asm__("$8"), b __asm__("$6");
    u32 magnitude = 0x7FFF0000;
    s32 leftExponent;
    s32 rightFraction;
    s32 leftSign;
    s32 rightExponent;
    s32 leftFraction;
    s32 result;
    /* ASM_BARRIER: Keep the high words in $t1 and $a3 across the zero and sign tests. */
    register s32 highA __asm__("$9"), highB __asm__("$7");

    a.bits = left; b.bits = right; highA = a.words.hi; highB = b.words.hi;
    if ((a.words.hi != b.words.hi) || ({
        /* ASM_BARRIER: Keep the initialized upper mask live through the low-word test. */
        __asm__("" : "+r"(magnitude));
        result = 0;
        a.words.lo != b.words.lo;
    })) {
        if (((highA & (magnitude | 0xFFFF)) == 0) && (a.words.lo == 0) && ((highB & (magnitude | 0xFFFF)) == 0) && (b.words.lo == 0)) {
            /* ASM_BARRIER: Prevent CSE from substituting $a2 for zero after the zero check. */
            __asm__("" : "+r"(b.bits));
            result = 0;
            goto return_result;
        }
        leftSign = a.words.hi & 0x80000000;
        if (leftSign != (b.words.hi & 0x80000000)) {
            result = leftSign < 1U;
            goto return_result;
        }
        leftExponent = (a.words.hi >> 0x14) & 0x7FF;
        rightExponent = (b.words.hi >> 0x14) & 0x7FF;
        {
            s32 zero = 0;
            if ((leftExponent > rightExponent) ||
                ((leftExponent == rightExponent) &&
                 ((leftFraction = (a.words.hi & 0xFFFFF) | 0x100000,
                   rightFraction = (b.words.hi & 0xFFFFF) | 0x100000,
                   leftFraction > rightFraction) ||
                  ((leftFraction == rightFraction) && (a.words.lo > b.words.lo))))) {
                result = ({
                    u32 m = 0x80000000;
                    highA & m;
                }) < 1;
                goto return_result;
            }
            result = a.words.hi < zero;
        }
    }
return_result:
    /* ASM_BARRIER: Retain the initialized result and the intact input registers. */
    __asm__("" : "=r"(result) : "0"(result), "r"(b.bits), "r"(highA));
    return result;
}

// cc: MASPSX
s32 __ltdf2(u64 left, u64 right) {
    register union {u64 bits; Wide64 words;} a __asm__("$8"),b __asm__("$6");
    u32 magnitude=0x7FFF0000;
    s32 leftExponent;
    s32 rightFraction;
    s32 leftSign;
    s32 rightExponent;
    s32 leftFraction;
    s32 result;
    register s32 highA __asm__("$9"),highB __asm__("$7");

    a.bits=left;b.bits=right;highA=a.words.hi;highB=b.words.hi;
    if ((a.words.hi != b.words.hi) || ({
        /* Keep the initialized upper mask live through the low-word test. */
        /* ASM_BARRIER: preserve original register scheduling. */
        __asm__("" : "+r"(magnitude));
        result=0;
        a.words.lo != b.words.lo;
    })) {
        if ((highA & (magnitude|0xFFFF)) || (a.words.lo != 0) || (highB & (magnitude|0xFFFF)) || (b.words.lo != 0)) {
            leftSign = a.words.hi & 0x80000000;
            if (leftSign != (b.words.hi & 0x80000000)) {
                result = -1;
                if (leftSign == 0) {
                    result=0;
                    goto return_result;
                }
                
                goto return_result;
            }
            leftExponent = (a.words.hi >> 0x14) & 0x7FF;
            rightExponent = (b.words.hi >> 0x14) & 0x7FF;
            if ((leftExponent < rightExponent) || ((leftExponent == rightExponent) && ((leftFraction = (a.words.hi & 0xFFFFF) | 0x100000, rightFraction = (b.words.hi & 0xFFFFF) | 0x100000, ((leftFraction < rightFraction) != 0)) || ((leftFraction == rightFraction) && (a.words.lo < b.words.lo))))) {
                result = 0;
                if (a.words.hi >= 0) {
                    result=-1;
                    goto return_result;
                }
                
                goto return_result;
            }
            result = -1;
            if (a.words.hi >= 0) {
                goto equal_result;
            }
            
            goto return_result;
        }
equal_result:
        result = 0;
        
        goto return_result;
    }
return_result:
    /* Retain the initialized result and the intact right-hand word pair. */
    /* ASM_BARRIER: preserve original register scheduling. */
    __asm__("" : "=r"(result) : "0"(result), "r"(b.bits));
    return result;
}

// cc: MASPSX
s64 __subdf3(s64 a_in, s64 b_in) {
    DW a, b, x;
    u32 sign;
    a.bits = a_in;
    b.bits = b_in;
    x.d = a.d;
    if ((b.words.hi & 0x7FFFFFFF) == 0 && b.words.lo == 0) return a.bits;
    if ((x.words.hi & 0x7FFFFFFF) != 0) goto add;
    sign = 0x80000000;
    if (x.words.lo != 0) goto add_sign;
    return __negdf2(b.bits);
add:
    sign = 0x80000000;
add_sign:
    b.words.hi ^= sign;
    return __adddf3(a.bits, b.bits);
}
