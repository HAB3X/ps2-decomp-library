/* sfmps: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sfmps_SkipNext(SfMps *mps, const unsigned char *p, int len, int *out)
{
    int n;
    int cnt;

    *out = 0;
    n = mps->hdr_size;
    if (len >= n + 3) {
        if (sfmps_IsZero(p, n)) {
            *out = n;
            return;
        }
    }
    cnt = 0;
    while (len >= 4) {
        if (MPS_CheckDelim(p++) & 0x000D0000) {
            *out = cnt;
            return;
        }
        len--;
        cnt++;
    }
    if ((unsigned int) (len - 1) < 3) {
        if (sfmps_IsEndOfRingBuf(mps, p + len))
            cnt += len;
    }
    *out = cnt;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_IsZero(unsigned char *p,int n){int i;for(i=0;i<n;i++){if(*p++!=0)return 0;}return 1;}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_IsEndOfRingBuf(void *mps, unsigned int p)
{
    SjInf *r = sfmps_GetSupSj(mps);

    if (r->f0 == 0 && (r->f10 != 0 || r->f14 != 0))
        return 0;
    return p == r->f8 + r->fC;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_CopyElemOutSj(int a0, int (*a1)(int, int), int a2, int a3, int a4, int a5) {
    int r;
    r = sfmps_CopySj(a0, a4, a5, a3);
    if (r == 1) {
        if (a1) {
            a1(a2, a3);
        }
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_AutoVchPlay(void *hn, int vch)
{
    int na;
    int nv;
    int cond;

    cond = GetArrayElemA0C_35A1C8(hn, 0x3B);
    if (cond == 1) return vch;
    if (cond < 2) return vch;
    if (cond != 2) goto ret_vch;
    sfmps_GetStmNum(hn, &na, &nv);
    if (nv >= 2) return cond;
    return vch;
ret_vch:
    return vch;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_CopyPrvate(void *hn, void *sj, int len, int ofs)
{
    int hd;

    if (SFHDS_SetHdr(hn, sj, len, ofs, &hd) != 0) {
        func_00350040(hn);
        if (hd != 0) {
            sfmps_CopyUsrSj(hn, 0, len - 0x12, ofs + 0x12);
        }
        return 1;
    }
    return sfmps_CopyUsrSj(hn, sj, len, ofs);
}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_CopySj(SfMps *mps, void *dst, int len)
{
    int n;

    if (mps->vt->GetSjSize(mps, 0) < len)
        return 0;
    n = sfmps_ExecCopySj(mps, dst, len);
    if (n == 0)
        return 0;
    len -= n;
    dst = (char *) dst + n;
    if (len > 0) {
        if (sfmps_ExecCopySj(mps, dst, len) != len)
            D_003EE2E8++;
    }
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_ExecCopySj(SfMps *mps, void *dst, int len)
{
    SjBlk blk;

    mps->vt->GetSj(mps, 0, len, &blk);
    MEM_Copy((void *) blk.addr, dst, blk.size);
    mps->vt->PutSj(mps, 1, &blk);
    return blk.size;
}

// cc: ee-gcc2.96 -O2 -G0
int sfmps_IsEffectiveEndcode(void *h, int code)
{
    if (code != 0x80000) return 0;
    if (SFCON_IsEndcodeSkip(h) || SFCON_IsSystemEndcodeSkip(h)) return 0;
    return 1;
}
