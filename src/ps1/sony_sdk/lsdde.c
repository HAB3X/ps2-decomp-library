/* lsdde: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq_2258
void ApplyMatrixToVectors(VECTOR *dst, VECTOR *src, int count, MATRIX *mtx)
{
    long *ptr = &dst->vx;
    for (int i = 0; i < count; dst = (VECTOR *)&dst->pad, i++) {
        ApplyMatrixLV(mtx, src, dst);
        src = (VECTOR *)&src->pad;
    }
}

// cc: psyq_2258
int CardWriteRead(int base, int size)
{
    (void)base; (void)size;
    return (int)_card_load(0);
}

// cc: psyq_2258
int CdDaMode_CheckComplete(void)
{
    u_char result;
    return CdSync(0, &result) >= 0 ? 1 : 0;
}

// cc: psyq_2258
int CdDaMode_CheckWait(int mode)
{
    (void)mode;
    return CdSync(0, 0) >= 0 ? 1 : 0;
}

// cc: psyq_2258
void *CdDaMode_Op(void *mode, int op)
{
    (void)mode; (void)op;
    return (void *)0x8006d9bc;
}

// cc: psyq_2258
int CdDaMode_PollVsync(void) { return 0; }

// cc: psyq_2258
int CdGetFilePathPrefix(void)
{
    return D_8008A854;
}

// cc: psyq_2258
void CdInitRom(void)
{
    volatile u32 *D0 = (volatile u32 *)0x800BAFF0;
    volatile u32 *D1 = (volatile u32 *)0x800BAFF4;
    *D0 = 0xDD; *D1 = 0x10;  /* marker: CdInitRom warm-up start */
    /* CD_init writes COMMON_DELAY before the first command */
    CD_COMMON_DELAY = 0x1325;
    /* Clear interrupt control, select command index */
    cd_hw_index(0);
    CD_CTRL = 0x00;
    /* CdlNop (0x01): sync until the drive answers */
    cd_hw_cmd(0x01, 0, 0);
    cd_hw_wait_response();
    /* CdlInit (0x0A): hardware reset + motor spin-up */
    cd_hw_cmd(0x0A, 0, 0);
    cd_hw_wait_response();
    /* CdlDemute (0x0C): unmute the data/audio path */
    cd_hw_cmd(0x0C, 0, 0);
    cd_hw_wait_response();
    *D0 = 0xDD; *D1 = 0x11;  /* marker: CdInitRom warm-up done */
}

// cc: psyq_2258
void CdLoadStage2(void *dest, u32 lba, u32 count)
{
    volatile u32 *D0 = (volatile u32 *)0x800BAFF0;
    volatile u32 *D1 = (volatile u32 *)0x800BAFF4;
    /* Single full-payload PS-EXE: the BIOS loads everything at boot. If the
       first word of the destination is already non-zero, data is in RAM and
       we skip CD operations entirely.
       We still signal completion so the boot state machine's gate flags pass:
         CdReadDone  - polled by EntityBehavior_State_80026170 via *(*(entity+0x20)+0xC)
         CdOperationPending - cleared so the license->logo transition is not blocked */
    if (*(volatile u32 *)dest != 0) {
        *D0 = 0xDD; *D1 = 1;  /* marker: data already loaded, skipping CdLoadStage2 */
        CdReadDone = 1;
        CdOperationPending = 0;
        extern char Cd_FilePathPrefix[];
        if (Cd_FilePathPrefix[0] == 0) {
            strcpy(Cd_FilePathPrefix, "CDI/STG04/TEXA.TIX;1");
        }
        return;
    }
    CdlLOC loc;
    u8 result[8];
    u8 mode;
    u32 sector;
    u32 *dst = (u32 *)dest;
    *D0 = 0xDD; *D1 = 2;  /* marker: CdLoadStage2 starting CD read */
    mode = CdlModeSpeed;
    CdControl(CdlSetmode, &mode, result);
    CdSync(0, result);
    CdIntToPos((int)lba, &loc);
    CdControl(CdlSetloc, (u_char *)&loc, result);
    CdSync(0, result);
    CdControl(CdlReadN, 0, result);
    for (sector = 0; sector < count; sector++) {
        volatile int cd_timeout = 500000;
        while (CdDataSync(1) > 0 && --cd_timeout > 0)
            ;
        if (cd_timeout <= 0) {
            /* CD interrupt never fired during the wait (the callback is not
               registered yet in this PS-EXE boot path, so CdDataSync never
               sees data). Do NOT trap forever: signal completion and return
               exactly like the pre-loaded-data skip path above so the boot
               state machine's gates pass and DreamSys init can proceed. */
            *D0 = 0xDD; *D1 = 0xCD;  /* marker: CdLoadStage2 CD read timed out */
            CdReadDone = 1;
            CdOperationPending = 0;
            return;
        }
        CdGetSector(dst, 512);
        dst += 512;
    }
    CdControl(CdlPause, 0, result);
    CdSync(0, result);
    *D0 = 0xDD; *D1 = 3;  /* marker: CdLoadStage2 complete */
}

// cc: psyq_2258
void CdModeBranchMode13A(void)
{
    if (D_8008A84C != 0x13)
        func_8002C448();
    else
        func_80027EF8();
}

// cc: psyq_2258
void CdModeBranchMode13B(void)
{
    if (D_8008A84C != 0x13)
        func_8002C478();
    else
        func_80028B6C();
}

// cc: psyq_2258
int CdModeCheckIsMode13(void)
{
    if (D_8008A84C != 0x13)
        return 0;
    return func_80027EC8();
}

// cc: psyq_2258
int CdModeCheckIsNotMode13(void)
{
    if (D_8008A84C != 0x13)
        return 1;
    return func_80027ED4();
}

// cc: psyq_2258
int CdModeCheckMode13A(void)
{
    if (D_8008A84C != 0x13)
        return 0;
    return func_80027EE0();
}

// cc: psyq_2258
int CdModeCheckMode13B(void)
{
    if (D_8008A84C != 0x13)
        return 0;
    return func_80027EEC();
}

// cc: psyq_2258
int CdModeDispatch(int *obj)
{
    int vtab;
    *(short *)&obj[8] = 0;
    vtab = *obj;
    (*(code *)(vtab + 0x0C))();
    vtab = GetCoordSystemVtable();
    (*(code *)(vtab + 0x0C))(obj);
    MemFreeImpl(obj);
    return 0;
}

// cc: psyq_2258
void CdModeInitDream(int *obj, int *src)
{
    int iVar1;
    int uVar2;
    int local_20;
    char *local_1c;
    iVar1 = (int)func_8003b20c();
    (*(code *)(iVar1 + 8))(obj, *src);
    iVar1 = (int)NopSub_269e0();
    *obj = iVar1;
    obj[8] = (int)src;
    uVar2 = (int)func_80048cf0();
    CdModeSubG(uVar2);
    local_20 = 0;
    local_1c = "ETC\\DREAME5.TMD";
    uVar2 = (int)Tmd_New(&local_20);
    iVar1 = New_DreamSys(uVar2, 0, 0);
    obj[10] = iVar1;
    obj[9] = 0;
    (*(code *)(*(int *)obj[10] + 0x228))(obj[10], src[5]);
    (*(code *)(*obj + 0x40))(obj);
}

// cc: psyq_2258
void CdModeInitialize(int *obj)
{
    if (obj[4] != 0 && obj[5] != 0 && *(short *)&obj[8] == 0)
    {
        MemFreeImpl((void *)obj[4]);
        obj[4] = 0;
    }
}

// cc: psyq_2258
void CdModePoll(void)
{
    if (D_8008A84C != 0x23)
        NopSub_27e68();
    else
        func_8002C438();
}

// cc: psyq_2258
int CdModeReturnZero(void)
{
    return 0;
}

// cc: psyq_2258
void CdModeRunTask(int mode)
{
    int i;
    int **pp;
    int *base;
    D_8008A84C = mode;
    if (mode == 0x13)
        i = NopSub_27e68();
    else
        i = func_8002C438();
    base = CdModeUnknown();
    /* Copy the mode template fields into the instance exactly once. Calling
       this inside the walk below re-zeroed slots +0x40..+0x58 and +0x68..+0x74
       of the instance after every primitive had run, wiping both the static
       entries (func_800272C8 etc.) and anything a primitive had just stored,
       while intact asm callers still dispatch through those offsets
       (e.g. func_8003b3fc loads 0x6C(v0) and calls it). */
    CdModeSubD(i, base);
    pp = (int **)&D_8006D4AC;
    for (;;)
    {
        if (!*pp)
            break;
        (*(code)(*pp))(i);
        pp++;
    }
}

// cc: psyq_2258
int CdModeSetFlag9(int *obj)
{
    obj[9] |= 1;
    return obj[9];
}

// cc: psyq_2258
void CdModeStartReading(void)
{
    if (D_8008A84C == 0x13)
        NopSub_280d0();
}

// cc: psyq_2258
void CdModeStopReading(void)
{
    if (D_8008A84C == 0x13)
        NopSub_280e0();
}

// cc: psyq_2258
void CdModeStoreTriplet(int *out, int a, int b, int c)
{
    out[0] = a;
    out[1] = b;
    out[2] = c;
}

// cc: psyq_2258
int CdModeSubA(int *obj)
{
    int vtab;
    int tmp;
    vtab = GetCoordSystemVtable();
    tmp = (*(code *)(vtab + 0x08))(obj);
    obj[0] = tmp;
    CdModeUnknown();
    obj[3] = 0;
    obj[4] = 0;
    obj[5] = 0;
    *(short *)&obj[8] = 0;
    *(short *)&obj[9] = 0;
    obj[9] = 0;
    *(short *)&obj[10] = 0;
    *(short *)&obj[10] = 0;
    return 0;
}

// cc: psyq_2258
void CdModeSubB(int *obj)
{
    int vtab;
    vtab = *obj;
    (*(code *)(vtab + 0x48))();
    vtab = *obj;
    (*(code *)(vtab + 0x5C))(obj);
}

// cc: psyq_2258
int CdModeSubC(int *obj)
{
    int vtab;
    int *child;
    int type;
    int oldArg;
    if (obj[4] != 0)
        return 0;
    oldArg = obj[3];
    obj[3] = 0;
    vtab = *obj;
    (*(code *)(vtab + 0x44))(obj, 0, 1, 0);
    vtab = *obj;
    type = (*(code *)(vtab + 0x4C))(obj, 0, 2);
    child = MemAlloc(type);
    if (child != 0)
    {
        vtab = *obj;
        (*(code *)(vtab + 0x4C))(obj, 0, 0);
        vtab = *obj;
        (*(code *)(vtab + 0x54))(obj, child, type);
        vtab = *obj;
        (*(code *)(vtab + 0x48))(obj);
        obj[4] = (int)child;
        obj[5] = type;
        obj[3] = oldArg;
    }
    else
    {
        MemFreeImpl(0);
        vtab = *obj;
        (*(code *)(vtab + 0x48))(obj);
    }
    return 0;
}

// cc: psyq_2258
void CdModeSubD(int *dst, int *src)
{
    dst[16] = src[16];
    dst[17] = src[17];
    dst[18] = src[18];
    dst[19] = src[19];
    dst[20] = src[20];
    dst[21] = src[21];
    dst[22] = src[22];
    dst[26] = src[26];
    dst[27] = src[27];
    dst[28] = src[28];
    dst[29] = src[29];
}

