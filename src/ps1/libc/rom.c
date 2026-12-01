/* rom: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
char *atob(char *s, int *res)
{
    char *end;

    *res = strtol(s, &end, 10);
    return end;
}

// cc: unknown
double atof(char *s)
{
    return strtod(s, NULL);
}

// cc: unknown
char *bsearch(char *key, char *base, int nel, int width, int (*compar)())
{
    int lo, hi, mid;
    char *p;

    lo = 0;
    hi = nel;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if ((*compar)(base + width * lo, key) < 0)
            lo = mid + 1;
        else
            hi = mid;
    }
    p = base + width * lo;
    if ((*compar)(p, key) == 0)
        return p;
    return NULL;
}

// cc: unknown
void *calloc(unsigned long n, unsigned long size)
{
    void *p;

    if ((p = malloc(size * n)) == 0)
        return 0;
    bzero(p, size * n);
    return p;
}

// cc: unknown
void free(void *ptr)
{
    ((unsigned long *)ptr)[-1] |= 1;
}

// cc: unknown
long labs(long n)
{
    long r;

    if (n >= 0)
        r = n;
    else
        r = -n;
    return r;
}

// cc: unknown
void *malloc(unsigned long size)
{
    int tries = 2;
    unsigned long *p;

    WORDALIGN(size);
    if (heap_initialized == 0) {
        if (heap_top >= heap_end)
            return 0;
        *heap_top = -2;
        heap_rover = heap_top;
        heap_top++;
        if (heap_grow(size) != 0)
            return 0;
        heap_first = heap_rover;
        heap_initialized = 1;
    }
    for (;;) {
        if (*heap_rover & 1) {                    /* free block */
            if (*heap_rover == (size | 1)) {
                *heap_rover = *heap_rover & ~1;
                break;
            }
            if ((size | 1) < *heap_rover) {       /* split */
                heap_rover[(int)size / 4 + 1] = *heap_rover - size - 4;
                *heap_rover = size;
                break;
            }
            if (*heap_rover < size) {             /* too small: merge with the next block or move on */
                p = heap_rover + (*heap_rover >> 2) + 1;
                if (*p == (unsigned long)-2) {
                    if (--tries <= 0) {
                        if (heap_grow(size) != 0)
                            return 0;
                    } else
                        heap_rover = heap_first;
                } else if (*p & 1)
                    *heap_rover = *heap_rover + (*p & ~1) + 4;
                else
                    heap_rover = p;
            }
        } else if (*heap_rover != (unsigned long)-2)
            heap_rover += (*heap_rover >> 2) + 1;
        else {                          /* end of the arena */
            if (--tries <= 0) {
                if ((p = (unsigned long *)heap_grow(size)) != 0)
                    return p;
            } else
                heap_rover = heap_first;
        }
    }
    return heap_rover + 1;
}

// cc: unknown
void *realloc(void *ptr, unsigned long size)
{
    void *new;

    if (ptr == 0) {
        new = malloc(size);
    } else if (size == 0) {
        free(ptr);
    } else {
        new = heap_resize(ptr, size);
        if (new == 0) {
            new = malloc(size);
            if (new != 0) {
                bcopy(ptr, new, size);
                free(ptr);
            }
        }
    }
    return new;
}

// cc: unknown
char *strchr(char *s, int c)
{
    c = (char)c;
    if (s == NULL)
        return NULL;
    do {
        if (*s == c)
            return s;
    } while (*s++);
    return NULL;
}

// cc: unknown
int strcspn(char *s, char *set)
{
    char *start = s;
    char *q;

    for (; *s; s++) {
        for (q = set; *q; q++)
            if (*q == *s)
                break;
        if (*q != '\0')
            break;
    }
    return s - start;
}

// cc: unknown
char *strncat(char *dst, char *src, int n)
{
    char *ret;

    if (dst == NULL || src == NULL)
        return NULL;
    ret = dst;
    while (*dst++)
        ;
    dst--;
    while (*dst++ = *src++) {
        if (--n < 0) {
            *--dst = '\0';
            break;
        }
    }
    return ret;
}

// cc: unknown
char *strncpy(char *dst, char *src, int n)
{
    char *ret;
    int i;

    if (dst == NULL || src == NULL)
        return NULL;
    ret = dst;
    for (i = 0; i < n; i++) {
        if ((*dst++ = *src++) == '\0') {
            while (++i < n)
                *dst++ = '\0';
            return ret;
        }
    }
    return ret;
}

// cc: unknown
char *strpbrk(char *s, char *set)
{
    char *start = s;
    char *q;

    for (; *s; s++)
        for (q = set; *q; q++)
            if (*q == *s)
                return s;
    if (start == s)
        return NULL;
    /* BIOS bug: no return here. The function falls off the end with start still
     * in $v0, so a non-empty string with no match returns the string itself. */
}

