/* libc2: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
s32 abs(s32 x) {
    return x < 0 ? -x : x;
}

// cc: MASPSX
void *bcopy(u8 *s, u8 *d, s32 n) {
    void *r;
    if (s == 0) {
        return 0;
    }
    r = s;
    while (n > 0) {
        *d++ = *s++;
        n--;
    }
    return r;
}

// cc: MASPSX
void *bzero(char *s, s32 n) {
    void *r;
    if (s == 0) {
        return 0;
    }
    if (n <= 0) {
        return 0;
    }
    r = s;
    while (n > 0) {
        *s++ = 0;
        n--;
    }
    return r;
}

// cc: MASPSX
s32 func_80010220(char *s) {
    return atoi(s);
}

// cc: MASPSX
void func_800105B0(void) {
    if (D_80063D34 > 0) {
        write(1, D_8006CE40, D_80063D34);
        D_80063D34 = 0;
    }
}

// cc: MASPSX
void func_800107A4(u32 seed) {
    D_8006CE60 = seed;
}

// cc: MASPSX
char *func_800108E4(char *s, char c) {
    if (s == 0) {
        return 0;
    }
    do {
        if (*s == c) {
            return s;
        }
    } while (*s++ != 0);
    return 0;
}

// cc: MASPSX
s32 func_80010D04(char c) {
    u8 t = D_80063CA1[(u8)c];
    if (t & 4) {
        return c - '0';
    }
    if (!(t & 3)) {
        return 9999999;
    }
    return tolower(c) - 'a' + 10;
}

// cc: MASPSX
char *itoa(s32 n) {
    func_80029B48(D_8006CE30, D_80056530, n);
    return D_8006CE30;
}

// cc: MASPSX
s32 labs(s32 x) {
    return x < 0 ? -x : x;
}

// cc: MASPSX
char *lsearch(char *key, char *base, s32 *nelp, s32 width, s32 (*compar)(char *, char *)) {
    while (compar(key, base) != 0) {
        base += width;
    }
    return base;
}

// cc: gcc-2.7.2-psx
void* memchr(unsigned char* pMem, unsigned char ch, int len) {
    if (pMem == NULL || len <= 0) {
        return NULL;
    }
    len--;
    while (len >= 0) {
        if (*pMem++ == ch) {
            return pMem - 1;
        }
        len--;
    }   
    return NULL;
}

// cc: MASPSX
void *memcpy(u8 *d, u8 *s, s32 n) {
    void *r;
    if (d == 0) {
        return 0;
    }
    r = d;
    while (n > 0) {
        *d++ = *s++;
        n--;
    }
    return r;
}

// cc: MASPSX
void *memset(char *s, s32 c, s32 n) {
    void *r;
    if (s == 0) {
        return 0;
    }
    if (n <= 0) {
        return 0;
    }
    r = s;
    while (n > 0) {
        *s++ = c;
        n--;
    }
    return r;
}

// cc: gcc-2.7.2-psx
int printf(char* fmt, int a1, int a2, int a3)
{
    &fmt;
    &a2;
    &a3;
    return prnt(1, fmt, &a1);
}

// cc: gcc-2.7.2-psx
int prnt(void *unused, char *control, char *args)
{
    char buf[BUF];
    int ret;
    int dprec;
    int fprec;
    int width;
    char *digs;
    char *fmt;
    char *cp;
    char sign;
    int n;
    int size;
    int flags;
    int prec;
    int realsz;
    int fieldsz;
    int base;
    unsigned long _ulong;
    char *p;

    if (control == 0) {
        return 0;
    }

    fmt = control;
    digs = "0123456789abcdef";
    ret = 0;

    for (;; fmt++) {
        if (*fmt == '\0') {
            return ret;
        }

        if (*fmt == '%') {
            flags = 0;
            prec = -1;
            sign = '\0';
            dprec = 0;
            fprec = 0;
            width = 0;

rflag:
            switch (*++fmt) {
            case '\0':
                return ret;

            case ' ':
                if (!sign) {
                    sign = ' ';
                }
                goto rflag;

            case '#':
                flags |= ALT;
                goto rflag;

            case '*':
                width = va_arg(args, int);
                if (width >= 0) {
                    goto rflag;
                }
                width = -width;
                /* FALLTHROUGH */
            case '-':
                flags |= LADJUST;
                goto rflag;

            case '+':
                sign = '+';
                goto rflag;

            case '.':
                if (*++fmt == '*') {
                    n = va_arg(args, int);
                } else {
                    n = 0;
                    while (isascii(*fmt) && isdigit(*fmt)) {
                        n = 10 * n + to_digit(*fmt++);
                    }
                    --fmt;
                }
                prec = n < 0 ? -1 : n;
                goto rflag;

            case '0':
                flags |= ZEROPAD;
                goto rflag;

            case '1': case '2': case '3': case '4': case '5':
            case '6': case '7': case '8': case '9':
                n = 0;
                do {
                    n = 10 * n + to_digit(*fmt);
                } while (isascii(*++fmt) && isdigit(*fmt));
                width = n;
                --fmt;
                goto rflag;

            case 'L':
                flags |= LONGDBL;
                goto rflag;

            case 'h':
                flags |= SHORTINT;
                goto rflag;

            case 'l':
                flags |= LONGINT;
                goto rflag;

            case 'c':
                cp = buf;
                *cp = va_arg(args, int);
                size = 1;
                sign = '\0';
                break;

            case 'D':
                flags |= LONGINT;
                /* FALLTHROUGH */
            case 'd':
            case 'i':
                _ulong = ARG();
                if ((long)_ulong < 0) {
                    _ulong = -_ulong;
                    sign = '-';
                }
                base = 10;
                goto number;

            case 'n':
                if (flags & LONGINT) {
                    *va_arg(args, long *) = ret;
                } else if (flags & SHORTINT) {
                    *va_arg(args, short *) = ret;
                } else {
                    *va_arg(args, int *) = ret;
                }
                continue;

            case 'O':
                flags |= LONGINT;
                /* FALLTHROUGH */
            case 'o':
                _ulong = ARG();
                base = 8;
                goto nosign;

            case 'p':
                _ulong = (unsigned long)va_arg(args, void *);
                base = 16;
                goto nosign;

            case 's':
                cp = va_arg(args, char *);
                if (cp == 0) {
                    cp = "(null)";
                }
                if (prec >= 0) {
                    p = memchr(cp, 0, prec);
                    if (p != 0) {
                        size = p - cp;
                        if (size > prec) {
                            size = prec;
                        }
                    } else {
                        size = prec;
                    }
                } else {
                    size = strlen(cp);
                }
                sign = '\0';
                break;

            case 'U':
                flags |= LONGINT;
                /* FALLTHROUGH */
            case 'u':
                _ulong = ARG();
                base = 10;
                goto nosign;

            case 'X':
                digs = "0123456789ABCDEF";
                /* FALLTHROUGH */
            case 'x':
                _ulong = ARG();
                base = 16;
                if (flags & ALT && _ulong != 0) {
                    flags |= HEXPREFIX;
                }
