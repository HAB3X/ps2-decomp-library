/* libgcc: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
// formerly: Libc_Bsearch
void* bsearch(const void* key, const void* base, unsigned int nmemb, unsigned int size, int (*compar)(const void*, const void*))
{
    void* current;
    unsigned int lower = 0;
    unsigned int upper = nmemb;
    unsigned int index;
    int result;
    if (nmemb == 0 || size == 0)
        return 0;
    while (lower < upper) {
        index = (lower + upper) / 2;
        current = (void*)(((char*)base) + (index * size));
        result = compar(key, current);
        if (result < 0)
            upper = index;
        else if (result > 0)
            lower = index + 1;
        else
            return current;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
DItype __muldi3(DItype u, DItype v)
{
    DIunion w;
    DIunion uu, vv;

    uu.ll = u;
    vv.ll = v;

    w.ll = __umulsidi3(uu.s.low, vv.s.low);
    w.s.high += ((USItype)uu.s.low * (USItype)vv.s.high + (USItype)uu.s.high * (USItype)vv.s.low);

    return w.ll;
}

// cc: ee-gcc2.96 -O2 -G0
long long __divdi3(long long u, long long v)
{
    word_type c = 0;
    DWunion uu, vv;
    long long w;

    uu.ll = u;
    vv.ll = v;

    if (uu.s.high < 0)
        c = ~c,
        uu.ll = __negdi2(uu.ll);
    if (vv.s.high < 0)
        c = ~c,
        vv.ll = __negdi2(vv.ll);

    w = __udivmoddi4(uu.ll, vv.ll, (UDWtype *) 0);
    if (c)
        w = __negdi2(w);

    return w;
}

// cc: ee-gcc2.96 -O2 -G0
long long __moddi3(long long u, long long v)
{
    word_type c = 0;
    DWunion uu, vv;
    long long w;

    uu.ll = u;
    vv.ll = v;

    if (uu.s.high < 0)
        c = ~c,
        uu.ll = __negdi2(uu.ll);
    if (vv.s.high < 0)
        vv.ll = __negdi2(vv.ll);

    (void) __udivmoddi4(uu.ll, vv.ll, (UDWtype *) &w);
    if (c)
        w = __negdi2(w);

    return w;
}

// cc: ee-gcc2.96 -O2 -G0
UDWtype __udivdi3(UDWtype n, UDWtype d)
{
    return __udivmoddi4(n, d, (UDWtype *) 0);
}

// cc: ee-gcc2.96 -O2 -G0
DFtype Libgcc_Floatdidf(DItype u)
{
  DFtype d;

  d = (SItype) (u >> WORD_SIZE);
  d *= HIGH_HALFWORD_COEFF;
  d *= HIGH_HALFWORD_COEFF;
  d += (USItype) (u & (HIGH_WORD_COEFF - 1));

  return d;
}

// cc: ee-gcc2.96 -O2 -G0
DItype func_0011BA88(DFtype a)
{
  if (a < 0)
    return - func_0011B970 (-a);
  return func_0011B970 (a);
}

// cc: ee-gcc2.96 -O2 -G0
FLO_type __pack_f(fp_number_type *src) {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    if (iszero(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < NORMAL_EXPMIN) {
            exp = 0;
            fraction = 0;
        } else if (src->normal_exp > EXPBIAS + 1
                   || (src->normal_exp == EXPBIAS + 1 && fraction >= IMPLICIT_2)) {
            exp = EXPMAX;
            fraction = 0;
        } else {
            exp = src->normal_exp + EXPBIAS;
            fraction >>= NGARDS;
        }
    }
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

// cc: ee-gcc2.96 -O2 -G0
void __unpack_f(FLO_union_type *src, fp_number_type *dst) {
    fractype fraction;
    int exp;
    int sign;

    fraction = src->bits.fraction;
    exp = src->bits.exp;
    sign = src->bits.sign;
    dst->sign = sign;
    if (exp == 0) {
        dst->class = CLASS_ZERO;
    } else {
        dst->normal_exp = exp - EXPBIAS;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << NGARDS) | IMPLICIT_1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void __make_fp(int class, int sign, int exp, int frac)
{
    fp_number_type buf;
    buf.class = class;
    buf.sign = sign;
    buf.normal_exp = exp;
    buf.fraction = frac;
    __pack_f(&buf);
}

// cc: ee-gcc2.96 -O2 -G0
int fptodp(float arg_a)
{
    fp_number_type in;
    float local1[4];
    long long a3_val;
    local1[0] = arg_a;
    __unpack_f(local1, &in);
    a3_val = (long long)in.fraction << 32;
    return __make_dp(in.class, in.sign, in.normal_exp,
                     (long long)((unsigned long long)a3_val >> 2));
}

// cc: ee-gcc2.96 -O2 -G0
FLO_type __pack_d(fp_number_type *src) {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    if (isnan(src)) {
        exp = EXPMAX;
        fraction |= QUIET_NAN;
    } else if (isinf(src)) {
        exp = EXPMAX;
        fraction = 0;
    } else if (iszero(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < NORMAL_EXPMIN) {
            exp = 0;
            fraction = 0;
        } else if (src->normal_exp > EXPBIAS) {
            exp = EXPMAX;
            fraction = 0;
        } else {
            exp = src->normal_exp + EXPBIAS;
            fraction >>= NGARDS;
        }
    }
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

// cc: ee-gcc2.96 -O2 -G0
void __unpack_d(FLO_union_type *src, fp_number_type *dst) {
    fractype fraction;
    int exp;
    int sign;

    fraction = src->bits.fraction;
    exp = src->bits.exp;
    sign = src->bits.sign;
    dst->sign = sign;
    if (exp == 0) {
        dst->class = CLASS_ZERO;
    } else if (exp == EXPMAX) {
        dst->normal_exp = EXPBIAS;
        if (fraction == 0) {
            dst->class = CLASS_INFINITY;
            dst->fraction.ll = IMPLICIT_1;
        } else {
            if (fraction & QUIET_NAN) {
                dst->class = CLASS_QNAN;
            } else {
                dst->class = CLASS_SNAN;
            }
            dst->fraction.ll = fraction;
        }
    } else {
        dst->normal_exp = exp - EXPBIAS;
        dst->class = CLASS_NUMBER;
        dst->fraction.ll = (fraction << NGARDS) | IMPLICIT_1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
fp_number_type_d *_fpadd_parts(fp_number_type_d *a, fp_number_type_d *b, fp_number_type_d *tmp)
{
    long long tfraction;
    int a_normal_exp;
    int b_normal_exp;
    unsigned long long a_fraction;
    unsigned long long b_fraction;
    int diff;

    if (isnan_d(a))
        return a;
    if (isnan_d(b))
        return b;
    if (isinf_d(a)) {
        /* adding infinities with opposite signs yields a NaN */
        if (isinf_d(b) && a->sign != b->sign)
            return nan_d();
        return a;
    }
    if (isinf_d(b))
        return b;
    if (iszero_d(b)) {
        if (iszero_d(a)) {
            *tmp = *a;
            tmp->sign = a->sign & b->sign;
            return tmp;
        }
        return a;
    }
    if (iszero_d(a))
        return b;

    a_normal_exp = a->normal_exp;
    b_normal_exp = b->normal_exp;
    a_fraction = a->fraction.ll;
    b_fraction = b->fraction.ll;

    diff = a_normal_exp - b_normal_exp;
    if (diff < 0)
        diff = -diff;
    if (diff < 64) {
        while (a_normal_exp > b_normal_exp) {
            b_normal_exp++;
            b_fraction = (b_fraction & 1) | (b_fraction >> 1);
        }
        while (b_normal_exp > a_normal_exp) {
            a_normal_exp++;
            a_fraction = (a_fraction & 1) | (a_fraction >> 1);
        }
    } else {
        if (a_normal_exp > b_normal_exp) {
            b_fraction = 0;
            b_normal_exp = a_normal_exp;
        } else {
            a_fraction = 0;
            a_normal_exp = b_normal_exp;
        }
    }

    if (a->sign != b->sign) {
        if (a->sign)
            tfraction = -a_fraction + b_fraction;
        else
            tfraction = a_fraction - b_fraction;

        if (tfraction >= 0) {
            tmp->sign = 0;
            tmp->normal_exp = a_normal_exp;
            tmp->fraction.ll = tfraction;
        } else {
            tmp->sign = 1;
            tmp->normal_exp = a_normal_exp;
            tmp->fraction.ll = -tfraction;
        }
        while (tmp->fraction.ll < 0x1000000000000000ULL && tmp->fraction.ll) {
            tmp->fraction.ll <<= 1;
            tmp->normal_exp--;
        }
    } else {
        tmp->sign = a->sign;
        tmp->normal_exp = a_normal_exp;
        tmp->fraction.ll = a_fraction + b_fraction;
    }
    tmp->class = CLASS_NUMBER;

    if (tmp->fraction.ll >= 0x2000000000000000ULL) {
        tmp->fraction.ll = (tmp->fraction.ll & 1) | (tmp->fraction.ll >> 1);
        tmp->normal_exp++;
    }
    return tmp;
}

