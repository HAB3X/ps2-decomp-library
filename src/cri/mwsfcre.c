/* mwsfcre: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void mwsfcre_CalcWorkStmBuf(MWSFCRE_PRM *prm, Sint32 *sbuf, Sint32 *abuf,
                            Sint32 *vbuf, Sint32 *wk1, Sint32 *wk2, Sint32 *wk3)
{
    Sint32 nstm;
    Sint32 size;

    nstm = prm->nstm;
    size = prm->size;
    if (nstm <= 0) nstm = 1;
    if (prm->mode == 2) {
        Sint32 nsct = size / 16384;
        *sbuf = nsct * nstm * 2048;
        *abuf = 0;
        *vbuf = 0;
        *wk1 = 0;
        *wk2 = 0;
        *wk3 = 0;
    } else if (prm->mode == 3) {
        Sint32 nsct2 = size / 16384;
        *sbuf = nsct2 * nstm * 2048;
        *abuf = 0;
        *vbuf = nsct2 * 1024 + 2048;
        *wk1 = 0;
        *wk2 = 0;
        *wk3 = 0;
    } else {
        Sint32 nsct3 = size / 16384;
        *sbuf = nsct3 * nstm * 2048;
        *abuf = 0;
        *vbuf = nsct3 * 1024 + 2048;
        *wk1 = 24012;
        *wk2 = 24332;
        *wk3 = 33216;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void mwsfcre_CalcFrmRes(struct S_mwsf *a0, int *a1, int *a2, int *a3, int *t0) {
    int t2 = a0->f8;
    int t3 = a0->fC;
    int v1 = t2 / 2;
    *a3 = ((v1 + 31) / 32) * 32;
    *t0 = t3 / 2;
    *a1 = t2;
    *a2 = t3;
}

// cc: ee-gcc2.96 -O2 -G0
int mwsfcre_ConvBufFmtFromMwsfd(int fmt)
{
    int ret;

    if (fmt == 1) {
        ret = 1;
    } else if (fmt == 0) {
        ret = 2;
    } else if (fmt == 2) {
        ret = 2;
    } else if (fmt == 3) {
        ret = 3;
    } else {
        MWSFSVM_Error(D_00457140);
        ret = 3;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFCRE_DestroySfd(void)
{
    if (SFD_Destroy() == 0) return;
    MWSFLIB_SetErrCode(-0x132);
    MWSFSVM_Error(D_004573B8);
}

// cc: ee-gcc2.96 -O2 -G0
int mwsfcre_CheckCprm(MwsfdCreInf *cprm) {
    int ok = 1;

    if (cprm->type == 2) {
        MWSFSVM_Error(E3012100_M1V_Decode_is_not_support_yet);
        ok = 0;
    }
    if ((unsigned int)cprm->bufFmt >= 3U) {
        MWSFSVM_Error(E3012101_Buffer_format_is_invalid);
        ok = 0;
    }
    return ok;
}

// cc: ee-gcc2.96 -O2 -G0
void *mwsfcre_UsrMalloc(int n)
{
    W *w;

    w = GetD003EC7E0_3452B0();
    return w->alloc(w->obj, n);
}

// cc: ee-gcc2.96 -O2 -G0
void mwsfcre_UsrFree(void *p)
{
    W *w;

    w = GetD003EC7E0_3452B0();
    w->freep(w->obj, p);
}