nosign:
                sign = '\0';
number:
                if ((dprec = prec) >= 0) {
                    flags &= ~ZEROPAD;
                }
                cp = buf + BUF;
                if (_ulong != 0 || prec != 0) {
                    do {
                        *--cp = digs[_ulong % base];
                        _ulong /= base;
                    } while (_ulong);
                    digs = "0123456789abcdef";
                    if (flags & ALT && base == 8 && *cp != '0') {
                        *--cp = '0';
                    }
                }
                size = buf + BUF - cp;
                break;

            default:
                goto dflt;
            }

            /* field size */
            fieldsz = size + fprec;
            if (sign) {
                fieldsz++;
            }
            if (flags & HEXPREFIX) {
                fieldsz += 2;
            }
            realsz = dprec > fieldsz ? dprec : fieldsz;

            /* right-adjusting blank padding */
            if ((flags & (LADJUST | ZEROPAD)) == 0 && width) {
                for (n = realsz; n < width; n++) {
                    putchar(' ');
                }
            }

            /* prefix */
            if (sign) {
                putchar(sign);
            }
            if (flags & HEXPREFIX) {
                putchar('0');
                putchar(*fmt);
            }

            /* right-adjusting zero padding */
            if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD) {
                for (n = realsz; n < width; n++) {
                    putchar('0');
                }
            }

            /* leading zeroes from decimal precision */
            for (n = fieldsz; n < dprec; n++) {
                putchar('0');
            }

            /* the string or number proper */
            for (n = size; --n >= 0;) {
                putchar(*cp++);
            }

            /* trailing f.p. zeroes */
            while (--fprec >= 0) {
                putchar('0');
            }

            /* left-adjusting padding (always blank) */
            if (flags & LADJUST) {
                for (n = realsz; n < width; n++) {
                    putchar(' ');
                }
            }

            ret += width > realsz ? width : realsz;
            continue;