// cc: psyq_2258
void CdModeSubE(int a0, int a1, int a2)
{
    int (*fn)(int, int, int);
    if (D_8008A84C != 0x13)
        fn = (int (*)(int, int, int))func_8002C468;
    else
        fn = NopSub_27f18;
    while (!fn(a0, a1, a2))
        ;
}

// cc: psyq_2258
int CdModeSubF(int *a0, int a1)
{
    int i;
    if (D_8008A84C != 0x13)
        return 1;
    D_8008A850 = 1;
    NopSub_27fd8(a0);
    i = NopSub_27ff0();
    NopSub_27fe4(i + a1);
    NopSub_27ffc(a0 + i * 7 * 4, a1);
    return 0;
}

// cc: psyq_2258
void CdModeSubG(int a0)
{
    D_8008A854 = a0;
}

// cc: psyq_2258
int *CdModeUnknown(void)
{
    return (int *)&D_8006D430;
}

// cc: psyq_2258
int CdReadComplete(void)
{
    CdResetState();
    return 0;
}

// cc: psyq_2258
void *CdReadMode_GetVtable(void)
{
    return (void *)0x8006d4e8;
}

// cc: psyq_2258
void *CdReadMode_Op(void *mode, int op)
{
    (void)mode; (void)op;
    return (void *)0x8006d9bc;
}

// cc: psyq_2258
int CdReadMode_WaitReady(int width, int height)
{
    extern unsigned int Cd_ReadModeWidth, Cd_ReadModeHeight;
    Cd_ReadModeWidth = width;
    Cd_ReadModeHeight = height;
    return 1;
}

// cc: psyq_2258
void GsGetLw(GsCOORDINATE2 *m,MATRIX *out)
{
  int iVar1;
  int uVar2;
  long lVar3;
  int uVar4;
  long lVar5;
  int iVar6;
  int uVar7;
  long lVar8;
  int iVar9;
  iVar9 = 0;
  iVar6 = 100;
  while( true ) {
    (&Gpu_TexClut2)[iVar9] = (int)m;
    iVar1 = Gpu_TexClut2;
    if (m->super == (struct _GsCOORDINATE2 *)0) break;
    if (m->flg == Gpu_UnknownB742) {
      uVar2 = *(int *)((m->workm).m[0] + 2);
      uVar4 = *(int *)((m->workm).m[1] + 1);
      uVar7 = *(int *)(m->workm).m[2];
      *(int *)out->m[0] = *(int *)(m->workm).m[0];
      *(int *)(out->m[0] + 2) = uVar2;
      *(int *)(out->m[1] + 1) = uVar4;
      *(int *)out->m[2] = uVar7;
      lVar3 = (m->workm).t[0];
      lVar5 = (m->workm).t[1];
      lVar8 = (m->workm).t[2];
      *(int *)(out->m[2] + 2) = *(int *)((m->workm).m[2] + 2);
      out->t[0] = lVar3;
      out->t[1] = lVar5;
      out->t[2] = lVar8;
      GS_133_OBJ_224();
      return;
    }
    if (m->flg == 0) {
      iVar6 = iVar9;
    }
    iVar9 = iVar9 + 1;
    m = m->super;
  }
  if ((m->flg != Gpu_UnknownB742) && (m->flg != 0)) {
    if (iVar6 == 100) {
      uVar2 = *(int *)(Gpu_TexClut2 + 0x28);
      uVar4 = *(int *)(Gpu_TexClut2 + 0x2c);
      uVar7 = *(int *)(Gpu_TexClut2 + 0x30);
      *(int *)out->m[0] = *(int *)(Gpu_TexClut2 + 0x24);
      *(int *)(out->m[0] + 2) = uVar2;
      *(int *)(out->m[1] + 1) = uVar4;
      *(int *)out->m[2] = uVar7;
      lVar3 = *(long *)(iVar1 + 0x38);
      lVar5 = *(long *)(iVar1 + 0x3c);
      lVar8 = *(long *)(iVar1 + 0x40);
      *(int *)(out->m[2] + 2) = *(int *)(iVar1 + 0x34);
      out->t[0] = lVar3;
      out->t[1] = lVar5;
      out->t[2] = lVar8;
      GS_133_OBJ_224();
      return;
    }
    iVar6 = (&Gpu_TexClut2)[iVar6 + 1];
    uVar2 = *(int *)(iVar6 + 0x28);
    uVar4 = *(int *)(iVar6 + 0x2c);
    uVar7 = *(int *)(iVar6 + 0x30);
    *(int *)out->m[0] = *(int *)(iVar6 + 0x24);
    *(int *)(out->m[0] + 2) = uVar2;
    *(int *)(out->m[1] + 1) = uVar4;
    *(int *)out->m[2] = uVar7;
    lVar3 = *(long *)(iVar6 + 0x38);
    lVar5 = *(long *)(iVar6 + 0x3c);
    lVar8 = *(long *)(iVar6 + 0x40);
    *(int *)(out->m[2] + 2) = *(int *)(iVar6 + 0x34);
    out->t[0] = lVar3;
    out->t[1] = lVar5;
    out->t[2] = lVar8;
    GS_133_OBJ_224();
    return;
  }
  uVar2 = *(int *)((m->coord).m[0] + 2);
  uVar4 = *(int *)((m->coord).m[1] + 1);
  uVar7 = *(int *)(m->coord).m[2];
  *(int *)(m->workm).m[0] = *(int *)(m->coord).m[0];
  *(int *)((m->workm).m[0] + 2) = uVar2;
  *(int *)((m->workm).m[1] + 1) = uVar4;
  *(int *)(m->workm).m[2] = uVar7;
  lVar3 = (m->coord).t[0];
  lVar5 = (m->coord).t[1];
  lVar8 = (m->coord).t[2];
  *(int *)((m->workm).m[2] + 2) = *(int *)((m->coord).m[2] + 2);
  (m->workm).t[0] = lVar3;
  (m->workm).t[1] = lVar5;
  (m->workm).t[2] = lVar8;
  uVar2 = *(int *)((m->workm).m[0] + 2);
  uVar4 = *(int *)((m->workm).m[1] + 1);
  uVar7 = *(int *)(m->workm).m[2];
  *(int *)out->m[0] = *(int *)(m->workm).m[0];
  *(int *)(out->m[0] + 2) = uVar2;
  *(int *)(out->m[1] + 1) = uVar4;
  *(int *)out->m[2] = uVar7;
  lVar3 = (m->workm).t[0];
  lVar5 = (m->workm).t[1];
  lVar8 = (m->workm).t[2];
  *(int *)(out->m[2] + 2) = *(int *)((m->workm).m[2] + 2);
  out->t[0] = lVar3;
  out->t[1] = lVar5;
  out->t[2] = lVar8;
  m->flg = Gpu_UnknownB742;
  GS_133_OBJ_224();
}

// cc: psyq_2258
void GsLinkObject2(int obj, int data)
{
    *(int *)(obj + 0x20) = data;
    *(int *)(obj + 0x18) = *(int *)(data + 0x10);
    GsLinkObject4(*(int *)(*(int *)(obj + 0x20) + 0xc) + 0xc, (GsDOBJ2 *)(obj + 0x10), 0);
}

// cc: psyq_2258
void GsSetClipMode(void* mode) {
    System_GsClipMode = mode;
}

// cc: psyq_2258
void GsSetLightMode(int mode)
{
  if (mode != 1) {
    if (mode < 2) {
      if (mode != 0) {
        GS_108_OBJ_6C();
        return;
      }
      Gpu_TexDisableFlag = 0;
      GS_108_OBJ_7C();
      return;
    }
    if ((mode != 2) && (mode != 3)) {
      GS_108_OBJ_6C();
      return;
    }
  }
  Gpu_TexDisableFlag = mode;
  GS_108_OBJ_7C();
}

// cc: psyq_2258
void GsSetProjection(long distance) {
    SetGeomScreen(distance);
}

// cc: psyq_2258
int GsSetRefView2(GsRVIEW2 *pv)
{
  long lVar1;
  int iVar2;
  long lVar3;
  int iVar4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  u8 auStack_90 [32];
  MATRIX local_70 [2];
  VECTOR local_30;
  Spu_ChanAttr12 = Spu_ChanAttr21;
  Spu_ChanAttr13 = Spu_ChanAttr22;
  Spu_ChanAttr14 = Spu_ChanAttr23;
  Spu_ChanAttr15 = Spu_ChanAttr24;
  Spu_ChanAttr16 = Spu_ChanAttr25;
  Spu_ChanAttr17 = Spu_ChanAttr26;
  Spu_ChanAttr18 = Spu_ChanAttr27;
  Spu_ChanAttr19 = Spu_ChanAttr28;
  gte_rotate_z_matrix((MATRIX *)&Spu_ChanAttr12,-pv->rz);
  scale_view_param(pv,&local_b0);
  lVar1 = SquareRoot0((local_a4 - local_b0) * (local_a4 - local_b0) +
                      (local_a0 - local_ac) * (local_a0 - local_ac) +
                      (local_9c - local_a8) * (local_9c - local_a8));
  iVar2 = 1;
  if (lVar1 != 0) {
    iVar2 = (local_ac - local_a0) * FIXED_12;
    if (lVar1 == 0) {
      trap(TRAP_DIVZERO);
    }
    if ((lVar1 == -1) && (iVar2 == -0x80000000)) {
      trap(TRAP_OVERFLOW);
    }
    lVar3 = SquareRoot0((local_a4 - local_b0) * (local_a4 - local_b0) +
                        (local_9c - local_a8) * (local_9c - local_a8));
    if (lVar1 == 0) {
      trap(TRAP_DIVZERO);
    }
    if ((lVar1 == -1) && (lVar3 << 0xc == -0x80000000)) {
      trap(TRAP_OVERFLOW);
    }
    Gssub_make_matrix((MATRIX *)auStack_90,(int)(short)-(short)(iVar2 / lVar1),
                      (int)(short)((lVar3 << 0xc) / lVar1),0x78);
    MulMatrix((MATRIX *)&Spu_ChanAttr12,(MATRIX *)auStack_90);
    if (lVar3 != 0) {
      iVar2 = (local_a4 - local_b0) * FIXED_12;
      if (lVar3 == 0) {
        trap(TRAP_DIVZERO);
      }
      if ((lVar3 == -1) && (iVar2 == -0x80000000)) {
        trap(TRAP_OVERFLOW);
      }
      iVar4 = (local_9c - local_a8) * FIXED_12;
      if (lVar3 == 0) {
        trap(TRAP_DIVZERO);
      }
      if ((lVar3 == -1) && (iVar4 == -0x80000000)) {
        trap(TRAP_OVERFLOW);
      }
      Gssub_make_matrix((MATRIX *)auStack_90,(int)(short)-(short)(iVar2 / lVar3),
                        (int)(short)(iVar4 / lVar3),0x79);
      MulMatrix((MATRIX *)&Spu_ChanAttr12,(MATRIX *)auStack_90);
    }
    local_30.vx = -pv->vpx;
    local_30.vy = -pv->vpy;
    local_30.vz = -pv->vpz;
    ApplyMatrixLV((MATRIX *)&Spu_ChanAttr12,&local_30,(VECTOR *)&Spu_ChanAttr17);
    if (pv->super != (GsCOORDINATE2 *)0x0) {
      GsGetLw(pv->super,(MATRIX *)auStack_90);
      TransposeMatrix((MATRIX *)auStack_90,local_70);
      ApplyMatrixLV(local_70,(VECTOR *)(auStack_90 + 0x14),&local_30);
      local_70[0].t[0] = -local_30.vx;
      local_70[0].t[2] = -local_30.vz;
      local_70[0].t[1] = -local_30.vy;
      GsMulCoord2((MATRIX *)&Spu_ChanAttr12,local_70);
      *(short *)((char *)&(Spu_ChanAttr12) + 0) = local_70[0].m[0][0];
      *(short *)((char *)&(Spu_ChanAttr12) + 2) = local_70[0].m[0][1];
      *(short *)((char *)&(Spu_ChanAttr13) + 0) = local_70[0].m[0][2];
      *(short *)((char *)&(Spu_ChanAttr13) + 2) = local_70[0].m[1][0];
      *(short *)((char *)&(Spu_ChanAttr14) + 0) = local_70[0].m[1][1];
      *(short *)((char *)&(Spu_ChanAttr14) + 2) = local_70[0].m[1][2];
      *(short *)((char *)&(Spu_ChanAttr15) + 0) = local_70[0].m[2][0];
      *(short *)((char *)&(Spu_ChanAttr15) + 2) = local_70[0].m[2][1];
      *(short *)((char *)&(Spu_ChanAttr16) + 0) = local_70[0].m[2][2];
      *(short *)((char *)&(Spu_ChanAttr16) + 2) = *(short *)((char *)&(local_70[0]) + 18);
      Spu_ChanAttr17 = local_70[0].t[0];
      Spu_ChanAttr18 = local_70[0].t[1];
      Spu_ChanAttr19 = local_70[0].t[2];
    }
    *(short *)((char *)&(Gpu_OTAddr) + 0) = (short)Spu_ChanAttr12;
    *(short *)((char *)&(Gpu_OTAddr) + 2) = *(short *)((char *)&(Spu_ChanAttr12) + 2);
    *(short *)((char *)&(Gpu_OTSz) + 0) = (short)Spu_ChanAttr13;
    *(short *)((char *)&(Gpu_OTSz) + 2) = *(short *)((char *)&(Spu_ChanAttr13) + 2);
    *(short *)((char *)&(Gpu_PrimAddr) + 0) = (short)Spu_ChanAttr14;
    *(short *)((char *)&(Gpu_PrimAddr) + 2) = *(short *)((char *)&(Spu_ChanAttr14) + 2);
    *(short *)((char *)&(Gpu_DrawId) + 0) = (short)Spu_ChanAttr15;
    *(short *)((char *)&(Gpu_DrawId) + 2) = *(short *)((char *)&(Spu_ChanAttr15) + 2);
    *(short *)((char *)&(Gpu_DispBufIdx) + 0) = (short)Spu_ChanAttr16;
    *(short *)((char *)&(Gpu_DispBufIdx) + 2) = *(short *)((char *)&(Spu_ChanAttr16) + 2);
    Gpu_IrqFlag = Spu_ChanAttr17;
    Gpu_DmaAddr = Spu_ChanAttr18;
    Gpu_DmaLen = Spu_ChanAttr19;
    iVar2 = 0;
  }
  return iVar2;
}

