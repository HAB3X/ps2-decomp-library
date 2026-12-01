/* adxf: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int ADXF_CALC_BYTE2SCT(int a0) { return a0 / 2048 + (a0 % 2048 > 0); }

// cc: ee-gcc2.96 -O2 -G0
void adxf_SetCmdHstry(int a, int b, int c, int d, int e) {
    int i;
    unsigned char *slot;

    i = D_003EB830;
    i = i % 16;
    slot = &D_003EB710[i * 16];
    D_003EB830 = i;
    if (b == 0) {
        D_003EB810[a] = D_003EB810[a] + 1;
    }
    *(int *)(slot + 0xC) = e;
    slot[0] = a;
    slot[1] = b;
    *(int *)(slot + 4) = c;
    *(int *)(slot + 8) = d;
    D_003EB830 = D_003EB830 + 1;
    *(short *)(slot + 2) = D_003EB810[a];
}

// cc: ee-gcc2.96 -O2 -G0
void adxf_wait_1ms(void) {
    int i;
    for (i = 0; i < 50000; i++) {
    }
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 adxf_ChkPrmPt(Sint32 ptid, void *ptinfo) {
    if ((Uint32)ptid >= 0x100) {
        func_0033F130(D_00451390);
        return -3;
    }
    if (ptinfo == 0) {
        func_0033F130(D_004513C8);
        return -3;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_LoadPartitionEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    int result = ADXF_LoadPartitionNw(ptid, fname, dir, ptinfo);
    int status;
    if (result < 0) {
        return result;
    }
    for (;;) {
        status = ADXF_GetPtStatEx(ptid);
        if (status == 3) {
            result = 0;
            break;
        }
        if (status == 4) {
            result = -1;
            break;
        }
        ADXM_ExecMain();
        adxf_wait_1ms();
    }
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_LoadPtNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize) {
    return adxf_LoadPtBothNw(ptid, 0, 0, fname, dir, ptinfo, tmpbuf, tbsize, 0);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_LoadPtFromAfsNwEx(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize) {
    return adxf_LoadPtBothNw(ptid, afsid, flid, 0, 0, ptinfo, tmpbuf, tbsize, 0);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_LoadPtFmgLongNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize) {
    return adxf_LoadPtBothNw(ptid, 0, 0, fname, dir, ptinfo, tmpbuf, tbsize, 1);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_LoadPtFromAfsFmgLongNwEx(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize) {
    return adxf_LoadPtBothNw(ptid, afsid, flid, 0, 0, ptinfo, tmpbuf, tbsize, 1);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXF_StopPtLd(void) {
    if (adxf_ldptnw_hn != 0 && adxf_ldptnw_ptid >= 0) {
        if (ADXF_GetStat(adxf_ldptnw_hn) != 1) {
            ADXF_Stop(adxf_ldptnw_hn);
        }
        adxf_CloseLdptnwHn();
    }
}

// cc: ee-gcc2.96 -O2 -G0
signed char *adxf_AllocAdxFs(void) {
    signed char *r;
    int i;
    r = 0;
    for (i = 0; i < 16; i++) {
        if (D_003EAEC8[i * 0x44] == 0) {
            r = &D_003EAEC8[i * 0x44];
            break;
        }
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int adxf_SetAfsFileInfo(AdxfHandle *adxf, int afsid, int flid)
{
    char fname[256];
    void *dir;
    int ofst;
    int nsct;
    char *ptname;

    if (ADXF_GetFnameRangeEx(afsid, flid, fname, &dir, &ofst, &nsct) < 0) {
        return -3;
    }
    adxf->skpsct = ofst;
    adxf->dir = dir;
    ptname = ADXF_GetFnameFromPt(afsid);
    adxf->ofst = 0;
    adxf->fname = ptname;
    adxf->stm_nsct = nsct;
    adxf->stm_ofst = ofst;
    ADXSTM_BindFile(adxf->stm, ptname, adxf->dir, ofst, nsct);
    if (ADXSTM_GetStat(adxf->stm) == 4) {
        ADXSTM_ReleaseFile(adxf->stm);
        return -1;
    }
    adxf->fsize_sct = nsct;
    adxf->fsize_byte = nsct << 11;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void adxf_CloseSjStm(int *a0) {
    int *s0;
    int *a1;
    int *v1;
    int (*v0)(int);
    s0 = a0;
    a1 = (int *)(*(int *)((char *)s0 + 0x8));
    if (a1 == 0) {
        return;
    }
    if (*(signed char *)((char *)s0 + 0x2) != 0) {
        return;
    }
    if (D_003EB708 == 1) {
        Forward3B0640_33F3D0(*(int *)((char *)s0 + 0x24), *(int *)((char *)s0 + 0x28));
        a1 = (int *)(*(int *)((char *)s0 + 0x8));
    }
    v1 = (int *)(*(int *)((char *)a1 + 0x0));
    *(int *)((char *)s0 + 0x8) = 0;
    v0 = (int (*)(int))(*(int *)((char *)v1 + 0xC));
    v0((int)a1);
}

// cc: ee-gcc2.96 -O2 -G0
int adxf_read_sj32(void *a0, int a1, int a2) {
    int diff, clamped, result;
    if (func_00328098(*(int *)((char *)a0 + 4)) != 1)
        ADXSTM_Stop(*(int *)((char *)a0 + 4));
    Forward33B658_33E678();
    diff = *(int *)((char *)a0 + 0xC) - *(int *)((char *)a0 + 0x14);
    *(int *)((char *)a0 + 0x20) = 0;
    clamped = (a1 < diff) ? a1 : diff;
    *(int *)((char *)a0 + 0x18) = *(int *)((char *)a0 + 0x30) + *(int *)((char *)a0 + 0x14);
    *(int *)((char *)a0 + 0x1C) = clamped;
    if (clamped == 0) {
        *(char *)((char *)a0 + 1) = 3;
        result = 0;
    } else {
        ADXSTM_SetEos(*(int *)((char *)a0 + 4), -1);
        ADXSTM_SetSj_328E38(*(int *)((char *)a0 + 4), a2);
        func_00328CE8(*(int *)((char *)a0 + 4), *(int *)((char *)a0 + 0x2C));
        *(char *)((char *)a0 + 1) = 2;
        *(char *)((char *)a0 + 3) = 0;
        ADXSTM_SetPause(*(int *)((char *)a0 + 4), 0);
        func_003280D8(*(int *)((char *)a0 + 4), *(int *)((char *)a0 + 0x14));
        func_00328240(*(int *)((char *)a0 + 4), *(int *)((char *)a0 + 0x1C));
        result = *(int *)((char *)a0 + 0x1C);
    }
    Forward33B670_33E690();
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_ReadSj32(AdxfHandle *adxf, int nsct, SfdSj *sj) {
    int count;
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040811:'adxf' is NULL.(ADXF_ReadSj32)");
        return -3;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1("E9040812:'nsct'is negative.(ADXF_ReadSj32)");
        return -3;
    }
    if (sj == 0) {
        ADXERR_CallErrFunc1("E9040813:'sj'is NULL.(ADXF_ReadSj32)");
        return -3;
    }
    if (adxf->stat == 2) {
        return 0;
    }
    count = adxf_read_sj32(adxf, nsct, sj);
    adxf->sjflag = 1;
    return count;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADXF_ReadNw(void *adxf, Sint32 nsct, void *buf) {
    if (((Sint32)buf & 0x3F)) {
        func_0033F130(D_004517C8);
        return -3;
    }
    return func_00323CF0(adxf, nsct, buf);
}

// cc: ee-gcc2.96 -O2 -G0
void adxf_ExecOne(S *s) {
    signed char b3;
    if (s->state == 2) {
        int r, d;
        s->state = func_00328098(s->w4);
        r = func_00328140(s->w4);
        d = r - s->w14;
        s->w20 = d;
        if ((unsigned)((unsigned char)s->state - 3) < 2u) {
            s->w14 += d;
            adxf_CloseSjStm(s);
        }
    }
    b3 = s->b3;
    if (b3 == 1) {
        int t = func_00328098(s->w4);
        if (t == b3) {
            int r = func_00328140(s->w4);
            s->w20 = r - s->w14;
            adxf_CloseSjStm(s);
            s->state = t;
            s->b3 = 0;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_Tell(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040827:'adxf' is NULL.(ADXF_Tell)");
        return -3;
    }
    return adxf->ofst;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_GetNumReqSct(AdxfHandle *adxf, int *ofst) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)");
        *ofst = 0;
        return -3;
    }
    *ofst = adxf->rqsct_ofst;
    return adxf->rqsct;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_GetNumReadSct(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)");
        return -3;
    }
    return adxf->rdsct;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 adxf_ChkPrmGfr(Sint32 ptid, Sint32 flid) {
    ADXF_PTINFO *info;
    if ((Uint32)ptid >= 0x100) {
        func_0033F130(D_00451A18);
        return -3;
    }
    info = D_003EB308[ptid];
    if (info == 0) {
        func_0033F130(D_00451A18);
        return -3;
    }
    if ((flid < 0) || (flid >= info->nfile)) {
        func_0033F130(D_00451A40);
        return -3;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_GetFnameRange(int ptid, int flid, char *fname, int *ofst, int *nsct) {
    void *dir[4];

    return ADXF_GetFnameRangeEx(ptid, flid, fname, dir, ofst, nsct);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *nsct)
{
    AdxfPtInfo *ptinfo;
    int ret;
    int off;
    int i;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *dir = 0;
        *ofst = -1;
        *nsct = -1;
        return ret;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo->rev == 1) {
        unsigned int *tbl = &ptinfo->top;

        off = *tbl++;
        for (i = 0; i < flid; i++) {
            off += tbl[i];
        }
        *nsct = tbl[flid];
    } else {
        unsigned short *tbl = (unsigned short *)&ptinfo->top;

        off = *tbl++;
        for (i = 0; i < flid; i++) {
            off += tbl[i];
        }
        *nsct = tbl[flid];
    }
    strncpy(fname, ptinfo->fname, 256);
    *dir = ptinfo->curdir;
    *ofst = ptinfo->base + off;
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXF_SetReqRdSct(AdxfHandle *adxf, int rqrdsct) {
    if (adxf->stat == 2) {
        ADXERR_CallErrFunc1("E0041201:state is reading(ADXF_SetReqRdSct)");
        return;
    }
    adxf->rqrdsct = rqrdsct;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXF_GetStatRead(AdxfHandle *adxf)
{
    if (adxf == 0)
        return 0;
    if (adxf->stm == 0)
        return 0;
    return ADXSTM_GetReadFlg(adxf->stm);
}