// cc: ee-gcc2.96 -O2 -G0
void dpadd(long arg_a, long arg_b)
{
    fp_number_type_d x, y, z;

    __unpack_d(&arg_a, &x);
    __unpack_d(&arg_b, &y);
    __pack_d(_fpadd_parts(&x, &y, &z));
}

// cc: ee-gcc2.96 -O2 -G0
long long dpsub(long arg_a, long arg_b)
{
    fp_number_type_d x, y, z;

    __unpack_d(&arg_a, &x);
    __unpack_d(&arg_b, &y);
    y.sign ^= 1;
    return __pack_d(_fpadd_parts(&x, &y, &z));
}

// cc: ee-gcc2.96 -O2 -G0
f64 dpmul(f64 a, f64 b) {
    fp_number_type_df left;
    fp_number_type_df right;
    fp_number_type_df result;

    sdfUnpackDouble(&a, &left);
    sdfUnpackDouble(&b, &right);
    return __pack_df(dfMultiplyParts(&left, &right, &result));
}

// cc: ee-gcc2.96 -O2 -G0
f64 dpdiv(f64 a, f64 b)
{
    fp_number_type_df numerator;
    fp_number_type_df denominator;
    const fp_number_type_df *result;

    sdfUnpackDouble(&a, &numerator);
    sdfUnpackDouble(&b, &denominator);
    result = dfDivideParts(&numerator, &denominator);
    return __pack_df(result);
}