// cc: psyq_2258
void GsUnlinkObject2(int obj)
{
    *(int *)(obj + 0x18) = 0;
    *(int *)(obj + 0x20) = 0;
}

// cc: psyq_2258
u32 GtePerspectiveTransform(int prim, int *renderCtx)
{
    renderCtx[0x1e] = 0;
    gte_rtpt();
    *(char *)(prim + 3) = (char)renderCtx[5];
    gte_stflg_4(renderCtx + 0x17);
    if (renderCtx[0x17] != 0) {
        if (renderCtx[0x17] != 0x40000) {
            return 1;
        }
        renderCtx[0x1e] = 1;
    }
    gte_nclip();
    gte_stopz(renderCtx + 10);
    if (renderCtx[10] < 1) {
        return 1;
    }
    gte_stdp(renderCtx + 9);
    if (renderCtx[9] < CLIP_FAR) {
        gte_avsz3();
        gte_stotz(renderCtx + 8);
        gte_stsxy3(renderCtx + 0x18, renderCtx + 0x19, renderCtx + 0x1a);
        renderCtx[0xc] = (renderCtx[8] >> (renderCtx[1] & 0x1f)) * 4 + *renderCtx;
        return 0;
    }
    return 1;
}

// cc: psyq_2258
void PadManagerAlloc(int obj)
{
  int iVar1;
  Pad_RefCount = Pad_RefCount + -1;
  if (Pad_RefCount == 0) {
    PadStop();
  }
  iVar1 = GetCoordSystemVtable();
  (*(code *)(iVar1 + 0xc))(obj);
}

// cc: psyq_2258
void PadManagerAnalogStick(void)
{
}

// cc: psyq_2258
void PadManagerConfigure(int *obj, int padMode, int arg3)
{
  int bVar1;
  int iVar2;
  iVar2 = GetCoordSystemVtable();
  (*(code *)(iVar2 + 8))(obj);
  iVar2 = PadManagerGetVtable();
  *obj = iVar2;
  iVar2 = Pad_RefCount + 1;
  bVar1 = Pad_RefCount == 0;
  Pad_RefCount = iVar2;
  if (bVar1) {
    PadInit(padMode);
  }
  (*(code *)(*obj + 0x40))(obj, arg3);
}

// cc: psyq_2258
int PadManagerConstructor(int type, int arg2)
{
  /* Original function was a stub (jr $ra) - returns 0, pad never initialized */
  (void)type;
  (void)arg2;
  return 0;
}

// cc: psyq_2258
void PadManagerDestructor(int obj)
{
  u_long uVar1;
  uint uVar2;
  uint uVar3;
  uVar1 = PadRead((uint)*(ushort *)(obj + 0xc));
  uVar3 = *(uint *)(obj + 0x10);
  *(u_long *)(obj + 0x10) = uVar1;
  uVar2 = uVar1 ^ uVar3;
  *(uint *)(obj + 0x14) = uVar2 & uVar3;
  *(uint *)(obj + 0x18) = uVar2 & uVar1;
}

// cc: psyq_2258
int PadManagerGetVtable(void)
{
  return (int)&Pad_Vtable;
}

// cc: psyq_2258
void PadManagerPollInput(void)
{
    u32 local_40[16];
    u32 *puVar8 = (u32 *)&Pad_InputMaskTable;
    int i;
    for (i = 0; i < 16; i++)
        local_40[i] = ((u32 *)&D_80010764)[i];
    for (i = 0; i < 16; i++)
        puVar8[i] = local_40[i];
}

// cc: psyq_2258
void PadManagerSetEnabled(int *obj, int active)
{
  *(ushort *)(obj + 3) = (ushort)(active != 0);
  obj[4] = 0;
  obj[5] = 0;
  obj[6] = 0;
  (*(code *)(*obj + 0x50))();
}

// cc: psyq_2258
void PadManagerUnknownA(void)
{
}

// cc: psyq_2258
void PadManagerUpdate(int *obj)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int *piVar8;
  code *pcVar9;
  int local_58 [16];
  uVar7 = obj[4];
  uVar6 = obj[5];
  uVar5 = obj[6];
  piVar8 = local_58;
  if (((uVar7 != 0) || (uVar6 != 0)) || (uVar5 != 0)) {
    iVar3 = 0;
    puVar4 = &Pad_InputMaskTable;
    do {
      uVar1 = *puVar4;
      iVar2 = -1;
      if ((uVar6 & uVar1) == 0) {
        if ((uVar5 & uVar1) == 0) {
          if ((uVar7 & uVar1) != 0) {
            iVar2 = 2;
          }
        }
        else {
          iVar2 = 0x12;
        }
      }
      else {
        iVar2 = 0x22;
      }
      puVar4 = puVar4 + 1;
      if (-1 < iVar2) {
        *piVar8 = iVar2 + iVar3;
        piVar8 = piVar8 + 1;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x10);
    pcVar9 = *(code **)(*obj + 0x30);
    while (piVar8 = piVar8 + -1, local_58 <= piVar8) {
      (*pcVar9)(obj,*piVar8);
    }
  }
}

// cc: psyq_2258
void SetPolyGtxFlags(int prim, int renderCtx)
{
    u8 flags;
    if (*(int *)(renderCtx + 0x1c) == 0) {
        flags = *(u8 *)(prim + 7) & 0xfd;
    } else {
        flags = *(u8 *)(prim + 7) | 2;
    }
    *(u8 *)(prim + 7) = flags;
    if (Other_PrimSemiTransFlag == 0) {
        flags = *(u8 *)(prim + 7) & 0xfe;
    } else {
        flags = *(u8 *)(prim + 7) | 1;
    }
    *(u8 *)(prim + 7) = flags;
    *(u8 *)(renderCtx + 0x14) = *(u8 *)(prim + 3);
    *(u8 *)(renderCtx + 0x15) = *(u8 *)(prim + 7);
}

// cc: psyq_2258
void SpuCallInit(void)
{
    SpuQuit();
}

// cc: psyq_2258
void SpuConfigureSequence(short seqHandle, s32 volLeft, s32 volRight)
{
    SpuSetVoiceVolume((int)seqHandle, volLeft, volRight, 0);
}

// cc: psyq_2258
void SpuDrawLineSegments(short *segments, int count, short *endpoints)
{
    int *lineBuffer;
    int segIdx;
    code *drawLine;
    short lineX, lineY;
    int lineLen;
    u32 lineColor;
    lineBuffer = (int *)GetGpuDisplayList();
    drawLine = *(code **)(*lineBuffer + 100);
    if ((count != 0) && (segIdx = 0, 0 < count)) {
        do {
            /* Draw horizontal line segment */
            lineX = *segments + segments[2] - 1;
            lineY = segments[1];
            lineLen = 1;
            lineColor = *(u32 *)(segments + 4);
            (*drawLine)(lineBuffer, &lineX, (int)*endpoints, (int)endpoints[1]);
            /* Draw vertical line segment */
            lineX = *segments;
            lineY = segments[1];
            lineLen = *(int *)(segments + 2) - 1;
            lineColor = *(u32 *)(segments + 4);
            (*drawLine)(lineBuffer, &lineX, *segments + 1, (int)segments[1]);
            /* Draw connecting line from endpoint to next segment */
            lineX = *endpoints;
            lineY = endpoints[1];
            segIdx++;
            lineLen = 1;
            lineColor = *(u32 *)(segments + 4);
            (*drawLine)(lineBuffer, &lineX, (int)*segments, (int)segments[1]);
        } while (segIdx < count);
    }
}

// cc: psyq_2258
u32 SpuGetFrameRate(void)
{
    return SpuFrameCounter;
}

// cc: psyq_2258
bool SpuGetInTransfer(void)
{
    return SpuTransferInProgress == 0;
}

// cc: psyq_2258
void *SpuGetVtable_ObjectA(void)
{
    return &SpuSeqObjectVtable;
}

// cc: psyq_2258
void *SpuGetVtable_ObjectB(void)
{
    return &SpuSeqTrackVtableB;
}

// cc: psyq_2258
void *SpuGetVtable_ObjectC(void) { return (void *)SPU_VTABLE_OBJECTC; }

// cc: psyq_2258
void *SpuGetVtable_SeqChannelAccessor(void)
{
    return &SpuSeqChannelVtable;
}

// cc: psyq_2258
void *SpuGetVtable_SeqLineDraw(void) { return (void *)SPU_VTABLE_OBJECTB; }

// cc: psyq_2258
void *SpuGetVtable_SeqPlayer(void) { return (void *)SPU_VTABLE_SEQPLAYER; }

// cc: psyq_2258
void *SpuGetVtable_SeqPlayerAccessor(void)
{
    return &SpuSeqPlayerVtable;
}

