/* libc2: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PsyQ 4.0
u8 *memchr(u8 *buf, s32 ch, s32 len) {
    if (buf == 0 || len <= 0)
        return 0;
    while (--len >= 0) {
        if (*buf++ == (ch & 0xFF))
            return buf - 1;
    }
    return 0;
}

// cc: PsyQ 4.0
u8 *memcpy(u8 *dst, u8 *src, s32 len) {
    u8 *ret;
    if (!dst) {
        return 0;
    }
    ret = dst;
    while (len > 0) {
        *dst = *src;
        src++;
        len--;
        dst++;
    }
    return ret;
}

// cc: PsyQ 4.0
void printf(s32 fmt, s32 a, s32 b, s32 c) {
    s32 *ap = &fmt;
    ap[1] = a;
    ap[2] = b;
    ap[3] = c;
    prnt(1, fmt, ap + 1);
}

// cc: PsyQ 4.0
s32 prnt(s32 fd, u8 *fmt0, char *argp) {
    u8 *fmt;
    s32 ch;
    s32 cnt;
    s32 n; /* BSD: "random handy integer" */
    char *t;
    u32 _ulong;
    s32 base;
    s32 dprec;
    s32 fieldsz;
    s32 flags;
    s32 fpprec;
    s32 prec;
    s32 realsz;
    s32 size;
    s32 width;
    char sign;
    const char *digs;
    char buf[PRNT_BUF];

    if (fmt0 == NULL) {
        return 0;
    }
    fmt = fmt0;
    digs = "0123456789abcdef";
    for (cnt = 0;; ++fmt) {
        if (!(ch = *fmt)) {
            return cnt;
        }
        if (ch != '%') {
            putchar(ch);
            continue;
        }

        flags = 0;
        dprec = 0;
        fpprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        switch (*++fmt) {
        case ' ':
            if (!sign) {
                sign = ' ';
            }
            goto rflag;
        case '#':
            flags |= PRNT_ALT;
            goto rflag;
        case '*':
            if ((width = prnt_va_arg(argp, s32)) >= 0) {
                goto rflag;
            }
            width = -width;
            /* FALLTHROUGH */
        case '-':
            flags |= PRNT_LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if (*++fmt == '*') {
                n = prnt_va_arg(argp, s32);
            } else {
                n = 0;
                while (isascii(*fmt) && isdigit(*fmt)) {
                    n = 10 * n + todigit(*fmt++);
                }
                --fmt;
            }
            prec = n < 0 ? -1 : n;
            goto rflag;
        case '0':
            flags |= PRNT_ZEROPAD;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + todigit(*fmt);
            } while (isascii(*++fmt) && isdigit(*fmt));
            width = n;
            --fmt;
            goto rflag;
        case 'L':
            flags |= PRNT_LONGDBL;
            goto rflag;
        case 'h':
            flags |= PRNT_SHORTINT;
            goto rflag;
        case 'l':
            flags |= PRNT_LONGINT;
            goto rflag;
        case 'c':
            *(t = buf) = prnt_va_arg(argp, s32);
            size = 1;
            sign = '\0';
            goto pforw;
        case 'D':
            flags |= PRNT_LONGINT;
            /* FALLTHROUGH */
        case 'd':
        case 'i':
            PRNT_ARG();
            if ((long)_ulong < 0) {
                _ulong = -_ulong;
                sign = '-';
            }
            base = 10;
            goto number;
        case 'n':
            if (flags & PRNT_LONGINT) {
                *prnt_va_arg(argp, long *) = cnt;
            } else if (flags & PRNT_SHORTINT) {
                *prnt_va_arg(argp, short *) = cnt;
            } else {
                *prnt_va_arg(argp, s32 *) = cnt;
            }
            break;
        case 'O':
            flags |= PRNT_LONGINT;
            /* FALLTHROUGH */
        case 'o':
            PRNT_ARG();
            base = 8;
            goto nosign;
        case 'p':
            _ulong = (u32)prnt_va_arg(argp, void *);
            base = 16;
            goto nosign;
        case 's':
            if (!(t = prnt_va_arg(argp, char *))) {
                t = "(null)";
            }
            if (prec >= 0) {
                char *p;

                if (p = memchr(t, 0, prec)) {
                    size = p - t;
                    if (size > prec) {
                        size = prec;
                    }
                } else {
                    size = prec;
                }
            } else {
                size = strlen(t);
            }
            sign = '\0';
            goto pforw;
        case 'U':
            flags |= PRNT_LONGINT;
            /* FALLTHROUGH */
        case 'u':
            PRNT_ARG();
            base = 10;
            goto nosign;
        case 'X':
            digs = "0123456789ABCDEF";
            /* FALLTHROUGH */
        case 'x':
            PRNT_ARG();
            base = 16;
            if (flags & PRNT_ALT && _ulong != 0) {
                flags |= PRNT_HEXPREFIX;
            }
        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0) {
                flags &= ~PRNT_ZEROPAD;
            }
            t = buf + PRNT_BUF;
            if (_ulong != 0 || prec != 0) {
                do {
                    *--t = digs[_ulong % base];
                    _ulong /= base;
                } while (_ulong);
                digs = "0123456789abcdef";
                if (flags & PRNT_ALT && base == 8 && *t != '0') {
                    *--t = '0';
                }
            }
            size = buf + PRNT_BUF - t;
        pforw:
            fieldsz = size + fpprec;
            if (sign) {
                fieldsz++;
            }
            if (flags & PRNT_HEXPREFIX) {
                fieldsz += 2;
            }
            realsz = dprec > fieldsz ? dprec : fieldsz;

            if ((flags & (PRNT_LADJUST | PRNT_ZEROPAD)) == 0 && width) {
                for (n = realsz; n < width; n++) {
                    putchar(' ');
                }
            }
            if (sign) {
                putchar(sign);
            }
            if (flags & PRNT_HEXPREFIX) {
                putchar('0');
                putchar((char)*fmt);
            }
            if ((flags & (PRNT_LADJUST | PRNT_ZEROPAD)) == PRNT_ZEROPAD) {
                for (n = realsz; n < width; n++) {
                    putchar('0');
                }
            }
            for (n = fieldsz; n < dprec; n++) {
                putchar('0');
            }
            n = size;
            while (--n >= 0) {
                putchar(*t++);
            }
            while (--fpprec >= 0) {
                putchar('0');
            }
            if (flags & PRNT_LADJUST) {
                for (n = realsz; n < width; n++) {
                    putchar(' ');
                }
            }
            cnt += width > realsz ? width : realsz;
            break;
        case '\0':
            return cnt;
        default:
            putchar((char)*fmt);
            cnt++;
        }
    }
}

