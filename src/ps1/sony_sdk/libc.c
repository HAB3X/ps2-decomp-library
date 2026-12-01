/* libc: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
void Mem_SwapBuffers(void *arg0, void *arg1, u32 len) {
    u32 i;

    i = 0;
    if (len != 0) {
        do {
            register u8 *left = arg0;
            u8 *left_ptr;
            u8 *right_ptr;
            u8 left_value;
            u8 *right = arg1;
            u8 right_value;

            left_ptr = left + i;
            right_ptr = right + i;
            left_value = *left_ptr;
            right_value = *right_ptr;
            i++;
            *left_ptr = right_value;
            *right_ptr = left_value;
        } while (i < len);
    }
}

// cc: MASPSX
u8 *PsyqMemmove(u8 *destination,const u8 *source,s32 length) {
    u8 *cursor=destination;
    if(cursor>=source) {
        while(length-- > 0) {
            cursor[length]=source[length];
        }
    } else {
        while(length-- > 0) {
            *cursor++=*source++;
        }
    }
    return cursor;
}

// cc: MASPSX
s32 PsyqSprintf(s8 *dst, const s8 *fmt, ...) {
    s8 buf[512];
    FmtState st;
    s32 * ap;
    s32 total;
    s32 c;
    s8 *p;
    s32 len;
    const s8 *digits;
    u32 uval;
    s32 sval;
    s32 ch_minus;
    s32 ch_plus;
    s32 ch_space;
    s32 ch_zero;

    ap = (s32 *)(&fmt + 1);
    total = 0;
    c = *fmt;
    if (c != 0) {
        ch_minus = '-';
        ch_plus = '+';
        ch_space = ' ';
        ch_zero = '0';
        do {
            if (c != '%') {
                goto literal;
            }
            {
                register FmtState *pst asm("$5"); /* ASM_BARRIER: pin &D_800ABC20 to a1 */
                s32 w0;
                s32 w1;
                s32 w2;
                pst = &D_800ABC20;
                w0 = ((s32 *)pst)[0];
                w1 = ((s32 *)pst)[1];
                w2 = ((s32 *)pst)[2];
                ((s32 *)&st)[0] = w0;
                ((s32 *)&st)[1] = w1;
                ((s32 *)&st)[2] = w2;
                __asm__ volatile("" : : "m"(st)); /* ASM_BARRIER: complete struct stores before '#' init */
            }
            {
                s32 ch_hash;
                ch_hash = '#';
                for (;;) {
                    const s8 *f;
                    const s8 *f1;
                    f = fmt;
                    f1 = f + 1;
                    fmt = f1;
                    c = f[1];
                    if (c == ch_minus) {
                        st.left = 1;
                    } else if (c == ch_plus) {
                        st.plus = 1;
                    } else if (c == ch_space) {
                        st.sign = c;
                    } else if (c == ch_hash) {
                        st.alt = 1;
                    } else if (c == ch_zero) {
                        st.zero = 1;
                    } else {
                        if (c == '*') {
                            sval = *ap++;
                            st.width = sval;
                            if (sval < 0) {
                                st.width = -sval;
                                st.left = 1;
                            }
                            f1 = f + 2;
                            fmt = f1;
                            c = f[2];
                        } else {
                            u32 d;
                            while ((d = c - '0') < 10U) {
                                s32 w = st.width * 10 - '0';
                                st.width = w + c;
                                c = *++fmt;
                            }
                        }
                        break;
                    }
                }
            }
            if (c == '.') {
                register const s8 *f asm("$4"); /* ASM_BARRIER: pin fmt reload to a0 */
                f = fmt;
                fmt = f + 1;
                c = f[1];
                if (c == '*') {
                    s32 pr = *ap++;
                    st.prec = pr;
                    fmt = f + 2;
                    c = f[2];
                } else {
                    u32 d;
                    while ((d = c - '0') < 10U) {
                        s32 pr = st.prec * 10 - '0';
                        st.prec = pr + c;
                        c = *++fmt;
                    }
                }
                if (st.prec >= 0) {
                    st.has_prec = 1;
                }
            }
            if (st.left) {
                p = (s8 *)&st;
                st.zero = 0;
            } else {
                p = (s8 *)&st;
            }
            again:
                switch (c) {
                case 'h':
                    st.is_short = 1;
                    c = *++fmt;
                    goto again;
                case 'l':
                    st.is_long = 1;
                    c = *++fmt;
                    goto again;
                case 'L':
                    st.is_long_double = 1;
                    c = *++fmt;
                    goto again;
                case 'd':
                case 'i':
                    sval = *ap++;
                    __asm__ volatile("" : : "m"(st)); /* ASM_BARRIER: load st after ap++ */
                    if (st.is_short) {
                        sval = (s16)sval;
                    }
                    if (sval < 0) {
                        uval = -sval;
                        st.sign = ch_minus;
                    } else {
                        uval = sval;
                        if (st.plus) {
                            st.sign = ch_plus;
                        }
                    }
                    goto do_dec;
                case 'u':
                    uval = *ap++;
                    __asm__ volatile("" : : "m"(st)); /* ASM_BARRIER: load st after ap++ */
                    if (st.is_short) {
                        uval &= 0xFFFF;
                    }
                    st.sign = 0;
                do_dec:
                    if (!st.has_prec) {
                        if (st.zero) {
                            st.prec = st.width;
                            if (st.sign != 0) {
                                st.prec = st.width - 1;
                            }
                        }
                        if (st.prec <= 0) {
                            st.prec = 1;
                        }
                    }
                    len = 0;
                    while (uval != 0) {
                        *--p = (uval % 10U) + '0';
                        uval /= 10U;
                        len++;
                    }
                    while (len < st.prec) {
                        *--p = ch_zero;
                        len++;
                    }
                    if (st.sign != 0) {
                        *--p = st.sign;
                        len++;
                    }
                    break;
                case 'o':
                    uval = *ap++;
                    __asm__ volatile("" : : "m"(st)); /* ASM_BARRIER: load st after ap++ */
                    if (st.is_short) {
                        uval &= 0xFFFF;
                    }
                    if (!st.has_prec) {
                        if (st.zero) {
                            st.prec = st.width;
                        }
                        if (st.prec <= 0) {
                            st.prec = 1;
                        }
                    }
                    len = 0;
                    while (uval != 0) {
                        *--p = (uval & 7) + '0';
                        uval >>= 3;
                        len++;
                    }
                    if (st.alt && len != 0 && *p != ch_zero) {
                        *--p = ch_zero;
                        len++;
                    }
                    while (len < st.prec) {
                        *--p = ch_zero;
                        len++;
                    }
                    break;
                case 'p':
                    st.prec = 8;
                    st.has_prec = 1;
                    st.is_long = 1;
                    /* fallthrough */
                case 'X':
                    digits = HexDigitsUpper;
                    goto do_hex;
                case 'x':
                    digits = StrHexDigitsLower;
                do_hex:
                    uval = *ap++;
                    __asm__ volatile("" : : "m"(st)); /* ASM_BARRIER: load st after ap++ */
                    if (st.is_short) {
                        uval &= 0xFFFF;
                    }
                    if (!st.has_prec) {
                        if (st.zero) {
                            s32 w;
                            w = st.width;
                            st.prec = w;
                            if (st.alt) {
                                s32 w2;
                                w2 = w - 2;
                                st.prec = w2;
                            }
                        }
                        if (st.prec <= 0) {
                            st.prec = 1;
                        }
                    }
                    len = 0;
                    while (uval != 0) {
                        *--p = digits[uval & 0xF];
                        uval >>= 4;
                        len++;
                    }
                    while (len < st.prec) {
                        *--p = ch_zero;
                        len++;
                    }
                    if (st.alt) {
                        *--p = c;
                        *--p = ch_zero;
                        len += 2;
                    }
                    break;
                case 'c':
                    {
                        s32 *a;
                        u8 ch;
                        p--;
                        a = *(s32 **)&ap;
                        len = 1;
                        ch = *(u8 *)a;
                        a++;
                        *p = ch;
                        *(s32 **)&ap = a;
                    }
                    break;
                case 's':
                    p = (s8 *)*ap++;
                    if (st.alt) {
                        len = (u8)*p++;
                        if (st.has_prec && st.prec < len) {
                            len = st.prec;
                        }
                    } else if (!st.has_prec) {
                        len = PsyqStrlen(p);
                    } else {
                        s8 *end = PsyqMemchr(p, 0, st.prec);
                        len = end - p;
                        if (end == 0) {
                            len = st.prec;
                        }
                    }
                    break;
                case 'n':
                    {
                        register s32 *a asm("$2"); /* ASM_BARRIER: pin ap reload to v0 */
                        u32 flags;
                        register u32 is_sh asm("$2"); /* ASM_BARRIER: pin is_short shift to v0 */
                        a = *(s32 **)&ap;
                        flags = *(u32 *)&st;
                        p = (s8 *)*a;
                        a++;
                        *(s32 **)&ap = a;
                        is_sh = flags >> 5;
                        is_sh &= 1;
                        if (is_sh) {
                            *(s16 *)p = total;
                        } else {
                            *(s32 *)p = total;
                        }
                        goto next_char;
                    }
                default:
                    if (c != '%') {
                        goto done;
                    }
                literal:
                    dst[total++] = c;
                    goto next_char;
                }
                if (len < st.width && !st.left) {
                    do {
                        dst[total++] = ch_space;
                        st.width--;
                    } while (len < st.width);
                }
                PsyqMemmove(dst + total, p, len);
                total += len;
                while (len < st.width) {
                    dst[total++] = ch_space;
                    len++;
                }
            next_char:
            c = *++fmt;
        } while (c != 0);
    }
