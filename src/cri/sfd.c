/* sfd: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFD_SetConcatPlay(SfdHn *sfd)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(sfd) != 0) {
        return func_0034DD70(0, SFD_ERR_CONCAT_PLAY_INVALID_HANDLE);
    }
    SFSET_SetCond(sfd, SFSET_COND_CONCAT_PLAY, SFD_CONCAT_PLAY_ENABLED);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SFD_SetMpvParaTbl(struct S24 *src, int *b, int *c) {
    int i, n;
    D_00766BA8 = *src;
    D_00766BA8.w[4] = 0;
    D_00766BA8.w[8] = 0;
    for (i = 0; i < 2; i++) D_00766BD0[i] = (b[i] + 0x3F) & -0x40;
    n = src->w[7];
    for (i = 0; i < 0x10; i++) {
        if (i < n) D_00766BD8[i] = (c[i] + 0x3F) & -0x40;
        else D_00766BD8[i] = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFD_CalcYccPlane(char *buf, int w, int h, char *out) {
    int mw;
    int mh;
    int bw;
    int bh;
    char *p;

    mw = (w + 15) / 16;
    bw = (mw * 16 + 63) / 64;
    bh = (mw * 8 + 63) / 64;
    mh = (h + 15) / 16;
    *(short *)(out + 0xE) = bw * 64;
    *(short *)(out + 0xC) = bh * 64;
    *(int *)(out + 0x8) = (int)buf;
    p = buf + bw * mh * 1024;
    *(int *)(out + 0x0) = (int)p;
    *(int *)(out + 0x4) = (int)(p + bh * mh * 512);
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_GetPaStat(void *obj) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(obj)) {
        func_0034DD70(0, 0xFF000141);
        return 0;
    }
    return *(int *)((char*)obj + 0x50);
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_Standby(void *h)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(h) != 0) {
        return func_0034DD70(0, 0xFF000143);
    }
    return SFPL2_Standby(h);
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_SetSpeed(void *h, int n)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(h) != 0) {
        return func_0034DD70(0, 0xFF000144);
    }
    func_0035BA48(h, n);
    SFAOAP_SetSpeed(h, n);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_SetAudioCh(void *sfd, int value) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000145);
    }
    SFD_SetCond(h, 30, value);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_SetVideoCh(void *sfd, int value) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000146);
    }
    SFD_SetCond(h, 29, value);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_IsSvrDone(void) {
    SfdPly **slot = sfply_handles;
    int i;
    for (i = 0; i < 8; i++) {
        SfdPly *h = *slot++;
        if (h != 0 && SFD_IsHnSvrWait(h) == 0) {
            return 0;
        }
    }
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
void SFD_ExecServer(void) {
    SfdPly **slot = sfply_handles;
    int i;
    for (i = 0; i < 8; i++) {
        SfdPly *h = *slot++;
        if (h != 0) {
            sfply_ExecOne(h);
        }
    }
    SFPLY_DecideSvrStat();
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_Destroy(void *a0) {
    int i;
    int *p;
    int r;
    if (Obj34D8_SetGlobalEE0B8_IfField48(a0)) {
        return func_0034DD70(0, 0xFF000131);
    }
    SFPLY_Stop(a0);
    SFHDS_FinishFhd((char *)a0 + 0x78);
    SFBUF_DestroySj(a0);
    r = sfply_TrDestroy(a0);
    p = D_003EE2C4;
    for (i = 7; i >= 0; i--) {
        if (*p == (int)a0)
            *p = 0;
        p++;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_Start(int *a0)
{
    int r;
    if (Obj34D8_SetGlobalEE0B8_IfField48(a0) != 0)
        return func_0034DD70(0, 0xFF000132);
    if (GetArrayElemA0C_35A1C8(a0, 0x2F) == 1)
        r = SFPL2_Standby(a0);
    else
        r = sfply_Start(a0);
    a0[0x11] = 1;
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_Stop(void *thisp) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(thisp)) {
        return func_0034DD70(0, 0xFF000133);
    }
    SFPLY_Stop(thisp);
    *(int *)((char *)thisp + 0x44) = 1;
}

// cc: ee-gcc2.96 -O2 -G0
void SFD_GetWritePtr(void *hn, void *p)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0) {
        func_0034DD70(0, 0xFF000134);
        return;
    }
    SFTRN_CallTrtTrif(hn, 0, 9, p, 0);
}

// cc: ee-gcc2.96 -O2 -G0
void SFD_AddWritePtr(void *hn, void *p, int n)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0) {
        func_0034DD70(0, 0xFF000135);
        return;
    }
    SFTRN_CallTrtTrif(hn, 0, 0xA, p, n);
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_SetSupplySj(int *a0, int a1)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(a0) != 0) {
        return func_0034DD70(0, 0xFF000139);
    }
    return SFBUF_SetSupplySj(a0, a1);
}

// cc: ee-gcc2.96 -O2 -G0
void SFD_StartHeadAnaly(SfdPly *h) {
    if (SFLIB_CheckHn(h) != 0) {
        sfd_ReportError(0, 0xFF000153);
        return;
    }
    SFSET_SetCond(h, 47, 1);
    SFPL2_Standby(h);
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_GetHnStat(int a0) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(a0)) {
        func_0034DD70(0, 0xFF000111);
    }
    return *(int*)((char*)a0 + 0x48);
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_SetCond(void *a0, int a1, int a2)
{
    if (!a0) {
        sfset_SetCondAll(a1, a2);
        D_003EE0C0[a1] = a2;
    } else if (Obj34D8_SetGlobalEE0B8_IfField48(a0)) {
        return func_0034DD70(0, 0xFF000112U);
    } else {
        SFSET_SetCond(a0, a1, a2);
        sfset_SetUsrCond(a0, a1, a2);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_GetCond(void *hn, int id, int *out)
{
    if (!hn) {
        *out = D_003EE0C0[id];
    } else if (Obj34D8_SetGlobalEE0B8_IfField48(hn)) {
        return func_0034DD70(0, 0xFF000113U);
    } else {
        *out = GetArrayElemA0C_35A1C8(hn, id);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_GetTrHn(void *h, int a, void *b)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(h) != 0) {
        return func_0034DD70(0, 0xFF000117);
    }
    SFSET_GetTrHn(h, a, b);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SFD_GetTime(void *hn, void *a1, void *a2)
{
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0) {
        func_0034DD70(0, 0xFF000121);
        return;
    }
    SFTIM_GetTimeSub(hn, a1, a2);
}

// cc: ee-gcc2.96 -O2 -G0
int SFD_GetFps(int a0, int *a1) {
    int v1;
    *a1 = -1;
    if (Obj34D8_SetGlobalEE0B8_IfField48(a0, (int)a1)) {
        return func_0034DD70(0, 0xFF00011Bu);
    }
    v1 = *(int *)((char *)a0 + 0x920);
    if (v1 != 0) {
        *a1 = D_00459920[v1];
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void sfd_ReleaseHn(volatile int *hn)
{
    if (hn != 0) {
        *hn = 0;
        D_003EE800 = D_003EE800 - 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void sfd_ReleaseHn(volatile int *hn)
{
    if (hn != 0) {
        *hn = 0;
        D_003EE800 = D_003EE800 - 1;
    }
}