// cc: psyq_2258
void *SpuGetVtable_SeqTrackAccessor(void)
{
    return &SpuSeqTrackVtable;
}

// cc: psyq_2258
void SpuInitCold(void)
{
    SpuInitSystem(0);
}

// cc: psyq_2258
void SpuInitSystem(s32 isColdBoot)
{
    s32 i, j;
    u16 val;
    volatile u16 *regPtr;
    volatile u16 *volPtr;
    if (isColdBoot == 0)
        SpuInit();
    else
        Sound_InitHot();
    /* Init SPU register shadows: 8 regs x 24 voices */
    regPtr = (volatile u16 *)0x1f801c0a;
    i = 0;
    do {
        j = 0;
        do {
            val = SpuRegDefaults[j];
            *regPtr = val;
            regPtr++;
            j++;
        } while (j < 8);
        i++;
    } while (i < 0x18);
    /* Set master volume */
    volPtr = &SPU_MAIN_VOL_L;
    i = 0;
    do {
        *volPtr = SpuMasterVolDefaults[i];
        volPtr++;
        i++;
    } while (i < SOUND_CHANNEL_MAX);
    SpuInitAllVoices(0x18);
    /* Clear attribute blocks: 32 channels x 0x40 bytes */
    for (i = 0; i < 0x20; i++)
        for (j = 0; j < 0x10; j++)
            *(u32 *)((s32)&SpuAttributeBlockBase + i * 0x40 + j * 4) = 0;
    SpuTickRate = 0x3c;
    SpuOpenChannelMask = 0;
    TimerSpinCounter = 0;
    TimerMode = 0xffffffff;
    TimerCountUp = 0;
    SavedInterruptCB = 0;
    VideoMode = GetVideoMode();
    SpuSeqBusyFlag = 0;
}

// cc: psyq_2258
void SpuInitVoiceArray(s32 baseAddr, s16 voiceCount, s16 voicesPerBank)
{
    s32 i, j, voiceOffs;
    s32 *ptrTable;
    SpuTotalVoiceCount = voiceCount;
    SpuVoicesPerBank = voicesPerBank;
    if (0 < voiceCount) {
        ptrTable = (s32 *)SpuVoicePtrTable;
        i = 0;
        do {
            *ptrTable = baseAddr + i * 0xac;
            ptrTable++;
            i += voicesPerBank;
        } while (i < voiceCount);
    }
    for (i = 0; i < SpuTotalVoiceCount; i++) {
        ptrTable = (s32 *)SpuVoicePtrTable + i;
        for (j = 0; j < (s32)SpuVoicesPerBank; j++) {
            voiceOffs = j * 0xac;
            *(u32 *)(voiceOffs + *ptrTable + 0x90) = 0;
            *(u8 *)(voiceOffs + *ptrTable + 0x3c) = 0xff;
            *(u8 *)(voiceOffs + *ptrTable) = 0;
            *(s16 *)(voiceOffs + *ptrTable + 0x3e) = 0;
            *(s16 *)(voiceOffs + *ptrTable + 0x40) = 0;
            *(u32 *)(voiceOffs + *ptrTable + 0x94) = 0;
            *(u32 *)(voiceOffs + *ptrTable + 0x98) = 0;
            *(s16 *)(voiceOffs + *ptrTable + 0x42) = 0;
            *(u32 *)(voiceOffs + *ptrTable + 0xa4) = 0;
            *(u32 *)(voiceOffs + *ptrTable + 0xa0) = 0;
            *(u32 *)(voiceOffs + *ptrTable + 0x9c) = 0;
            *(s16 *)(voiceOffs + *ptrTable + 0x44) = 0;
            *(s16 *)(voiceOffs + *ptrTable + 0x74) = SOUND_VOLUME_DEFAULT;
            *(s16 *)(voiceOffs + *ptrTable + 0x76) = SOUND_VOLUME_DEFAULT;
            *(s16 *)(voiceOffs + *ptrTable + 0x78) = SOUND_VOLUME_DEFAULT;
            *(s16 *)(voiceOffs + *ptrTable + 0x7a) = SOUND_VOLUME_DEFAULT;
        }
    }
}

// cc: psyq_2258
s32 SpuMallocInternal(u32 *vabData, s32 bankIndex, s16 skipAlloc, s32 spuAddr)
{
    u8   progCount;
    s16  bankId;
    s32  totalSize;
    s32  *sizeTable;
    u32 *progTable;   /* base of program entries (vabData + 8), preserved */
    u32 *iter;        /* iterator over program entries */
    u32 *voiceTbl;    /* voice attribute table pointer */
    u32  tmp;
    s32  i, j;
    s32  local_428[0x100];
    s32  vabVersion;
    bankId = 0x10;
    if (SpuGetInTransfer() == 1) return -1;
    SpuSetInTransfer(1);
    i = (s32)(s16)bankIndex;
    if (0xf < i) {
        SpuSetInTransfer(0);
        return -1;
    }
    /* Find or assign bank slot */
    if (i == -1) {
        for (j = 0; j < SOUND_CHANNEL_MAX; j++) {
            if (SpuBankLoadedFlags[j] == '\0') {
                SpuBankLoadedFlags[j] = 1;
                bankIndex = j;
                goto found;
            }
        }
    } else {
        if (SpuBankLoadedFlags[i] == '\0') {
            SpuBankLoadedFlags[i] = 1;
found:
            SpuLoadedBankCount++;
            bankId = (s16)bankIndex;
        }
    }
    if (bankId >= SOUND_CHANNEL_MAX)
        goto cleanup;
    /* Store VAB data pointer for this bank */
    *(u32 *)((u8 *)SpuBankVabDataPtrs + bankId * 4) = (u32)vabData;
    /* Validate VAB signature: top byte = 'VAB' (SOUND_VAB_MAGIC) */
    if (*vabData >> 8 != SOUND_VAB_MAGIC) {
        SpuBankLoadedFlags[bankId] = 0;
        goto cleanup;
    }
    SpuMaxPrograms = 0x40; /* default max programs */
    vabVersion = *vabData & 0xff;
    if ((vabVersion == 0x70) && (4 < (s32)vabData[1]))
        SpuMaxPrograms = 0x80;
    if (*(u16 *)((s32)vabData + 0x12) > (s32)SpuMaxPrograms)
        goto clearBank;
    /* Program table starts at vabData + 8. Store base for later writes. */
    progTable = vabData + 8;
    *(u32 *)((u8 *)SpuBankProgramTables + bankId * 4) = (u32)progTable;
    /* Count active programs using iterator (does not modify progTable) */
    i = 0;
    tmp = 0;
    iter = progTable;
    if (SpuMaxPrograms != 0) {
        do {
            iter[2] = tmp;
            if ((s8)*iter != '\0')
                tmp++;
            i++;
            iter += 4; /* 4 u32 = 16 bytes per program entry */
        } while (i < (s32)SpuMaxPrograms);
    }
    /* iter now points past program table = start of voice attribute data */
    i = 0;
    sizeTable = local_428;
    *(u32 *)((u8 *)SpuBankVoiceAttrTables + bankId * 4) = (u32)iter;
    progCount = *(u8 *)((s32)vabData + 0x16);
    /* Skip past voice attribute entries (numVoices * 0x80 bytes) */
    voiceTbl = (u32 *)((u8 *)iter +
                       (u32)*(u16 *)((s32)vabData + 0x12) * 0x80);
    /* Build size table from the SPU offset table entries (2 bytes each).
       voiceTbl points past voice attribute data to the offset table. */
    do {
        if ((s32)sizeTable <= (s32)(sizeTable + progCount)) {
            totalSize = (u32)(u16)*(u16 *)voiceTbl << 2;
            if (4 < (s32)vabData[1])
                totalSize = (u32)(u16)*(u16 *)voiceTbl << 3;
            *sizeTable = totalSize;
            i += *sizeTable;
        }
        sizeTable++;
        voiceTbl = (u32 *)((u8 *)voiceTbl + 2);
    } while ((s32)sizeTable < (s32)(local_428 + progCount + 1));
    *(u32 *)((u8 *)SpuBankVoiceOffsetTable + bankId * 4) = (u32)voiceTbl;
    /* Allocate SPU memory if requested */
    if ((skipAlloc == 0) && (spuAddr = PsyqSpuMalloc(i), spuAddr == -1)) {
        SpuBankLoadedFlags[bankId] = 0;
        goto cleanup;
    }
    if ((u32)(spuAddr + i) >= 0x80001)
        goto clearBank;
    *(s32 *)((u8 *)SpuBankSpuAddrTable + bankId * 4) = spuAddr;
    /* Write program SPU offsets into the program table (using progTable base).
       Each 16-byte program entry gets offsets at +12 and +14 bytes. */
    tmp = 0;
    j = 0;
    sizeTable = local_428;
    do {
        j += *sizeTable;
        if ((tmp & 1) == 0) {
            /* Even index: write at +3 u32 = byte offset +12 */
            *(s16 *)(progTable + ((s32)tmp / 2) * 4 + 3) =
                (s16)((u32)(spuAddr + j) >> 3);
        } else {
            /* Odd index: write at byte offset ((tmp/2)*16 + 14) */
            *(s16 *)((u8 *)progTable + ((s32)tmp / 2) * 0x10 + 0xe) =
                (s16)((u32)(spuAddr + j) >> 3);
        }
        tmp++;
        sizeTable++;
    } while ((s32)tmp <= (s32)(u32)progCount);
    *(s32 *)((u8 *)SpuBankTotalSizes + bankId * 4) = j;
    SpuBankLoadedFlags[bankId] = 2;
    SpuSetInTransfer(0);
    return bankId;
clearBank:
    SpuBankLoadedFlags[bankId] = 0;
cleanup:
    SpuSetInTransfer(0);
    SpuLoadedBankCount--;
    return -1;
}

// cc: psyq_2258
s32 SpuMallocSimple(u32 *vabData, s16 bankIndex)
{
    return SpuMallocInternal(vabData, (s32)bankIndex, 0, 0);
}