dflt:
            ret++;
            putchar(*fmt);
        } else {
            putchar(*fmt);
        }
    }
}

// cc: unknown
void putchar(char ch) {
    if (ch != 0x9) {
        if (ch == 0xa) {
            putchar(0xd);
            D_8005A234 = 0;
            write(1, &ch, 1);
            return;
        }
    } else {
        do {
            putchar(0x20);
        } while (D_8005A234 & 0x7);
        return;
    }

    if (_ctype_[ch] & 0x97) {
        D_8005A234++;
    }

    write(1, &ch, 1);
}

// cc: MASPSX
void puts(u8 *s) {
    char c;
    if (s == 0) {
        s = (u8 *)D_80056540;
    }
    while ((c = *s++) != 0) {
        func_800104B4_p(c);
    }
    func_800105B0();
}

// cc: MASPSX
s32 rand(void) {
    D_8006CE60 = D_8006CE60 * 1103515245 + 12345;
    return (D_8006CE60 >> 16) & 0x7FFF;
}

// cc: gcc-2.7.2-psx
void srand(unsigned int seed) {
    RAND_SEED = seed;
}

// cc: MASPSX
char *strcat(char *d, char *s) {
    char *r;
    if (d != 0) {
        if (s == 0) {
            return 0;
        }
        if (d + strlen(d) != s + strlen(s)) {
            r = d;
            while (*d++) {
            }
            d--;
            while ((*d++ = *s++) != 0) {
            }
            return r;
        }
    }
    return 0;
}

// cc: MASPSX
s32 strcmp(char *s1, char *s2) {
    if (s1 == 0 || s2 == 0) {
        if (s1 == s2) {
            return 0;
        }
        if (s1 == 0) {
            return -1;
        }
        return 1;
    }
    while (*s1 == *s2++) {
        if (*s1++ == 0) {
            return 0;
        }
    }
    return *s1 - *(s2 - 1);
}

// cc: MASPSX
char *strcpy(char *dst, char *src) {
    char *r;
    if (dst == 0) {
        return 0;
    }
    if (src == 0) {
        return 0;
    }
    r = dst;
    while ((*dst++ = *src++) != 0) {
    }
    return r;
}

// cc: gcc-2.7.2-psx
int strlen(char* pString) {
    int nLen;
    char chCur;

    nLen = 0;
    if (pString == NULL)
        return 0;

    while (chCur = *pString, pString++, chCur != '\0')
        nLen++;
    return nLen;
}

// cc: gcc-2.7.2-psx
u_char* strncat(u_char* dest, u_char* src, int count) {
    u_char* temp;
    
    if (dest == NULL) {
        return NULL;
    }
    temp = dest;
    if (src == NULL) return NULL;
    while (*dest++) {
    }
    dest--;
    while ((*dest++ = *src++) != 0) {
        if (--count < 0) {
            dest[-1] = '\x00';
            break;
        }   
    }
    return temp;
}

// cc: gcc-2.7.2-psx
u_char* strncpy(u_char* dest, u_char* src, int count) {
    int i;
    u_char* tmp;

    if ((dest == NULL) || (src == NULL)) {
        return NULL;
    }
    tmp = dest;
    for (i = 0; i < count; i++) {
        if ((*dest++ = *src++) == '\x00') {
            for (i=i+1; i < count; i++) {
                *dest++ = '\x00';
            }
            return tmp;
        }
    }
    return tmp;
}

// cc: gcc-2.7.2-psx
char* strstr(const char* str, const char* substr)
{
    const char* s = str;
    bool in_match = false;
    const char* subs = substr;
    const char* candidate = str;

    while (*s) {
        if (*s == *subs) {
            subs++;
            if (*subs == '\0') {
                // Found
                return (char*)candidate; // cast away const
            }
            if (!in_match) {
                candidate = s;
                in_match = true;
            }
        } else {
            subs = substr;
            in_match = false;
        }
        s++;
    }

    // Not found
    return NULL;
}

// cc: MASPSX
char tolower(char c) {
    if (D_80063CA1[(u8)c] & 1) {
        c += 0x20;
    }
    return c;
}

// cc: MASPSX
char toupper(char c) {
    if (D_80063CA1[(u8)c] & 2) {
        c -= 0x20;
    }
    return c;
}