done:
    dst[total] = 0;
    return total;
}

// cc: maspsx
void *memmove(void *dst, const void *src, int len) {
    unsigned char *out = dst;
    const unsigned char *in = src;
    register int count asm("$6") = len;
    register int test asm("$2");
    void *ret;
    if (out >= in) {
        test = count;
        count--;
        if (test > 0) {
            do {
                out[count] = in[count];
            } while (count-- > 0);
        }
    } else {
        test = count;
        count--;
        if (test > 0) {
            do {
                *out++ = *in++;
            } while (count-- > 0);
        }
    }

    ret = out;
    asm volatile("" : "=r"(ret) : "0"(ret));
    return ret;
}

// cc: maspsx
void qsort(void *base, unsigned int count, unsigned int size,
           PsyqSortCompare compare)
{
    register char *pivot asm("$20") = base;
    char *current = pivot + size;
    register unsigned int smaller asm("$22") = 0;
    char *last;
    unsigned int i;
    unsigned int half;

    if (count < 2) return;
    if (count == 2) {
        if (compare(pivot, current) > 0) {
            Mem_SwapBuffers(pivot, current, size);
        }
        return;
    }
    half = count >> 1;
    /* Keep the pivot reload after the two-element path, with the shift before it. */
    asm volatile("" : "+r"(pivot) : "r"(half));
    Mem_SwapBuffers(pivot, pivot + half * size, size);
    last = pivot;
    for (i = 1; i < count; i++, current += size) {
        if (compare(current, pivot) < 0) {
            last += size;
            smaller++;
            if (current != last) Mem_SwapBuffers(current, last, size);
        }
    }
    if (last != pivot) Mem_SwapBuffers(pivot, last, size);
    qsort(pivot, smaller, size, compare);
    qsort(last + size, count - smaller - 1, size, compare);
}

