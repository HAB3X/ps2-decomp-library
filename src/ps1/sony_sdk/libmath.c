/* libmath: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
double __adddf3(double x, double y) {
    struct {
        MathU64 a, b, round;
        MathDoubleBits zero;
    } w;
    register MathDoubleBits left, right;
    register int exponent, rexp;
    register unsigned sign;
    register unsigned signMask asm("$21");
    register unsigned shift;
    register MathU64 *bp;
    register unsigned topMask;
    register int one;
    int amount;
    w.zero.bits.lo = 0;
    asm("" : : "m"(w.zero.bits.lo));
    sign = 0;
    left.value = x;
    right.value = y;
    w.zero.bits.hi = 0;
    if (!(left.bits.hi & 0x7fffffff) && !left.bits.lo)
        return y;
    if (!(right.bits.hi & 0x7fffffff)) {
        {
            register int raw = (int)left.bits.hi >> 20;
            asm("" : : "r"(raw));
        }
        if (!right.bits.lo)
            return left.value;
    }
    {
        register int raw = (int)left.bits.hi >> 20;
        exponent = raw & 0x7ff;
    }
    rexp = ((int)right.bits.hi >> 20) & 0x7ff;
    if (exponent > rexp + 54)
        return left.value;
    if (rexp > exponent + 54)
        return right.value;
    w.a.hi = (left.bits.hi & 0xfffff) | 0x100000;
    w.a.lo = left.bits.lo;
    w.b.hi = (right.bits.hi & 0xfffff) | 0x100000;
    w.b.lo = right.bits.lo;
    signMask = 0x80000000;
    if ((int)left.bits.hi < 0)
        _mainasu(&w.a, w.a);
    {
        register unsigned negative asm("$2") = right.bits.hi & signMask;
        if (negative)
            _mainasu(&w.b, w.b);
    }
    shift = 9;
    _dbl_shift(&w.a, 0, w.a, shift);
    bp = &w.b;
    _dbl_shift(bp, 0, w.b, shift);
    if (exponent > rexp)
        _dbl_shift(bp, 1, w.b, exponent - rexp);
    else {
        register MathU64 *ptr = &w.a;
        register int direction = 1;
        amount = rexp - exponent;
        _dbl_shift(ptr, direction, w.a, amount);
        exponent = rexp;
    }
    _add_mant_d(&w.a, w.a, w.b);
    if ((int)w.a.hi >= 0) {
        if (!w.a.hi && !w.a.lo)
            return w.zero.value;
    } else {
        _mainasu(&w.a, w.a);
        sign = 0x80000000;
    }
    if (!(w.a.hi & 0xe0000000)) {
        topMask = 0xe0000000;
        one = 1;
        do {
            _dbl_shift(&w.a, 0, w.a, one);
            exponent--;
        } while (!(w.a.hi & topMask));
    }
    topMask = 0x40000000;
    if (w.a.hi & topMask) {
        _dbl_shift(&w.a, 1, w.a, 1);
        exponent++;
    }
    w.round.hi = 0;
    w.round.lo = (w.a.lo & 0x200) ? 0x100 : 0xff;
    _add_mant_d(&w.a, w.a, w.round);
    if (w.a.hi & topMask) {
        _dbl_shift(&w.a, 1, w.a, 1);
        exponent++;
    }
    _dbl_shift(&w.a, 1, w.a, 9);
    w.a.hi &= 0xffefffff;
    if (exponent >= 2047) {
        _err_math(34, 11);
        left.bits.hi = sign ? 0xfff00000 : 0x7ff00000;
        left.bits.lo = 0;
    } else {
        {
            register unsigned packed = sign | ((unsigned)exponent << 20);
            left.bits.hi = packed | w.a.hi;
        }
        left.bits.lo = w.a.lo;
    }
    return left.value;
}

// cc: maspsx
double __divdf3(double numerator, double denominator) {
    struct {
        MathU64 quotient, bit, round, n, d, temp;
    } w;
    register MathDoubleBits left, right;
    register MathDoubleBits result;
    register int exponent;
    register unsigned sign;
    register int shift asm("$16");
    register MathU64 *savedN;
    register unsigned absMask;
    register MathU64 *qp asm("$4");
    left.value = numerator;
    right.value = denominator;
    asm("" : : "r"(left), "r"(right));
    {
        register int e = (((int)left.bits.hi >> 20) & 0x7ff);
        e -= (((int)right.bits.hi >> 20) & 0x7ff);
        exponent = e + 1022;
    }
    absMask = 0x7fffffff;
    {
        unsigned mask = 0x80000000;
        register unsigned lsign = left.bits.hi & mask;
        register unsigned rsign = right.bits.hi & mask;
        sign = lsign ^ rsign;
    }
    if (!(right.bits.hi & absMask) && !right.bits.lo) {
        {
            register unsigned mask asm("$2") = 0x7fff0000;
            asm("" : : "r"(mask));
        }
        result.bits.hi = 0xffffffff;
        if (!sign)
            result.bits.hi = 0x7fffffff;
        result.bits.lo = 0xffffffff;
    } else if (!(left.bits.hi & 0x7fffffff) && !left.bits.lo) {
        result.bits.hi = sign;
        result.bits.lo = 0;
    } else {
        w.n.hi = (left.bits.hi & 0xfffff) | 0x100000;
        w.n.lo = left.bits.lo;
        w.d.hi = (right.bits.hi & 0xfffff) | 0x100000;
        w.d.lo = right.bits.lo;
        if (_comp_mant(w.n, w.d) < 0) {
            _dbl_shift(&w.n, 0, w.n, 1);
            exponent--;
        }
        savedN = &w.n;
        shift = 1;
        w.bit.hi = 0x200000;
        w.bit.lo = 0;
        w.quotient.lo = 0;
        w.quotient.hi = 0;
        do {
            if (_comp_mant(w.n, w.d) >= 0) {
                w.quotient.hi |= w.bit.hi;
                w.quotient.lo |= w.bit.lo;
                _mainasu(&w.temp, w.d);
                _add_mant_d(savedN, w.n, w.temp);
            }
            _dbl_shift(&w.n, 0, w.n, shift);
            _dbl_shift_us(&w.bit, 1, w.bit, shift);
        } while (w.bit.hi || w.bit.lo);
        qp = &w.quotient;
        if (exponent >= 0) {
            shift = 1;
            w.round.hi = 0;
            w.round.lo = 1;
            _add_mant_d(qp, w.quotient, w.round);
            exponent++;
            qp = &w.quotient;
        } else {
            shift = -exponent;
            w.round.hi = 0;
            w.round.lo = 1U << shift;
            _add_mant_d(qp, w.quotient, w.round);
            exponent = 0;
            qp = &w.quotient;
            shift++;
        }
        _dbl_shift_us(qp, 1, w.quotient, shift);
        w.quotient.hi &= 0xffefffff;
        if (exponent >= 2047) {
            _err_math(34, 15);
            result.bits.hi = sign ? 0xfff00000 : 0x7ff00000;
            result.bits.lo = 0;
        } else {
            {
                register unsigned packed = sign | ((unsigned)exponent << 20);
                result.bits.hi = packed | w.quotient.hi;
            }
            result.bits.lo = w.quotient.lo;
        }
    }
    return result.value;
}

// cc: maspsx
s32 __fixdfsi(register double value)
{
    register MathDoubleBits input;
    volatile MathU64 parts;
    register s32 exponent;
    register s32 shift;
    s32 mantissa;
    s32 result;

    input.value = value;
    if (((input.bits.hi & 0x7FFFFFFF) == 0) && (input.bits.lo == 0)) {
        result = input.bits.hi & 0x80000000;
        return result;
    }

    exponent = 20;
    exponent = (input.signedBits.hi >> exponent) & 0x7FF;
    shift = exponent - 0x41D;
    if (shift > 0) {
        _err_math(0x22, 0x11);
        result = 0x7FFFFFFF;
        if (input.signedBits.hi < 0) {
            result = 0x80000000;
        }
        return result;
    }

    parts.hi = (input.bits.hi & 0xFFFFF) | 0x100000;
    parts.lo = input.bits.lo;
    _dbl_shift(&parts, 0, parts, 10);
    mantissa = parts.hi;
    if (exponent >= 0x3FE && exponent < 0x41E) {
    if (mantissa != 0) {
    mantissa >>= -shift;
    goto applySign;

    }
    }
zero:
    result = 0;
    return result;
applySign:
    result = mantissa;
    if (input.signedBits.hi < 0) {
        result = -result;
    }
done:
    return result;
}

// cc: maspsx
double __floatsidf(int value) {
    register unsigned int sign = 0;
    register int exponent = 0x41D;
    register MathDoubleBits result asm("$16");
    MathU64 parts;

    if (value == 0) {
        register unsigned int zero asm("$0");
        /* Architectural zero; this empty output does not read uninitialized C storage. */
                result.bits.lo = zero;
        result.bits.hi = zero;
    } else {
        if (value < 0) {
            sign = 0x80000000;
            value = (unsigned int)0 - value;
        }
        while (value <= 0xFFFFFF) {
            value = (unsigned int)value << 4;
            exponent -= 4;
        }
        while (value <= 0x3FFFFFFF) {
            value = (unsigned int)value << 1;
            exponent--;
        }
        parts.hi = value;
        parts.lo = 0;
        _dbl_shift_us(&parts, 1, parts, 10);
        {
            register unsigned int high;
            register unsigned int packed asm("$17");
            register unsigned int mask asm("$2") = 0xFFEF0000;
            high = parts.hi;
            mask |= 0xFFFF;
            high &= mask;
            packed = high | sign;
            mask = exponent << 20;
            packed |= mask;
            result.bits.hi = packed;
            result.bits.lo = parts.lo;
            parts.hi = high;
        }
    }
    return result.value;
}

