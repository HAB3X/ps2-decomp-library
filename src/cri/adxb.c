/* adxb: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADXB_CheckAu(Sint8 *ibuf) {
    if ((func_003A50B4(ibuf, D_00457050, 4) == 0) || (func_003A50B4(ibuf, D_00457058, 4) == 0)) {
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXB_ExecOneAuUlaw(ADXB adxb)
{
    AdxDecPara *dp;
    Uint16 *pcmbuf_l;
    Uint16 *pcmbuf_r;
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
            pcmbuf_l = (Uint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Uint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = D_003EC460[ibuf[i * 2]];
                    pcmbuf_r[i] = D_003EC460[ibuf[i * 2 + 1]];
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = D_003EC460[ibuf[i]];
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
short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest)
{
    AdxbObj *obj = adxb;

    *wpos = obj->curwpos;
    *room = obj->pcmbsize - obj->curwpos;
    *rest = obj->total_nsmpl - obj->total_ndecsmpl;
    return obj->pcmbuf;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXB_DecodeHeader(AdxbObj *dec, unsigned char *hdr, int size)
{
    if (SWAP16(*(unsigned short *)hdr) == 0x8000) {  /* the ADX mark is read as one halfword */
        return ADXB_DecodeHeaderAdx(dec, hdr, size);
    }
    if (ADXB_CheckSpsd(hdr) != 0) {
        return ADXB_DecodeHeaderSpsd(dec, hdr, size);
    }
    if (ADXB_CheckWav(hdr) != 0) {
        return ADXB_DecodeHeaderWav(dec, hdr, size);
    }
    if (ADXB_CheckAiff(hdr) != 0) {
        return ADXB_DecodeHeaderAiff(dec, hdr, size);
    }
    if (ADXB_CheckAu(hdr) != 0) {
        return ADXB_DecodeHeaderAu(dec, hdr, size);
    }
    if (ADXB_CheckAc3(hdr) != 0) {
        return ADXB_DecodeHeaderAc3(dec, hdr, size);
    }
    return -1;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXB_Reset(int *a0)
{
    if (a0[1] == 3) {
        ADXPD_Reset(a0[2]);
        a0[35] = 0;
        a0[1] = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXB_EvokeExpandSte(ADXB adxb, Sint32 nblk) {
    AdxDecPara *dp;
    ADXPD xpd;
    Sint16 *obuf_l;
    dp = &adxb->dp;
    xpd = adxb->xpd;
    obuf_l = (Sint16 *)dp->pcmbuf;
    obuf_l += dp->wpos;
    ADXPD_EntrySte(xpd, dp->ibuf, nblk * 2, obuf_l, obuf_l + dp->pcmbdist);
    ADXPD_Start(xpd);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXB_CopyExtraBufSte(Sint16 *obuf, Sint32 obsize, Sint32 obdist, Sint32 nxsmpl) {
    memcpy2(obuf, &obuf[obsize], nxsmpl);
    memcpy2(&obuf[obdist], &obuf[obdist + obsize], nxsmpl);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXB_ExecOneWav8(ADXB adxb)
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
                    pcmbuf_l[i] = (ibuf[i * 2] + 0xff80) << 8;
                    pcmbuf_r[i] = (ibuf[i * 2 + 1] + 0xff80) << 8;
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = (ibuf[i] + 0xff80) << 8;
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
void ADXB_ExecOneWav4(ADXB adxb)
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
                    pcmbuf_l[i] = ibuf[i * 4] | (ibuf[i * 4 + 2] << 8);
                    pcmbuf_r[i] = ibuf[i * 4 + 1] | (ibuf[i * 4 + 3] << 8);
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i * 2] | (ibuf[i * 2 + 1] << 8);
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
