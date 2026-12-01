/* mwsfsfx: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int MWSFSFX_Init(void)
{
    SFX_Init();
    return Obj0000_Set_D_003EE340_Args_0_1_35F958(Forward348BE0_346BE0, 0);
}

// cc: ee-gcc2.96 -O2 -G0
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm)
{
    prm->frmfmt = mwsfsfx_CnvFrmFmtTypeToSfx(frm->buffmt);
    mwsfsfx_SetYcc420plnInfToSfx(frm, prm);
    mwsfsfx_SetNfrm(frm, prm);
    mwsfsfx_SetSfxInfTag(ply, frm, prm);
    mwsfsfx_SetPicFmtToSfx(ply, prm);
}

// cc: ee-gcc2.96 -O2 -G0
int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int fmt)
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
        MWSFSVM_Error(D_004588B0);
        ret = 3;
        break;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c)
{
    void *sfx;

    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error("E306091: MWSFSFX_SetOutBufSize: handle is invalid.");
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    SFX_SetOutBufSize(sfx, a, b);
    SFX_SetUnitWidth(sfx, c);
}
