/* views: PS1 libgcc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
s32 __fixdfsi(u64 value)
{
    /* Keep the input pair live across the error and shift calls. */
    register union {u64 bits;Wide64 words;} input __asm__("$16");
    Wide64 mantissa;
    s32 exponent,shift,result;
    /* Capture the mantissa before the exponent and sign gates. */
    s32 scaled;
    input.bits=value;
    if((input.words.hi&0x7FFFFFFF)||(result=0,input.words.lo!=0)) {
        exponent=(input.words.hi>>20)&0x7FF;
        shift=exponent-0x41D;
        if(shift>0) {
            _err_math(34,17);
            result=0x7FFFFFFF;
            if(input.words.hi<0) result=0x80000000;
        } else {
            mantissa.hi=(input.words.hi&0xFFFFF)|0x100000;
            mantissa.lo=input.words.lo;
            /* Retain the original initialized stack-pair argument read. */
            mantissa=_dbl_shift(0,*(volatile Wide64 *)&mantissa,10);
            scaled=mantissa.hi;
            if((u32)(exponent-0x3FE)<32U&&scaled!=0) {
                /* The exponent gate proves that -shift is in0..31. */
                scaled=scaled>>-shift;
                goto signed_result;
            }
            result=0;
            goto done;
signed_result:
            result=scaled;
            if(input.words.hi<0) result=(s32)(0U-(u32)result);
        }
    }
done:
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
    __asm__("" : "=r"(result) : "0"(result), "r"(b.bits));
    return result;
}
