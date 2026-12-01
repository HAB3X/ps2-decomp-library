/* adxt: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void ADXT_VsyncProc(void) {
    adxt_vsync_cnt += 1;
    ADXT_ExecServer();
}

// cc: ee-gcc2.96 -O2 -G0
int adxt_exec_main_nothrd(void *arg) {
    adxt_exec_tsvr(0);
    adxt_exec_fssvr(0);
    adxt_exec_main_thrd(0);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_EntryAfs(AdxtObj *adxt, int afs, int fid) {
    LscObj *lsc = adxt->lsc;
    char text[16];
    void *dir;
    int ofst;
    int nsct;
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080855 ADXT_EntryAfs: parameter error");
        return;
    }
    if (ADXF_GetFnameRangeEx(afs, fid, adxt->fnbuf, &dir, &ofst, &nsct) == 0) {
        LSC_EntryFileRange(lsc, ADXF_GetFnameFromPt(afs), dir, ofst, nsct);
    } else {
        ADXERR_ItoA2(afs, fid, text, sizeof(text));
        ADXERR_CallErrFunc2("E0071301 ADXT_EntryAfs: can't entry ", text);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_SetSeamlessLp(AdxtObj *adxt, int enable) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080851 ADXT_SetSeamlessLp: parameter error");
        return;
    }
    LSC_SetLpFlg(adxt->lsc, enable);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_GetNumFiles(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080854 ADXT_GetNumFiles: parameter error");
        return -1;
    }
    return LSC_GetNumStm(adxt->lsc);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_ResetEntry(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1("E02080849 ADXT_ResetEntry: parameter error");
        return;
    }
    /* matching construct: manual — early return (not an if block) lets ee-gcc emit the tail call */
    if (adxt->stat != 0) {
        return;
    }
    LSC_ResetEntry(adxt->lsc);
}