// cc: psyq_2258
s32 SpuMixVolume(u32 voiceId, s16 stage, s16 program, u32 volMultiplier, u16 envAdjust)
{
    u32 idx;
    u32 attrA, attrB, envC, envD;
    u32 base, scaledL, scaledR;
    s32 matchCount;
    s32 voicePtr;
    s32 pitchVal;
    u8 i;
    matchCount = 0;
    voicePtr = ((s32)(voiceId & 0xff00) >> 8) * 0xac + SpuVoicePtrTable[voiceId & 0xff];
    SpuSelectProgram((s32)stage, (s32)program);
    SpuCurrentVoiceId = (s16)voiceId;
    if (SpuVoiceCount != 0) {
        for (i = 0; i < SpuVoiceCount; i++) {
            if ((VoiceSoundId[i * 0x1a / 2] == (s16)voiceId) &&
                ((s32)VoiceChannel[i * 0x1a / 2] == (s32)program) &&
                (VoiceLocation[i * 0x1a / 2] == stage)) {
                attrA = (u32)*(u8 *)((s16)VoiceProgramIdx[i * 0x1a / 2] * 0x10 + SpuCurrentProgramData + 1);
                attrB = (u32)*(u8 *)((s16)VoiceChannel[i * 0x1a / 2] * 0x10 + SpuCurrentProgramData + 1);
                if (attrA != attrB)
                    attrA = attrB;
                pitchVal = (s32)VoiceVolume[i * 0x1a / 2] * (s32)(volMultiplier & 0xffff) / SOUND_VOLUME_DEFAULT;
                base = ((u32)*(u8 *)(SpuCurrentBankData + 0x18) * pitchVal * SPU_PITCH_MAX) / SPU_PITCH_MIN;
                base = base * attrA *
                       (u32)*(u8 *)((s16)VoiceBankIdx[i * 0x1a / 2] * 0x20 + SpuCurrentVoiceAttr + 2) / SPU_PITCH_MIN;
                scaledL = (base * *(u16 *)(voicePtr + 0x74)) / SOUND_VOLUME_DEFAULT;
                envC = (u32)*(u8 *)((s16)VoiceBankIdx[i * 0x1a / 2] * 0x20 + SpuCurrentVoiceAttr + 3);
                scaledR = (base * *(u16 *)(voicePtr + 0x76)) / SOUND_VOLUME_DEFAULT;
                if (envC < SOUND_VOLUME_HALF)
                    scaledR = (scaledR * envC) / 0x3f;
                else
                    scaledL = (scaledL * (SOUND_VOLUME_DEFAULT - envC)) / 0x3f;
                envD = (u32)*(u8 *)((s16)VoiceProgramIdx[i * 0x1a / 2] * 0x10 + SpuCurrentProgramData + 4);
                if (envD < SOUND_VOLUME_HALF)
                    scaledR = (scaledR * envD) / 0x3f;
                else
                    scaledL = (scaledL * (SOUND_VOLUME_DEFAULT - envD)) / 0x3f;
                envD = envAdjust & 0xff;
                if (envD < SOUND_VOLUME_HALF)
                    scaledR = (scaledR * envD) / 0x3f;
                else
                    scaledL = (scaledL * (SOUND_VOLUME_DEFAULT - envD)) / 0x3f;
                if (SpuMonoMixFlag == 1) {
                    if (scaledL < scaledR)
                        scaledL = scaledR;
                    scaledR = scaledL;
                }
                idx = (u32)i;
                SpuVolShadowL[idx * 8] = (s16)((scaledL * scaledL) / SPU_PITCH_MAX);
                SpuVolShadowR[idx * 8] = (s16)((scaledR * scaledR) / SPU_PITCH_MAX);
                matchCount++;
                VoiceDirtyFlags[idx] |= 3;
            }
        }
    }
    return matchCount;
}

// cc: psyq_2258
u32 SpuOpenSequence(void *seqDataPtr, short channel)
{
    u32 chanIdx;
    bool found;
    short parseResult;
    if (SpuOpenChannelMask == 0xffffffff) {
        /* All 32 channels in use */
        printf("Can\'t Open Sequence data any more\n\n");
        return (u32)-1;
    }
    chanIdx = 0;
    found = false;
    /* Find first free channel bit */
    do {
        if ((1 << (chanIdx & 0x1f) & SpuOpenChannelMask) == 0) {
            found = true;
        }
        chanIdx++;
    } while (!found);
    chanIdx--;
    /* Mark channel as in-use */
    SpuOpenChannelMask = 1 << (chanIdx & 0x1f) | SpuOpenChannelMask;
    /* Parse the sequence data for this channel */
    parseResult = SpuParseSeqData(chanIdx, (int)channel, seqDataPtr);
    if (parseResult == -1) {
        return (u32)-1;
    }
    return chanIdx;
}

// cc: psyq_2258
void SpuParamSetter(short param) { SetSpuParam((int)param, 0); }

// cc: psyq_2258
int SpuParseSeqData(int channel, int soundBankId, void *seqData)
{
    unsigned int sampleRate;
    int result;
    int i;
    int framesPerSec;
    short playSpeedCalc;
    int voicePtr;
    unsigned int speedRatio, ticksPerSec;
    char *seq = (char *)seqData;
    result = 0;
    voicePtr = channel * 0xac + SpuVoicePtrTable[channel];
    *(short *)(voicePtr + 0x4c) = (short)soundBankId;
    *(short *)(voicePtr + 0x4a) = 0;
    *(char *)(voicePtr + 0x13) = 0;
    *(char *)(voicePtr + 0x14) = 0;
    *(char *)(voicePtr + 0x29) = 0;
    *(char *)(voicePtr + 0x15) = 0;
    *(char *)(voicePtr + 0x16) = 0;
    *(char *)(voicePtr + 0x2a) = 0;
    *(char *)(voicePtr + 0x12) = 0;
    *(int *)(voicePtr + 0x7c) = 0;
    *(int *)(voicePtr + 0x80) = 0;
    *(int *)(voicePtr + 0x84) = 0;
    *(short *)(voicePtr + 0x72) = 0;
    *(short *)(voicePtr + 0x48) = 0;
    *(char *)(voicePtr + 0x2b) = 0;
    *(int *)(voicePtr + 0x88) = 0;
    *(char *)(voicePtr + 0x27) = 0;
    *(char *)(voicePtr + 0x28) = 0;
    *(char *)(voicePtr + 0x10) = 0;
    *(char *)(voicePtr + 0x11) = 0;
    *(short *)(voicePtr + 0xa8) = SOUND_VOLUME_DEFAULT;
    *(short *)(voicePtr + 0xaa) = 0;
    for (i = 0; i < 0x10; i++) {
        *(char *)(voicePtr + i + 0x2c) = (char)i;
        *(unsigned char *)(voicePtr + i + 0x17) = SOUND_VOLUME_HALF;
        *(short *)(voicePtr + (i * 2) + 0x4e) = SOUND_VOLUME_DEFAULT;
    }
    *(short *)(voicePtr + 0x6e) = 1;
    *(int *)(voicePtr + 4) = (int)seq;
    if ((*seq == 'S') || (*seq == 'p')) {
        *(int *)(voicePtr + 4) = (int)(seq + 8);
        if (seq[7] == 0x01) {
            char highByte, lowByte;
            unsigned char b1, b2, b3;
            unsigned char *dataPtr;
            *(int *)(voicePtr + 4) = (int)(seq + 9);
            highByte = seq[8];
            *(int *)(voicePtr + 4) = (int)(seq + 10);
            lowByte = seq[9];
            *(short *)(voicePtr + 0x4a) = (short)((unsigned char)highByte << 8 | (unsigned char)lowByte);
            dataPtr = (unsigned char *)*(int *)(voicePtr + 4);
            *(unsigned char **)(voicePtr + 4) = dataPtr + 1;
            b1 = *dataPtr;
            *(unsigned char **)(voicePtr + 4) = dataPtr + 2;
            b2 = dataPtr[1];
            *(unsigned char **)(voicePtr + 4) = dataPtr + 3;
            b3 = dataPtr[2];
            sampleRate = (unsigned int)b1 << 16 | (unsigned int)b2 << 8 | (unsigned int)b3;
            if (sampleRate == 0) trap(0x1c00);
            *(int *)(voicePtr + 0x84) = (int)sampleRate;
            if (sampleRate >> 1 < 60000000U % sampleRate)
                *(int *)(voicePtr + 0x84) = (int)(60000000 / sampleRate + 1);
            else
                *(int *)(voicePtr + 0x84) = (int)(60000000 / sampleRate);
            *(int *)(voicePtr + 0x8c) = *(int *)(voicePtr + 0x84);
            *(int *)(voicePtr + 4) = *(int *)(voicePtr + 4) + 2;
            result = Sound_AdvanceDataPtrEx(channel, 0);
            speedRatio = (unsigned int)(*(short *)(voicePtr + 0x4a) * *(int *)(voicePtr + 0x84));
            *(int *)(voicePtr + 0x0c) = *(int *)(voicePtr + 4);
            framesPerSec = SpuTickRate;
            *(int *)(voicePtr + 0x7c) = result;
            *(int *)(voicePtr + 0x88) = result;
            *(int *)(voicePtr + 8) = *(int *)(voicePtr + 4);
            ticksPerSec = (unsigned int)framesPerSec * 0x3c;
            if (speedRatio * 10 < ticksPerSec) {
                if (speedRatio == 0) trap(0x1c00);
                playSpeedCalc = (short)((unsigned int)(framesPerSec * 600) / speedRatio);
                *(short *)(voicePtr + 0x6e) = playSpeedCalc;
                *(short *)(voicePtr + 0x70) = playSpeedCalc;
            } else {
                if (ticksPerSec == 0) trap(0x1c00);
                if (ticksPerSec == 0) trap(0x1c00);
                *(short *)(voicePtr + 0x6e) = (short)0xffff;
                playSpeedCalc = (short)(((unsigned int)(*(short *)(voicePtr + 0x4a) * *(int *)(voicePtr + 0x84) * 10)) / ticksPerSec);
                *(short *)(voicePtr + 0x70) = playSpeedCalc;
                if ((unsigned int)(framesPerSec * 0x1e) <
                    ((unsigned int)(*(short *)(voicePtr + 0x4a) * *(int *)(voicePtr + 0x84) * 10)) % ticksPerSec)
                    *(short *)(voicePtr + 0x70) = playSpeedCalc + 1;
            }
            result = 0;
            *(short *)(voicePtr + 0x72) = *(short *)(voicePtr + 0x70);
        } else {
            printf("This is not SEQ Data.\n");
            result = -1;
        }
    } else {
        printf("This is an old SEQ Data Format.\n");
        result = 0;
    }
    return result;
}