// cc: unknown
char *strrchr(char *s, int c)
{
    char *start;

    c = (char)c;
    if (s == NULL)
        return NULL;
    start = s;
    while (*s++)
        ;
    s--;
    do {
        if (*s == c)
            return s;
    } while (start < s--);
    return NULL;
}

// cc: unknown
int strspn(char *s, char *set)
{
    char *start = s;
    char *q;

    for (; *s; s++) {
        for (q = set; *q; q++)
            if (*q == *s)
                break;
        if (*q == '\0')
            break;
    }
    return s - start;
}

// cc: unknown
char *strstr(char *s, char *sub)
{
    int matching;
    char *p;
    char *start;

    matching = 0;
    p = sub;
    start = s;
    for (; *s; s++) {
        if (*s == *p) {
            if (*++p == '\0')
                return start;
            if (!matching) {
                start = s;
                matching = 1;
            }
        } else {
            p = sub;
            matching = 0;
        }
    }
    return NULL;
}

// cc: unknown
double strtod(char *s, char **endp)
{
    double val, scale;
    int flags, exp, e;

    flags = 0;
    exp = 0;
    val = 0.0;
    while (isspace(*s))
        ++s;
    if (*s == '+') {
        ++s;
    } else if (*s == '-') {
        ++s;
        flags = 1;
    }
    for (;;) {
        if (isdigit(*s)) {
            val = val * 10.0 + (*s - '0');
            if (flags & 4)
                exp--;
        } else if (*s == '.') {
            flags |= 4;
        } else {
            break;
        }
        ++s;
    }
    if (*s == 'e' || *s == 'E') {
        e = 0;
        ++s;
        if (*s == '+') {
            ++s;
        } else if (*s == '-') {
            ++s;
            flags |= 2;
        }
        while (isdigit(*s)) {
            if (e < 1000)
                e = e * 10 + *s - '0';
            ++s;
        }
        if (flags & 2)
            exp -= e;
        else
            exp += e;
    }
    if (exp > 350)
        exp = 350;
    else if (exp < -350)
        exp = -350;
    if (endp != NULL)
        *endp = s;
    if (val == 0.0)
        return 0.0;
    scale = 10.0;
    if (exp < 0) {
        scale = 0.1;
        exp = -exp;
    }
    while (exp-- > 0)
        val *= scale;
    return (flags & 1) ? -val : val;
}

// cc: unknown
long strtol(char *s, char **endp, unsigned int base)
{
    unsigned long val, d;
    unsigned long cutoff;
    int sign;

    sign = 1;
    val = 0;
    if (s == NULL)
        return 0;
    while (isspace(*s))
        s++;
    while (*s == '-') {
        s++;
        sign = -sign;
    }
    if (base < 2 || base > 36)
        base = 0;
    if (base == 0)
        base = 10;
    if (*s == '0') {
        s++;
        switch (*s) {
        case 'X':
        case 'x':
            s++;
            base = 16;
            break;
        case 'B':
        case 'b':
            s++;
            base = 2;
            break;
        }
    } else if (toupper(*s) == 'O') {
        s++;
        base = 8;
    }
    if ((d = todigit(*s++)) < base) {
        cutoff = (unsigned long)-1 / base;
        do {
            if (val > cutoff) {
                /* overflow: the handling (LONG_MIN or LONG_MAX by sign) is compiled
                 * out of this build, but the test on sign still shapes the code */
                if (sign < 0)
                    ;
            }
            val *= base;
            val += d;
        } while ((d = todigit(*s++)) < base);
    }
    *endp = --s;
    return val * sign;
}

// cc: unknown
unsigned long strtoul(char *s, char **endp, int base)
{
    unsigned long val, d;

    val = 0;
    if (s == NULL)
        return 0;
    while (isspace(*s))
        s++;
    if (base < 2 || base > 36)
        base = 0;
    if (base == 0)
        base = 10;
    if (*s == '0') {
        s++;
        switch (*s) {
        case 'X':
        case 'x':
            s++;
            base = 16;
            break;
        case 'B':
        case 'b':
            s++;
            base = 2;
            break;
        }
    } else if (toupper(*s) == 'O') {
        s++;
        base = 8;
    }
    while ((d = todigit(*s++)) < base) {
        val *= base;
        val += d;
    }
    *endp = --s;
    return val;
}

// cc: unknown
unsigned long todigit(int c)
{
    unsigned long d;

    c = (char)c;
    if (isdigit(c))
        d = c - '0';
    else if (isalpha(c))
        d = tolower(c) - 'a' + 10;
    else
        d = 9999999;
    return d;
}
