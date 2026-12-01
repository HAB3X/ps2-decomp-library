/* functions: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void putchar(s8 c) {
    putchar_add(c);
    putchar_flash();
}

// cc: MASPSX
s32 strncmp(char* s1, char* s2, s32 n) {
    if (s1 == 0 || s2 == 0) {
        if (s1 == s2) {
            return 0;
        }
        if (s1 == 0) {
            return -1;
        }
        return 1;
    }
    while (--n >= 0 && *s1 == *s2++) {
        if (*s1++ == '\0') {
            return 0;
        }
    }
    return n < 0 ? 0 : *s1 - *--s2;
}

// cc: MASPSX
s8 tolower(s8 c) {
    if (D_80075359[(u8)c] & 1) {
        c += 0x20;
    }
    return c;
}

// cc: MASPSX
s8 toupper(s8 c) {
    if (D_80075359[(u8)c] & 2) {
        c -= 0x20;
    }
    return c;
}