// cc: PsyQ 4.0
void putchar(s8 c) {
    u8 ch;
    s32 code;

    ch = c;
    code = c & 0xFF;
    switch (code) {
    case '\n':
        putchar('\r');
        column = 0;
        break;
    case '\t':
        for (;;) {
            putchar(' ');
            if ((column & 7) == 0)
                return;
        }
    default:
        if ((_ctype_ + 1)[code] & (_P | _U | _L | _N | _B)) {
            column += 1;
        }
        break;
    }
    write(1, &ch, 1);
}

// cc: PsyQ 4.0
void puts(char *s) {
    char c;

    if (s == NULL) {
        s = "<NULL>";
    }
    while ((c = *s++) != 0) {
        putchar(c);
    }
}

// cc: PsyQ 4.0
s32 rand(void) {
    _randx = _randx * 0x41C64E6D + 0x3039;
    return (_randx >> 16) & 0x7FFF;
}

// cc: PsyQ 4.0
void srand(u32 seed) { _randx = seed; }

// cc: PsyQ 4.0
u8 *strcpy(u8 *dst, u8 *src) {
    u8 *ret;
    if (!dst) {
        return 0;
    }
    if (!src) {
        return 0;
    }
    ret = dst;
    while ((*dst++ = *src++) != 0) {
    }
    return ret;
}

// cc: PsyQ 4.0
s32 strlen(char *s) {
    s32 n = 0;
    if (!s) {
        return 0;
    }
    while (*s++ != 0) {
        n++;
    }
    return n;
}

// cc: PsyQ 4.0
char tolower(char ch) {
    char c = ch;
    if ((_ctype_ + 1)[c] & _U) {
        c = ch + 0x20;
    }
    return c;
}

// cc: PsyQ 4.0
char toupper(char ch) {
    char c = ch;
    if ((_ctype_ + 1)[c] & _L) {
        c = ch - 0x20;
    }
    return c;
}
