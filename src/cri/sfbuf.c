/* sfbuf: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sfbuf_MakeBufPtr(int *d, int *s, int base) {
    int i = 0;
    do {
        int v = s[i];
        d[i] = base;
        i++;
        base = base + v;
    } while (i < 8);
}

// cc: ee-gcc2.96 -O2 -G0
void SFBUF_DestroySj(void *sj)
{
    func_0034BD98(sj, 0);
    func_0034BD98(sj, 1);
    func_0034BD98(sj, 2);
}

// cc: ee-gcc2.96 -O2 -G0
void sfbuf_InitAringBuf(SjBuf *buf, int *a, int *b, int no)
{
    char *d = (char *)&buf[no];
    int *p = (int *)(d + 0x10);
    int *pa = a + no;
    int *pb = b + no;
    int va;
    int vb;
    sfbuf_InitBufData(d, 2, *pb != 0);
    va = *pa;
    vb = *pb;
    do { } while (0);
    p[0] = va;
    p[1] = vb;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void sfbuf_InitUoSjBuf(SjBuf *buf, int *p1, int *p2, int no)
{
    char *d = (char *)&buf[no];
    char *u = d + 0x10;
    sfbuf_InitBufData(d, 3, 1);
    sfbuf_InitUoSj(u);
}

// cc: ee-gcc2.96 -O2 -G0
void sfbuf_InitUoSj(int *p) {
    int i = 2;
    do {
        i--;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (i >= 0);
}

// cc: ee-gcc2.96 -O2 -G0
int SFBUF_SetSupplySj(void *hn, SupInfo *q)
{
    int no;

    if (sfbuf_ChkSupSj(q) != 0) {
        return func_0034DD70(hn, 0xFF000408U);
    }
    if (Obj35C0_IsIndexedSet_1F3C_C380(hn, 1) != 0) {
        no = 0;
    } else if (Obj35C0_IsIndexedSet_1F3C_C380(hn, 2) != 0) {
        no = 1;
    } else if (Obj35C0_IsIndexedSet_1F3C_C380(hn, 3) != 0) {
        no = 2;
    } else {
        no = 0;
    }
    return sfbuf_SetSupplySjSub(hn, q, no);
}

// cc: ee-gcc2.96 -O2 -G0
void sfbuf_SetSupSj(SupBuf *d, SupInfo *q, int *e, int flag)
{
    int cs[4];

    Thunk_func_0033B658(cs);
    e[1] = flag;
    d->inf = *q;
    func_0034C1F8(d->conti);
    d->f20 = 0;
    d->f24 = 0;
    func_003592D0(d->que);
    Thunk_func_0033B670(cs);
}

// cc: ee-gcc2.96 -O2 -G0
void sfbuf_ResetConti(SfBuf *a0) {
    SfConti *s0;
    SfChunk chunk1;
    SfChunk chunk2;
    unsigned int pos;
    s0 = &a0->conti;
    sfbuf_PeekChunk(a0->buf, 1, &chunk1, &chunk2);
    pos = (unsigned int)s0->pos;
    if ((unsigned int)pos < (unsigned int)chunk1.start) {
        goto check2;
    }
    if ((unsigned int)pos < (unsigned int)(chunk1.start + chunk1.len)) {
        return;
    }
check2:
    if ((unsigned int)pos < (unsigned int)chunk2.start) {
        s0->pos = 0;
        s0->next = 0;
        return;
    }
    if ((unsigned int)pos < (unsigned int)(chunk2.start + chunk2.len)) {
        return;
    }
    s0->pos = 0;
    s0->next = 0;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 sfbuf_PeekChunk(SJ sj, Sint32 type, SJCK *ck1, SJCK *ck2)
{
    Sint32 ndata;

    ndata = SJ_GetNumData(sj, type);
    SJ_GetChunk(sj, type, 0x7FFFFFFF, ck1);
    if (ck1->len < ndata) {
        SJ_GetChunk(sj, type, 0x7FFFFFFF, ck2);
        SJ_UngetChunk(sj, type, ck2);
    } else {
        ck2->data = 0;
        ck2->len = 0;
    }
    SJ_UngetChunk(sj, type, ck1);
    return ndata;
}
