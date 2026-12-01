/* gcc-win32: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
int bcmp (const void *a, const void *b, size_t n) { return memcmp (a, b, n); }

// cc: GCC 2.6.3
char *index (const char *s, int c) { return strchr (s, c); }

// cc: GCC 2.6.3
char *rindex (const char *s, int c) { return strrchr (s, c); }
