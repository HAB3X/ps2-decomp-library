/* uty: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int UTY_CmpTime(int a0,int a1,int a2,int a3){if((long)a0*(long)a3<=(long)a2*(long)a1)return 1;return 0;}

// cc: ee-gcc2.96 -O2 -G0
void UTY_MemcpyByte(char *d, signed char *s, unsigned int n) {
    unsigned int r = n & 0x1F;
    if (r != 0) {
        do {
            *d++ = *(unsigned char *)s++;
        } while (--r != 0);
    }
    n >>= 5;
    if (n == 0) {
        return;
    }
    do {
        int t0, t1, t2, t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[4] = t0; d[5] = t1; d[6] = t2; d[7] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[8] = t0; d[9] = t1; d[10] = t2; d[11] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[12] = t0; d[13] = t1; d[14] = t2; d[15] = t3;
        d += 0x10;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[4] = t0; d[5] = t1; d[6] = t2; d[7] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[8] = t0; d[9] = t1; d[10] = t2; d[11] = t3;
        t0 = *s++; t1 = *s++; t2 = *s++; t3 = *s++;
        d[12] = t0; d[13] = t1; d[14] = t2; d[15] = t3;
        d += 0x10;
    } while (--n != 0);
}

// cc: ee-gcc2.96 -O2 -G0
void UTY_MemcpyDword(int *d, int *s, unsigned int n)
{
    unsigned int r = n & 0xF;
    int a, b, c, e;

    if (r != 0) {
        do {
            *d++ = *s++;
        } while (--r);
    }
    n >>= 4;
    if (n == 0) return;
    do {
        a = *s++; b = *s++; c = *s++; e = *s++;
        d[0] = a; d[1] = b; d[2] = c; d[3] = e;
        a = *s++; b = *s++; c = *s++; e = *s++;
        d[4] = a; d[5] = b; d[6] = c; d[7] = e;
        a = *s++; b = *s++; c = *s++; e = *s++;
        d[8] = a; d[9] = b; d[10] = c; d[11] = e;
        a = *s++; b = *s++; c = *s++; e = *s++;
        d[12] = a; d[13] = b; d[14] = c; d[15] = e;
        d += 16;
    } while (--n);
}

// cc: ee-gcc2.96 -O2 -G0
void UTY_MemsetDword(int *a0, int a1, unsigned int a2) {
    int *p = a0 + a2;
    unsigned int rem = a2 & 0xF;
    if (rem != 0) {
        do {
            *--p = a1;
        } while (--rem != 0);
    }
    a2 >>= 4;
    if (a2 != 0) {
        do {
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
        } while (--a2 != 0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int UTY_MulDiv(int a, int b, int c) {
    if (c == 0)
        return ((a ^ b) < 0) ? (int)0x80000000 : 0x7FFFFFFF;
    return (int)((long long)a * b / c);
}
