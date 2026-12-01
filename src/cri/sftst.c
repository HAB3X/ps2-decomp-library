/* sftst: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFTST_GoNextFrame(char *a0, char *a1) {
    long long r, r2;
    if (*(int *)(a0 + 0xC) == 0) {
        r = func_0031DE10(*(long long *)(a0 + 0x130), *(long long *)(a1));
        r2 = func_003B7FE0(r, *(long long *)(a1 + 8));
        *(long long *)(a0 + 0x128) += r2;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void sftst_ModifyHist(int *a0, int a1)
{
    int *s0;
    int i;
    int *v1;
    s0 = a0;
    i = 0;
    if (*(int *)((char *)s0 + 0x10) > 0) {
        v1 = (int *)((char *)s0 + 0x18);
        do {
            *v1 -= a1;
            v1++;
            i++;
        } while (i < *(int *)((char *)s0 + 0x10));
    }
    *(int *)((char *)s0 + 0x1A8) = sftst_CalcMovAve(s0);
}

// cc: ee-gcc2.96 -O2 -G0
int sftst_CalcMovAve(char *a0) {
    int n = *(int *)(a0 + 0x10);
    int sum = 0;
    if (n > 0) {
        int *p = (int *)(a0 + 0x18);
        int i = n;
        do {
            sum += *p++;
        } while (--i);
    }
    return sum / n;
}

// cc: ee-gcc2.96 -O2 -G0
void sftst_DebInit(void) {
    struct S35CB20 buf = *(struct S35CB20 *)D_00459990;
    if (D_003EE320 != 0) {
        func_003A52F0(D_003EE320, 0, D_003EE31C);
        D_003EE328 = D_003EE320;
        func_003A57C4(D_003EE320, buf.b);
        D_003EE328 = D_003EE328 + strlen(buf.b);
        D_003EE32C = D_003EE328;
    }
}