// cc: psyq_2258
u32 SpuParseSeqHeader(u16 channel, s16 soundBankId, char *seqData)
{
    int voicePtr;
    u32 sampleRate;
    u32 result;
    int i;
    s32 framesPerSec;
    short playSpeedCalc;
    int voiceOffset;
    result = 0;
    voicePtr = GetVoicePtr((s16)channel, 0);
    /* Initialize voice fields */
    *(s16 *)(voicePtr + 0x4c) = soundBankId;
    *(u16 *)(voicePtr + 0x4a) = 0;     /* seqType */
    *(u8 *)(voicePtr + 0x13) = 0;      /* effect1Type */
    *(u8 *)(voicePtr + 0x14) = 0;      /* effect2Type */
    *(u8 *)(voicePtr + 0x29) = 0;      /* effectChangeCount */
    *(u8 *)(voicePtr + 0x15) = 0;      /* volumeParam */
    *(u8 *)(voicePtr + 0x16) = 0;      /* sfxType */
    *(u8 *)(voicePtr + 0x2a) = 0;      /* volumeChangeCount */
    *(u8 *)(voicePtr + 0x12) = 0;      /* channelIndex */
    *(u32 *)(voicePtr + 0x7c) = 0;     /* initialDataOffset */
    *(u32 *)(voicePtr + 0x80) = 0;     /* seqOffset */
    *(u32 *)(voicePtr + 0x84) = 0;     /* sampleRate */
    *(u16 *)(voicePtr + 0x72) = 0;     /* playSpeedBackup */
    *(u16 *)(voicePtr + 0x48) = 0;     /* reserved */
    *(u8 *)(voicePtr + 0x2b) = 0;      /* keyOn */
    *(u32 *)(voicePtr + 0x88) = 0;     /* currentDataOffset */
    *(u8 *)(voicePtr + 0x27) = 0;      /* damperMode */
    *(u8 *)(voicePtr + 0x28) = 0;      /* damperCounter */
    *(u8 *)(voicePtr + 0x10) = 0;      /* mode */
    *(u8 *)(voicePtr + 0x11) = 0;      /* keyOff */
    /* Default values */
    *(u16 *)(voicePtr + 0xa8) = SOUND_VOLUME_DEFAULT;  /* panVolL */
    *(u16 *)(voicePtr + 0xaa) = 0;     /* panVolR */
    /* Initialize per-channel volumes and effect levels */
    voiceOffset = voicePtr;
    for (i = 0; i < 0x10; i++) {
        *(s8 *)(voicePtr + i + 0x2c) = (s8)i;           /* channelOrder[i] = i */
        *(u8 *)(voicePtr + i + 0x17) = SOUND_VOLUME_HALF;             /* volume[i] = default (0x40) */
        *(u16 *)(voiceOffset + 0x4e) = SOUND_VOLUME_DEFAULT;             /* effectVol[i] = max */
        i++;
        voiceOffset += 2;
    }
    /* Set default play speed */
    *(u16 *)(voicePtr + 0x6e) = 1;    /* playSpeed */
    /* Store sequence data pointer */
    *(char **)(voicePtr + 4) = seqData;
    /* Check for 'S' or 'p' header (SEQ format marker) */
    if ((*seqData == 'S') || (*seqData == 'p')) {
        /* Skip 8-byte header */
        *(char **)(voicePtr + 4) = seqData + 8;
        if (seqData[7] == '\x01') {
            /* Version 1 SEQ format - full parsing */
            char highByte;
            char lowByte;
            byte b1, b2, b3;
            byte *dataPtr;
            u32 frameRate;
            u32 speedRatio;
            u32 ticksPerSec;
            /* Read sequence type (2 bytes big-endian) */
            *(char **)(voicePtr + 4) = seqData + 9;
            highByte = seqData[8];
            *(char **)(voicePtr + 4) = seqData + 10;
            lowByte = seqData[9];
            *(u16 *)(voicePtr + 0x4a) = (u16)((u8)highByte << 8 | (u8)lowByte);
            /* Read 3-byte sample rate (big-endian) */
            dataPtr = *(byte **)(voicePtr + 4);
            *(byte **)(voicePtr + 4) = dataPtr + 1;
            b1 = *dataPtr;
            *(byte **)(voicePtr + 4) = dataPtr + 2;
            b2 = dataPtr[1];
            *(byte **)(voicePtr + 4) = dataPtr + 3;
            b3 = dataPtr[2];
            sampleRate = (u32)b1 << 0x10 | (u32)b2 << 8 | (u32)b3;
            if (sampleRate == 0) {
                trap(0x1c00);  /* Division by zero */
            }
            /* Calculate frames per second from sample rate */
            *(u32 *)(voicePtr + 0x84) = sampleRate;
            if (sampleRate >> 1 < 60000000U % sampleRate) {
                *(u32 *)(voicePtr + 0x84) = 60000000 / sampleRate + 1;
            } else {
                *(u32 *)(voicePtr + 0x84) = 60000000 / sampleRate;
            }
            /* Store backup of sample rate */
            *(u32 *)(voicePtr + 0x8c) = *(u32 *)(voicePtr + 0x84);
            /* Skip 2 padding bytes */
            *(int *)(voicePtr + 4) = *(int *)(voicePtr + 4) + 2;
            /* Get initial data offset from sequence */
            result = Sound_AdvanceDataPointer();
            /* Calculate total ticks per second */
            speedRatio = (int)*(short *)(voicePtr + 0x4a) * *(int *)(voicePtr + 0x84);
            /* Store initial data offset and base pointers */
            *(u32 *)(voicePtr + 0x0c) = *(u32 *)(voicePtr + 4);  /* loopStartPtr */
            framesPerSec = SpuTickRate;
            *(u32 *)(voicePtr + 0x7c) = result;   /* initialDataOffset */
            *(u32 *)(voicePtr + 0x88) = result;   /* currentDataOffset */
            *(u32 *)(voicePtr + 8) = *(u32 *)(voicePtr + 4);      /* dataBasePtr */
            ticksPerSec = framesPerSec * 0x3c;
            /* Calculate play speed: ticks per second vs sequence speed */
            if (speedRatio * 10 < ticksPerSec) {
                /* Sequence is slower than frame rate - calculate speed multiplier */
                if (speedRatio == 0) {
                    trap(0x1c00);  /* Division by zero */
                }
                playSpeedCalc = (short)((u32)(framesPerSec * 600) / speedRatio);
                *(u16 *)(voicePtr + 0x6e) = playSpeedCalc;     /* playSpeed */
                *(u16 *)(voicePtr + 0x70) = playSpeedCalc;     /* playSpeedDefault */
            } else {
                /* Sequence is faster than frame rate - set max speed */
                if (ticksPerSec == 0) {
                    trap(0x1c00);  /* Division by zero */
                }
                if (ticksPerSec == 0) {
                    trap(0x1c00);  /* Division by zero */
                }
                *(u16 *)(voicePtr + 0x6e) = 0xffff;  /* playSpeed = max */
                playSpeedCalc = (short)((u32)(
                    (int)*(short *)(voicePtr + 0x4a) *
                    *(int *)(voicePtr + 0x84) * 10
                ) / ticksPerSec);
                *(s16 *)(voicePtr + 0x70) = playSpeedCalc;
                /* Round up if remainder exceeds half-tick */
                if ((u32)(framesPerSec * 0x1e) <
                    (u32)((int)*(short *)(voicePtr + 0x4a) *
                          *(int *)(voicePtr + 0x84) * 10) % ticksPerSec) {
                    *(s16 *)(voicePtr + 0x70) = playSpeedCalc + 1;
                }
            }
            /* Store play speed backup */
            result = 0;
            *(u16 *)(voicePtr + 0x72) = *(u16 *)(voicePtr + 0x70);
        } else {
            /* Unknown SEQ version */
            printf("This is not SEQ Data.\n");
            result = (u32)-1;
        }
    } else {
        /* Old SEQ format - no additional parsing needed */
        printf("This is an old SEQ Data Format.\n");
        result = 0;
    }
    return result;
}

// cc: psyq_2258
void SpuPlaySequence(int obj)
{
    int *vobj;
    int texId;
    int clutId;
    int local_18[2];
    if (*(int *)(*(int *)(obj + 0x20) + 8) != 0) {
        CdModeSubE(0, 0, 0);
        vobj = (int *)Spu_NewSeqTrack(0, 0, 0, 0);
        (*(code *)(*vobj + 300))(vobj, 0);
        texId = (int)func_800491fc(local_18, 0);
        clutId = (int)func_800493c8(local_18[0]);
        (*(code *)(*vobj + 0x44))(vobj, *(int *)(obj + 0x1c), texId, clutId, 1);
        (*(code *)(*vobj + 4))(vobj);
    }
}

// cc: psyq_2258
void SpuReadVoiceVolume(u16 bank, s16 voiceIndex)
{
    int voicePtr;
    int *bankVoices;
    bankVoices = (int *)&SpuVoicePtrTable + ((int)((u32)bank << 0x10) >> 0xe);
    voicePtr = voiceIndex * 0xac + *bankVoices;
    /* Read current volume L/R from PsyQ */
    SpuGetVoiceVolume(
        (int)(short)(bank | voiceIndex << 8),
        voicePtr + *bankVoices + 0x78,    /* pitch address */
        voicePtr + *bankVoices + 0x7a     /* reserved address */
    );
    /* Clear keyOn and pendingKeyOn, set needsUpdate */
    *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) & ~VOICE_FLAG_ACTIVE;
    *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) & ~VOICE_FLAG_REVERB;
    *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) | 0x02;
}

// cc: psyq_2258
void SpuReadVoiceVolumeSimple(s16 bank)
{
    SpuReadVoiceVolume((int)bank, 0);
}

// cc: psyq_2258
void SpuResetAllVoices(void)
{
    u32 idx;
    u16 bitLow, bitHigh;
    s32 regOffs;
    u8 i;
    if (SpuVoiceCount != 0) {
        for (i = 0; (s16)i < (s16)(u16)SpuVoiceCount; i++) {
            VoiceAge[i * 0x1a / 2] = 0x18;
            VoicePitch[i * 0x1a / 2] = 0xff;
            VoiceStatus[i * 0x34] = 0;
            VoiceSampleRate[i * 0x1a / 2] = 0;
            VoiceLifetime[i * 0x1a / 2] = 0;
            VoiceSoundId[i * 0x1a / 2] = 0xff;
            VoiceProgramIdx[i * 0x1a / 2] = 0;
            VoiceChannel[i * 0x1a / 2] = 0;
            VoiceBankIdx[i * 0x1a / 2] = 0xff;
            regOffs = i * 0x10;
            *(u16 *)(REG_SPU_VOICE_BASE + regOffs) = 0x200;
            *(u16 *)(0x1f801c04 + regOffs) = FIXED_12;
            *(u16 *)(0x1f801c08 + regOffs) = SPU_NOISE_FREQ;
            *(u16 *)(0x1f801c0a + regOffs) = 0;
            *(u16 *)(0x1f801c0c + regOffs) = 0;
            *(u16 *)(0x1f801c0a + regOffs) = SPU_NOTE_HOLD;
            idx = (u32)(u16)i;
            bitHigh = (u16)(1 << (idx & 0x1f));
            if (idx < SOUND_CHANNEL_MAX)
                bitLow = 0;
            else {
                bitHigh = 0;
                bitLow = (u16)(1 << (idx - SOUND_CHANNEL_MAX & 0x1f));
            }
            SpuCurrentChannelIdx = i;
            VoiceStatus[idx * 0x34] = 0;
            VoiceSampleRate[idx * 0x1a / 2] = 0;
            VoicePitch[idx * 0x1a / 2] = 0;
            SpuVoiceFreeMaskL = bitHigh | SpuVoiceFreeMaskL;
            SpuKeyOnMaskL &= ~SpuVoiceFreeMaskL;
            SpuVoiceFreeMaskH = bitLow | SpuVoiceFreeMaskH;
            SpuKeyOnMaskH &= ~SpuVoiceFreeMaskH;
        }
    }
}

// cc: psyq_2258
void SpuResetVoiceBank(s16 bank)
{
    int voicePtr;
    int i;
    int *bankVoices;
    u32 chanMask;
    chanMask = (u32)bank;
    /* Stop playback and release channel */
    SpuSetVoiceVolume(chanMask, 0, 0, 1);
    SpuStopVoice(chanMask);
    /* Release this bank's channel from the open bitmask */
    SpuOpenChannelMask = ~(1 << (chanMask & 0x1f)) & SpuOpenChannelMask;
    /* Reset all voices in this bank */
    i = 0;
    if (0 < (int)SpuVoicesPerBank) {
        bankVoices = (int *)&SpuVoicePtrTable + chanMask;
        voicePtr = 0;
        do {
            /* Clear all state fields */
            *(u32 *)(voicePtr + *bankVoices + 0x90) = 0;       /* flags */
            *(u8 *)(voicePtr + *bankVoices + 0x3c) = 0xff;     /* reserved */
            *(u8 *)(voicePtr + *bankVoices) = 0;                /* reserved */
            *(s16 *)(voicePtr + *bankVoices + 0x3e) = 0;       /* fadeStartVol */
            *(s16 *)(voicePtr + *bankVoices + 0x40) = 0;       /* fadeTargetVol */
            *(u32 *)(voicePtr + *bankVoices + 0x94) = 0;       /* fadeTargetVol2 */
            *(u32 *)(voicePtr + *bankVoices + 0x98) = 0;       /* fadeTotalFrames */
            *(s16 *)(voicePtr + *bankVoices + 0x42) = 0;       /* fadeDelta */
            *(u32 *)(voicePtr + *bankVoices + 0xa4) = 0;       /* reserved */
            *(u32 *)(voicePtr + *bankVoices + 0xa0) = 0;       /* reserved */
            *(u32 *)(voicePtr + *bankVoices + 0x9c) = 0;       /* reserved */
            *(s16 *)(voicePtr + *bankVoices + 0x44) = 0;       /* reserved */
            i++;
            /* Set default volume L/R to max (0x7f) */
            *(u16 *)(voicePtr + *bankVoices + 0x74) = SOUND_VOLUME_DEFAULT;    /* volumeL */
            voicePtr = voicePtr + 0xac;
            *(u16 *)(voicePtr + *bankVoices - 0xac + 0x76) = SOUND_VOLUME_DEFAULT; /* volumeR */
        } while (i < (int)SpuVoicesPerBank);
    }
}