// cc: maspsx
double __muldf3(double x, double y)
{
    struct {
        MathU64 product;
        MathU64 rounding;
        MathU64 a;
        MathU64 b;
        MathU64 temporary;
        MathU64 cross;
    } work;
    MathDoubleBits result;
    unsigned int infinityBits;
    MathDoubleBits left;
    MathDoubleBits right;
    int leftExponent, rightExponent;
    int leftHighIsZero;
    unsigned sign;
    unsigned aHigh;
    unsigned bHigh;
    unsigned aLow;
    unsigned bLow;
    int exponent;
    int scratch;

    left.value = x;
    right.value = y;
    sign = (left.bits.hi & 0x80000000u) ^ (right.bits.hi & 0x80000000u);
    leftHighIsZero = (left.bits.hi & 0x7fffffffu) == 0;
    scratch = leftHighIsZero;
    if ((scratch && left.bits.lo == 0) ||
        ((right.bits.hi & 0x7fffffffu) == 0 && right.bits.lo == 0)) {
        result.bits.hi = sign;
        result.bits.lo = 0;
    } else {
        leftExponent = ((int)left.bits.hi >> 20) & 0x7ff;
        rightExponent = ((int)right.bits.hi >> 20) & 0x7ff;
        exponent = leftExponent + rightExponent - 1022;
        /* Keep the adjusted exponent independent of the shared sum. */
        asm volatile("" : "=r"(exponent) : "0"(exponent));

        work.a.hi = (left.bits.hi & 0xfffff) | 0x100000;
        work.a.lo = left.bits.lo;
        work.b.hi = (right.bits.hi & 0xfffff) | 0x100000;
        work.b.lo = right.bits.lo;
        _dbl_shift_us(&work.temporary, 1, work.a, 21);
        aHigh = work.temporary.lo;
        _dbl_shift_us(&work.temporary, 1, work.b, 21);
        bHigh = work.temporary.lo;
        aLow = work.a.lo & 0x1fffff;
        bLow = work.b.lo & 0x1fffff;

        /* Form the retained product from 32-bit high and 21-bit low parts. */
        _mul_mant_d(&work.product, aHigh, bHigh);
        _mul_mant_d(&work.cross, aLow, bHigh);
        _dbl_shift_us(&work.temporary, 1, work.cross, 21);
        scratch = aHigh;
        _add_mant_d(&work.product, work.product, work.temporary);
        _mul_mant_d(&work.cross, bLow, scratch);
        _dbl_shift_us(&work.temporary, 1, work.cross, 21);
        _add_mant_d(&work.product, work.product, work.temporary);
        if ((scratch = work.product.hi & 0x80000000u)) {
            work.rounding.hi = 0;
            work.rounding.lo = 0x400;
            _add_mant_d(&work.product, work.product, work.rounding);
            _dbl_shift_us(&work.product, 1, work.product, 11);
        } else {
            work.rounding.hi = 0;
            work.rounding.lo = 0x200;
            _add_mant_d(&work.product, work.product, work.rounding);
            if (work.product.hi & 0x80000000u) {
                _dbl_shift_us(&work.product, 1, work.product, 11);
            } else {
                _dbl_shift_us(&work.product, 1, work.product, 10);
                exponent = leftExponent + rightExponent - 1023;
            }
        }

        work.product.hi = work.product.hi & 0xffefffff;
        if (exponent >= 2047) {
            _err_math(34, 13);
            infinityBits = sign ? 0xfff00000u : 0x7ff00000u;
            result.bits.hi = infinityBits;
            result.bits.lo = 0;
        } else {
            result.bits.hi = (sign | ((unsigned)exponent << 20)) | work.product.hi;
            result.bits.lo = work.product.lo;
        }
    }
    return result.value;
}