// cc: maspsx
s32 sprintf(char *dest, s8 *format, ...)
{
    FormatWork work;
    u8 *argState[2];
#define args argState[0]
    u8 *src;
    u8 *end;
    const u8 *digits;
    u32 value;
    s32 length;
    s32 count;
    s32 c;
    s32 hash;
    s32 zero;
    s32 space;
    s32 plus;
    s32 minus;
    s8 *flagBase;
    s8 *precisionBase;

    args = (u8 *)(&format + 1);
    c = *format;
    length = 0;
    if (c != 0) {
    minus = '-';
    plus = '+';
    space = ' ';
    zero = '0';

    do {
        if (c != '%') {
            dest[length++] = c;
            continue;
        }

        {
            register FormatSpec *initial asm("$5") = &g_SprintfFormatSpecDefault;
            u32 flags = initial->header.flags;
            s32 width = initial->width;
            s32 precision = initial->precision;

            work.spec.header.flags = flags;
            work.spec.width = width;
            work.spec.precision = precision;
        }
        /* Keep the template stores before initializing the flag parser. */
        asm volatile("" : : "m"(work.spec));
        hash = '#';

        for (;;) {
            /* Keep the base for the optional width argument below. */
            flagBase = format;
            format = flagBase + 1;

            c = flagBase[1];
            if (c == minus) {
                work.spec.header.flags |= 1;
                continue;
            }
            if (c == plus) {
                work.spec.header.flags |= 2;
                continue;
            }
            if (c == space) {
                work.spec.header.bytes.prefix = c;
                continue;
            }
            if (c == hash) {
                work.spec.header.flags |= 4;
                continue;
            }
            if (c == zero) {
                work.spec.header.flags |= 8;
                continue;
            }
            break;
        }

        if (c == '*') {
            s32 w = *(s32 *)args;
            args += 4;
            work.spec.width = w;
            if (w < 0) {
                u32 nf = work.spec.header.flags;
                work.spec.width = -w;
                work.spec.header.flags = nf | 1;
            }
            format = flagBase + 2;
            c = flagBase[2];
        } else {
            while (c >= '0' && c <= '9') {
                work.spec.width = work.spec.width * 10 - ('0' - c);
                c = *++format;
            }
        }

        if (c == '.') {
            /* The star arm advances by two from this same base. */
            precisionBase = format;
            format = precisionBase + 1;

            c = precisionBase[1];
            if (c == '*') {
                work.spec.precision = *(s32 *)args;
                args += 4;
                format = precisionBase + 2;
                c = precisionBase[2];
            } else {
                while (c >= '0' && c <= '9') {
                    work.spec.precision = work.spec.precision * 10 - ('0' - c);
                    c = *++format;
                }
            }
            if (work.spec.precision >= 0) {
                work.spec.header.flags |= 0x10;
            }
        }

        src = (u8 *)&work.spec;
        if (work.spec.header.flags & 1) {
            work.spec.header.flags &= ~8;
        }

conversion:
        switch (c) {
        case 'h':
            work.spec.header.flags |= 0x20;
            c = *++format;
            goto conversion;

        case 'l':
            work.spec.header.flags |= 0x40;
            c = *++format;
            goto conversion;

        case 'L':
            work.spec.header.flags |= 0x80;
            c = *++format;
            goto conversion;

        case 'd':
        case 'i':
            value = *(s32 *)args;
            args += 4;
            asm volatile("" : : "m"(args));
            if ((work.spec.header.flags >> 5) & 1) {
                value = (s16)value;
            }
            if (value & 0x80000000) {
                value = -value;
                work.spec.header.bytes.prefix = minus;
            } else if ((work.spec.header.flags >> 1) & 1) {
                work.spec.header.bytes.prefix = plus;
            }
            goto decimal;

        case 'u':
            value = *(u32 *)args;
            args += 4;
            asm volatile("" : : "m"(args));
            if ((work.spec.header.flags >> 5) & 1) {
                value &= 0xFFFF;
            }
            work.spec.header.bytes.prefix = 0;
decimal:
            if (!((work.spec.header.flags >> 4) & 1)) {
                if ((work.spec.header.flags >> 3) & 1) {
                    work.spec.precision = work.spec.width;
                    if (work.spec.header.bytes.prefix != 0) {
                        work.spec.precision = work.spec.width - 1;
                    }
                }
                if (work.spec.precision <= 0) {
                    work.spec.precision = 1;
                }
            }
            count = 0;
            while (value != 0) {
                u32 q = value / 10;
                *--src = value - q * 10 + '0';
                value = q;
                count++;
            }
            
                while (count < work.spec.precision) {
                    *--src = zero;
                    count++;
                }
            
            {
                s32 psgn = work.spec.header.bytes.prefix;
                s32 pch = *(u8 *)&work.spec.header.bytes.prefix;
                if (psgn != 0) {
                    *--src = pch;
                    count++;
                }
            }
            break;

        case 'o':
            value = *(u32 *)args;
            args += 4;
            asm volatile("" : : "m"(args));
            if ((work.spec.header.flags >> 5) & 1) {
                value &= 0xFFFF;
            }
            if (!((work.spec.header.flags >> 4) & 1)) {
                if ((work.spec.header.flags >> 3) & 1) {
                    work.spec.precision = work.spec.width;
                }
                if (work.spec.precision <= 0) {
                    work.spec.precision = 1;
                }
            }
            count = 0;
            while (value != 0) {
                *--src = (value % 8) + '0';
                value >>= 3;
                count++;
            }
            if (((work.spec.header.flags >> 2) & 1) && count != 0 && *(s8 *)src != zero) {
                *--src = zero;
                count++;
            }
            
                while (count < work.spec.precision) {
                    *--src = zero;
                    count++;
                }
            
            break;

        case 'p':
            {
                u32 pf = work.spec.header.flags;
                work.spec.precision = 8;
                work.spec.header.flags = pf | 0x50;
            }

        case 'X':
            digits = g_SprintfDigitsUpper;
            goto hexadecimal;

        case 'x':
            digits = g_SprintfDigitsLower;
hexadecimal:
            value = *(u32 *)args;
            args += 4;
            asm volatile("" : : "m"(args));
            if ((work.spec.header.flags >> 5) & 1) {
                value &= 0xFFFF;
            }
            if (!((work.spec.header.flags >> 4) & 1)) {
                if ((work.spec.header.flags >> 3) & 1) {
                    work.spec.precision = work.spec.width;
                    if ((work.spec.header.flags >> 2) & 1) {
                        work.spec.precision = work.spec.width - 2;
                    }
                }
                if (work.spec.precision <= 0) {
                    work.spec.precision = 1;
                }
            }
            count = 0;
            while (value != 0) {
                *--src = digits[value % 16];
                value >>= 4;
                count++;
            }
            
                while (count < work.spec.precision) {
                    *--src = zero;
                    count++;
                }
            
            if ((work.spec.header.flags >> 2) & 1) {
                --src;
                *src = c;
                --src;
                *src = zero;
                count += 2;
            }
            break;

        case 'c':
            src--;
            {
                u8 *p = args;
                s32 ch = *(u8 *)p;
                count = 1;
                *src = ch;
                args = p + 4;
            }
            break;

        case 's':
            src = *(u8 **)args;
            args += 4;
            if ((work.spec.header.flags >> 2) & 1) {
                count = *src++;
                if (((work.spec.header.flags >> 4) & 1) && work.spec.precision < count) {
                    count = work.spec.precision;
                }
            } else if (!((work.spec.header.flags >> 4) & 1)) {
                count = strlen(src);
            } else {
                end = memchr(src, 0, work.spec.precision);
                count = end - src;
                if (end == 0) {
                    count = work.spec.precision;
                }
            }
            break;

        case 'n': {
            register u32 isShort asm("$2");
            register u32 nf asm("$3") = work.spec.header.flags;
            src = *(u8 **)args;
            args += 4;
            asm volatile("" : : "r"(nf));
            isShort = (nf >> 5) & 1;
            if (isShort) {
                *(s16 *)src = length;
            } else {
                *(s32 *)src = length;
            }
            continue;
        }

        default:
            if (c != '%') {
                goto finished;
            }
            dest[length++] = c;
            continue;
        }

        if (count < work.spec.width && !(work.spec.header.flags & 1)) {
            while (count < work.spec.width) {
                dest[length++] = space;
                work.spec.width--;
            }
        }
        memmove(dest + length, src, count);
        length += count;
        while (count < work.spec.width) {
            dest[length++] = space;
            count++;
        }
    } while ((c = *++format) != 0);

    }
finished:
    dest[length] = 0;
    return length;
#undef args
}