// cc: psyq_2258
void SpuResetVoiceBankSimple(s16 bank)
{
    SpuResetVoiceBank((int)bank);
}

// cc: psyq_2258
s32 SpuSelectProgram(u16 bank, s16 program)
{
    s8 bankIdx;
    if (bank >= SOUND_CHANNEL_MAX)
        return 0xffffffff;
    bankIdx = (s8)bank;
    if (SpuBankLoadedFlags[bankIdx] != 1)
        return 0xffffffff;
    if ((s32)program >= (s32)SpuMaxPrograms)
        return 0xffffffff;
    /* Byte-level access: each bank owns 4 bytes in these tables */
    SpuCurrentProgramData = *(u32 *)((u8 *)SpuBankProgramTables + bankIdx * 4);
    SpuCurrentBankData = *(u32 *)((u8 *)SpuBankVabDataPtrs + bankIdx * 4);
    SpuCurrentVoiceAttr = *(u32 *)((u8 *)SpuBankVoiceAttrTables + bankIdx * 4);
    SpuCurrentBankIdx = bankIdx;
    SpuCurrentProgramIdx = (s8)program;
    SpuCurrentVoiceAttrIdx = *(u8 *)(program * 0x10 + SpuCurrentProgramData + 8);
    return 0;
}

// cc: psyq_2258
void SpuSetFrameRate(u32 setting)
{
    bool isPal;
    isPal = (setting & 0x1000) != 0;
    FrameRateSetting = setting;
    if (isPal)
        FrameRateSetting = setting & 0xfff;
    FrameRatePalFlag = (u32)isPal;
    if (5 < (s32)FrameRateSetting) {
        SpuTickRate = FrameRateSetting;
        return;
    }
    switch (FrameRateSetting) {
    case 0:
        break;
    case 1:
        if (VideoMode == 0) {
            FrameRateSetting = 5;
            SpuTickRate = 0x3c;
        } else {
            FrameRateSetting = 0x3c;
            SpuTickRate = 0x3c;
        }
        return;
    case 2:
        SpuTickRate = 0xf0;
        return;
    case 3:
        SpuTickRate = 0x78;
        return;
    case 4:
        if (VideoMode == 1) {
            FrameRateSetting = 5;
            SpuTickRate = 0x32;
        } else {
            FrameRateSetting = 0x32;
            SpuTickRate = 0x32;
        }
        return;
    case 5:
        break;
    default:
        goto useDefault;
    }
    if ((VideoMode == 0) || (VideoMode != 1))
useDefault:
        SpuTickRate = 0x3c;
    else
        SpuTickRate = 0x32;
}

// cc: psyq_2258
void SpuSetInTransfer(s32 flag)
{
    SpuTransferInProgress = (u32)(flag != 1);
}

// cc: psyq_2258
s32 SpuSetSeqParam(u16 channel, s16 voiceIndex, s16 fadeStartVol, s16 fadeTotalFrames)
{
    if (channel < 0x18) {
        SpuSetVoiceFade((s32)(s16)channel, (s32)voiceIndex, (s32)fadeStartVol, (s32)fadeTotalFrames);
        return 0;
    }
    return 0xffffffff;
}

// cc: psyq_2258
void SpuSetVoiceFade(s16 bank, s16 voiceIndex, s16 fadeStartVol, u32 fadeTotalFrames)
{
    u32 absVol;
    u32 flags;
    int voicePtr;
    int *bankVoices;
    voicePtr = GetVoicePtr(bank, voiceIndex);
    /* Only apply fade if voice is not stopped or in reset */
    if (((*(u32 *)(voicePtr + 0x90) & VOICE_FLAG_LOOP) == 0) &&
        ((*(u32 *)(voicePtr + 0x90) & VOICE_FLAG_PITCH) == 0)) {
        absVol = (u32)fadeStartVol;
        if (absVol != 0) {
            /* Use absolute value for delta calculation */
            if ((s32)absVol < 0) {
                absVol = -absVol;
            }
            /* Store fade parameters */
            *(s16 *)(voicePtr + 0x3e) = fadeStartVol;   /* fadeStartVol */
            *(u32 *)(voicePtr + 0x94) = fadeTotalFrames; /* fadeTargetVol2 */
            *(s16 *)(voicePtr + 0x40) = fadeStartVol;   /* fadeTargetVol */
            *(u32 *)(voicePtr + 0x98) = fadeTotalFrames; /* fadeTotalFrames */
            /* Calculate fade delta: positive = fade up, negative = fade down */
            if (absVol < fadeTotalFrames) {
                if (absVol == 0) {
                    trap(0x1c00);  /* Division by zero */
                }
                *(s16 *)(voicePtr + 0x42) = (s16)(fadeTotalFrames / absVol);
            } else {
                if (fadeTotalFrames == 0) {
                    trap(0x1c00);  /* Division by zero */
                }
                *(s16 *)(voicePtr + 0x42) = -(s16)(absVol / fadeTotalFrames);
            }
        }
    }
    /* Mark voice for fade processing: set bit 4, clear bit 5 */
    bankVoices = (int *)&SpuVoicePtrTable + (bank * 4);
    voicePtr = voiceIndex * 0xac + *bankVoices;
    *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) | VOICE_FLAG_PLAYING;
    voicePtr = voiceIndex * 0xac + *bankVoices;
    *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) & ~VOICE_FLAG_STOPPED;
}

// cc: psyq_2258
void SpuSetVoiceFadeSimple(s16 bank, s16 fadeStartVol, u32 fadeTotalFrames)
{
    SpuSetVoiceFade(bank, 0, fadeStartVol, fadeTotalFrames);
}

// cc: psyq_2258
void SpuSetVoiceFlags(s16 bank, s16 voiceIndex)
{
    u32 flags;
    int voicePtr;
    voicePtr = GetVoicePtr(bank, voiceIndex);
    flags = *(u32 *)(voicePtr + 0x90);
    /* Only modify if not stopped (bit 9) and not in reset (bit 2) */
    if (((flags & VOICE_FLAG_KEYOFF) == 0) && ((flags & VOICE_FLAG_PITCH) == 0)) {
        /* Clear needsUpdate (bit 1), set pendingKeyOn (bit 3), set keyOn (bit 0) */
        *(u32 *)(voicePtr + 0x90) = flags & ~0x02;
        *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) | VOICE_FLAG_REVERB;
        *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) | VOICE_FLAG_ACTIVE;
    }
}

// cc: psyq_2258
void SpuSetVoiceFlagsSimple(s16 bank)
{
    SpuSetVoiceFlags(bank, 0);
}

// cc: psyq_2258
u32 SpuStartSeqVoice(s16 soundId, u16 program, u8 voiceAttrIdx,
                     u16 volParam1, u16 volParam2, s16 step1, s16 step2)
{
    u16  envVal;
    s32  result;
    s32  voicePtr;
    u32  voiceIdx;
    if (SpuSeqBusyFlag != 1) {
        SpuSeqBusyFlag = 1;
        result = SpuSelectProgram((s32)soundId, (s32)(s16)program);
        if (result == 0) {
            SpuCurrentVoiceId = 0x21;
            SpuVoiceVolParam1 = (s8)volParam1;
            SpuVoiceVolParam2 = (s8)volParam2;
            SpuVoiceStep1 = (s8)step1;
            if (step1 == step2) {
                SpuVoiceStepCalc = '@';
            } else if (step2 < step1) {
                if (step1 == 0) trap(0x1c00);
                if ((step1 == -1) && (step2 << 6 == -0x80000000)) trap(0x1800);
                SpuVoiceStepCalc = (char)((step2 << 6) / step1);
            } else {
                if (step2 == 0) trap(0x1c00);
                if ((step2 == -1) && (step1 << 6 == -0x80000000)) trap(0x1800);
                SpuVoiceStep1 = (s8)step2;
                SpuVoiceStepCalc = (char)SOUND_VOLUME_DEFAULT - (char)((step1 << 6) / step2);
            }
            /* Read program attribute bytes */
            voicePtr = (s32)((u32)program << 0x10) >> 0xc;
            SpuVoiceAttrByte1 = *(u8 *)(voicePtr + SpuCurrentProgramData + 1);
            SpuVoiceAttrByte4 = *(u8 *)(voicePtr + SpuCurrentProgramData + 4);
            SpuVoiceAttrType = *(u8 *)(voicePtr + SpuCurrentProgramData);
            /* Read voice attribute bytes */
            voicePtr = ((u32)voiceAttrIdx + (u32)SpuCurrentVoiceAttrIdx * 0x10) * 0x20 + SpuCurrentVoiceAttr;
            SpuVoiceAttrByte0 = *(u8 *)voicePtr;
            SpuCurrentPitch = *(s16 *)(voicePtr + 0x16);
            SpuVoiceAttrByte3 = *(u8 *)(voicePtr + 2);
            SpuVoiceAttrByte4b = *(u8 *)(voicePtr + 3);
            SpuVoiceAttrByte5 = *(u8 *)(voicePtr + 4);
            SpuVoiceAttrByte6 = *(u8 *)(voicePtr + 5);
            SpuVoiceAttrByte1b = *(u8 *)(voicePtr + 1);
            SpuVoiceAttrByte7 = *(u8 *)(voicePtr + 6);
            SpuVoiceAttrByte8 = *(u8 *)(voicePtr + 7);
            SpuVoiceAttrStoredIdx = voiceAttrIdx;
            if (SpuCurrentPitch != 0) {
                voiceIdx = SpuFindFreeVoice() & 0xff;
                if (voiceIdx != SpuVoiceCount) {
                    SpuCurrentChannelIdx = (u16)voiceIdx;
                    VoiceSoundId[voiceIdx * 0x1a / 2] = 0x21;
                    VoiceLocation[voiceIdx * 0x1a / 2] = soundId;
                    VoiceChannel[voiceIdx * 0x1a / 2] = program;
                    VoiceProgramIdx[voiceIdx * 0x1a / 2] = (u16)SpuCurrentVoiceAttrIdx;
                    VoicePitch[voiceIdx * 0x1a / 2] = SpuCurrentPitch;
                    Spu_DefaultParam[voiceIdx * 0x34 / 2] = volParam1;
                    VoiceStatus[voiceIdx * 0x34] = 1;
                    VoiceAge[voiceIdx * 0x1a / 2] = 0;
                    VoiceBankIdx[voiceIdx * 0x1a / 2] = (u16)SpuVoiceAttrStoredIdx;
                    SpuSetVoiceSample();
                    if (SpuCurrentPitch == 0xff)
                        SpuSetNoiseVoice(voiceIdx);
                    else {
                        envVal = SpuCalcSamplePitch(volParam1, volParam2);
                        SpuSetVoiceVolume(1, envVal, 0, 0);
                    }
                    SpuSeqBusyFlag = 0;
                    return voiceIdx;
                }
            }
        }
        SpuSeqBusyFlag = 0;
    }
    return 0xffffffff;
}