// cc: ee-gcc2.96 -O2 -G0
int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b) {
    if (isnan(a) || isnan(b)) {
        return 1;
    }
    if (isinf(a) && isinf(b)) {
        return b->sign - a->sign;
    }
    if (isinf(a)) {
        return a->sign ? -1 : 1;
    }
    if (isinf(b)) {
        return b->sign ? 1 : -1;
    }
    if (iszero(a) && iszero(b)) {
        return 0;
    }
    if (iszero(a)) {
        return b->sign ? 1 : -1;
    }
    if (iszero(b)) {
        return a->sign ? -1 : 1;
    }
    if (a->sign != b->sign) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp > b->normal_exp) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp < b->normal_exp) {
        return a->sign ? 1 : -1;
    }
    if (a->fraction.ll > b->fraction.ll) {
        return a->sign ? -1 : 1;
    }
    if (a->fraction.ll < b->fraction.ll) {
        return a->sign ? 1 : -1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int dpcmp(long arg_a, long arg_b)
{
    fp_number_type_d x, y;

    __unpack_d(&arg_a, &x);
    __unpack_d(&arg_b, &y);
    return __fpcmp_parts_d(&x, &y);
}

// cc: ee-gcc2.96 -O2 -G0
long long litodp(int arg_a)
{
    fp_number_type_d in;

    in.class = CLASS_NUMBER;
    in.sign = arg_a < 0;
    if (!arg_a) {
        in.class = CLASS_ZERO;
    } else {
        in.normal_exp = 60;
        if (in.sign) {
            /* there is no positive representation of the most negative int;
               the literal is the IEEE-754 double -2147483648.0 */
            if (arg_a == (-0x7FFFFFFF) - 1) {
                return 0xC1E0000000000000LL;
            }
            in.fraction.ll = -arg_a;
        } else {
            in.fraction.ll = arg_a;
        }
        while (in.fraction.ll < 0x1000000000000000ULL) {
            in.fraction.ll <<= 1;
            in.normal_exp--;
        }
    }
    return __pack_d(&in);
}

// cc: ee-gcc2.96 -O2 -G0
int dptoli(long arg_a)
{
    fp_number_type_d a;
    int tmp;

    __unpack_d(&arg_a, &a);

    if (iszero_d(&a)) {
        return 0;
    }
    if (isnan_d(&a)) {
        return 0;
    }
    if (isinf_d(&a)) {
        return a.sign ? (-0x7FFFFFFF) - 1 : 0x7FFFFFFF;
    }
    if (a.normal_exp < 0) {
        return 0;
    }
    if (a.normal_exp > 30) {
        return a.sign ? (-0x7FFFFFFF) - 1 : 0x7FFFFFFF;
    }
    tmp = a.fraction.ll >> (60 - a.normal_exp);
    return a.sign ? -tmp : tmp;
}

// cc: ee-gcc2.96 -O2 -G0
int __make_dp(int class, int sign, int exp, long long frac)
{
    fp_number_type_d s;

    s.class = class;
    s.sign = sign;
    s.normal_exp = exp;
    s.fraction.ll = frac;
    __pack_d(&s);
}

// cc: ee-gcc2.96 -O2 -G0
float dptofp(double arg_a)
{
    fp_number_type_d buf;

    long long m;
    int hi, t;
    __unpack_d(&arg_a, &buf);
    m = buf.fraction.ll;
    hi = (int)(m >> 30);
    t = hi | 1;
    if ((m & 0x3FFFFFFF) == 0)
        t = hi;
    __make_fp(buf.class, buf.sign, buf.normal_exp, t);
}

// cc: ee-gcc2.96 -O2 -G0
unsigned int dptoul(long arg_a)
{
    fp_number_type_d a;

    __unpack_d(&arg_a, &a);

    if (iszero_d(&a)) {
        return 0;
    }
    if (isnan_d(&a)) {
        return 0;
    }
    if (a.sign) {
        return 0;
    }
    if (isinf_d(&a)) {
        return 0xFFFFFFFF;
    }
    if (a.normal_exp < 0) {
        return 0;
    }
    if (a.normal_exp > 31) {
        return 0xFFFFFFFF;
    }
    if (a.normal_exp > 60) {
        return a.fraction.ll << (a.normal_exp - 60);
    }
    return a.fraction.ll >> (60 - a.normal_exp);
}
