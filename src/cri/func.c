/* func: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7380(int a0) {
    int r1, r2;
    r1 = DIntr();
    r2 = iStartTimerCounter(a0);
    if (r1 != 0)
        EIntr();
    return r2;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7380(int a0) {
    int r1, r2;
    r1 = DIntr();
    r2 = iStartTimerCounter(a0);
    if (r1 != 0)
        EIntr();
    return r2;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7380(int a0) {
    int r1, r2;
    r1 = DIntr();
    r2 = iStartTimerCounter(a0);
    if (r1 != 0)
        EIntr();
    return r2;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7380(int a0) {
    int r1, r2;
    r1 = DIntr();
    r2 = iStartTimerCounter(a0);
    if (r1 != 0)
        EIntr();
    return r2;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7380(int a0) {
    int r1, r2;
    r1 = DIntr();
    r2 = iStartTimerCounter(a0);
    if (r1 != 0)
        EIntr();
    return r2;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7768(int time, void *fn, void *common)
{
    Alarm *p;
    int id;
    int intr;

    if (fn == 0) {
        return 0x80000016;
    }
    intr = DIntr();
    p = AllocAlarm();
    if (p == 0) {
        if (intr) EIntr();
        return 0x80008005;
    }
    id = AllocTimerCounter();
    if (id < 0) {
        FreeAlarm(p);
        if (intr) EIntr();
        return id;
    }
    p->fn = fn;
    p->arg = common;
    p->id = id;
    SetTimerHandler(id, time, AlarmHandler, p);
    func_003B7380(id);
    if (intr) EIntr();
    return (((u_int)p << 4) | (id & 0xFE)) | 1;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7898(int time, void *fn, void *common)
{
    Alarm *p;
    int id;

    if (fn == 0) {
        return 0x80000016;
    }
    p = AllocAlarm();
    if (p == 0) {
        return 0x80008005;
    }
    id = iAllocTimerCounter();
    if (id < 0) {
        FreeAlarm(p);
        return id;
    }
    p->fn = fn;
    p->arg = common;
    p->id = id;
    func_003B7400(id, time, AlarmHandler, p);
    iStartTimerCounter(id);
    return (((u_int)p << 4) | (id & 0xFE)) | 1;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void func_003B79C0(int sys, void *arg)
{
    NotifyHandler *h;
    int n;
    void *oldgp;

    if (sys != 0) {
        h = D_00784048;
        n = 0x20;
    } else {
        h = D_003FBEB8;
        n = D_003FBEBC;
    }
    oldgp = GetGp();
    if (n > 0) {
        NotifyHandler *p = h;
        int c = n;
        do {
            if (p->func != 0) {
                SetGp(p->gp);
                p->func(arg, p->arg);
            }
            c = c - 1;
            p = p + 1;
        } while (c != 0);
    }
    SetGp(oldgp);
}

// cc: ee-gcc2.96 -O2 -G0
void *func_00340B00(void *hdr, Sint32 *sfreq, Sint32 *nch, Sint32 *bps, Sint32 *nsmpl)
{
    Uint8 *pdw;
    Uint8 *pdwEnd;
    Sint32 ck_id;
    Sint32 ck_size;
    Sint32 form_type;
    Sint32 comm_ck_flag;
    Sint32 ssnd_ck_flag;
    Uint32 ssnd_ofst;
    Sint32 exp;
    Sint32 mant;
    void *data;

    pdw = (Uint8 *)hdr;
    data = 0;
    ssnd_ck_flag = 0;
    comm_ck_flag = 0;
    ck_id = RD32(pdw);
    pdw += 4;
    ck_size = RD32(pdw);
    pdw += 4;
    ck_size = SWP32(ck_size);
    form_type = RD32(pdw);
    pdw += 4;
    if (ck_id != 0x4D524F46) {
        return 0;
    }
    if (form_type != 0x46464941) {
        return 0;
    }
    pdwEnd = pdw + ck_size - 4;
    while (pdw < pdwEnd) {
        ck_id = RD32(pdw);
        pdw += 4;
        ck_size = RD32(pdw);
        pdw += 4;
        ck_size = SWP32(ck_size);
        switch (ck_id) {
        case 0x4D4D4F43:                     /* COMM */
            if (comm_ck_flag == 0) {
                if (ck_size < 0x12) {
                    return 0;
                }
                comm_ck_flag = 1;
                *nch = SWP16(RD16(pdw));
                pdw += 2;
                *nsmpl = SWP32(RD32(pdw));
                pdw += 4;
                *bps = SWP16(RD16(pdw));
                pdw += 2;
                exp = SWP16W(RD16(pdw));
                pdw += 2;
                mant = RD16(pdw);
                pdw += 8;
                *sfreq = (Uint16)SWP16W(mant) >> (0x400E - exp);
                if (ssnd_ck_flag != 0) {
                    return data;
                }
            }
            break;
        case 0x444E5353:                     /* SSND */
            if (ssnd_ck_flag == 0) {
                ssnd_ck_flag = 1;
                ssnd_ofst = RD32(pdw);
                pdw += 4;
                ssnd_ofst = SWP32(ssnd_ofst);
                data = pdw + ssnd_ofst;
                if (comm_ck_flag != 0) {
                    return data;
                }
            }
            break;
        default:
            pdw += (ck_size + 1) & -2;
            break;
        }
    }
    return data;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 func_0033E558(Sint8 *ibuf)
{
    if (func_003A50B4(ibuf, D_00456918, 4) == 0 && func_003A50B4(ibuf + 8, D_00456920, 4) == 0) {
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00341A00(ADXB adxb)
{
    AdxDecPara *dp;
    Uint16 *pcmbuf_l;
    Uint16 *pcmbuf_r;
    Uint16 tmp;
    Uint16 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Uint16 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = (Uint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Uint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    tmp = ibuf[i * 2];
                    pcmbuf_l[i] = (tmp >> 8) | (tmp << 8);
                    tmp = ibuf[i * 2 + 1];
                    pcmbuf_r[i] = (tmp >> 8) | (tmp << 8);
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    tmp = ibuf[i];
                    pcmbuf_l[i] = (tmp >> 8) | (tmp << 8);
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch * 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_003412D8(ADXB adxb)
{
    AdxDecPara *dp;
    Sint16 *pcmbuf_l;
    Sint16 *pcmbuf_r;
    Uint8 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Uint8 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = (Sint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Sint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i * 2] << 8;
                    pcmbuf_r[i] = ibuf[i * 2 + 1] << 8;
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i] << 8;
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void *func_00341480(void *hdr, Sint32 hdrlen, Sint32 *sfreq, Sint32 *nch,
                    Sint32 *bps, Sint32 *nsmpl, Sint32 *cdc)
{
    Uint32 magic, hdr_size, data_size, encoding;
    Uint8 *pdw;

    pdw = (Uint8 *)hdr;
    magic = RD32(pdw);
    pdw += 4;
    if ((magic != 0x0064732E) && (magic != 0x646E732E)) {
        return 0;
    }
    hdr_size = RD32(pdw);
    pdw += 4;
    hdr_size = SWP32(hdr_size);
    if (hdrlen < (Sint32)hdr_size) {
        return 0;
    }
    data_size = RD32(pdw);
    pdw += 4;
    data_size = SWP32(data_size);
    encoding = RD32(pdw);
    pdw += 4;
    encoding = SWP32(encoding);
    switch (encoding) {
    case 1:
        *cdc = 2;
        *bps = 8;
        break;
    case 2:
        *cdc = 1;
        *bps = 8;
        break;
    case 3:
        *cdc = 0;
        *bps = 16;
        break;
    default:
        return 0;
    }
    *sfreq = SWP32(RD32(pdw));
    pdw += 4;
    *nch = SWP32(RD32(pdw));
    pdw += 4;
    if (*cdc == 2) {
        *nsmpl = (Sint32)data_size / *nch;
    } else if (*cdc == 1) {
        *nsmpl = (Sint32)data_size / *nch;
    } else if (*cdc == 0) {
        *nsmpl = ((Sint32)data_size / 2) / *nch;
    } else {
        *nsmpl = 0x7FFF0000;
    }
    return (Uint8 *)hdr + hdr_size;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00341A00(ADXB adxb)
{
    AdxDecPara *dp;
    Uint16 *pcmbuf_l;
    Uint16 *pcmbuf_r;
    Uint16 tmp;
    Uint16 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Uint16 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = (Uint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Uint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    tmp = ibuf[i * 2];
                    pcmbuf_l[i] = (tmp >> 8) | (tmp << 8);
                    tmp = ibuf[i * 2 + 1];
                    pcmbuf_r[i] = (tmp >> 8) | (tmp << 8);
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    tmp = ibuf[i];
                    pcmbuf_l[i] = (tmp >> 8) | (tmp << 8);
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch * 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_003412D8(ADXB adxb)
{
    AdxDecPara *dp;
    Sint16 *pcmbuf_l;
    Sint16 *pcmbuf_r;
    Uint8 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Uint8 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = (Sint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Sint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i * 2] << 8;
                    pcmbuf_r[i] = ibuf[i * 2 + 1] << 8;
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i] << 8;
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_0033C548(signed char *str, int len, short *k0, short *k1, short *k2)
{
    int i;
    short a;
    short b;
    short c;

    if (D_003E9D3C == 0)
        func_0033C520();
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    if (str == 0 && len <= 0)
        return 0;
    a = D_00456080[0x100];
    for (i = 0; i < len; i++)
        a = D_00456080[(a * D_00456080[0x80 + str[i]]) % 1024];
    b = D_00456080[0x200];
    for (i = 0; i < len; i++)
        b = D_00456080[(b * D_00456080[0x80 + str[i]]) % 1024];
    c = D_00456080[0x300];
    for (i = 0; i < len; i++)
        c = D_00456080[(c * D_00456080[0x80 + str[i]]) % 1024];
    *k0 = a;
    *k1 = b;
    *k2 = c;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033DBD8(ADXB adxb)
{
    AdxDecPara *dp;
    Sint16 *pcmbuf_l;
    Sint16 *pcmbuf_r;
    Sint16 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Sint16 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = (Sint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Sint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i * 2];
                    pcmbuf_r[i] = ibuf[i * 2 + 1];
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i];
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch * 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.96 -O2 -G0
s32 func_088A53A4(s32 arg0) {
    return func_0880EFF8(arg0, (s32) &D_089B267C, 4) == 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033DBD8(ADXB adxb)
{
    AdxDecPara *dp;
    Sint16 *pcmbuf_l;
    Sint16 *pcmbuf_r;
    Sint16 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Sint16 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = (Sint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Sint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i * 2];
                    pcmbuf_r[i] = ibuf[i * 2 + 1];
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i];
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch * 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 func_0033E558(Sint8 *ibuf)
{
    if (func_003A50B4(ibuf, D_00456918, 4) == 0 && func_003A50B4(ibuf + 8, D_00456920, 4) == 0) {
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 func_0033E8A0(Sint8 *ibuf, Sint32 hdlen, Sint16 *dlen, Sint8 *code,
                      Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq,
                      Sint32 *total_nsmpl, Sint32 *nsmpl_blk)
{
    if (hdlen < 16) return -1;
    if (GET16(ibuf) != 0x8000) return -2;
    *dlen = GET16(ibuf + 2) + 4;
    *code = ibuf[4];
    *blksize = ibuf[5];
    *bps = ibuf[6];
    *nch = ibuf[7];
    *sfreq = GET32(ibuf + 8);
    *total_nsmpl = GET32(ibuf + 12);
    if (*bps == 0) {
        *nsmpl_blk = 0;
    } else {
        *nsmpl_blk = (*blksize * 8 - 16) / *bps;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033F0B8(void) {
    func_003A52F0(D_003EADC0, 0, 0x100);
    D_003EADB8 = 0;
    D_003EADBC = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033F0B8(void) {
    func_003A52F0(D_003EADC0, 0, 0x100);
    D_003EADB8 = 0;
    D_003EADBC = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void *func_00323660(void *a0, void *a1) {
    void *p;
    adxf_SetCmdHstry(1, 0, a0, a1, -1);
    p = adxf_CreateAdxFs();
    if (p != 0) {
        if (func_00323568(p, a0, a1) < 0) {
            func_00323AA0(p);
            p = 0;
        }
    }
    adxf_SetCmdHstry(1, 1, a0, a1, -1);
    return p;
}

// cc: ee-gcc2.96 -O2 -G0
void *func_00323960(void *a0, void *a1) {
    void *s0;
    adxf_SetCmdHstry(2, 0, a0, a1, -1);
    s0 = adxf_CreateAdxFs();
    if (s0 != 0) {
        if (adxf_SetAfsFileInfo(s0, a0, a1) < 0) {
            func_00323AA0(s0);
            s0 = 0;
        }
    }
    adxf_SetCmdHstry(2, 1, a0, a1, -1);
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00323AA0(StmHandle *hn)
{
    void *stm;

    adxf_SetCmdHstry(3, 0, hn, -1, -1);
    if (hn == 0)
        return;
    if (hn->stat == 2)
        OpenStreamHandle(hn);
    stm = hn->stm;
    if (stm != 0) {
        hn->used = 0;
        hn->stm = 0;
        ADXSTM_ReleaseFile(stm);
        ADXSTM_Destroy(stm);
    }
    func_003A52F0(hn, 0, 0x44);
    adxf_SetCmdHstry(3, 1, hn, -1, -1);
}

// cc: ee-gcc2.96 -O2 -G0
void func_00323B80(void) {
    int s0;
    int s1;
    int s2;
    s0 = (int)&D_003EAEC8;
    s1 = 0xF;
    s2 = 1;
    do {
        if (*(char *)s0 == s2) {
            func_00323AA0(s0);
        }
        s1--;
        s0 += 0x44;
    } while (s1 >= 0);
}

// cc: ee-gcc2.96 -O2 -G0
int func_00323CF0(CdReadReq *h, int nsct, void *buf)
{
    SjObj *sj;
    int size;
    int n;

    adxf_SetCmdHstry(4, 0, h, nsct, buf);
    if (h == 0) { func_0033F130(D_00451718); return -3; }
    if (nsct < 0) { func_0033F130(D_00451740); return -3; }
    if (buf == 0) { func_0033F130(D_00451770); return -3; }
    if (h->stat == 2)
        return 0;
    if (h->sj != 0) {
        func_0033F130(D_00451798);
        return -1;
    }
    size = nsct << 11;
    sj = (SjObj *)func_003395A0((int)buf, size, 0);
    if (sj == 0)
        return -2;
    Forward33B658_33E678();
    h->buf = buf;
    h->sj = sj;
    h->size = size;
    if (D_003EB708 == 1)
        Forward3B0640_33F3D0(buf, size);
    Forward33B670_33E690();
    n = adxf_read_sj32(h, nsct, h->sj);
    if (n <= 0) {
        Forward33B658_33E678();
        if (h->sj != 0) {
            h->sj->vt->destroy(h->sj);
            h->sj = 0;
        }
        Forward33B670_33E690();
    }
    h->busy = 0;
    adxf_SetCmdHstry(4, 1, h, nsct, buf);
    return n;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00324040(int *a0) {
    adxf_SetCmdHstry(7, 0, a0, -1, -1);
    if (a0 == 0) {
        func_0033F130(&D_00451858);
        return -3;
    }
    {
        signed char v1 = *((signed char*)a0 + 1);
        if (v1 == 1) {
            return a0[5];
        }
        if (v1 == 3) {
            *((char*)a0 + 1) = 1;
            return a0[5];
        }
        if (a0[1] == 0) {
            func_0033F130(&D_00451880);
            return -1;
        }
        ADXSTM_StopNw(a0[1]);
        *((char*)a0 + 3) = 1;
        adxf_SetCmdHstry(7, 1, a0, -1, -1);
        return a0[5];
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_003241F8(void)
{
    signed char *entry;
    int remaining;
    Forward33B658_33E678();
    entry = D_003EAEC8;
    for (remaining = 15; remaining >= 0; remaining--) {
        if (*entry == 1)
            adxf_ExecOne(entry);
        entry += 0x44;
    }
    Forward33B670_33E690();
}

// cc: ee-gcc2.96 -O2 -G0
int func_003242B0(void *a0, int a1, int a2) {
    adxf_SetCmdHstry(6, 0, a0, (void *)a1, a2);
    if (a0 == 0) {
        func_0033F130((int)D_004518B0);
        return -3;
    }
    if (*(signed char *)((char *)a0 + 1) == 2)
        OpenStreamHandle(a0);
    if (a2 == 0) {
        *(int *)((char *)a0 + 0x14) = a1;
    } else if (a2 == 1) {
        *(int *)((char *)a0 + 0x14) = *(int *)((char *)a0 + 0x14) + a1;
    } else if (a2 == 2) {
        *(int *)((char *)a0 + 0x14) = *(int *)((char *)a0 + 0xC) + a1;
    } else {
        func_0033F130((int)D_004518D8);
        return -3;
    }
    if (*(int *)((char *)a0 + 0x14) < 0)
        *(int *)((char *)a0 + 0x14) = 0;
    else if (*(int *)((char *)a0 + 0xC) < *(int *)((char *)a0 + 0x14))
        *(int *)((char *)a0 + 0x14) = *(int *)((char *)a0 + 0xC);
    adxf_SetCmdHstry(6, 1, a0, (void *)a1, a2);
    return *(int *)((char *)a0 + 0x14);
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_00324500(signed char *a0)
{
    if (a0 == 0) {
        func_0033F130(D_004519F0);
        return -3;
    }
    return a0[1];
}

// cc: ee-gcc2.96 -O2 -G0
void func_00324C90(int arg)
{
    if (D_003C80E0 == 0) {
        int thid = GetThreadId();

        D_003CF9D0 = ChangeThreadPriority(thid, D_003C80B0.a);
        D_003CF9D4 = thid;
        adxm_ResumeThread(D_003C8138);
        D_003C8138;
    }
    D_003C80E0++;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00325240(int a0) {
    int local[12];
    int status;
    if (a0 != 0) {
        iReferThreadStatus(a0, local);
        status = local[0];
        if (status == 4 || status == 0xC)
            iWakeupThread_3B0A40(a0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00325240(int a0) {
    int local[12];
    int status;
    if (a0 != 0) {
        iReferThreadStatus(a0, local);
        status = local[0];
        if (status == 4 || status == 0xC)
            iWakeupThread_3B0A40(a0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00325468(void) {
    struct ThreadParam param;
    param.entry = adxm_vsync_proc;
    param.stack = D_003C99D0;
    param.stackSize = 0x1000;
    param.initPriority = D_003CF9D8;
    param.gpReg = &D_00468CF0;
    D_003C8140 = CreateThread(&param);
    D_003C8140;
    StartThread_3B0BA8(D_003C8140, 0);
    ChangeThreadPriority(D_003C8140, D_003C80B0.d);
}

// cc: ee-gcc2.96 -O2 -G0
void func_00325468(void) {
    struct ThreadParam param;
    param.entry = adxm_vsync_proc;
    param.stack = D_003C99D0;
    param.stackSize = 0x1000;
    param.initPriority = D_003CF9D8;
    param.gpReg = &D_00468CF0;
    D_003C8140 = CreateThread(&param);
    D_003C8140;
    StartThread_3B0BA8(D_003C8140, 0);
    ChangeThreadPriority(D_003C8140, D_003C80B0.d);
}

// cc: ee-gcc2.96 -O2 -G0
void func_00325468(void) {
    struct ThreadParam param;
    param.entry = adxm_vsync_proc;
    param.stack = D_003C99D0;
    param.stackSize = 0x1000;
    param.initPriority = D_003CF9D8;
    param.gpReg = &D_00468CF0;
    D_003C8140 = CreateThread(&param);
    D_003C8140;
    StartThread_3B0BA8(D_003C8140, 0);
    ChangeThreadPriority(D_003C8140, D_003C80B0.d);
}

// cc: ee-gcc2.96 -O2 -G0
void func_00325578(void) {
    struct ThreadParam param;
    param.entry = adxm_mwidle_proc;
    param.stack = D_003CB9D0;
    param.stackSize = 0x2000;
    param.initPriority = D_003CF9D8;
    param.gpReg = &D_00468CF0;
    D_003C814C = CreateThread(&param);
    D_003C814C;
    StartThread_3B0BA8(D_003C814C, 0);
    ChangeThreadPriority(D_003C814C, D_003C80B0.g);
    adxm_SuspendThread(D_003C814C);
    D_003C814C;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00327230(struct SJD *hn)
{
    void *sj;
    int a, b, c, n;
    sj = hn->f4;
    a = Obj33C8_GetField_18(sj);
    b = func_0033D2B8(sj);
    c = func_0033D2C0(sj);
    n = a - hn->f34;
    if (c < n) n = c;
    hn->f2C = hn->f2C + n;
    hn->f30 = hn->f30 + b;
    hn->f34 = hn->f34 + n;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0033C548(signed char *str, int len, short *k0, short *k1, short *k2)
{
    int i;
    short a;
    short b;
    short c;

    if (D_003E9D3C == 0)
        func_0033C520();
    *k0 = 0;
    *k1 = 0;
    *k2 = 0;
    if (str == 0 && len <= 0)
        return 0;
    a = D_00456080[0x100];
    for (i = 0; i < len; i++)
        a = D_00456080[(a * D_00456080[0x80 + str[i]]) % 1024];
    b = D_00456080[0x200];
    for (i = 0; i < len; i++)
        b = D_00456080[(b * D_00456080[0x80 + str[i]]) % 1024];
    c = D_00456080[0x300];
    for (i = 0; i < len; i++)
        c = D_00456080[(c * D_00456080[0x80 + str[i]]) % 1024];
    *k0 = a;
    *k1 = b;
    *k2 = c;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00329E08(StmPly *p)
{
    StmRd *rd;

    Forward33B658_33E678();
    Obj3260_Tramp_003382A0_D320(p->sj, 0);
    Obj3260_Tramp_00338338_D338(p->sj, 0);
    PS2RNA_SetDiscardSw(p->sj, 1);
    ADXSJD_Stop(p->dec);
    if (p->kind == 2) {
        rd = p->rd;
        if (rd != 0) {
            p->rd = 0;
            rd->vt->destroy(rd);
        }
    }
    if (p->buf != 0)
        func_0033C228(p->buf);
    p->rd = 0;
    p->stat = 0;
    p->eos = 0;
    Forward33B670_33E690();
}

// cc: ee-gcc2.96 -O2 -G0
void func_00329ED8(void *a0) {
    if (a0 == 0) {
        func_0033F130((int)D_00452060);
        return;
    }
    if (D_003D1420 != 0) {
        ADXSJD_Stop(*(int **)((char *)a0 + 4));
        (*(void (*)(void *))D_003D1420)(a0);
    }
    if (*(int *)((char *)a0 + 8) != 0)
        ADXSTM_ReleaseFileNw(*(int *)((char *)a0 + 8));
    if (*(signed char *)((char *)a0 + 2) == 4) {
        func_00335950(*(int *)((char *)a0 + 0x94));
        {
            void *o = *(void **)((char *)a0 + 0x14);
            if (o != 0)
                (*(void (**)(void *))(*(char **)o + 0x14))(o);
        }
    }
    func_00329E08(a0);
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_0032DC90(char *a0) {
    if (a0 == 0) {
        Obj33F8_Tramp_0033F130_FCB0(&D_00452B48);
        return -1;
    }
    return *(char *)(a0 + 1);
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032A4E0(char *a0) {
    int v0;

    if (a0) goto nonnull;
    func_0033F130(D_004520D8);
    return -1;
nonnull:
    v0 = a0[1];
    if (v0 >= 2) {
        return Obj3270_GetVia4_Obj33C8_18_77E8(*(void **)(a0 + 4));
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032A4E0(char *a0) {
    int v0;

    if (a0) goto nonnull;
    func_0033F130(D_004520D8);
    return -1;
nonnull:
    v0 = a0[1];
    if (v0 >= 2) {
        return Obj3270_GetVia4_Obj33C8_18_77E8(*(void **)(a0 + 4));
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032A4E0(char *a0) {
    int v0;

    if (a0) goto nonnull;
    func_0033F130(D_004520D8);
    return -1;
nonnull:
    v0 = a0[1];
    if (v0 >= 2) {
        return Obj3270_GetVia4_Obj33C8_18_77E8(*(void **)(a0 + 4));
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032A4E0(char *a0) {
    int v0;

    if (a0) goto nonnull;
    func_0033F130(D_004520D8);
    return -1;
nonnull:
    v0 = a0[1];
    if (v0 >= 2) {
        return Obj3270_GetVia4_Obj33C8_18_77E8(*(void **)(a0 + 4));
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032A4E0(char *a0) {
    int v0;

    if (a0) goto nonnull;
    func_0033F130(D_004520D8);
    return -1;
nonnull:
    v0 = a0[1];
    if (v0 >= 2) {
        return Obj3270_GetVia4_Obj33C8_18_77E8(*(void **)(a0 + 4));
    }
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_0032A9C0(short *a0) {
    if (a0 == 0) {
        func_0033F130(D_00452288);
        return 0;
    }
    return *(short *)((char *)a0 + 0x46);
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_0032AAD8(short *a0) {
    if (a0 == 0) {
        func_0033F130(D_004522E8);
        return 0;
    }
    return *(short *)((char *)a0 + 0x40);
}

// cc: ee-gcc2.96 -O2 -G0
float func_0032AE50(void *a0)
{
    float r = 0.0f;
    void *obj;
    int *vt;
    int num;
    int cnt;
    int total;

    if (a0 == 0) {
        func_0033F130(D_00452438);
        return -1.0f;
    }
    if (func_00329FD0(a0) >= 2) {
        obj = *(void **)((char *)a0 + 0x14);
        if (obj != 0) {
            vt = *(int **)obj;
            num = (*(int (**)(void *, int))((char *)vt + 0x24))(obj, 1);
            cnt = func_0032A5F0(a0);
            total = func_0032A568(a0);
            r = (float)((num / (cnt * 18)) * 32) / (float)total;
        }
    }
    return r;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_0032B0E8(short *a0) {
    if (a0 == 0) {
        func_0033F130(D_004524D0);
        return -1;
    }
    return *(short *)((char *)a0 + 0x60);
}

// cc: ee-gcc2.96 -O2 -G0
void func_0032B340(AdxPly *adxt, int mode)
{
    int x;
    int y;
    int saved;
    int kind;

    if (adxt == 0) {
        func_0033F130(D_00452630);
        return;
    }
    kind = adxt->stat;
    if (mode == adxt->pause) {
        return;
    }
    Forward33B658_33E678();
    adxt->pause = mode;
    if (kind == ADXT_STAT_PLAYING || kind == ADXT_STAT_DECEND) {
        if (mode == 1) {
            Obj3260_Tramp_00338338_D338((int)adxt->rna, 0);
        } else {
            Obj3260_Tramp_00338338_D338((int)adxt->rna, 1);
            adxt->baseVsync = D_003C7418;
        }
        saved = D_003D1408;
        D_003D1408 = 0;
        adxt_GetTime(adxt, &x, &y);
        D_003D1408 = saved;
        adxt->baseCount = (float)x / y * D_003D1454;
    }
    Forward33B670_33E690();
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032B530(AdxPly *adxt)
{
    int x;
    int y;
    int saved;
    int r;

    if (adxt->pause == 0) {
        return 0;
    }
    r = Obj3260_Tramp_003388B0_D468((int)adxt->rna);
    func_0032AF88();
    saved = D_003D1408;
    D_003D1408 = 0;
    adxt_GetTime(adxt, &x, &y);
    D_003D1408 = saved;
    adxt->baseCount = (float)x / y * D_003D1454;
    adxt->baseVsync = D_003C7418;
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032B718(int a0) {
    if (a0 == 0) {
        func_0033F130((int)D_00452688);
        return -1;
    }
    return Obj3270_GetField_2C(*(int *)((char *)a0 + 0x4));
}

// cc: ee-gcc2.96 -O2 -G0
int func_0032D0F8(struct ADXT *adxt)
{
    struct SJ *sj;
    void *x;
    if (adxt == 0) return 0;
    if (adxt->f8 == 0) {
        sj = adxt->f94;
        if (sj == 0) return 0;
        x = sj->f28;
        if (x != 0) return func_00328F30(x);
        return 0;
    }
    return func_00328F30(adxt->f8);
}

// cc: ee-gcc2.96 -O2 -G0
void func_003302B0(void) {
    if (D_003D8404 != 0) {
        D_003D8404(D_003D8408);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00330318(char *name, void *openfn)
{
    int *dev;
    CVFS_INITFN initfn;
    int unused = D_003D8400;

    if (name == 0) {
        Tramp_003302B0_003302E0(D_00453128);
        return;
    }
    if (openfn == 0) {
        Tramp_003302B0_003302E0(D_00453150);
        return;
    }
    dev = addDevice(name, openfn);
    if (dev == 0) {
        Tramp_003302B0_003302E0(D_00453178);
        return;
    }
    initfn = (CVFS_INITFN)dev[1];
    if (initfn != 0) {
        initfn(func_003302B0, 0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00330AD0(void *a0) {
    void (*fn)(int);
    if (a0 == 0) {
        Tramp_003302B0_003302E0(D_004532D8);
        return;
    }
    fn = (void (*)(int))(*(int **)a0)[5];
    if (fn != 0) {
        fn(*(int *)((char *)a0 + 4));
        func_00330910(a0);
        return;
    }
    Tramp_003302B0_003302E0(D_004532F8);
}

// cc: ee-gcc2.96 -O2 -G0
int func_00330B48(int *a0) {
    int s0;
    if (a0 == 0) {
        Tramp_003302B0_003302E0(&D_00453310);
        return 0;
    }
    {
        int (*fp)(int) = (int (*)(int))*(int*)(*(int*)a0 + 0x1C);
        if (fp != 0) {
            s0 = fp(a0[1]);
        } else {
            s0 = 0;
            Tramp_003302B0_003302E0(&D_00453330);
        }
    }
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00330BB0(int *a0) {
    int s0;
    if (a0 == 0) {
        Tramp_003302B0_003302E0(&D_00453348);
        return 0;
    }
    {
        int (*fp)(int) = (int (*)(int))*(int*)(*(int*)a0 + 0x18);
        if (fp != 0) {
            s0 = fp(a0[1]);
        } else {
            s0 = 0;
            Tramp_003302B0_003302E0(&D_00453368);
        }
    }
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00330C18(int *a0) {
    int s0;
    if (a0 == 0) {
        Tramp_003302B0_003302E0(&D_00453380);
        return 0;
    }
    {
        int (*fp)(int) = (int (*)(int))*(int*)(*(int*)a0 + 0x20);
        if (fp != 0) {
            s0 = fp(a0[1]);
        } else {
            s0 = 0;
            Tramp_003302B0_003302E0(&D_004533A0);
        }
    }
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00330CF0(int *a0) {
    int s0 = 3;
    if (a0 == 0) {
        Tramp_003302B0_003302E0(&D_00453430);
        return 3;
    }
    {
        int (*fp)(int) = *(int (**)(int))((char *)(*a0) + 0x2C);
        if (fp != 0) {
            s0 = fp(*(int *)((char *)a0 + 4));
        } else {
            Tramp_003302B0_003302E0(&D_00453450);
        }
    }
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00330E70(int a, int b)
{
    if (a == 0) {
        D_003D8404 = 0;
        D_003D8408 = 0;
    } else {
        D_003D8404 = a;
        D_003D8408 = b;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_00331570(int *a0) {
    int *s0 = a0;
    Forward33B568_33B688();
    if (s0 == 0) {
        func_003B1F28(&D_00453EB0);
    } else if (s0[1] == 1) {
        func_003B1F28(&D_00453ED0);
    } else {
        s0[1] = 1;
    }
    return Forward33B5C8_33B6B8();
}

// cc: ee-gcc2.96 -O2 -G0
void func_00331BF0(void) {
    D_003D8460 = 0;
    while (1) {
        if (D_003D844C != 1) {
            return;
        }
        D_003D8460 = D_003D8460 + 1;
        if (0x19640000U < D_003D8460) {
            func_003B1F28(&D_00453F98);
            return;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00331D40(void) {
    if (D_003D8484 == 1) {
        Forward33B568_33B6A0();
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00331D40(void) {
    if (D_003D8484 == 1) {
        Forward33B568_33B6A0();
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_00331E70(int a0, int a1, int a2) {
    int s0;
    int s1;
    int s2;
    int r;

    s0 = a0;
    s1 = a1;
    s2 = a2;
    func_00331D40(a0, a1, a2);
    r = sceIoctl(s0, s1, s2);
    if (r < 0) {
        func_003B1F28((int)&D_00454110, r);
    }
    func_00331D78();
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00331E70(int a0, int a1, int a2) {
    int s0;
    int s1;
    int s2;
    int r;

    s0 = a0;
    s1 = a1;
    s2 = a2;
    func_00331D40(a0, a1, a2);
    r = sceIoctl(s0, s1, s2);
    if (r < 0) {
        func_003B1F28((int)&D_00454110, r);
    }
    func_00331D78();
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00336330(int a0, int a1) {
    void (*fn)(int, int, int);
    fn = (void (*)(int, int, int))D_003DECFC;
    if (fn != 0) {
        fn(D_003DED00, a1, a0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_00332E68(int *hn)
{
    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    return hn[3];
}

// cc: ee-gcc2.96 -O2 -G0
int func_00332EA0(CdReadHn *hn, int nsct, void *buf)
{
    void *srd;
    int ret;

    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    if (nsct < 0) {
        func_00332808(hn, D_00454470);
        return 0;
    }
    if (buf == 0) {
        func_00332808(hn, D_00454490);
        return 0;
    }
    if (hn->stat == 2)
        return 0;
    if (nsct == 0) {
        hn->stat = 1;
        return 0;
    }
    srd = SRD_Create();
    hn->srd = srd;
    if (srd == 0)
        return 0;
    hn->mode[0] = D_003D9DD0[0];
    hn->mode[1] = D_003D9DD0[1];
    hn->mode[2] = D_003D9DD0[2];
    hn->buf = buf;
    hn->rqsct = MIN(nsct, hn->fsize - hn->ofs);
    func_003B0640(buf, (char *)buf + hn->rqsct * 2048 - 1);
    if (SRD_ReqRdDvd(hn->srd, hn->top + hn->ofs, hn->rqsct, hn->buf, hn->mode) == 0) {
        func_00331070(hn->srd);
        return 0;
    }
    if (D_003D9DD4 == 1) {
        func_00398DA0(0);
        func_00331BF0();
        CdSrd_finishRead();
        SRD_WaitComplete(hn->srd);
        func_00331070(hn->srd);
        hn->srd = 0;
        hn->rdsct = nsct;
        hn->stat = 1;
        ret = hn->rqsct;
        hn->ofs += ret;
    } else {
        hn->stat = 2;
        ret = hn->rqsct;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00333130(signed char *hn)
{
    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    return hn[2];
}

// cc: ee-gcc2.96 -O2 -G0
int func_00333170(char *a0)
{
    char *a1 = a0;
    if (!a1) {
        func_00332808(a0, D_00454458);
        return 0;
    }
    return (a1[2] == 1) ? (*(int *)(a1 + 0x14) << 11) : 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_003332C8(int a0, int a1) {
    int r = 0;
    if (a0 == 0) return 0;
    switch (a1) {
        case 0xC8: r = dvci_getnumtr_upper(); break;
        case 0xC9: r = dvci_getnumtr_lower(); break;
        case 0xCA: r = func_003332A8(); break;
        case 0xCB: r = Forward3331E0_3332B0(); break;
        case 0xCC: r = func_003332A8(); break;
        case 0xCD: r = Forward3331E0_3332B0(); break;
        case 0x12B: r = 1; break;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00333390(char *a0, char *a1) {
    char c;

    func_003A57C4(a1, D_003D9DE0);
    c = *a0;
    if (c != 0x2F && c != 0x5C) {
        func_003A53A8(a1, D_004544E0);
    }
    func_003A53A8(a1, a0);
    if (func_003A5678(a1 + strlen(a1) - 2, D_004544E8) != 0) {
        func_003A53A8(a1, D_004544E8);
    }
    return dvci_to_large_to_yen(a1);
}

// cc: ee-gcc2.96 -O2 -G0
int func_00333438(char c) {
    char r = c;

    if ((unsigned int)(c - 0x61) < 0x1A) {
        r = c - 0x20;
    }
    return (c == 0x5C) ? 0x2F : r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00333470(int a0, int a1) {
    signed char b = a1;
    int r = func_00333438((signed char)a0);
    return (r ^ func_00333438(b)) ? -1 : 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_003334C8(char *s1, char *s2)
{
    int len1, len2, i;

    len1 = strlen(s1);
    len2 = strlen(s2);
    if (len1 != len2) return -1;
    for (i = 0; i < len1; i++) {
        if (func_00333470(s1[i], s2[i]) != 0) return -1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00333A10(int *out, char *name, char *tbl, int num)
{
    int i;

    for (i = 0; i < num; i++) {
        if (func_003334C8(name, tbl + ((D_003D9DC0.f8 << 3) + (D_003D9DC0.fC * i + i))) == 0) {
            out[0] = ((int *)tbl)[i * 2];
            out[1] = ((int *)tbl)[i * 2 + 1];
            return;
        }
    }
    out[0] = 0;
    out[1] = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00336330(int a0, int a1) {
    void (*fn)(int, int, int);
    fn = (void (*)(int, int, int))D_003DECFC;
    if (fn != 0) {
        fn(D_003DED00, a1, a0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_003347D0(int *hn)
{
    if (hn == 0) {
        func_00334008(hn, D_00454960);
        return 0;
    }
    return hn[7];
}

// cc: ee-gcc2.96 -O2 -G0
int func_00333130(signed char *hn)
{
    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    return hn[2];
}

// cc: ee-gcc2.96 -O2 -G0
int func_00334AD0(char *a0)
{
    char *a1 = a0;
    if (!a1) {
        func_00334008(a0, D_00454960);
        return 0;
    }
    return (a1[2] == 1) ? (*(int *)(a1 + 0x28) << 11) : 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_003332C8(int a0, int a1) {
    int r = 0;
    if (a0 == 0) return 0;
    switch (a1) {
        case 0xC8: r = dvci_getnumtr_upper(); break;
        case 0xC9: r = dvci_getnumtr_lower(); break;
        case 0xCA: r = func_003332A8(); break;
        case 0xCB: r = Forward3331E0_3332B0(); break;
        case 0xCC: r = func_003332A8(); break;
        case 0xCD: r = Forward3331E0_3332B0(); break;
        case 0x12B: r = 1; break;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00333470(int a0, int a1) {
    signed char b = a1;
    int r = func_00333438((signed char)a0);
    return (r ^ func_00333438(b)) ? -1 : 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_003334C8(char *s1, char *s2)
{
    int len1, len2, i;

    len1 = strlen(s1);
    len2 = strlen(s2);
    if (len1 != len2) return -1;
    for (i = 0; i < len1; i++) {
        if (func_00333470(s1[i], s2[i]) != 0) return -1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00333A10(int *out, char *name, char *tbl, int num)
{
    int i;

    for (i = 0; i < num; i++) {
        if (func_003334C8(name, tbl + ((D_003D9DC0.f8 << 3) + (D_003D9DC0.fC * i + i))) == 0) {
            out[0] = ((int *)tbl)[i * 2];
            out[1] = ((int *)tbl)[i * 2 + 1];
            return;
        }
    }
    out[0] = 0;
    out[1] = 0;
}

// cc: ee-gcc2.96 -O2 -G0
LSC_OBJ *func_003353F8(SJ_OBJ *sj)
{
    LSC_OBJ *lsc;
    Sint32 crs;
    Sint32 i;

    if (sj == 0) {
        func_00335D40(D_00454BB8);
        return 0;
    }
    Forward33B658_335CE8(&crs);
    lsc = (LSC_OBJ *)lsc_Alloc();
    if (lsc == 0) {
        func_00335D40(D_00454BE8);
        goto unlock;
    }
    lsc->stat = 0;
    lsc->sj = sj;
    lsc->bsize = sj->vtbl->GetNumData(sj, 0) + sj->vtbl->GetNumData(sj, 1);
    lsc->bufmin = lsc->bsize * 8 / 10;
    for (i = 15; i >= 0; i--) {
        lsc->sinfo[i].stat = 0;
    }
    lsc->used = 1;
unlock:
    Forward33B670_335D00(&crs);
    return lsc;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00335530(void *a0) {
    if (a0 != 0) {
        func_00335950();
        *(char *)a0 = 0;
        func_003A52F0(a0, 0, 0x238);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_003358E8(void *a0) {
    void *s0;
    int v;

    s0 = a0;
    if (s0 == 0) {
        func_00335D40(D_00454CA8);
        return;
    }
    if (*(signed char *)((char *)s0 + 1) != 0) {
        func_00335950(s0);
    }
    v = *(int *)((char *)s0 + 0x24);
    if (v > 0) {
        *(signed char *)((char *)s0 + 1) = 2;
    } else {
        *(signed char *)((char *)s0 + 1) = 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00335980(void *a0) {
    void *s0;
    int v0;
    int v1;
    s0 = a0;
    if (!s0) {
        func_00335D40(&D_00454CD8);
        return;
    }
    if (!(v0 = *(signed char *)((char *)s0 + 1))) {
        goto end;
    }
    a0 = (void *)*(int *)((char *)s0 + 0x28);
    *(signed char *)((char *)s0 + 1) = 0;
    if (!a0) {
        goto common_0x2C;
    }
    v1 = *(signed char *)((char *)s0 + 2);
    if (v1 != 1) {
        *(int *)((char *)s0 + 0x2C) = 0;
        goto common_exit;
    }
    ADXSTM_Stop(a0);
    *(signed char *)((char *)s0 + 2) = 0;
common_0x2C:
    *(int *)((char *)s0 + 0x2C) = 0;
common_exit:
    func_00335848(s0);
    *(int *)((char *)s0 + 0x34) = 0;
end:;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_0032DC90(char *a0) {
    if (a0 == 0) {
        Obj33F8_Tramp_0033F130_FCB0(&D_00452B48);
        return -1;
    }
    return *(char *)(a0 + 1);
}

// cc: ee-gcc2.96 -O2 -G0
void func_00335C30(void) {
    if (D_003DA4C4) {
        D_003DA4C4(D_003DA4C8, D_003DA4CC);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00335CA8(int a0, int a1) {
    if (a0 == 0) {
        func_00335D40((int)D_00454FA0);
    } else {
        *(unsigned char *)((char *)a0 + 0x3) = a1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00330E70(int a, int b)
{
    if (a == 0) {
        D_003D8404 = 0;
        D_003D8408 = 0;
    } else {
        D_003D8404 = a;
        D_003D8408 = b;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00335D40(void *fmt, ...) {
    func_003A7AE8(D_003DA4D8, fmt, (char *)__builtin_next_arg(fmt) - 0x38);
    if (D_003DA4D0)
        D_003DA4D0(D_003DA4D4, D_003DA4D8);
}

// cc: ee-gcc2.96 -O2 -G0
void func_00336F48(void)
{
    StmEnt *e;
    char *buf;
    int i;

    if (D_003E0710 == 0) {
        D_003E0708 = 16;
        D_003E070C = 0x41000;
    }
    if (D_003E0714 == 0) {
        D_003E0714 = sceSifAllocIopHeap(D_003E070C + 0x40);
        if (D_003E0714 == 0) {
            func_003260C8(D_00455438, D_003E070C + 0x40);
            for (;;);
        }
        func_003260C8(D_00455480, D_003E070C + 0x40, D_003E0714);
        D_003E0718 = (char *)(((int)D_003E0714 + 0x40) & ~0x3F);
        D_003E071C = 1;
    }
    func_003A52F0(D_003E0768, 0, 0x300);
    buf = D_003E0718;
    for (i = 0; i < D_003E0708; i++) {
        e = &D_003E0768[i];
        e->used = 0;
        if ((int)buf & 0x3F) {
            func_003260C8(D_004554B0);
            for (;;);
        }
        e->f4 = SJUNI_CreateRmt(1, buf, 0x100);
        buf += 0x100;
        if (e->f4 == 0) {
            func_003260C8(D_004554E0);
            for (;;);
        }
        if ((int)buf & 0x3F) {
            func_003260C8(D_00455518);
            for (;;);
        }
        e->obj = func_0033A190(1, D_003E0A68 + i * 0x100, 0x100);
        if (e->obj == 0) {
            func_003260C8(D_00455548);
            for (;;);
        }
        e->buf = buf;
        e->bufSize = 0x4000;
        e->obj->vt->setBuf(e->obj, 0, &e->buf);
        buf += 0x4000;
        e->sjx = SJX_Create(e->obj, e->f4, 1);
        if (e->sjx == 0) {
            func_003260C8(D_00455580);
            for (;;);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_00338B40(void)
{
    if (--D_003E3AC8 != 0) {
        return;
    }
    func_003A52F0(D_003E3AD0, 0, 0x480);
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033A140(void)
{
    if (--D_003E7FE8 != 0) {
        return;
    }
    func_003A52F0(D_003E7FF0, 0, 0xC00);
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033B010(void)
{
    if (--D_003E8DCC == 0) DTX_Finish();
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033B0F0(void *unused, int *out)
{
    char buf[0x10];
    struct SJXE *e;
    int base = (int)out + 0x10;
    struct ENT *q;
    int w;
    int n = 0;
    int i;

    Forward33B658_3389F8();
    for (i = 0, e = D_003E8DE8; i < 0x20; e++) {
        if (e->f0 != 1) { i++; continue; }
        q = (struct ENT *)(n * 0x10 + base);
        for (;;) {
            struct SJ *sj;
            if (n == 0x80) goto done;
            sj = e->f4;
            sj->vt->f18(sj, e->fC, 0x7FFFFFFF, buf);
            if (*(int *)(buf + 4) == 0) break;
            q->f0 = 0;
            n++;
            w = e->f10;
            q->f1 = e->fC;
            q->f4 = w;
            do { } while (0);
            q->f2 = e->f2;
            *(T8 *)q->f8 = *(T8 *)buf;
            q++;
        }
        i++;
    }
done:
    Forward33B670_338A10();
    *out = n;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033B0F0(void *unused, int *out)
{
    char buf[0x10];
    struct SJXE *e;
    int base = (int)out + 0x10;
    struct ENT *q;
    int w;
    int n = 0;
    int i;

    Forward33B658_3389F8();
    for (i = 0, e = D_003E8DE8; i < 0x20; e++) {
        if (e->f0 != 1) { i++; continue; }
        q = (struct ENT *)(n * 0x10 + base);
        for (;;) {
            struct SJ *sj;
            if (n == 0x80) goto done;
            sj = e->f4;
            sj->vt->f18(sj, e->fC, 0x7FFFFFFF, buf);
            if (*(int *)(buf + 4) == 0) break;
            q->f0 = 0;
            n++;
            w = e->f10;
            q->f1 = e->fC;
            q->f4 = w;
            do { } while (0);
            q->f2 = e->f2;
            *(T8 *)q->f8 = *(T8 *)buf;
            q++;
        }
        i++;
    }
done:
    Forward33B670_338A10();
    *out = n;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0033B218(void)
{
    if (D_003E8DD4 == 0) {
        func_003A52F0(D_003E9070, 0, 0x8D0);
        DTX_Init();
        D_003E906C = 0x880;
        D_003E8DD8 = (int)(D_003E9070 + 0x40) & ~0x3F;
        if (D_003E8DDC == 0) {
            D_003E8DDC = sceSifAllocIopHeap(0x8D0);
            if (D_003E8DDC == 0) {
                func_003260C8(D_00455DC8);
                while (1) {
                }
            }
        }
        D_003E8DE0 = (D_003E8DDC + 0x40) & ~0x3F;
        D_003E9068 = func_00332178(0, D_003E8DD8, D_003E8DE0, D_003E906C);
        if (D_003E9068 == 0) {
            func_003260C8(D_00455DF8);
            while (1) {
            }
        }
        func_00332378(D_003E9068, sjx_rcvcbf, 0);
        func_00332388(D_003E9068, func_0033B0F0, 0);
        DTX_CallUrpc(3, 0, 0, 0, 0);
    }
    D_003E8DD4++;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void func_0039DF50(void *pic, char *mv, int p3, int *tbl, int idx,
                   int mtype, int p7, int p8,
                   int p9, int p10, int p11)
{
    int r;
    int *m;

    if (mtype == 1) {
        if (p7 == 0 && p10 == 0) {
            int *q;
            r = func_0039EAA8(pic, 1);
            q = (int *)(idx * 4 + (unsigned int)tbl);
            q[0] = r;
            q[2] = r;
        }
        m = (int *)(mv + idx * 8);
        _motionVector(pic, m, p3, p8, p9, p10, p11, 0);
        m[4] = m[0];
        m[5] = m[1];
    } else {
        int *w;
        int off;
        r = func_0039EAA8(pic, 1);
        w = (int *)(idx * 4 + (unsigned int)tbl);
        off = idx * 8;
        w[0] = r;
        _motionVector(pic, (int *)(mv + off), p3, p8, p9, p10, p11, 0);
        r = func_0039EAA8(pic, 1);
        off = off + 0x10;
        w[2] = r;
        _motionVector(pic, (int *)(mv + off), p3, p8, p9, p10, p11, 0);
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_0039C140(int chan, MpegDmaRest *p)
{
    D_STAT = 0x10;
    if (p->qwc == 0) {
        GH_SYNC();
        GH_EI();
        return 1;
    }
    if (p->qwc > 0xFFFF) {
        D4_MADR = p->madr;
        D4_QWC  = 0xFFFF;
        D4_CHCR = 0x101;
        p->madr = (p->madr + 0xFFFF0) & 0x0FFFFFFF;
        p->qwc  = p->qwc - 0xFFFF;
    } else {
        D4_MADR = p->madr;
        D4_QWC  = p->qwc;
        D4_CHCR = 0x101;
        p->qwc  = 0;
    }
    GH_SYNC();
    GH_EI();
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
cbfn func_0039AAD8(void *m, int cbid, cbfn func, void *data)
{
    Ctx *c = *(Ctx **)((char *)m + 0x40);
    cbfn old;

    old = c->cb[cbid].func;
    c->cb[cbid].func = func;
    c->cb[cbid].data = data;
    c->cb[cbid].gp = GetGp();
    return old;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00360D28(int a0) {
    int *p = GetD003EEA90_360D18();
    *p = a0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0036CD18(void) {
    if (D_003F2004) {
        return D_003F2004();
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_0036CD18(void) {
    if (D_003F2004) {
        return D_003F2004();
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_088A2410(void *arg0) {
    if (D_09A0D250 != 0) {
        ((void (*)(void *))D_09A0D250)(arg0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_00368EE0(int *a0, int a1){
  int v = a1;
  a0[2] = v;
  if (v != 0) {
    v = a0[0];
    if (v != 0)
      v = ((int (*)(int))v)(a0[1]);
  }
  return v;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00369FB8(MpvHandle *hn, SjObj *sj)
{
    int err;
    int r;

    if (Obj0000_Set_D_00766D44_Check_Field_188_NE_2(hn) != 0) {
        return func_00369F20(0, 0xFF03020A);
    }
    err = 0xFF030305;
    for (;;) {
        r = MPV_GoNextDelimSj(sj);
        if (r == 0) {
            break;
        }
        if (r & (MPV_DLM_PSC | MPV_DLM_GSC | MPV_DLM_SHC | MPV_DLM_SEC)) {
            err = 0;
            break;
        }
        if (func_0036BDA0(sj, 1, 4) != 4) {
            break;
        }
    }
    return func_00369F20(hn, err);
}

// cc: ee-gcc2.96 -O2 -G0
int func_00368EE0(int *a0, int a1){
  int v = a1;
  a0[2] = v;
  if (v != 0) {
    v = a0[0];
    if (v != 0)
      v = ((int (*)(int))v)(a0[1]);
  }
  return v;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00369130(void *a0) {
    int v = -1;
    *(int *)((char *)a0 + 0x0) = v;
    *(int *)((char *)a0 + 0x4) = v;
    *(int *)((char *)a0 + 0x8) = v;
    *(int *)((char *)a0 + 0xC) = v;
    *(int *)((char *)a0 + 0x10) = v;
    *(int *)((char *)a0 + 0x14) = v;
    *(int *)((char *)a0 + 0x18) = v;
    *(int *)((char *)a0 + 0x1C) = v;
}

// cc: ee-gcc2.96 -O2 -G0
void func_00369130(void *a0) {
    int v = -1;
    *(int *)((char *)a0 + 0x0) = v;
    *(int *)((char *)a0 + 0x4) = v;
    *(int *)((char *)a0 + 0x8) = v;
    *(int *)((char *)a0 + 0xC) = v;
    *(int *)((char *)a0 + 0x10) = v;
    *(int *)((char *)a0 + 0x14) = v;
    *(int *)((char *)a0 + 0x18) = v;
    *(int *)((char *)a0 + 0x1C) = v;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00368EE0(int *a0, int a1){
  int v = a1;
  a0[2] = v;
  if (v != 0) {
    v = a0[0];
    if (v != 0)
      v = ((int (*)(int))v)(a0[1]);
  }
  return v;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00369FB8(MpvHandle *hn, SjObj *sj)
{
    int err;
    int r;

    if (Obj0000_Set_D_00766D44_Check_Field_188_NE_2(hn) != 0) {
        return func_00369F20(0, 0xFF03020A);
    }
    err = 0xFF030305;
    for (;;) {
        r = MPV_GoNextDelimSj(sj);
        if (r == 0) {
            break;
        }
        if (r & (MPV_DLM_PSC | MPV_DLM_GSC | MPV_DLM_SHC | MPV_DLM_SEC)) {
            err = 0;
            break;
        }
        if (func_0036BDA0(sj, 1, 4) != 4) {
            break;
        }
    }
    return func_00369F20(hn, err);
}

// cc: ee-gcc2.96 -O2 -G0
void func_0036BF60(int a0) {
    int s0;

    func_0036BFB0(a0);
    s0 = a0;
    if (s0) {
        UTY_MemcpyDword(s0, &D_003F1AC8, 0x100);
        D_003F1ABC = (int *)(s0 + 0x180);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_0036BFB0(void)
{
    unsigned char *p;
    int i;
    int fill;

    p = D_003F1AC8;
    i = 0x17F;
    do {
        *p++ = 0;
        i--;
    } while (i >= 0);

    i = 0;
    do {
        *p++ = (unsigned char)i;
        i++;
    } while (i < 0x100);

    fill = -1;
    i = 0x17F;
    do {
        *p++ = (unsigned char)fill;
        i--;
    } while (i >= 0);

    D_003F1ABC = D_003F1C48;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00344BF0(unsigned int fmt)
{
    int ret;

    switch (fmt) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    default:
        ret = 3;
        break;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00344C30(int a0)
{
    int r;

    if (a0 == 2) {
        r = 2;
    } else if ((unsigned int)a0 < 3) {
        if (a0 == 1) {
            r = 1;
        } else {
            MWSFSVM_Error(D_00457890);
            r = 1;
        }
    } else {
        if (a0 == 3) {
            r = 3;
        } else if (a0 == 4) {
            r = 4;
        } else {
            MWSFSVM_Error(D_00457890);
            r = 1;
        }
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00344BF0(unsigned int fmt)
{
    int ret;

    switch (fmt) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    default:
        ret = 3;
        break;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00344C30(int a0)
{
    int r;

    if (a0 == 2) {
        r = 2;
    } else if ((unsigned int)a0 < 3) {
        if (a0 == 1) {
            r = 1;
        } else {
            MWSFSVM_Error(D_00457890);
            r = 1;
        }
    } else {
        if (a0 == 3) {
            r = 3;
        } else if (a0 == 4) {
            r = 4;
        } else {
            MWSFSVM_Error(D_00457890);
            r = 1;
        }
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00347160(unsigned int flag)
{
    int ret = 1;

    switch (flag) {
    case 0:
        ret = 0;
        break;
    case 1:
        break;
    default:
        MWSFSVM_Error(D_00458928);
        break;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0034CAD0(int a0, int a1) {
    int buf[8];
    SFBUF_RingGetRead(a0, a1, buf);
    return buf[1] + buf[3];
}

// cc: ee-gcc2.96 -O2 -G0
int func_0034CAD0(int a0, int a1) {
    int buf[8];
    SFBUF_RingGetRead(a0, a1, buf);
    return buf[1] + buf[3];
}

// cc: ee-gcc2.96 -O2 -G0
void func_0034D2D8(SftimHn *hn) {
    SfdHdInf *p = (SfdHdInf *)sfhds_GetHd(hn);
    if (p != 0) {
        func_0034D318(p, &hn->hdr);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void func_0034D318(SfdHdInf *dst, SfdHdInf *src) { *dst = *src; }

// cc: ee-gcc2.96 -O2 -G0
int func_0034E140(void)
{
    int r;
    if (func_0034E1B0() != 0) {
        for (;;)
            ;
    }
    r = sfd_InitPool(8, &D_00762058);
    if (r != 0)
        return func_0034DD70(0, 0xFF000D01);
    D_003EE2E8 = 0;
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int func_003505F8(void)
{
    int r;

    SFMPVP_Init();
    if (func_003506D8() != 0) {
        for (;;) {
        }
    }
    r = M2vDec_init(8, D_00762868);
    if (r != 0) {
        return func_0034DD70(0, r == (int)0xFF03FF05 ? (int)0xFF000F13 : (int)0xFF000F01);
    }
    func_003A52F0(D_00766BA8, 0, 0x24);
    func_003A52F0(D_00766BD0, 0, 8);
    func_003A52F0(D_00766BD8, 0, 0x40);
    D_003EE2EC = 0;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00355E88(ViBuf *b)
{
    WaitSema(b->sema);
    b->active = 0;
    func_00355880(5);
    b->f1C = D4_MADR;
    b->f20 = D4_TADR;
    b->f24 = D4_QWC;
    b->f28 = D4_CHCR;
    while ((VIF1_STAT & 0xF0) != 0) {
    }
    setD3_CHCR(0);
    b->f2C = D3_MADR;
    b->f30 = D3_QWC;
    b->f34 = D3_CHCR;
    b->f38 = VIF1_FBRST;
    b->f3C = VIF1_STAT;
    SignalSema(b->sema);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int func_00357068(void *a0, void *a1) {
    unsigned int x = *(int *)((char *)a0 + 0x4C) - 3;
    if (x >= 2) {
        return 0;
    }
    SFTIM_Pause();
    return sfpl2_TrPause(a0, a1);
}

// cc: ee-gcc2.96 -O2 -G0
void func_0035BB60(struct S_35BB60 *a0, long a1) {
    a0->f0 += a1;
    a0->f8 = (a1 < a0->f8) ? a1 : a0->f8;
    a0->f10 = (a0->f10 < a1) ? a1 : a0->f10;
    a0->f18++;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0035C480(char *a0) {
    func_003A52F0(a0 + 0x18, 0, 0xF0);
    *(int *)(a0 + 0x14) = 0;
    *(int *)(a0 + 0x19C) += 1;
}

// cc: ee-gcc2.96 -O2 -G0
int func_0035CA08(int *a0, int a1)
{
    int *sp = a0 + 5;
    int slot = *sp;
    int r;
    a0[(slot % a0[4]) + 6] = a1;
    *sp = slot + 1;
    r = sftst_CalcMovAve(a0);
    a0[0x1A4 / 4] = r;
    a0[0x1A8 / 4] = r;
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
void *func_0035FEF0(void) {
    int *s0 = (int *)sfxzmv_SearchFreeHn();
    if (s0 == 0) return 0;
    sfxzmv_InitHn((int)s0);
    D_003EE800 += 1;
    *s0 = 1;
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0035FE20(char *p, int n, int k)
{
    *(int *)(p + 0x8) = *(int *)(p + 0x8) - n;
    *(int *)(p + 0x0) = *(int *)(p + 0x0) + n * *(int *)(p + 0x4) + k;
}

// cc: ee-gcc2.96 -O2 -G0
void *func_0035FEF0(void) {
    int *s0 = (int *)sfxzmv_SearchFreeHn();
    if (s0 == 0) return 0;
    sfxzmv_InitHn((int)s0);
    D_003EE800 += 1;
    *s0 = 1;
    return s0;
}

// cc: ee-gcc2.96 -O2 -G0
void func_0035BB60(struct S_35BB60 *a0, long a1) {
    a0->f0 += a1;
    a0->f8 = (a1 < a0->f8) ? a1 : a0->f8;
    a0->f10 = (a0->f10 < a1) ? a1 : a0->f10;
    a0->f18++;
}
