/* shims: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq.
void FUN_8005bd24(const void *s, void *d, unsigned int n)
{
    static int use_memmove = -1;
    if (use_memmove < 0) {
        const char *env = getenv("PORT_LZ_MEMMOVE");
        use_memmove = env && *env == '1';
    }
    if (use_memmove) memmove(d, s, n);
    else psx_bcopy(s, d, n);
}

// cc: psyq.
void *mcpy(void *d, const void *s, size_t_ n) { return memcpy(d, s, n); }

// cc: psyq.
void *memfill(void *d, int c, size_t_ n) { return memset(d, c, n); }

// cc: psyq.
void *memset_(void *d, int c, size_t_ n) { return memset(d, c, n); }

// cc: psyq.
static void psx_bcopy(const void *s, void *d, unsigned int n) {
    const volatile unsigned char *src = s;
    unsigned char *dst = d;
    while (n--) *dst++ = *src++;
}