// cc: maspsx
MathU64 *_add_mant_d(MathU64 *result, MathU64 left, MathU64 right)
{
    unsigned int parts[4];

    parts[1] = left.lo >> 16;
    parts[0] = left.lo & 0xFFFF;
    parts[3] = right.lo >> 16;
    parts[2] = right.lo & 0xFFFF;
    parts[0] += parts[2];
    if (parts[0] & 0x10000) {
        parts[1]++;
    }
    parts[1] += parts[3];
    if (parts[1] & 0x10000) {
        left.hi++;
    }
    left.lo = (parts[1] << 16) | (parts[0] & 0xFFFF);
    left.hi += right.hi;
    *(unsigned long long *)result = *(unsigned long long *)&left;
        return result;
}

// cc: maspsx
int _comp_mant(MathU64 left, MathU64 right)
{
    if (left.hi <= right.hi) {
    if (left.hi < right.hi) return -1;
    if (left.lo > right.lo) return 1;
    {
        register int less asm("$3") = left.lo < right.lo;
        if (less) return -1;
    }
    asm("");
    return 0;
    }
greater:
    {
        register int result asm("$2") = 1;
        asm("" : : "r"(result));
        return result;
    }
}

// cc: maspsx
MathU64 *_dbl_shift(MathU64 *result, int right, MathU64 value, int amount)
{
    register MathU64 *out asm("$8") = result;
    int shift = amount;
    int i;
    unsigned int lo;
    unsigned int hi;
    if (!right) {
        for (i = 0; i < shift; i++) {
            value.hi <<= 1;
            if (value.lo & 0x80000000) {
                value.hi |= 1;
            }
            value.lo <<= 1;
        }
    } else {
        for (i = 0; i < shift; i++) {
            value.lo >>= 1;
            if (value.hi & 1) {
                value.lo |= 0x80000000;
            }
            value.hi = (int)value.hi >> 1;
        }
    }

    lo = value.lo;
    hi = value.hi;
    out->lo = lo;
    out->hi = hi;
    __asm__ volatile("" ::: "memory");
    return out;
}

