/* sftrn: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFTRN_Init(TrTbl *dst, TrTbl *src)
{
    *dst = *src;
    return sftrn_CallTrEntry(src, 0);
}

// cc: ee-gcc2.96 -O2 -G0
int sftrn_CallTrEntry(TrFn **tbl, int idx)
{
    int i;
    int r = 0;

    for (i = 0; i < 15; i++) {
        TrFn *e = *tbl++;
        if (e == 0) break;
        r = e[idx](0, 0, 0, 0);
        if (r != 0) break;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int SFTRN_InitHn(void *a0, char *a1, int **a2) {
    int *s3 = *a2;
    int *q = s3;
    char *p = a1;
    int i;
    for (i = 8; i >= 0; i--) {
        *(int *)(p + 8) = 0;
        sftrn_InitTrData(p, *q);
        p += 0x44;
        q++;
    }
    if (sftrn_BuildAll(a0, s3))
        return func_0034DD70(a0, 0xFF000302);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void sftrn_InitTrData(void *a0, int a1) {
    char *p = (char *)a0;
    int i;
    int *q;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0xC) = a1;
    *(int *)(p + 0x10) = 8;
    for (i = 2, q = (int *)(p + 0x1C); i >= 0; i--) {
        *q = 8;
        q--;
    }
    *(int *)(p + 0x20) = -1;
}

// cc: ee-gcc2.96 -O2 -G0
int sftrn_BuildVideo(void *h, S *s)
{
    sftrn_ConnBufTrn(h, 1, 2);
    Obj35C0_Set_a1_0_a2_C140(h, 2, 3);
    if (s->f10 != 0) {
        sftrn_ConnBufTrn(h, 3, 4);
        Obj35C0_Set_a1_0_a2_C140(h, 4, 5);
        return sftrn_ConnBufTrn(h, 5, 6);
    }
    return sftrn_ConnBufTrn(h, 3, 6);
}

// cc: ee-gcc2.96 -O2 -G0
void sftrn_BuildAudio(char *h, char *s)
{
    sftrn_ConnBufTrn(h, 2, 3);
    Obj35C0_Set_a1_0_a2_C140(h, 3, 4);
    if (*(int *)(s + 0x14) != 0) {
        sftrn_ConnBufTrn(h, 4, 5);
        Obj35C0_Set_a1_0_a2_C140(h, 5, 6);
        sftrn_ConnBufTrn(h, 6, 7);
        return;
    }
    sftrn_ConnBufTrn(h, 4, 7);
}