// cc: ee-gcc2.96 -O2 -G0
void adxt_disp_rna_stat(AdxtObj *adxt)
{
    Ps2Rna *rna = adxt->rna;
    void *sjrmt = PS2RNA_GetSjRmt(rna, 0);
    SfdSj *sjuni = PS2RNA_GetSjUni(rna, 0);
    int ntmp1 = sjuni->vtbl->getNumData(sjuni, SJ_LIN_DATA);
    int ntmp0 = sjuni->vtbl->getNumData(sjuni, SJ_LIN_FREE);
    int niop1 = SJRMT_GetNumData(sjrmt, SJ_LIN_DATA);
    int niop0 = SJRMT_GetNumData(sjrmt, SJ_LIN_FREE);

    scePrintf(ntmp0_4d_ntmp2_4d_sum_4d, ntmp1, ntmp0, ntmp1 + ntmp0);
    scePrintf(niop0_4d_niop2_4d_sum_4d, niop1, niop0, niop1 + niop0);
    scePrintf(stat_4d_ttl_4d, adxt->stat, ntmp1 + ntmp0 + niop1 + niop0);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_DestroyAll(void)
{
    AdxtObj *adxt = adxt_obj;
    int i;

    for (i = ADXT_MAX_OBJ - 1; i >= 0; i--, adxt++) {
        if (adxt->used == 1) {
            ADXT_Destroy(adxt);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void adxt_start_sj(AdxtObj *adxt, SfdSj *sji)
{
    int i;

    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->reset(adxt->sjo[i]);
    }
    ADXSJD_SetInSj(adxt->sjd, sji);
    adxt->sji = sji;
    ADXSJD_Start(adxt->sjd);
    /* matching construct: statement-order sweep — lesct is written before trpnsmpl */
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->lesct = 0x7fffffff;
    adxt->trpnsmpl = -1;
    adxt->lpcnt = 0;
    adxt->pstready_flag = 0;
    adxt->vtime = 0;
    adxt->decofst = 0;
    adxt->vbase = adxt_vsync_cnt;
    if (adxt->amp != 0) {
        ADXAMP_Start(adxt->amp);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_SetTimeMode(int mode)
{
    if (mode == ADXT_TMODE_NTSC) {
        adxt_time_unit = 5994;
    } else if (mode == ADXT_TMODE_PAL) {
        adxt_time_unit = 5000;
    }
    adxt_time_mode = mode;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_GetTimeSfreq(AdxtObj *adxt, int *ncount, int *tscale)
{
    if (adxt->stat == ADXT_STAT_PLAYING || adxt->stat == ADXT_STAT_DECEND) {
        ADXRNA_GetTime(adxt->rna, ncount, tscale);
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount *= 16 / ADXSJD_GetOutBps(adxt->sjd);
    } else {
        *ncount = 0;
        *tscale = 1;
    }
    *ncount += adxt->time_ofst;
}

// cc: ee-gcc2.96 -O2 -G0
void adxt_GetTime(AdxPly *adxt, int *ncount, int *tscale)
{
    int nsmpl;
    int sfreq;

    if (adxt == 0 || ncount == 0 || tscale == 0) {
        func_0033F130(D_004520B0);
        return;
    }
    if (D_003D1408 == 0) {
        func_0032A018(adxt, ncount, tscale);
        return;
    }
    D_003D1458 = 0.0f;
    if (adxt->stat == ADXT_STAT_PLAYING || adxt->stat == ADXT_STAT_DECEND) {
        if (adxt->pause == 0) {
            *ncount = (D_003C7418 - adxt->baseVsync) * 100 + adxt->baseCount;
        } else {
            *ncount = adxt->baseCount;
        }
        func_0032A018(adxt, &nsmpl, &sfreq);
        D_003D1458 = ((float)nsmpl / sfreq - (float)*ncount / D_003D1454) * 1000.0f;
        if (D_003D1458 > ADXT_SYNC_LIMIT_MS || D_003D1458 < -ADXT_SYNC_LIMIT_MS) {
            if (D_003D142C == 1) {
                int use = D_003D1408;

                D_003D1408 = 0;
                adxt_GetTime(adxt, &nsmpl, &sfreq);
                D_003D1408 = use;
                Obj0000_PostInc_D_003D1428_32A148();
            }
            adxt->baseCount = (float)nsmpl / sfreq * D_003D1454;
            adxt->baseVsync = D_003C7418;
        }
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        nsmpl = Obj3270_GetVia4_Obj33C8_18_77E8(adxt->sjd);
        sfreq = Obj3270_GetVia4_Obj33C8_14_7788(adxt->sjd);
        nsmpl = nsmpl * (16 / Obj3270_GetVia4_0033CEF0_77B8(adxt->sjd));
        *ncount = (float)nsmpl / sfreq * D_003D1454;
        *ncount += (int)(adxt->baseCount + 1);
    } else {
        *ncount = 0;
    }
    *ncount += adxt->ofs;
    *tscale = D_003D1454;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_GetTimeReal(AdxtObj *adxt)
{
    int ncount;
    int tscale;

    ADXT_GetTime(adxt, &ncount, &tscale);
    return (float)ncount / (float)tscale * 100.0f;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_GetOutPan(int adxt, int ch)
{
    if (adxt == 0) {
        func_0033F130(D_00452228);
        return 0;
    }
    return *(short *)(ch * 2 + adxt + 0x42);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_SetOutVol(AdxtObj *adxt, int vol)
{
    Ps2Rna *rna;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080823_ADXT_SetOutVol_parameter_error);
        return;
    }
    adxt->outvol = vol;
    rna = adxt->rna;
    ADXRNA_SetOutVol(rna, adxt->outvol + ADXSJD_GetDefOutVol(adxt->sjd));
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_GetNumSctIbuf(struct ADXT *adxt)
{
    SJ *sj;
    if (adxt == 0) {
        func_0033F130(D_004523D8);
        return -1;
    }
    sj = adxt->f14;
    if (sj != 0) return sj->vt->f24(sj, 1) / 2048;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_GetNumSmplObuf(AdxPly *adxt, int ch)
{
    SjObj *sj;
    if (adxt == 0 || ch < 0) {
        func_0033F130(D_00452408);
        return -1;
    }
    sj = adxt->sjiA[ch];
    if (sj != 0) return sj->vt->getNumData(sj, 1) / 2;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_IsIbufSafety(AdxtObj *adxt)
{
    SfdSj *sji;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080836_ADXT_IsIbufSafety_parameter_error);
        return -1;
    }
    sji = adxt->sji;
    if (sji != 0) {
        if (sji->vtbl->getNumData(sji, SJ_LIN_DATA) < adxt->minsct << 11) {
            return 0;
        }
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_IsCompleted(AdxtObj *adxt)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080802_ADXT_IsCompleted_parameter_error);
        return -1;
    }
    return adxt->stat == ADXT_STAT_PLAYEND;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_ClearErrCode(char *adxt)
{
    if (adxt == 0) {
        func_0033F130(D_00452500);
        return;
    }
    *(short *)(adxt + 0x60) = 0;
    *(int *)(adxt + 0x64) = 0;
    *(short *)(adxt + 0x68) = 0;
    *(short *)(adxt + 0x6A) = 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_GetLpCnt(AdxtObj *adxt)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080829_ADXT_GetLpCnt_parameter_error);
        return -1;
    }
    return adxt->lpcnt;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_SetLpFlg(AdxtObj *adxt, int flg)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080828_ADXT_SetLpFlg_parameter_error);
        return;
    }
    adxt->lpflg = flg;
}

// cc: ee-gcc2.96 -O2 -G0
SfdSj *ADXT_GetInputSj(AdxtObj *adxt)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080833_ADXT_GetInputSj_parameter_error);
        return 0;
    }
    return adxt->sji;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_SetWaitPlayStart(AdxtObj *adxt, int flg)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080830_ADXT_SetWaitPlayStart_parameter_error);
        return;
    }
    adxt->pstwait_flag = flg;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_IsReadyPlayStart(AdxtObj *adxt)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080831_ADXT_IsReadyPlayStart_parameter_error);
        return -1;
    }
    return adxt->pstready_flag;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_GetStatPause(AdxtObj *adxt)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080847_ADXT_GetStatPause_parameter_error);
        return 0;
    }
    return adxt->pause_flag;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_IsHeader(unsigned short *buf, int len, int *out)
{
    short a;
    char b, c, d, e;
    int f, g, h;
    unsigned short v;
    if (len < 2) return 0;
    v = buf[0];
    if ((unsigned short)((v >> 8) | (v << 8)) != 0x8000) return 0;
    if (func_0033E8A0(buf, len, &a, &b, &c, &d, &e, &f, &g, &h) < 0) return 0;
    *out = a;
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADXT_IsEndcode(Sint8 *adr, Sint32 siz, Sint32 *endsiz) {
    if (siz <= 1) {
        return 0;
    }
    if (BSWAP_U16(adr) != 0x8001) {
        return 0;
    }
    *endsiz = siz;
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXT_InsertSilence(AdxtObj *adxt, int nch, int nsmpl)
{
    SfdSj *sj;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int flen;
    int total;
    int done;
    int n;
    int nblk;

    sj = adxt->sji;
    if (sj == 0) {
        return 0;
    }
    nblk = nsmpl / 32;
    flen = nch * 18;
    total = nblk * flen;
    done = 0;
    sj->vtbl->getChunk(sj, 0, total, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, 1, &ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
    done += n;
    sj->vtbl->getChunk(sj, 0, total - done, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, 1, &ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
    done += n;
    return done / flen * 32;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_EntryDecFunc(AdxtObj *adxt, AdxtDecFunc func, void *obj)
{
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E04041901_ADXT_GetDecDtLen_parameter_error);
        return;
    }
    ADXSJD_EntryDecFunc(adxt->sjd, func, obj);
}

// cc: ee-gcc2.96 -O2 -G0
void adxt_trap_entry_lps(char *self)
{
    void *sj = *(void **)(self + 4);
    int top = GetVia4_Obj33C8_GetField_28_7818_327818(sj);
    int size = ADXSJD_GetLpStartOfst(sj);
    int end = GetVia4_Obj33C8_GetField_30_7860_327860(sj);
    int len;

    Forward33CFB8_327970(sj);
    len = end - top;
    Obj3270_SetField_40(sj, 0);
    *(int *)(self + 0x90) = len;
    Obj3270_SetField_3C(sj, len);
    Obj3270_SetField_44(sj, size);
    Obj3270_SetField_34(sj, top);
    Obj3270_SetField_48_4C(sj, func_0032C048, self);
}

// cc: ee-gcc2.96 -O2 -G0
void adxt_stat_prep(AdxtObj *adxt)
{
    SfdSjChunk ck;
    Ps2Rna *rna;
    AdxSjdObj *sjd;
    int ndata;
    int nroom;
    int nch;
    int len;
    int i;
    SfdSj *sjo;

    rna = adxt->rna;
    sjd = adxt->sjd;
    ndata = ADXRNA_GetNumData(rna);
    nroom = ADXRNA_GetNumRoom(rna);
    if (ndata >= adxt->maxdecsmpl * 2 || ADXSJD_GetBlkSmpl(sjd) >= nroom
        || ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        if (adxt->pstwait_flag == 0) {
            if (adxt->pause_flag == 0) {
                ADXRNA_SetPlaySw(rna, 1);
                adxt->vtime = 0;
                adxt->vbase = adxt_vsync_cnt;
            }
            adxt->stat = ADXT_STAT_PLAYING;
        }
        adxt->pstready_flag = 1;
    }
    if (ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        nch = ADXT_GetNumChan(adxt);
        len = adxt->maxdecsmpl * nch * 2;
        for (i = 0; i < nch; i++) {
            sjo = adxt->sjo[i];
            sjo->vtbl->getChunk(sjo, SJ_LIN_FREE, len, &ck);
            memset(ck.data, 0, ck.len);
            sjo->vtbl->putChunk(sjo, SJ_LIN_DATA, &ck);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void adxt_stat_decend(AdxSjdObj *hn)
{
    SjChunk ck[2];
    SjChunk tail[2];
    int n;
    int i;
    unsigned int len;
    int mx;
    int v;

    i = 0;
    D_003D1468 = Obj3260_Tramp_003383B0_D358(hn->rna);
    n = Obj3270_GetVia4_0033CE98_77A0(hn->sjd);
    Forward33B658_33E678();
    len = hn->flush;
    for (; i < n; i++) {
        hn->sj[i]->vt->getChunk(hn->sj[i], 0, len * 2, &ck[i]);
        if ((unsigned int)ck[i].len / 2 < len)
            len = (unsigned int)ck[i].len / 2;
    }
    for (i = 0; i < n; i++) {
        SJ_SplitChunk(&ck[i], len * 2, &ck[i], &tail[i]);
        func_003A52F0(ck[i].data, 0, ck[i].len);
        hn->sj[i]->vt->putChunk(hn->sj[i], 1, &ck[i]);
        hn->sj[i]->vt->ungetChunk(hn->sj[i], 0, &tail[i]);
    }
    hn->written += len;
    Forward33B670_33E690();
    mx = 0;
    for (i = 0; i < n; i++) {
        v = (unsigned int)hn->sj[i]->vt->getNumData(hn->sj[i], 1) >> 1;
        if (v >= mx)
            mx = v;
    }
    if (mx + Obj3260_Tramp_003383B0_D358(hn->rna) - hn->written <= 0) {
        Obj3260_Tramp_003382A0_D320(hn->rna, 0);
        Obj3260_Tramp_00338338_D338(hn->rna, 0);
        PS2RNA_SetDiscardSw(hn->rna, 1);
        hn->stat = 5;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void adxt_RcvrReplay(AdxtObj *adxt)
{
    int i;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    ADXSJD_Stop(adxt->sjd);
    ADXCRS_Unlock();
    if (adxt->stm != 0) {
        ADXSTM_Stop(adxt->stm);
        adxt->sji->vtbl->reset(adxt->sji);
    }
    ADXCRS_Lock();
    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->reset(adxt->sjo[i]);
    }
    if (adxt->stm != 0) {
        ADXSTM_Seek(adxt->stm, 0);
        ADXSTM_Start(adxt->stm);
    }
    adxt_start_sj(adxt, adxt->sji);
    ADXCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_ExecErrChk(AdxtObj *adxt)
{
    int stat;
    int pos;
    int n;

    stat = adxt->stat;
    if (stat == ADXT_STAT_PLAYING && adxt->pause_flag == 0 && ADXSJD_GetStat(adxt->sjd) != stat) {
        pos = ADXSJD_GetDecNumSmpl(adxt->sjd);
        if (adxt->edecpos == pos) {
            adxt->edeccnt++;
            if (adxt->svrfreq * 5 < adxt->edeccnt) {
                adxt->ercode = ADXT_ERR_SNDBLK;
            }
        } else {
            adxt->edeccnt = 0;
        }
        adxt->edecpos = pos;
        if (adxt->ercode != ADXT_ERR_OK) {
            if (adxt->autorcvr == ADXT_RMODE_STOP || adxt->autorcvr == ADXT_RMODE_REPLAY) {
                ADXT_Stop(adxt);
            }
            if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->edeccnt = 0;
            }
        }
    } else {
        adxt->edeccnt = 0;
    }
    if (stat >= ADXT_STAT_DECINFO && stat <= ADXT_STAT_PLAYING && adxt->pause_flag == 0
        && ADXSJD_GetStat(adxt->sjd) != ADXSJD_STAT_DECEND) {
        n = (adxt->sji != 0) ? adxt->sji->vtbl->getNumData(adxt->sji, SJ_LIN_DATA) : 0;
        if (n < 64) {
            adxt->eshrtcnt++;
            if (stat == ADXT_STAT_PLAYING) {
                if (adxt->svrfreq * 5 < adxt->eshrtcnt) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            } else {
                if (adxt->svrfreq * 20 < adxt->eshrtcnt) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            }
            if (adxt->ercode != ADXT_ERR_OK) {
                if (adxt->autorcvr == ADXT_RMODE_STOP) {
                    ADXT_Stop(adxt);
                } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                    adxt_RcvrReplay(adxt);
                }
                if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                    adxt->ercode = ADXT_ERR_OK;
                    adxt->eshrtcnt = 0;
                }
            }
        } else {
            adxt->eshrtcnt = 0;
        }
    } else {
        adxt->eshrtcnt = 0;
    }
    if (adxt->stm != 0 && ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_ERROR) {
        if (adxt->autorcvr == ADXT_RMODE_STOP) {
            ADXT_Stop(adxt);
        } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
            adxt_RcvrReplay(adxt);
        }
        if (adxt->autorcvr != ADXT_RMODE_NOACT) {
            adxt->ercode = ADXT_ERR_OK;
            adxt->eshrtcnt = 0;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_ExecRdErrChk(struct ADXT *adxt)
{
    if (adxt->f8 != 0) {
        if (func_00328098(adxt->f8) == 4) {
            adxt->f60 = -1;
            adxt->f1 = 6;
        }
    }
    if (adxt->f94 != 0) {
        if (func_00335AA0(adxt->f94) == 3) {
            adxt->f60 = -1;
            adxt->f1 = 6;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXT_ExecRdCompChk(char *arg) {
    if (*(int *)(arg + 8) == 0) {
        return;
    }
    if (GuardedCall_00329FD0_329F98() == 0) {
        return;
    }
    switch (arg[2]) {
    case 0:
    case 1:
        if (func_00328098(*(int *)(arg + 8)) == 3) {
            ADXSJD_TermSupply(*(int *)(arg + 4));
        }
        break;
    case 2:
        ADXSJD_TermSupply(*(int *)(arg + 4));
        break;
    case 3:
    case 4:
    default:
        break;
    }
}
