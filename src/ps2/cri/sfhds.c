/* sfhds: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFHDS_SetHdr(void *hn, int kind, char *buf, int len, int *out)
{
    *out = 0;
    if (kind != 2) return 0;
    buf -= 6;
    len += 6;
    if (sfhds_IsPrvate2PketStart(buf) == 0) {
        buf -= 2;
        len += 2;
        if (sfhds_IsPrvate2PketStart(buf) == 0) return 0;
    }
    buf -= 12;
    len += 12;
    if (SFHDS_IsSfdHeader(buf, len) == 0) return 0;
    *out = sfhds_SetHdrRaw(hn, buf, len);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
unsigned int sfhds_ReadLong(unsigned char *a0){
  unsigned int v = a0[0];
  v = (v << 8) | a0[1];
  v = (v << 8) | a0[2];
  v = (v << 8) | a0[3];
  return v;
}

// cc: ee-gcc2.96 -O2 -G0
int SFHDS_IsSfdHeader(void *buf, int size)
{
    int r;
    void *h;

    h = SFH_Create(buf, size);
    if (h == 0) return 0;
    if (SFH_IsSfdHeader(h, &r) == 0) r = 0;
    SFH_Destroy(h);
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
void SFHDS_ReprocessHdr(SftimHn *hn) {
    SfdHdInf *hdr = &hn->hdr;
    SfdHdInf *r = (SfdHdInf *)sfhds_GetHd(hn);
    if (r != 0) {
        func_0034D318(hdr, r);
        SFHDS_ProcessHdr(hdr);
        Obj34D8_CopyVec3_From98_To934(hn);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFHDS_ProcessHdr(Hds *p)
{
    void *h;

    h = SFH_Create(p->f94, p->f90);
    if (h == 0) return;
    sfhds_DoProcessHdr(h, p);
    SFH_Destroy(h);
}

// cc: ee-gcc2.96 -O2 -G0
void sfhds_DoProcessHdr(void *h, HdInf *inf)
{
    int ok;
    int ver;
    int rev;
    int rate;
    int tv;

    if (SFH_IsSfdHeader(h, &ok) == 0) ok = 0;
    if (ok == 0) return;
    if (SFH_AnlyHdrToolVer(h, &ver, &rev) == 0) {
        ver = 0;
        rev = 0;
    }
    inf->ver = ver;
    inf->rev = rev;
    tv = ver * 100 + rev;
    if (SFH_AnlyByteRate(h, &rate) == 0) rate = 0;
    if (tv < 0x6E) rate = -rate;
    inf->rate = rate;
    sfhds_AnlyHead(h, inf);
    sfhds_AnlySys(h, inf->sys);
    inf->naud = sfhds_AnlyUsedStmid(h, 0xBD, 0xBD);
    inf->nvid = sfhds_AnlyUsedStmid(h, 0xBF, 0xBF);
    inf->nprv = sfhds_AnlyUsedStmid(h, 0xC0, 0xDF);
    inf->nusr = sfhds_AnlyUsedStmid(h, 0xE0, 0xEF);
    sfhds_AnlyAudio(h, inf->nprv, inf->aud);
    sfhds_AnlyVideo(h, inf->nusr, inf->vid);
    inf->valid = 1;
}

// cc: ee-gcc2.96 -O2 -G0
void sfhds_AnlyHead(void *h, R *r)
{
    int v;

    r->f10 = sfhds_CallN(h, D_0035DC10);
    r->f14 = sfhds_CallN(h, SFH_AnlyPackType);
    v = sfhds_CallN(h, SFH_AnlyPketSizLen);
    r->f18 = v;
    if (v == -1) r->f18 = 2;
    r->f1C = sfhds_CallN(h, SFH_AnlyPackSiz);
}

// cc: ee-gcc2.96 -O2 -G0
void sfhds_AnlySys(void *h, R *r)
{
    r->f0 = sfhds_CallN(h, SFH_AnlyNumElemTot);
    r->f4 = sfhds_CallN(h, SFH_AnlyNumElemAud);
    r->f8 = sfhds_CallN(h, SFH_AnlyNumElemVid);
    r->fC = sfhds_CallN(h, SFH_AnlyNumElemPrv);
    r->f10 = sfhds_CallN(h, SFH_AnlyMaxPlyLenAud);
    r->f14 = sfhds_CallN(h, SFH_AnlyMaxPlyLenVid);
    r->f18 = sfhds_CallN(h, SFH_AnlyMaxFrmNum);
}

// cc: ee-gcc2.96 -O2 -G0
int sfhds_AnlyUsedStmid(void *h, int from, int to)
{
    int exist;
    int i;

    for (i = from; i <= to; i++) {
        if (SFH_IsExistStmId(h, i, &exist) != 0) {
            if (exist != 0) return i;
        }
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void sfhds_AnlyAudio(int h, int p, int *r)
{
    if (p == 0) return;
    r[0] = sfhds_CallS(h, p, SFH_AnlyElemCodecAud);
    r[1] = sfhds_CallS(h, p, SFH_AnlyElemLayer);
    r[2] = sfhds_CallS(h, p, SFH_AnlyElemChNum);
    r[3] = sfhds_CallS(h, p, SFH_AnlyElemSmpHz);
}

// cc: ee-gcc2.96 -O2 -G0
void sfhds_AnlyVideo(int a0, int a1, int *obj) {
    int local;
    int a1b = a1 & 0xFF;
    int r;

    obj[0] = sfhds_CallS(a0, a1, SFH_AnlyElemCodecVid);
    obj[1] = sfhds_CallS(a0, a1, SFH_AnlyElemBitRate);
    if (SFH_AnlyElemPicSz(a0, a1b, &obj[2], &obj[3]) == 0) {
        obj[2] = -1;
        obj[3] = -1;
    }
    obj[4] = sfhds_CallS(a0, a1, SFH_AnlyElemPicRate);
    r = SFH_IsEffFtrInf(a0, a1b, &local);
    if (r == 0) local = 0;
    obj[5] = (local != 0);
    if (local) {
        obj[6] = sfhds_CallS(a0, a1, SFH_AnlyFtrColType);
        obj[7] = sfhds_CallS(a0, a1, SFH_AnlyFtrPicType);
        obj[8] = sfhds_CallS(a0, a1, SFH_AnlyFtrFixFlg);
        obj[9] = sfhds_CallS(a0, a1, SFH_AnlyFtrShcFixFlg);
        obj[10] = sfhds_CallS(a0, a1, SFH_AnlyFtrExpand);
        obj[11] = sfhds_CallS(a0, a1, SFH_AnlyFtrGopN);
        obj[12] = sfhds_CallS(a0, a1, SFH_AnlyFtrGopM);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int sfhds_CallN(int a0, int (*fn)(int, int *)) {
    int local;
    int r = fn(a0, &local);
    if (r != 0) return local;
    return -1;
}

// cc: ee-gcc2.96 -O2 -G0
int sfhds_CallS(int a0, int a1, int (*fn)(int, unsigned char, int *)) {
    int local;
    int r = fn(a0, a1, &local);
    if (r != 0) return local;
    return -1;
}