// cc: psyq_2258
int SpuStartSequence(int player)
{
    int soundBankPtr;
    int programPtr;
    short seqHandle;
    soundBankPtr = *(int *)(player + 0xc);
    programPtr = *(int *)(player + 0x10);
    /* Validate sound bank and program are loaded */
    if (soundBankPtr == 0 || programPtr == 0) {
        return 0;
    }
    if (*(short *)(soundBankPtr + 0x58) == 0) {
        return 0;
    }
    if (*(int *)(programPtr + 0x2c) == 0) {
        return 0;
    }
    /* Open the sequence: pass program data pointer and sound bank ID */
    seqHandle = SpuOpenSequence(
        *(int *)(programPtr + 0x10),
        (int)*(short *)(soundBankPtr + 0x54)
    );
    *(short *)(player + 0x14) = seqHandle;
    if (seqHandle == -1) {
        printf("Seq Open error in WBgmHandleMonitorEvent", 0x34);
    }
    /* Configure the opened sequence */
    SpuConfigureSequence((int)*(short *)(player + 0x14), 0x34, 0x34);
    /* Mark as playing */
    *(short *)(player + 0x1a) = 2;
    return 1;
}

// cc: psyq_2258
void SpuStartTimer(s32 arg)
{
    s32 i;
    u32 count;
    u32 spec;
    /* Spin wait */
    for (i = 0x3e6; -1 < i; i--);
    if (FrameRateSetting == 2) {
        count = 0x44e8;
        spec = 0xf2000002;
        TimerMode = 6;
    } else if (FrameRateSetting < 3) {
        if (FrameRateSetting == 0) return;
    } else {
        if (FrameRateSetting == 3) {
            count = 0x89d0;
            spec = 0xf2000002;
            TimerMode = 6;
        } else if (FrameRateSetting == 5) {
            if (arg == 0) {
                TimerSpinCounter++;
                return;
            } else {
                spec = 0xf2000003;
                TimerMode = 0;
                count = 1;
            }
            goto setupTimer;
        }
    }
    if (FrameRatePalFlag != 0) return;
    TimerMode = 6;
    spec = 0xf2000002;
    if (FrameRateSetting < 0x46) {
        count = 0x204cc0 / FrameRateSetting;
        TimerCountUp++;
    } else {
        count = 0x409980 / FrameRateSetting;
    }
setupTimer:
    if (TimerSpinCounter == 0) {
        EnterCriticalSection();
        ResetRCnt(spec);
        SetRCnt(spec, count & 0xffff, 0x1000);
        for (i = 0x7ce; -1 < i; i--);
        for (i = 0x7ce; -1 < i; i--);
        StartRCnt(spec);
        if (TimerMode == 0) {
            SavedInterruptCB = (void *) InterruptCallback (0, 0);
             InterruptCallback (6, &TimerCallback_SpuSet);
        } else {
            if (TimerCountUp == 0)
                 InterruptCallback (6, &TimerCallback_Default);
            else
                 InterruptCallback (6, &TimerCallback_VSync);
        }
        ExitCriticalSection();
    } else {
        VSyncCallback(TimerCallback_Default);
    }
}

// cc: psyq_2258
void SpuStartTimerHot(void)
{
    SpuStartTimer(1);
}

// cc: psyq_2258
void SpuStartVoicePlayback(u16 bank, s16 voiceIndex, s8 playMode, s16 initialPan)
{
    int voicePtr;
    int *bankVoices;
    bankVoices = (int *)&SpuVoicePtrTable + ((int)((u32)bank << 0x10) >> 0xe);
    voicePtr = voiceIndex * 0xac + *bankVoices;
    /* Clear stopped (bit 9) and reset-pending (bit 2) flags */
    *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) & ~VOICE_FLAG_KEYON;
    *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) & ~VOICE_FLAG_LOOP;
    /* Store panning value */
    *(s16 *)(voicePtr + 0x46) = initialPan;
    if (playMode == '\x01') {
        /* Start playback: set keyOn (bit 0), clear reserved, set keyOn flag */
        *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) | VOICE_FLAG_ACTIVE;
        *(u16 *)(voicePtr + 0x48) = 0;
        *(u8 *)(voicePtr + 0x2b) = 1;
        /* Trigger initial voice setup via PsyQ */
        SpuSetVoiceVolume(
            (int)(short)(bank | voiceIndex << 8),
            *(u16 *)(voicePtr + 0x74),   /* volumeL */
            *(u16 *)(voicePtr + 0x76),   /* volumeR */
            0
        );
    } else if (playMode == '\0') {
        /* Pause: set needsUpdate (bit 1) */
        *(u32 *)(voicePtr + 0x90) = *(u32 *)(voicePtr + 0x90) | 0x02;
    }
}

// cc: psyq_2258
void SpuStartVoicePlaybackSimple(s16 bank, s8 playMode, s16 initialPan)
{
    SpuStartVoicePlayback((int)bank, 0, playMode, initialPan);
}

// cc: psyq_2258
s32 SpuStopSeqChannel(u16 channel)
{
    u32 idx;
    u16 bitLow, bitHigh;
    if (SpuSeqBusyFlag != 1) {
        if (channel < 0x18) {
            idx = (u32)channel;
            bitHigh = (u16)(1 << (idx & 0x1f));
            if (idx < SOUND_CHANNEL_MAX)
                bitLow = 0;
            else {
                bitHigh = 0;
                bitLow = (u16)(1 << (idx - SOUND_CHANNEL_MAX & 0x1f));
            }
            SpuCurrentChannelIdx = channel;
            VoiceStatus[idx * 0x34] = 0;
            VoiceSampleRate[idx * 0x1a / 2] = 0;
            VoicePitch[idx * 0x1a / 2] = 0;
            SpuKeyOnMaskL &= ~(bitHigh | SpuVoiceFreeMaskL);
            SpuKeyOnMaskH &= ~(bitLow | SpuVoiceFreeMaskH);
            SpuSeqBusyFlag = 0;
            SpuVoiceFreeMaskL = bitHigh | SpuVoiceFreeMaskL;
            SpuVoiceFreeMaskH = bitLow | SpuVoiceFreeMaskH;
            return 0;
        }
        SpuSeqBusyFlag = 0;
    }
    return 0xffffffff;
}

// cc: psyq_2258
void SpuStopTimer(void)
{
    s32 i;
    void *cb;
    if (FrameRatePalFlag != 0) return;
    TimerCountUp = 0;
    EnterCriticalSection();
    if (TimerSpinCounter == 0) {
        if (TimerMode != -1) {
            i = TimerMode;
            cb = 0;
            if (TimerMode == 0) {
                i = 0;
                cb = SavedInterruptCB;
            }
             InterruptCallback (i, cb);
            TimerMode = -1;
        }
    } else {
        VSyncCallback(0);
        TimerSpinCounter = 0;
    }
    ExitCriticalSection();
}

// cc: psyq_2258
void SpuStopVoice(s16 soundId)
{
    u32 idx;
    u16 bitLow, bitHigh;
    u8 i;
    if (SpuVoiceCount != 0) {
        for (i = 0; i < SpuVoiceCount; i++) {
            if (VoiceSoundId[i * 0x1a / 2] == soundId) {
                idx = (u32)(u16)i;
                bitHigh = (u16)(1 << (idx & 0x1f));
                if (idx < SOUND_CHANNEL_MAX)
                    bitLow = 0;
                else {
                    bitHigh = 0;
                    bitLow = (u16)(1 << (idx - SOUND_CHANNEL_MAX & 0x1f));
                }
                SpuCurrentChannelIdx = (u16)i;
                VoiceStatus[idx * 0x34] = 0;
                VoiceSampleRate[idx * 0x1a / 2] = 0;
                VoicePitch[idx * 0x1a / 2] = 0;
                SpuVoiceFreeMaskL = bitHigh | SpuVoiceFreeMaskL;
                SpuKeyOnMaskL &= ~SpuVoiceFreeMaskL;
                SpuVoiceFreeMaskH = bitLow | SpuVoiceFreeMaskH;
                SpuKeyOnMaskH &= ~SpuVoiceFreeMaskH;
            }
        }
    }
}

// cc: psyq_2258
void  SpuVoice_InitDefaults (int obj)
{
  *(int *)(obj + 0x90) = 0;
  *(int *)(obj + 0x70) = 0;
  *(int *)(obj + 0x34) = DEFAULT_SCALE;
  *(int *)(obj + 0x38) = 0xf0;
  *(int *)(obj + 0x3c) = 0xd;
  *(int *)(obj + 0x44) = 2000;
  *(int *)(obj + 0x48) = 0x40;
  *(int *)(obj + 0x40) = DEFAULT_SCALE;
  *(int *)(obj + 0x4c) = 10;
  *(int *)(obj + 0x50) = 0x10000;
  *(int *)(obj + 0x54) = 0;
  *(int *)(obj + 0x60) = 20000;
  *(u8 *)(obj + 0x5b) = 0;
  *(u8 *)(obj + 0x5c) = 0;
  *(u8 *)(obj + 0x5d) = 0;
  *(u8 *)(obj + 0x58) = 0;
  *(u8 *)(obj + 0x59) = 0;
  *(u8 *)(obj + 0x5a) = 0;
  *(int *)(obj + 0xb4) = 0;
  *(int *)(obj + 0xb8) = 1;
}

// cc: psyq_2258
void  SpuVoice_Nop1 (void)
{
}

// cc: psyq_2258
void  SpuVoice_Nop2 (void)
{
}

// cc: psyq_2258
void  SpuVoice_SetColor (int obj,u8 *arg2)
{
  char uVar1;
  char uVar2;
  uVar1 = arg2[1];
  uVar2 = arg2[2];
  *(u8 *)(obj + 0x58) = *arg2;
  *(u8 *)(obj + 0x59) = uVar1;
  *(u8 *)(obj + 0x5a) = uVar2;
}

// cc: psyq_2258
void  SpuVoice_SetColor2 (int obj,u8 *arg2)
{
  char uVar1;
  char uVar2;
  uVar1 = arg2[1];
  uVar2 = arg2[2];
  *(u8 *)(obj + 0x5b) = *arg2;
  *(u8 *)(obj + 0x5c) = uVar1;
  *(u8 *)(obj + 0x5d) = uVar2;
}

// cc: psyq_2258
void  SpuVoice_SetDepth (int obj,int val)
{
  *(int *)(obj + 0x3c) = val;
}

// cc: psyq_2258
void  SpuVoice_SetDimensions (int obj,int *arg2)
{
  int uVar1;
  uVar1 = arg2[1];
  *(int *)(obj + 0x34) = *arg2;
  *(int *)(obj + 0x38) = uVar1;
}

// cc: psyq_2258
void  SpuVoice_SetUnk40 (int obj,int val)
{
  *(int *)(obj + 0x40) = val;
}

// cc: psyq_2258
void  SpuVoice_SetUnk44 (int obj,int val)
{
  if (*(int *)(obj + 0x70) == 0) {
    *(int *)(obj + 0x44) = val;
  }
}

// cc: psyq_2258
void  SpuVoice_SetUnk48 (int obj,int val)
{
  if (*(int *)(obj + 0x70) == 0) {
    *(int *)(obj + 0x48) = val;
  }
}

// cc: psyq_2258
void  SpuVoice_SetUnk54 (int obj,int val)
{
  *(int *)(obj + 0x54) = val;
}
