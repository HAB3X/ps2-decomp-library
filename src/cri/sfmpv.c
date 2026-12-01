/* sfmpv: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sfmpv_SetCondY16(SfMpv *p)
{
    int r;
    int cond;

    if (GetArrayElemA0C_35A1C8(p, 0x1C) == 0) return;
    r = SFHDS_GetColType(p);
    cond = 1;
    if (r != 0) {
        if (r <= 0) {
            if (r == -1) return;
        }
        cond = 0;
    }
    SFD_SetMpvCond(p, 5, cond);
}

// cc: ee-gcc2.96 -O2 -G0
int sfmpv_IsPrepEnd(void *h)
{
    if (func_003554E8(h) || (sfmpv_IsPrepFrmEnough(h) && sfmpv_IsVbvEnough(h))) return 1;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
unsigned int sfmpv_CalcDistance(SfMpv *p, unsigned int v) {
    unsigned int lo0 = p->f0;
    unsigned int r;
    if (v >= lo0 && v < lo0 + p->f4) {
        r = v - lo0;
    } else if (v >= p->f8 && v < p->f8 + p->fC) {
        r = (v - p->f8) + p->f4;
    } else {
        r = 0;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmpv_Concat(SfMpv *p, int n)
{
    if (sfmpv_ConcatSub(p, n) == -1)
        return -1;
    sfmpv_DiscardSec(p, n);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void sfmpv_DiscardSec(void *a0, SjObj *sj) {
    SjChunk ck;

    while (1) {
        sj->vt->getChunk(sj, 1, 4, &ck);
        if (ck.len != 4) break;
        if (MPV_CheckDelim(ck.data) != MPV_DLM_SEC) break;
        sj->vt->putChunk(sj, 0, &ck);
        sfmpv_AddRtotSj(a0, 4);
    }
    sj->vt->ungetChunk(sj, 1, &ck);
}

// cc: ee-gcc2.96 -O2 -G0
int sfmpv_IsTerm(SfMpv *p, int n, int code)
{
    if (code == 0x80) return 1;
    if (n < 5) {
        if (sfmpv_GetTermSrc(p) == 1) return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void sfmpv_SetMvInf(SfdMvInf *mv, int bitRate, MpvPicAtr *pic, int vbv) {
    int t = pic->rate;
    mv->width = pic->width;
    mv->height = pic->height;
    mv->f08 = pic->f08;
    mv->f0C = pic->f0C;
    mv->rate = t;
    mv->bitRate = bitRate;
    mv->vbv = vbv;
}

// cc: ee-gcc2.96 -O2 -G0
void sfmpv_CopyPicUsrInf(SfdUsrBuf *dst, SfdUsrBuf *src)
{
    func_003A5148(dst->buf, src->buf, src->len);
    dst->len = src->len;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmpv_CheckMpvPara(void) {
    int i;
    if ((unsigned int)(D_00766BA8[7] - 1) < 0x10) goto ok;
err:
    return -1;
ok:
    if (D_00766BA8[4] != 0) {
        if (D_00766BA8[8] != 0) goto ret0;
    }
    for (i = 0; i < 2; i++) {
        if (D_00766BD0[i] == 0) goto err;
    }
    for (i = 0; i < D_00766BA8[7]; i++) {
        if (D_00766BD8[i] == 0) goto err;
    }
ret0:
    return 0;
}
