/* adx: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADX_DecodeInfoAiff(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk) {
    Sint8 *dt;
    Sint32 lsfreq, lnch, lbps, lnsmpl;
    if (ibuflen < 4096) { *dlen = 0; return -1; }
    dt = func_00340B00(ibuf, &lsfreq, &lnch, &lbps, &lnsmpl);
    if (dt == 0) { return -1; }
    *dlen = dt - ibuf;
    if ((*dlen * 1024) <= 0) { return -1; }
    *sfreq = lsfreq;
    *nch = lnch;
    *bps = lbps;
    *total_nsmpl = lnsmpl;
    *code = -1;
    *blksize = (*nch * *bps) / 8;
    *nsmpl_blk = 1;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADX_DecodeInfoAu(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk, Sint32 *cdc) {
    Sint8 *dt;
    Sint32 lsfreq, lnch, lbps, lnsmpl;
    if (ibuflen < 8) { *dlen = 0; return -1; }
    dt = func_00341480(ibuf, ibuflen, &lsfreq, &lnch, &lbps, &lnsmpl, cdc);
    if (dt == 0) { return -1; }
    *dlen = dt - ibuf;
    if ((*dlen * 1024) <= 0) { return -1; }
    *sfreq = lsfreq;
    *nch = lnch;
    *bps = lbps;
    *total_nsmpl = lnsmpl;
    *code = -1;
    *blksize = (*nch * *bps) / 8;
    *nsmpl_blk = 1;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADX_DecodeInfoSpsd(struct Obj_0033d198 *obj, int a1u, short *out2, char *outNeg1, signed char *out5, signed char *out6, signed char *out7, int *out8, int *out9, int *out10, short *out11) {
 unsigned char type; int v;
 *out2 = obj->unk7 << 4; *out7 = (obj->unk9 & 3) + 1; *out8 = obj->unk2A;
 type = obj->unk8;
 switch (type) {
 case 0: { int d; *out5 = 0x10; d = *out7; *out6 = d << 1; *out10 = 1; *out11 = 0; v = obj->unkC/2; *out9 = v; break; }
 case 1: { int d; *out5 = 8; d = *out7; *out6 = d; *out10 = type; *out11 = type; v = obj->unkC; *out9 = v; break; }
 case 2: case 3: { int d; *out5 = 4; d = *out7; *out6 = d; *out10 = 2; *out11 = 2; v = obj->unkC*2; *out9 = v; break; }
 }
 *out6 = 2; *out10 = 1; *out9 = obj->unkC / 2; *out5 = 0x10; *outNeg1 = -1; return 0; }

// cc: ee-gcc2.96 -O2 -G0
int ADX_DecodeInfoWav(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                    signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, short *pcmfmt)
{
    int i;
    WAVEFORMATEX *fmt;
    int size;

    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, wav_fmt_chunk, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    if (i & 3) {
        return -1;
    }
    fmt = (WAVEFORMATEX *)(buf + i + 8);
    if (fmt->wFormatTag >= 2) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, wav_data_chunk, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    *hdrlen = i + 8;
    size = *(int *)(buf + i + 4);
    *hdrtype = -1;
    *sfreq = fmt->nSamplesPerSec;
    *nch = fmt->nChannels;
    *fmtbps = fmt->wBitsPerSample;
    *blklen = fmt->nBlockAlign;
    *nsmpl = size / *blklen;
    *blksmpl = 1;
    if (*fmtbps == 16) {
        *pcmfmt = ADXB_PCM_16;
    } else if (*fmtbps == 8) {
        *pcmfmt = ADXB_PCM_8;
    } else if (*fmtbps == 4) {
        *blklen = *nch * 2;
        *blksmpl = 4;
        *nsmpl = size / 2 / *nch;
        *fmtbps = 16;
        *pcmfmt = ADXB_PCM_4;
    }
    if (*fmtbps == 0) {
        return -1;
    }
    if (*blklen == 0) {
        return -1;
    }
    if (*nch != 1 && *nch != 2) {
        return -1;
    }
    if (*sfreq == 0) {
        return -1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADX_GetCoefficient(int a0, int a1, short *a2, short *a3) {
    float s = __builtin_sqrtf(2.0f);
    float c = func_003A18F0((float)a0 * 6.2831850051879883f / (float)a1);
    float u = s - c;
    float d = __builtin_sqrtf(2.0f) - 1.0f;
    float w = __builtin_sqrtf((u + d) * (u - d));
    float r = (u - w) / d;
    *a2 = (short)(int)((r + r) * 4096.0f);
    *a3 = (short)(int)(-r * r * 4096.0f);
}

// cc: ee-gcc2.96 -O2 -G0
int ADX_IsAdxFmt(unsigned char *hdr, int size, short *ofst)
{
    int hdrlen;
    int copyright;

    if (size < 16) {
        return 0;
    }
    if ((hdr[1] | (hdr[0] << 8)) != 0x8000) {
        return 0;
    }
    hdrlen = ((hdr[2] << 8) | hdr[3]) + 4;
    /* the six copyright bytes end the header, just before the data */
    copyright = hdrlen - 6;
    if (size < 0x8000) {
        return 0;
    }
    if (memcmp(hdr + copyright, "(c)CRI", 6) != 0) {
        return 0;
    }
    if (ofst != 0) {
        *ofst = hdrlen;
    }
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADX_DecodeInfoExADPCM2(Sint8 *ibuf, Sint32 ibuflen, Sint16 *blksize)
{
    if (ibuflen < 0x12) {
        return -1;
    }
    if ((Uint16)SWP16(*(Uint16 *)ibuf) != 0x8000) {
        return -2;
    }
    if ((Sint16)(((Uint8 *)ibuf)[3] | ((*(Uint16 *)(ibuf + 2) << 8) & ~0xFF)) < 0xE) {
        return -1;
    }
    *blksize = (Sint16)SWP16(*(Uint16 *)(ibuf + 0x10));
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADX_DecodeInfoExVer(Sint8 *ibuf, Sint32 hdlen, Uint8 *ver, Uint8 *rev)
{
    if (hdlen < 20) return -1;
    if ((Uint16)SWAP16(*(Uint16 *)(ibuf + 0)) != 0x8000) return -2;
    if ((Sint16)SWAP16B(ibuf + 2) < 16) return -1;
    *ver = ibuf[18];
    *rev = ibuf[19];
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADX_DecodeInfoExIdly(Sint8 *ibuf, Sint32 hdlen, Sint16 *idly0, Sint16 *idly1)
{
    Uint8 ver, rev;

    if (ADX_DecodeInfoExVer(ibuf, hdlen, &ver, &rev) != 0) return -1;
    if (ver >= 4) {
        if (hdlen < 32) return -1;
        if ((Uint16)SWAP16(*(Uint16 *)(ibuf + 0)) != 0x8000) return -2;
        if ((Sint16)SWAP16B(ibuf + 2) < 28) return -1;
        idly0[0] = SWAP16(*(Uint16 *)(ibuf + 24));
        idly1[0] = SWAP16(*(Uint16 *)(ibuf + 26));
        idly0[1] = SWAP16(*(Uint16 *)(ibuf + 28));
        idly1[1] = SWAP16(*(Uint16 *)(ibuf + 30));
    } else {
        idly1[1] = 0;
        idly0[1] = 0;
        idly1[0] = 0;
        idly0[0] = 0;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADX_DecodeInfoExLoop(unsigned char *hdr, int size, int *lptype, short *nloop, short *lpflg, int *lpstart,
                 int *lpstartofst, int *lpend, int *lpendofst)
{
    const unsigned short *words = (const unsigned short *)hdr;
    unsigned char ver;
    unsigned char flag;
    int ret;
    int need;
    int pos;

    *nloop = 0;
    ret = ADX_DecodeInfoExVer(hdr, size, &ver, &flag);
    if (ret != 0) {
        return ret;
    }
    need = 48;
    if (ver == 4) {
        need = 60;
    }
    if (size < need) {
        return -1;
    }
    if ((unsigned short)SWAP16(words[0]) != 0x8000) {
        return -2;
    }
    if ((short)((words[1] << 8) & 0xFF00 | hdr[3]) < need - 4) {
        return -1;
    }
    pos = 20;
    if (ver == 4) {
        pos = 32;
    }
    *lptype = (short)RD16(hdr, pos);
    pos += 2;
    *nloop = RD16(hdr, pos);
    pos += 2;
    if (*nloop != 1) {
        return -2;
    }
    pos += 2;
    *lpflg = RD16(hdr, pos);
    pos += 2;
    *lpstart = RD32(hdr, pos);
    pos += 4;
    *lpstartofst = RD32(hdr, pos);
    pos += 4;
    *lpend = RD32(hdr, pos);
    pos += 4;
    *lpendofst = RD32(hdr, pos);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADX_DecodeFooter(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen)
{
    if (ibuflen < 0x10) {
        return -1;
    }
    if ((Uint16)SWP16(*(Uint16 *)ibuf) != 0x8001) {
        return -2;
    }
    *dlen = (((Uint8 *)ibuf)[3] | ((*(Uint16 *)(ibuf + 2) << 8) & ~0xFF)) + 4;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADX_CalcHdrInfoLen(int type, int len, int ofst, unsigned int blk)
{
    if (type == 0) {
        return ((len + (ofst + blk) + 33) / blk) * blk - ofst;
    }
    return ((len + (ofst + blk) + 57) / blk) * blk - ofst;
}

// cc: ee-gcc2.96 -O2 -G0
int ADX_DecodeMono4(unsigned char *ibuf, int nblk, short *obuf, short *dly, short k0, short k1,
                    unsigned short *seed, short mul, short add)
{
    unsigned char *p;
    int i;
    int j;
    int hdr;
    int scale;
    int key;
    int b;
    int nib;
    int v;
    int d1;
    int d2;

    p = ibuf;
    d1 = dly[0];
    d2 = dly[1];
    for (i = 0; i < nblk; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i;
        }
        scale = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = *seed * mul + add;
        *seed = key & 0x7FFF;
        p += 2;
        for (j = 0; j < 32; j += 2) {
            b = (signed char)*p;
            nib = b >> 4;
            p++;
            v = ((k0 * d1 + k1 * d2) >> 12) + nib * scale;
            ADX_CLAMP16(v);
            d2 = d1;
            d1 = v;
            *obuf++ = d1;
            b = adx_nibble_tbl[b & 0xF];
            v = ((k0 * d1 + k1 * d2) >> 12) + b * scale;
            ADX_CLAMP16(v);
            d2 = d1;
            d1 = v;
            *obuf++ = d1;
        }
    }
    dly[0] = d1;
    dly[1] = d2;
    return nblk;
}

// cc: ee-gcc2.96 -O2 -G0
int ADX_DecodeSte4AsMono(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add)
{
    unsigned char *p;
    int i;
    int j;
    int n;
    int hdr;
    int scale_l;
    int scale_r;
    int key;
    int bl;
    int br;
    int nibl;
    int nibr;
    int v;
    int l1;
    int l2;
    int r1;
    int r2;

    p = ibuf;
    l1 = dlyl[0];
    l2 = dlyl[1];
    r1 = dlyr[0];
    r2 = dlyr[1];
    n = nblk / 2;
    for (i = 0; i < n; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_l = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = (*seed * mul + add) & 0x7FFF;
        *seed = key;
        hdr = (short)(((*(short *)(p + 18) & 0xFF00) >> 8) | ((*(short *)(p + 18) << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_r = ((hdr ^ key) & 0x1FFF) + 1;
        *seed = (mul * key + add) & 0x7FFF;
        p += 2;
        for (j = 0; j < 32; j += 2) {
            bl = (signed char)p[0];
            nibl = bl >> 4;
            br = (signed char)p[18];
            nibr = br >> 4;
            p++;
            v = ((k0 * l1 + k1 * l2) >> 12) + nibl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + nibr * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            v = (l1 + r1) * 7 / 10;
            ADX_CLAMP16(v);
            *obufl++ = *obufr++ = v;
            bl = adx_nibble_tbl[bl & 0xF];
            br = adx_nibble_tbl[br & 0xF];
            v = ((k0 * l1 + k1 * l2) >> 12) + bl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + br * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            v = (l1 + r1) * 7 / 10;
            ADX_CLAMP16(v);
            *obufl++ = *obufr++ = v;
        }
        p += 18;
    }
    dlyl[0] = l1;
    dlyl[1] = l2;
    dlyr[0] = r1;
    dlyr[1] = r2;
    return nblk;
}

// cc: ee-gcc2.96 -O2 -G0
int ADX_DecodeSte4AsSte(unsigned char *ibuf, int nblk, short *obufl, short *dlyl, short *obufr, short *dlyr,
                 short k0, short k1, unsigned short *seed, short mul, short add)
{
    unsigned char *p;
    int i;
    int j;
    int n;
    int hdr;
    int scale_l;
    int scale_r;
    int key;
    int bl;
    int br;
    int nibl;
    int nibr;
    int v;
    int l1;
    int l2;
    int r1;
    int r2;

    p = ibuf;
    l1 = dlyl[0];
    l2 = dlyl[1];
    r1 = dlyr[0];
    r2 = dlyr[1];
    n = nblk / 2;
    for (i = 0; i < n; i++) {
        hdr = (short)(((*(short *)p & 0xFF00) >> 8) | ((*(short *)p << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_l = ((hdr ^ *seed) & 0x1FFF) + 1;
        key = (*seed * mul + add) & 0x7FFF;
        *seed = key;
        hdr = (short)(((*(short *)(p + 18) & 0xFF00) >> 8) | ((*(short *)(p + 18) << 8) & 0xFF00));
        if (hdr & 0x8000) {
            return i * 2;
        }
        scale_r = ((hdr ^ key) & 0x1FFF) + 1;
        *seed = (mul * key + add) & 0x7FFF;
        p += 2;
        for (j = 0; j < 32; j += 2) {
            bl = (signed char)p[0];
            nibl = bl >> 4;
            br = (signed char)p[18];
            nibr = br >> 4;
            p++;
            v = ((k0 * l1 + k1 * l2) >> 12) + nibl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + nibr * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            *obufl++ = l1;
            *obufr++ = r1;
            bl = adx_nibble_tbl[bl & 0xF];
            br = adx_nibble_tbl[br & 0xF];
            v = ((k0 * l1 + k1 * l2) >> 12) + bl * scale_l;
            ADX_CLAMP16(v);
            l2 = l1;
            l1 = v;
            v = ((k0 * r1 + k1 * r2) >> 12) + br * scale_r;
            ADX_CLAMP16(v);
            r2 = r1;
            r1 = v;
            *obufl++ = l1;
            *obufr++ = r1;
        }
        p += 18;
    }
    dlyl[0] = l1;
    dlyl[1] = l2;
    dlyr[0] = r1;
    dlyr[1] = r2;
    return nblk;
}

// cc: ee-gcc2.96 -O2 -G0
void ADX_DecodeSte4(int a0, int a1, int a2, int a3, int a4, int a5,
                   short k0, short k1, int a8, short d0, short d1)
{
    if (D_003EC660 == 0) {
        ADX_DecodeSte4AsSte(a0, a1, a2, a3, a4, a5, k0, k1, a8, d0, d1);
        return;
    }
    func_003420E0(a0, a1, a2, a3, a4, a5, k0, k1, a8, d0, d1);
}
