/* port: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-3.6
static int Contains(const char *set, char c)
{
    while (*set) {
        if (*set++ == c) {
            return 1;
        }
    }
    return 0;
}

// cc: psyq-3.6
static int Digits(char *out, u32 value, u32 base, int upper)
{
    const char *set = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    int n = 0;

    do {
        out[n++] = set[value % base];
        value /= base;
    } while (value);
    return n;
}

// cc: psyq-3.6
int abs(int x)
{
    return x < 0 ? -x : x;
}

// cc: psyq-3.6
void exit(void)
{
    HostExit(0);
}

// cc: PsyQ 4.0
s32 memcmp(const void *first, const void *second, u32 count) {
    const u8 *left = first;
    const u8 *right = second;

    for (; count-- != 0; left++, right++) {
        if (*left != *right) {
            return *left - *right;
        }
    }
    return 0;
}

// cc: unknown
long rename(char *from, char *to) {
    if (!XEM_CARD_DEVICE(from) || !XEM_CARD_DEVICE(to)) {
        return 0;
    }
    return xem_card_result(xem_host_card_rename(from, to));
}

// cc: psyq-3.6
char *strtok(char *s, char *delims)
{
    static char *next;
    char *start;

    if (s == 0) {
        s = next;
    }
    if (s == 0) {
        return 0;
    }
    while (*s && Contains(delims, *s)) {
        s++;
    }
    if (*s == 0) {
        next = 0;
        return 0;
    }
    start = s;
    while (*s && !Contains(delims, *s)) {
        s++;
    }
    next = *s ? s + 1 : 0;
    *s = 0;
    return start;
}

// cc: unknown
int tolower(int c) {
    return c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c;
}

// cc: unknown
int toupper(int c) {
    return c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c;
}

// cc: unknown
static s32 xem_format_digits(char *out, u32 value, u32 base, s32 upper) {
    const char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    s32 n = 0;

    do {
        out[n++] = digits[value % base];
        value /= base;
    } while (value != 0);
    return n;
}
