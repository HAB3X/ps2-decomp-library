/* adxsjd: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void ADXSJD_TermSupply(void *obj) {
    func_0033C4E8(*(int *)((char *)obj + 4));
    func_0033C290(*(int *)((char *)obj + 4));
}

// cc: ee-gcc2.96 -O2 -G0
void ADXSJD_Start(void *a0) {
    adxsjd_clear(a0);
    *(char *)((char *)a0 + 0x1) = 1;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXSJD_Stop(int *a0) {
    ADXB_Stop(a0[1]);
    *((char *)a0 + 1) = 0;
}

// cc: ee-gcc2.96 -O2 -G0
int adxsjd_get_wr(struct S *p, int *o1, int *o2, int *o3)
{
    int i = 0;
    OBJ *sj0 = p->fC[0];
    int *r = &p->f1C;
    OBJ **q = p->fC;
    OBJ *o;
    int t, u;

    while (i < func_0033CE98(p->f4)) {
        o = *q;
        q++;
        o->vt->f18(o, 0, 0x4000, r);
        r += 2;
        i++;
    }
    *o1 = (p->f1C - func_00339FF8(sj0)) / 2;
    t = p->f20 / 2;
    u = p->f38;
    if (t < u) u = t;
    *o2 = u;
    if (p->f3C >= 0) *o3 = p->f3C - p->f40;
    else *o3 = 0x1FFFFFFF;
    return GetField_F_33CE80(p->f4);
}

// cc: ee-gcc2.96 -O2 -G0
void adxsjd_decexec_end(AdxSjdObj *sjd)
{
    AdxbObj *adxb;
    SfdSj *sji;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int total;
    int bytes;
    int n;
    int ch;

    adxb = sjd->adxb;
    sji = sjd->sji;
    total = ADXB_GetTotalNumSmpl(adxb);
    bytes = ADXB_GetDecDtLen(adxb);
    n = ADXB_GetDecNumSmpl(adxb);
    total -= sjd->decpos;
    if (n >= total) {
        n = total;
    }
    SJ_SplitChunk(&sjd->cki, bytes, &ck, &rest);
    sji->vtbl->putChunk(sji, 0, &ck);
    sji->vtbl->ungetChunk(sji, 1, &rest);
    for (ch = 0; ch < ADXB_GetNumChan(sjd->adxb); ch++) {
        SJ_SplitChunk(&sjd->cko[ch], n * 2, &ck, &rest);
        if (sjd->dfltfunc != 0) {
            sjd->dfltfunc(sjd->dfltobj, ch, ck.data, ck.len);
        }
        sjd->sjo[ch]->vtbl->putChunk(sjd->sjo[ch], 1, &ck);
        sjd->sjo[ch]->vtbl->ungetChunk(sjd->sjo[ch], 0, &rest);
    }
    sjd->total_decsmpl += n;
    sjd->total_decdtlen += bytes;
    sjd->decpos += n;
    sjd->dtrpcnt += n;
    sjd->dtrpdtlen += bytes;
    ADXB_Reset(adxb);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXSJD_GetLpStartOfst(int a0) {
    if (a0 == 0) return 0;
    return Obj33C8_GetField_2C_OrZeroIfNull(*(int *)((char *)a0 + 0x4));
}

// cc: ee-gcc2.96 -O2 -G0
int ADXSJD_GetDefOutVol(char *a0) {
    if (ADXB_GetAinfLen(*(struct ADX_BASIC **)(a0 + 4)) <= 0) {
        return 0;
    }
    if ((unsigned int)(*(unsigned char*)(a0 + 1) - 2) < 2) {
        return ADXB_GetDefOutVol(*(struct ADX_BASIC **)(a0 + 4));
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXSJD_GetDefPan(char *a0, int idx) {
    if (ADXB_GetAinfLen(*(struct ADX_BASIC **)(a0 + 4)) <= 0) {
        return -0x80;
    }
    if ((unsigned int)(*(unsigned char*)(a0 + 1) - 2) < 2) {
        return ADXB_GetDefPan(*(struct ADX_BASIC **)(a0 + 4), idx);
    }
    return -0x80;
}

// cc: ee-gcc2.96 -O2 -G0
char *ADXSJD_GetDataId(AdxSjdObj *sjd)
{
    if (ADXB_GetAinfLen(sjd->adxb) > 0 && (sjd->stat == ADXSJD_STAT_DECODE || sjd->stat == ADXSJD_STAT_DECEND)) {
        return ADXB_GetDataId(sjd->adxb);
    }
    return 0;
}