// cc: maspsx
MathU64 *_dbl_shift_us(MathU64 *result, int right, MathU64 value, int amount)
{
    register MathU64 *out asm("$8") = result;
    int shift = amount;
    int i;
    unsigned int lo;
    unsigned int hi;
    if (!right) {
        for (i = 0; i < shift; i++) {
            value.hi <<= 1;
            if (value.lo & 0x80000000) {
                value.hi |= 1;
            }
            value.lo <<= 1;
        }
    } else {
        for (i = 0; i < shift; i++) {
            value.lo >>= 1;
            if (value.hi & 1) {
                value.lo |= 0x80000000;
            }
            value.hi = (unsigned int)value.hi >> 1;
        }
    }

    lo = value.lo;
    hi = value.hi;
    out->lo = lo;
    out->hi = hi;
    __asm__ volatile("" ::: "memory");
    return out;
}

// cc: gcc-2.8.1-psx
int _err_math(int err, int value) {
    math_errno = err;
    math_err_point = value;
    switch (err) {
    case 33:
        DeliverEvent(0xf4000002, 0x301);
        break;
    case 34:
        DeliverEvent(0xf4000002, 0x302);
        break;
    }
    return 0;
}

// cc: maspsx
MathU64 *_mainasu(MathU64 *out, MathU64 value)
{
    MathU64 one;

    one.hi = 0;
    one.lo = 1;
    value.hi = ~value.hi;
    value.lo = ~value.lo;
    asm("" : "+m"(value.lo), "+m"(value.hi), "+m"(one.lo));
    _add_mant_d(&value, value, one);
    {
        u32 resultLo;
        s32 resultHi;

        resultLo = value.lo;
        resultHi = value.hi;
        out->lo = resultLo;
        out->hi = resultHi;
    }
    asm volatile("" : : "m"(*out));
    return out;
}

// cc: maspsx
MathU64 *_mul_mant_d(MathU64 *out, unsigned int left, unsigned int right) {
    volatile MathU64 result;
    MathU64 part;
    register unsigned int low asm("$18") = left & 0xFFFF;
    register unsigned int firstProduct;
    register unsigned int product asm("$2");
    register MathU64 *resultPtr;

    asm("" : "=r"(low), "=r"(right) : "0"(low), "1"(right));
    product = right & 0xFFFF;
    firstProduct = low * product;
    left >>= 16;
    product = left * product;
    resultPtr = (MathU64 *)&result;
    asm("" : "=r"(resultPtr) : "0"(resultPtr));
    result.hi = 0;
    result.lo = firstProduct;
    part.hi = product >> 16;
    part.lo = product << 16;
    right >>= 16;
    _add_mant_d(resultPtr, result, part);

    product = low * right;
    part.hi = product >> 16;
    part.lo = product << 16;
    _add_mant_d(&result, result, part);
    {
        unsigned int last = left * right;
        register unsigned int hi = result.hi;
        hi += last;
        result.hi = hi;
    }
    {
        register unsigned int lo;
        register unsigned int hi;
        lo = result.lo;
        hi = result.hi;
        out->lo = lo;
        out->hi = hi;
    }
    asm volatile("" : : "m"(*out));
    return out;
}
