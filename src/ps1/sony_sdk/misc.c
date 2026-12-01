/* misc: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void AddPrim(void *ot,void *p)

{
  // Probable PsyQ macro: addPrim().
  *(uint *)p = *(uint *)p & 0xff000000 | *(uint *)ot & 0xffffff;
  *(uint *)ot = *(uint *)ot & 0xff000000 | (uint)p & 0xffffff;
  return;
}

// cc: unknown
void AddPrims(void *ot,void *p0,void *p1)

{
  // Probable PsyQ macro: addPrim().
  *(uint *)p1 = *(uint *)p1 & 0xff000000 | *(uint *)ot & 0xffffff;
  *(uint *)ot = *(uint *)ot & 0xff000000 | (uint)p0 & 0xffffff;
  return;
}

// cc: unknown
VECTOR * ApplyMatrixLV(MATRIX *m,VECTOR *_2,VECTOR *_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m->m[0]);
  gte_ldR13R21(*(undefined4 *)(m->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m->m[2]);
  gte_ldR33(*(undefined4 *)(m->m[2] + 2));
  uVar1 = _2->vx;
  uVar2 = _2->vy;
  uVar3 = _2->vz;
  iVar4 = (int)uVar1 >> 0xf;
  if ((int)uVar1 < 0) {
    iVar4 = -((int)-uVar1 >> 0xf);
    uVar1 = -(-uVar1 & 0x7fff);
  }
  else {
    uVar1 = uVar1 & 0x7fff;
  }
  iVar5 = (int)uVar2 >> 0xf;
  if ((int)uVar2 < 0) {
    iVar5 = -((int)-uVar2 >> 0xf);
    uVar2 = -(-uVar2 & 0x7fff);
  }
  else {
    uVar2 = uVar2 & 0x7fff;
  }
  iVar6 = (int)uVar3 >> 0xf;
  if ((int)uVar3 < 0) {
    iVar6 = -((int)-uVar3 >> 0xf);
    uVar3 = -(-uVar3 & 0x7fff);
  }
  else {
    uVar3 = uVar3 & 0x7fff;
  }
  gte_ldsv_(iVar4,iVar5,iVar6);
  gte_rtir_sf0_b();
  read_mt(iVar4,iVar5,iVar6);
  gte_ldsv_(uVar1,uVar2,uVar3);
  gte_rtir_b();
  if (iVar4 < 0) {
    iVar4 = iVar4 * 8;
  }
  else {
    iVar4 = iVar4 << 3;
  }
  if (iVar5 < 0) {
    iVar5 = iVar5 * 8;
  }
  else {
    iVar5 = iVar5 << 3;
  }
  if (iVar6 < 0) {
    iVar6 = iVar6 * 8;
  }
  else {
    iVar6 = iVar6 << 3;
  }
  read_mt(uVar1,uVar2,uVar3);
  _3->vx = uVar1 + iVar4;
  _3->vy = uVar2 + iVar5;
  _3->vz = uVar3 + iVar6;
  return _3;
}

// cc: unknown
char * CdComstr(u_char com)

{
  char *pcVar1;
  
  if (com < 0x1c) {
    pcVar1 = (char *)SYS_OBJ_110();
    return pcVar1;
  }
  return (char *)0x800101c8;
}

// cc: unknown
int CdControl(u_char com,u_char *param,u_char *result)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_8003187c;
  iVar3 = 3;
  while( true ) {
    DAT_8003187c = 0;
    if ((com != 1) && (((byte)DAT_8003188c & 0x10) != 0)) {
      CD_cw(1,(undefined *)0x0,(undefined *)0x0,0);
    }
    if ((((param == (u_char *)0x0) || (*(int *)(&DAT_800317fc + (uint)com * 4) == 0)) ||
        (iVar2 = CD_cw(2,param,result,0), iVar2 == 0)) &&
       (DAT_8003187c = uVar1, iVar2 = CD_cw(com,param,result,0), iVar2 == 0)) break;
    iVar3 = iVar3 + -1;
    if (iVar3 == -1) {
      DAT_8003187c = uVar1;
      return 0;
    }
  }
  return 1;
}

// cc: unknown
int CdControlB(u_char com,u_char *param,u_char *result)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = DAT_8003187c;
  iVar4 = 3;
  do {
    DAT_8003187c = 0;
    if ((com != 1) && (((byte)DAT_8003188c & 0x10) != 0)) {
      CD_cw(1,(undefined *)0x0,(undefined *)0x0,0);
    }
    if (((param == (u_char *)0x0) || (*(int *)(&DAT_800317fc + (uint)com * 4) == 0)) ||
       (iVar2 = CD_cw(2,param,result,0), iVar2 == 0)) {
      DAT_8003187c = uVar1;
      iVar2 = CD_cw(com,param,result,0);
      iVar3 = 0;
      if (iVar2 == 0) break;
    }
    iVar4 = iVar4 + -1;
    iVar3 = -1;
    DAT_8003187c = uVar1;
  } while (iVar4 != -1);
  if (iVar3 != 0) {
    return 0;
  }
  CD_sync(0,result);
  iVar4 = SYS_OBJ_538();
  return iVar4;
}

// cc: unknown
int CdControlF(u_char com,u_char *param)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_8003187c;
  iVar3 = 3;
  while( true ) {
    DAT_8003187c = 0;
    if ((com != 1) && (((byte)DAT_8003188c & 0x10) != 0)) {
      CD_cw(1,(undefined *)0x0,(undefined *)0x0,0);
    }
    if ((((param == (u_char *)0x0) || (*(int *)(&DAT_800317fc + (uint)com * 4) == 0)) ||
        (iVar2 = CD_cw(2,param,(undefined *)0x0,0), iVar2 == 0)) &&
       (DAT_8003187c = uVar1, iVar2 = CD_cw(com,param,(undefined *)0x0,1), iVar2 == 0)) break;
    iVar3 = iVar3 + -1;
    if (iVar3 == -1) {
      DAT_8003187c = uVar1;
      return 0;
    }
  }
  return 1;
}

// cc: unknown
_func_49 * CdDataCallback(func *func)

{
  _func_49 *p_Var1;
  
  p_Var1 = (_func_49 *)DMACallback();
  return p_Var1;
}

// cc: unknown
int CdDataSync(int mode)

{
  int iVar1;
  
  iVar1 = CD_datasync(mode);
  return iVar1;
}

// cc: unknown
void CdFlush(void)

{
  CD_flush();
  return;
}

// cc: unknown
int CdGetSector(void *madr,int size)

{
  int iVar1;
  
  iVar1 = CD_getsector(madr,size);
  return (uint)(iVar1 == 0);
}

// cc: unknown
int CdInit(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 4;
  do {
    iVar1 = CdReset(1);
    iVar2 = iVar2 + -1;
    if (iVar1 == 1) {
      CdSyncCallback(def_cbsync);
      CdReadyCallback(def_cbready);
      CdReadCallback(def_cbread);
      iVar2 = EVENT_OBJ_7C();
      return iVar2;
    }
  } while (iVar2 != -1);
  // WARNING: Subroutine does not return
  printf(s_CdInit__Init_failed_800101b0);
}

// cc: unknown
CdlLOC * CdIntToPos(int i,CdlLOC *p)

{
  int sectors;
  int seconds;
  int minutes;
  
  seconds = (i + 150) / 75;
  sectors = (i + 150) % 75;
  minutes = seconds / 60;
  seconds = seconds % 60;
  p->second = (char)seconds + (char)(seconds / 10) * 6;
  p->sector = (char)sectors + (char)(sectors / 10) * 6;
  p->minute = (char)minutes + (char)(minutes / 10) * 6;
  return p;
}

// cc: unknown
char * CdIntstr(u_char intr)

{
  char *pcVar1;
  
  if (intr < 7) {
    pcVar1 = (char *)SYS_OBJ_144();
    return pcVar1;
  }
  return (char *)0x800101c8;
}

// cc: unknown
int CdLastCom(void)

{
  return (uint)DAT_8003189d;
}

// cc: unknown
CdlLOC * CdLastPos(void)

{
  return (CdlLOC *)&DAT_80031898;
}

// cc: unknown
int CdMix(CdlATV *vol)

{
  CD_vol(&vol->val0);
  return 1;
}

// cc: unknown
int CdMode(void)

{
  return (uint)DAT_8003189c;
}

// cc: unknown
int CdPosToInt(CdlLOC *p)

{
  return (((uint)(p->minute >> 4) * 10 + (p->minute & 0xf)) * 0x3c +
         (uint)(p->second >> 4) * 10 + (p->second & 0xf)) * 0x4b +
         (uint)(p->sector >> 4) * 10 + (p->sector & 0xf) + -0x96;
}

// cc: unknown
int CdRead(int sectors,u_long *buf,int mode)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined4 unaff_retaddr;
  
  CDSubsystemMode = mode;
  if ((mode & 0x30U) == 0) {
    DAT_80031b9c = 0x200;
    bVar1 = CDREAD_OBJ_468(sectors,buf,mode,sectors,unaff_retaddr);
    return CONCAT31(extraout_var_00,bVar1);
  }
  if ((mode & 0x30U) != 0x20) {
    bVar1 = CDREAD_OBJ_45C(sectors,buf,mode,sectors);
    return CONCAT31(extraout_var,bVar1);
  }
  DAT_80031b9c = 0x249;
  bVar1 = CDREAD_OBJ_468(sectors,buf,mode,sectors,unaff_retaddr);
  return CONCAT31(extraout_var_01,bVar1);
}

// cc: unknown
int CdRead2(long mode)

{
  int iVar1;
  u_char local_10 [8];
  
  local_10[0] = (u_char)mode;
  CdControl('\x0e',local_10,(u_char *)0x0);
  if ((mode & 0x100U) != 0) {
    if ((mode & 0x20U) != 0) {
      DAT_80037070 = 0;
      iVar1 = CDREAD2_OBJ_50();
      return iVar1;
    }
    DAT_80037070 = 1;
    CdDataCallback(data_ready_callback);
    CdReadyCallback(StCdInterrupt2);
  }
  iVar1 = CdControl('\x1b',(u_char *)0x0,(u_char *)0x0);
  return iVar1;
}

// cc: unknown
CdlCB CdReadCallback(CdlCB func)

{
  CdlCB pCVar1;
  
  pCVar1 = DAT_80031b88;
  DAT_80031b88 = func;
  return pCVar1;
}

// cc: unknown
int CdReadSync(int mode,u_char *result)

{
  int iVar1;
  int iVar2;
  
  do {
    iVar1 = VSync(-1);
    iVar2 = -1;
    if ((iVar1 <= DAT_80031ba8 + 0x4b0) &&
       ((CDReadNumSect < 0 ||
        (iVar1 = VSync(-1), iVar2 = CDReadNumSect, DAT_80031ba4 + 0x3c < iVar1)))) {
      cd_read_retry(1);
      iVar2 = DAT_80031b8c;
    }
  } while ((mode == 0) && (0 < iVar2));
  CdReady(1,result);
  return iVar2;
}

// cc: unknown
int CdReady(int mode,u_char *result)

{
  int iVar1;
  
  iVar1 = CD_ready(mode,result);
  return iVar1;
}

// cc: unknown
CdlCB CdReadyCallback(CdlCB func)

{
  CdlCB pCVar1;
  
  pCVar1 = DAT_80031880;
  DAT_80031880 = func;
  return pCVar1;
}

// cc: unknown
undefined4 CdReset(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 == 2) {
    CD_initintr();
    uVar1 = SYS_OBJ_98();
    return uVar1;
  }
  iVar2 = CD_init();
  uVar1 = 0;
  if ((iVar2 == 0) && (uVar1 = 1, param_1 == 1)) {
    iVar2 = CD_initvol();
    uVar1 = 0;
    if (iVar2 == 0) {
      uVar1 = 1;
    }
  }
  return uVar1;
}

// cc: unknown
int CdSetDebug(int level)

{
  int iVar1;
  
  iVar1 = DAT_80031888;
  DAT_80031888 = level;
  return iVar1;
}

// cc: unknown
int CdStatus(void)

{
  return (uint)(byte)DAT_8003188c;
}

// cc: unknown
int CdSync(int mode,u_char *result)

{
  int iVar1;
  
  iVar1 = CD_sync(mode,result);
  return iVar1;
}

// cc: unknown
CdlCB CdSyncCallback(CdlCB func)

{
  CdlCB pCVar1;
  
  pCVar1 = DAT_8003187c;
  DAT_8003187c = func;
  return pCVar1;
}

// cc: unknown
void ChangeClearPAD(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
void ChangeClearRCnt(void)

{
  (*(code *)&LAB_000000c0)();
  return;
}

// cc: unknown
int ClearImage(RECT *rect,u_char r,u_char g,u_char b)

{
  int iVar1;
  
  checkRECT(s_ClearImage_800107ec,rect);
  iVar1 = (**(code **)(PTR_PTR_8003288c + 8))
                    (*(undefined4 *)(PTR_PTR_8003288c + 0xc),rect,8,
                     (uint)b << 0x10 | (uint)g << 8 | (uint)r);
  return iVar1;
}

// cc: unknown
u_long * ClearOTag(u_long *ot,int n)

{
  u_long *puVar1;
  
  if (DAT_80032896 < 2) {
    while (n = n + -1, n != 0) {
      *(undefined1 *)((int)ot + 3) = 0;
      *ot = *ot & 0xff000000 | (uint)(ot + 1) & 0xffffff;
      ot = ot + 1;
    }
    *ot = 0x32950;
    return ot;
  }
  puVar1 = (u_long *)(*(code *)PTR_printf_80032890)(s_ClearOTag__08x__d_____8001081c,ot,n);
  return puVar1;
}

// cc: unknown
u_long * ClearOTagR(u_long *ot,int n)

{
  u_long *puVar1;
  
  if (1 < DAT_80032896) {
    puVar1 = (u_long *)(*(code *)PTR_printf_80032890)(s_ClearOTagR__08x__d_____80010834,ot,n);
    return puVar1;
  }
  (**(code **)(PTR_PTR_8003288c + 0x2c))(ot,n);
  *ot = 0x32950;
  return ot;
}

// cc: unknown
void CloseEvent(ulong Event)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
MATRIX * CompMatrix(MATRIX *m0,MATRIX *m1,MATRIX *m2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m2->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m2->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  gte_stIR3();
  iVar6 = m1->trz;
  gte_ldVXY0((uint)(ushort)m1->trx | m1->try << 0x10);
  gte_ldVZ0(iVar6);
  gte_rtv0_b();
  uVar1 = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m2->m[0] + 2) = uVar1;
  uVar3 = iVar4 << 0x10 | uVar5 & 0xffff;
  *(uint *)(m2->m[1] + 1) = uVar3;
  read_mt(uVar1,uVar3,iVar6);
  iVar4 = m0->try;
  iVar2 = m0->trz;
  m2->trx = uVar1 + m0->trx;
  m2->try = uVar3 + iVar4;
  m2->trz = iVar6 + iVar2;
  return m2;
}

// cc: unknown
int DecDCTBufSize(u_long *bs)

{
  return (uint)(ushort)*bs;
}

// cc: unknown
DECDCTENV * DecDCTGetEnv(DECDCTENV *env)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  short *psVar4;
  DECDCTENV *pDVar5;
  u_char *puVar6;
  short *psVar7;
  
  pcVar3 = iq_y;
  iVar2 = 0xf;
  pDVar5 = env;
  do {
    uVar1 = *(undefined4 *)pcVar3;
    pcVar3 = pcVar3 + 4;
    iVar2 = iVar2 + -1;
    *(undefined4 *)pDVar5->iq_y = uVar1;
    pDVar5 = (DECDCTENV *)(pDVar5->iq_y + 4);
  } while (iVar2 != -1);
  puVar6 = env->iq_c;
  pcVar3 = iq_c;
  iVar2 = 0xf;
  do {
    uVar1 = *(undefined4 *)pcVar3;
    pcVar3 = pcVar3 + 4;
    iVar2 = iVar2 + -1;
    *(undefined4 *)puVar6 = uVar1;
    puVar6 = puVar6 + 4;
  } while (iVar2 != -1);
  psVar7 = env->dct;
  psVar4 = decode_scale;
  iVar2 = 0x1f;
  do {
    uVar1 = *(undefined4 *)psVar4;
    psVar4 = psVar4 + 2;
    iVar2 = iVar2 + -1;
    *(undefined4 *)psVar7 = uVar1;
    psVar7 = psVar7 + 2;
  } while (iVar2 != -1);
  return env;
}

// cc: unknown
DECDCTENV * DecDCTPutEnv(DECDCTENV *env)

{
  undefined4 uVar1;
  int iVar2;
  DECDCTENV *pDVar3;
  u_char *puVar4;
  char *pcVar5;
  
  pcVar5 = iq_y;
  iVar2 = 0xf;
  pDVar3 = env;
  do {
    puVar4 = pDVar3->iq_y;
    pDVar3 = (DECDCTENV *)(pDVar3->iq_y + 4);
    iVar2 = iVar2 + -1;
    *(undefined4 *)pcVar5 = *(undefined4 *)puVar4;
    pcVar5 = pcVar5 + 4;
  } while (iVar2 != -1);
  pcVar5 = iq_c;
  puVar4 = env->iq_c;
  iVar2 = 0xf;
  do {
    uVar1 = *(undefined4 *)puVar4;
    puVar4 = puVar4 + 4;
    iVar2 = iVar2 + -1;
    *(undefined4 *)pcVar5 = uVar1;
    pcVar5 = pcVar5 + 4;
  } while (iVar2 != -1);
  MDEC_in(&MDEC_2__SET_QUANT_BRIGHTCOLOR,0x20);
  MDEC_in(&MDEC_3__SET_SCALE,0x20);
  return env;
}

// cc: unknown
void DecDCTReset(int mode)

{
  if (mode == 0) {
    ResetCallback();
  }
  MDEC_reset(mode);
  return;
}

// cc: unknown
void DecDCTin(u_long *buf,int mode)

{
  if ((mode & 1U) != 0) {
    LIBPRESS_OBJ_19C(buf,mode);
    return;
  }
  *buf = *buf | 0x8000000;
  if ((mode & 2U) != 0) {
    LIBPRESS_OBJ_1C8();
    return;
  }
  *buf = *buf & 0xfdffffff;
  MDEC_in(buf,(uint)(ushort)*buf);
  return;
}

// cc: unknown
int DecDCTinCallback(func *func)

{
  int iVar1;
  
  iVar1 = DMACallback();
  return iVar1;
}

// cc: unknown
int DecDCTinSync(int mode)

{
  int iVar1;
  
  iVar1 = MDEC_in_sync();
  return iVar1;
}

// cc: unknown
void DecDCTout(u_long *buf,int size)

{
  MDEC_out(buf,size);
  return;
}

// cc: unknown
int DecDCToutCallback(func *func)

{
  int iVar1;
  
  iVar1 = DMACallback();
  return iVar1;
}

// cc: unknown
int DecDCToutSync(int mode)

{
  int iVar1;
  
  iVar1 = MDEC_out_sync();
  return iVar1;
}

// cc: unknown
int DecDCTvlc(u_long *bs,u_long *buf)

{
  bool bVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  u_long uVar4;
  undefined2 *puVar5;
  undefined *puVar6;
  uint uVar7;
  uint uVar8;
  u_long *puVar9;
  undefined2 *puVar10;
  undefined2 *puVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  uint uVar18;
  undefined2 *puVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  
  if (bs == (u_long *)0x0) {
    puVar19 = DAT_OPEN__80073f14 + VLC_OBJ_0;
    uVar7 = DAT_OPEN__80073f18;
    uVar8 = DAT_OPEN__80073f1c;
    puVar9 = VLC_OBJ_374;
    puVar5 = DAT_OPEN__80073f14;
    iVar17 = DAT_OPEN__80073f20;
    uVar18 = DAT_OPEN__80073f24;
    iVar20 = DAT_OPEN__80073f2c;
    iVar21 = DAT_OPEN__80073f30;
    iVar22 = DAT_OPEN__80073f34;
    goto VLC_OBJ_204;
  }
  iVar20 = 0;
  iVar21 = 0;
  iVar22 = 0;
  puVar19 = (undefined2 *)((int)buf + VLC_OBJ_0 * 2);
  uVar2 = *(undefined2 *)((int)bs + 2);
  uVar4 = bs[2];
  uVar3 = *(undefined2 *)((int)bs + 10);
  iVar17 = (uint)(ushort)bs[1] << 10;
  uVar18 = (uint)(-1 < (int)(*(ushort *)((int)bs + 6) - 3));
  puVar9 = bs + 3;
  uVar8 = 0;
  *(short *)buf = (short)*bs;
  *(undefined2 *)((int)buf + 2) = uVar2;
  uVar15 = CONCAT22((short)uVar4,uVar3);
  puVar11 = (undefined2 *)((int)buf + 2);
VLC_OBJ_E8:
  if (uVar18 == 0) {
    if (uVar15 >> 0x16 == 0x1ff) goto VLC_OBJ_30C;
    uVar7 = uVar15 << 10;
    uVar14 = uVar8 + 10;
    uVar8 = uVar14 & 0xf;
    if ((uVar14 & 0x10) != 0) {
      uVar4 = *puVar9;
      puVar9 = (u_long *)((int)puVar9 + 2);
      uVar7 = uVar7 | (uint)(ushort)uVar4 << uVar8;
    }
    puVar11[1] = (ushort)iVar17 | (ushort)(uVar15 >> 0x16);
  }
  else {
    if (uVar15 >> 0x16 == 0x3ff) {
VLC_OBJ_30C:
      iVar17 = 0x40;
      do {
        puVar11 = puVar11 + 1;
        *puVar11 = 0xfe00;
        bVar1 = iVar17 != 0;
        iVar17 = iVar17 + -1;
      } while (bVar1);
      setCopReg(0,Status,Status | 0x20000,0);
      return 0;
    }
    puVar6 = &DAT_OPEN__800745bc;
    if (-1 < (int)(uVar18 - 3)) {
      puVar6 = &DAT_OPEN__800741bc;
    }
    uVar14 = (uint)*(ushort *)(puVar6 + (uVar15 >> 0x18) * 4);
    uVar16 = (uint)*(ushort *)((int)(puVar6 + (uVar15 >> 0x18) * 4) + 2);
    uVar12 = 0;
    uVar7 = uVar15 << (uVar14 & 0x1f);
    if (uVar16 != 0) {
      uVar12 = uVar7 >> (0x20 - uVar16 & 0x1f);
      bVar1 = -1 < (int)uVar7;
      uVar7 = uVar7 << (uVar16 & 0x1f);
      if (bVar1) {
        uVar12 = uVar12 - (0xffffffffU >> (0x20 - uVar16 & 0x1f));
      }
      uVar8 = uVar8 + uVar16;
    }
    uVar14 = uVar8 + uVar14;
    uVar8 = uVar14 & 0xf;
    if ((uVar14 & 0x10) != 0) {
      uVar4 = *puVar9;
      puVar9 = (u_long *)((int)puVar9 + 2);
      uVar7 = uVar7 | (uint)(ushort)uVar4 << uVar8;
    }
    uVar15 = iVar22 + uVar12;
    if ((int)(uVar18 - 2) < 1) {
      uVar15 = iVar21 + uVar12;
      if (uVar18 == 2) {
        iVar21 = iVar21 + uVar12;
      }
      else {
        uVar15 = iVar20 + uVar12;
        iVar20 = iVar20 + uVar12;
      }
    }
    else {
      iVar22 = iVar22 + uVar12;
    }
    bVar1 = uVar18 == 6;
    puVar11[1] = (ushort)iVar17 | (ushort)((uVar15 & 0xff) << 2);
    uVar18 = uVar18 + 1;
    if (bVar1) {
      uVar18 = 1;
    }
  }
  puVar5 = puVar11 + 2;
  if (-1 < (int)puVar11 + (2 - (int)puVar19)) {
    VLC_OBJ_374 = puVar9;
    DAT_OPEN__80073f14 = puVar11 + 2;
    DAT_OPEN__80073f18 = uVar7;
    DAT_OPEN__80073f1c = uVar8;
    DAT_OPEN__80073f20 = iVar17;
    DAT_OPEN__80073f24 = uVar18;
    DAT_OPEN__80073f2c = iVar20;
    DAT_OPEN__80073f30 = iVar21;
    DAT_OPEN__80073f34 = iVar22;
    return 1;
  }
VLC_OBJ_204:
  puVar10 = puVar5;
  iVar13 = (uVar7 >> 0x13) * 8;
  uVar14 = *(uint *)(&DAT_OPEN__800749bc + iVar13);
  if (uVar14 == 0) {
    uVar7 = uVar7 << 8;
    uVar15 = uVar8 + 8;
    uVar8 = uVar15 & 0xf;
    if ((uVar15 & 0x10) != 0) {
      uVar4 = *puVar9;
      puVar9 = (u_long *)((int)puVar9 + 2);
      uVar7 = uVar7 | (uint)(ushort)uVar4 << uVar8;
    }
    uVar14 = *(uint *)(&DAT_OPEN__800849bc + (uVar7 >> 0x17) * 4);
    uVar12 = 0;
  }
  else {
    uVar12 = *(uint *)(&DAT_OPEN__800749c0 + iVar13);
  }
  uVar7 = uVar7 << (uVar14 & 0x1f);
  uVar15 = uVar8 + (uVar14 & 0xff);
  uVar8 = uVar15 & 0xf;
  if ((uVar15 & 0x10) != 0) {
    uVar4 = *puVar9;
    puVar9 = (u_long *)((int)puVar9 + 2);
    uVar7 = uVar7 | (uint)(ushort)uVar4 << uVar8;
  }
  puVar11 = puVar10;
  if (uVar14 >> 0x10 == 0x7c1f) goto VLC_OBJ_2E8;
  *puVar10 = (short)(uVar14 >> 0x10);
  uVar15 = uVar7;
  if (uVar14 >> 0x10 != 0xfe00) goto code_r0x80073e3c;
  goto VLC_OBJ_E8;
code_r0x80073e3c:
  puVar11 = puVar10 + 1;
  puVar5 = puVar11;
  if (uVar12 != 0) {
    if ((uVar12 & 0xffff) != 0x7c1f) {
      *puVar11 = (short)uVar12;
      if ((uVar12 & 0xffff) == 0xfe00) goto VLC_OBJ_E8;
      uVar14 = uVar12 >> 0x10;
      puVar11 = puVar10 + 2;
      puVar5 = puVar11;
      if (uVar14 == 0) goto VLC_OBJ_204;
      if (uVar14 != 0x7c1f) {
        *puVar11 = (short)(uVar12 >> 0x10);
        if (uVar14 != 0xfe00) {
          puVar5 = puVar10 + 3;
          goto VLC_OBJ_204;
        }
        goto VLC_OBJ_E8;
      }
    }
VLC_OBJ_2E8:
    *puVar11 = (short)(uVar7 >> 0x10);
    uVar4 = *puVar9;
    puVar9 = (u_long *)((int)puVar9 + 2);
    uVar7 = uVar7 << 0x10 | (uint)(ushort)uVar4 << uVar8;
    puVar5 = puVar11 + 1;
  }
  goto VLC_OBJ_204;
}

// cc: unknown
undefined4 DecDCTvlcSize(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = VLC_OBJ_0;
  if (0 < param_1 + -1) {
    VLC_OBJ_0 = param_1 << 1;
    return uVar1;
  }
  VLC_OBJ_0 = 0xffffff;
  return uVar1;
}

// cc: unknown
void DeliverEvent(ulong Event,long EventClass)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
void DisableEvent(ulong Event)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
void DrawOTag(u_long *p)

{
  if (1 < DAT_80032896) {
    (*(code *)PTR_printf_80032890)(s_DrawOTag__08x_____8001084c,p);
    return;
  }
  (**(code **)(PTR_PTR_8003288c + 8))(*(undefined4 *)(PTR_PTR_8003288c + 0x18),p,0,0);
  return;
}

// cc: unknown
void DrawOTagEnv(uint param_1,undefined4 *param_2)

{
  undefined *puVar1;
  
  if (1 < DAT_80032896) {
    (*(code *)PTR_printf_80032890)(s_DrawOTagEnv__08x__08x_____80010878,param_1,param_2);
    return;
  }
  SetDrawEnv((DR_ENV *)(param_2 + 7),(DRAWENV *)param_2);
  puVar1 = PTR_PTR_8003288c;
  param_2[7] = param_2[7] & 0xff000000 | param_1 & 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),(DR_ENV *)(param_2 + 7),0x40,0);
  memcpy(&DAT_800328a4,(uchar *)param_2,0x5c);
  return;
}

// cc: unknown
int DrawSync(int mode)

{
  int iVar1;
  
  if (1 < DAT_80032896) {
    iVar1 = (*(code *)PTR_printf_80032890)(s_DrawSync__d_____800107b4,mode);
    return iVar1;
  }
  iVar1 = (**(code **)(PTR_PTR_8003288c + 0x3c))(mode);
  return iVar1;
}

// cc: unknown
u_long DrawSyncCallback(func *func)

{
  u_long uVar1;
  
  if (1 < DAT_80032896) {
    uVar1 = (*(code *)PTR_printf_80032890)(s_DrawSyncCallback__08x_____80010784,func);
    return uVar1;
  }
  uVar1 = (u_long)DAT_800328a0;
  DAT_800328a0 = func;
  return uVar1;
}

// cc: unknown
void EnableEvent(ulong Event)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
void EnterCriticalSection(void)

{
  syscall(0);
  return;
}

// cc: unknown
void ExitCriticalSection(void)

{
  syscall(0);
  return;
}

// cc: unknown
void FlushCache(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}

// cc: unknown
u_long * FntFlush(int id)

{
  byte bVar1;
  bool bVar2;
  u_long *puVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  u_long *puVar7;
  int iVar8;
  u_long *ot;
  void *in_a1;
  u_long *puVar9;
  undefined1 in_a3;
  undefined4 unaff_s0;
  byte *pbVar10;
  byte *pbVar11;
  undefined4 unaff_s1;
  int iVar12;
  undefined4 unaff_s2;
  void *p;
  void *pvVar13;
  undefined4 unaff_s3;
  undefined4 unaff_s4;
  undefined4 unaff_s5;
  int iVar14;
  undefined4 unaff_s6;
  int iVar15;
  undefined4 unaff_s7;
  int iVar16;
  undefined4 unaff_s8;
  int iVar17;
  undefined4 unaff_retaddr;
  undefined in_stack_ffffffa8;
  u_long *p_00;
  undefined1 in_stack_ffffffac;
  short sVar18;
  int iVar19;
  undefined1 in_stack_ffffffb4;
  undefined in_stack_ffffffb8;
  undefined1 in_stack_ffffffbc;
  int iVar20;
  int iVar21;
  uint uVar22;
  
  iVar20 = 0x80;
  iVar21 = 0x80;
  iVar19 = 0;
  uVar22 = 0x80;
  if (((id < 0) || (DAT_80031e3c <= id)) &&
     (id = DAT_80031e40, *(int *)(&DAT_80031ce0 + DAT_80031e40 * 0x30) == 0)) {
    puVar3 = (u_long *)
             FONT_OBJ_68C((char)DAT_80031e40,(char)in_a1,0x80,in_a3,in_stack_ffffffa8,
                          in_stack_ffffffac,0,in_stack_ffffffb4,in_stack_ffffffb8,in_stack_ffffffbc,
                          unaff_s0,unaff_s1,unaff_s2,unaff_s3,unaff_s4,unaff_s5,unaff_s6,unaff_s7,
                          unaff_s8,unaff_retaddr);
    return puVar3;
  }
  iVar4 = id * 0x30;
  puVar3 = (u_long *)(iVar4 + -0x7ffce334);
  pbVar10 = *(byte **)(&DAT_80031ce0 + iVar4);
  iVar17 = *(int *)(&DAT_80031cd8 + iVar4);
  iVar12 = (int)*(short *)(&DAT_80031cc4 + iVar4);
  iVar14 = (int)*(short *)(&DAT_80031cc6 + iVar4);
  puVar7 = (u_long *)(iVar14 + *(short *)(&DAT_80031cca + iVar4));
  p = *(void **)(&DAT_80031cdc + iVar4);
  iVar15 = *(int *)(&DAT_80031ce8 + iVar4);
  iVar16 = iVar12 + *(short *)(&DAT_80031cc8 + iVar4);
  puVar9 = puVar3;
  ot = puVar3;
  TermPrim(puVar3);
  bVar1 = *pbVar10;
  for (; (p_00 = ot, bVar1 != 0 && (iVar17 != 0)); iVar17 = iVar17 + -1) {
    bVar1 = *pbVar10;
    bVar2 = false;
    pvVar13 = p;
    pbVar11 = pbVar10;
    if (bVar1 == 0x20) {
FONT_OBJ_5C8:
      iVar12 = iVar12 + 8;
      if ((iVar16 <= iVar12) && (iVar15 == 0)) {
FONT_OBJ_5E0:
        bVar2 = true;
      }
    }
    else {
      if (bVar1 < 0x21) {
        if (bVar1 == 9) {
          puVar5 = FONT_OBJ_5CC();
          return puVar5;
        }
        if (bVar1 != 10) {
          puVar5 = FONT_OBJ_538();
          return puVar5;
        }
        goto FONT_OBJ_5E0;
      }
      if (bVar1 != 0x7e) {
        if (*pbVar10 - 0x61 < 0x1a) {
          puVar5 = FONT_OBJ_568((char)puVar3,(char)in_a1,(char)puVar9,in_a3,ot,in_stack_ffffffac,
                                (char)iVar19,in_stack_ffffffb4,(char)puVar7,in_stack_ffffffbc,
                                (char)iVar20,(char)iVar21,(char)uVar22);
          return puVar5;
        }
        iVar8 = *pbVar10 - 0x20;
        iVar6 = iVar8;
        if (iVar8 < 0) {
          iVar6 = *pbVar10 - 0x11;
        }
        *(char *)((int)p + 0xc) = ((char)iVar8 + (char)(iVar6 >> 4) * -0x10) * '\b';
        *(char *)((int)p + 0xd) = (char)((iVar6 >> 4) << 3);
        *(short *)((int)p + 8) = (short)iVar12;
        *(short *)((int)p + 10) = (short)iVar14;
        *(char *)((int)p + 4) = (char)iVar20;
        *(char *)((int)p + 5) = (char)iVar21;
        puVar9 = (u_long *)(uVar22 & 0xff);
        *(char *)((int)p + 6) = (char)uVar22;
        pvVar13 = (void *)((int)p + 0x10);
        AddPrim(ot,p);
        puVar3 = ot;
        in_a1 = p;
        goto FONT_OBJ_5C8;
      }
      pbVar11 = pbVar10 + 1;
      if (pbVar10[1] == 99) {
        iVar20 = (pbVar10[2] - 0x30) * 0x10;
        iVar21 = (pbVar10[3] - 0x30) * 0x10;
        uVar22 = (pbVar10[4] - 0x30) * 0x10;
        pbVar11 = pbVar10 + 4;
      }
    }
    if (bVar2) {
      iVar14 = iVar14 + 8;
      if (iVar19 < iVar12) {
        iVar19 = iVar12;
      }
      iVar12 = (int)*(short *)(&DAT_80031cc4 + iVar4);
      puVar9 = puVar7;
      if ((int)puVar7 <= iVar14) break;
    }
    pbVar10 = pbVar11 + 1;
    bVar1 = *pbVar10;
    p = pvVar13;
    ot = p_00;
  }
  sVar18 = (short)iVar19;
  if (((&DAT_80031cc3)[iVar4] != '\0') && (AddPrim(p_00,&DAT_80031cbc + iVar4), iVar15 != 0)) {
    *(short *)(&DAT_80031cc8 + iVar4) = sVar18 - *(short *)(&DAT_80031cc4 + iVar4);
    *(short *)(&DAT_80031cca + iVar4) = (short)iVar14 - (*(short *)(&DAT_80031cc6 + iVar4) + -8);
  }
  DrawOTag(p_00);
  *(undefined4 *)(&DAT_80031ce4 + iVar4) = 0;
  **(undefined1 **)(&DAT_80031ce0 + iVar4) = 0;
  return p_00;
}

// cc: unknown
void FntLoad(int tx,int ty)

{
  uint uVar1;
  
  uVar1 = LoadClut2(&DAT_80031e44,tx,ty + 0x80);
  DAT_80036eb0 = (undefined2)uVar1;
  DAT_80036eac = LoadTPage((u_long *)&DAT_80032044,0,0,tx,ty,0x80,0x20);
  DAT_80031e3c = 0;
  memset(&DAT_80031cbc,'\0',0x180);
  return;
}

// cc: unknown
int FntOpen(int x,int y,int w,int h,int isbg,int n)

{
  int iVar1;
  int iVar2;
  SPRT_8 *p;
  RECT local_38 [2];
  
  if (7 < DAT_80031e3c) {
    iVar1 = FONT_OBJ_36C();
    return iVar1;
  }
  if (DAT_80031e3c == 0) {
    DAT_80032844 = 0;
  }
  iVar1 = DAT_80032844;
  iVar2 = DAT_80031e3c * 0x30;
  *(uint *)(&DAT_80031ce8 + iVar2) = (uint)(w == 0);
  if (0x400 < n + iVar1) {
    n = 0x400 - iVar1;
  }
  local_38[0].w = 0x100;
  local_38[0].h = 0x100;
  local_38[0].x = 0;
  local_38[0].y = 0;
  SetDrawMode((DR_MODE *)(iVar2 + -0x7ffce334),0,0,(uint)DAT_80036eac,local_38);
  if (isbg != 0) {
    SetTile((TILE *)(&DAT_80031cbc + DAT_80031e3c * 0x30));
    (&DAT_80031cc0)[DAT_80031e3c * 0x30] = 0;
    (&DAT_80031cc1)[DAT_80031e3c * 0x30] = 0;
    (&DAT_80031cc2)[DAT_80031e3c * 0x30] = 0;
    SetSemiTrans(&DAT_80031cbc + DAT_80031e3c * 0x30,(uint)(isbg == 2));
  }
  iVar1 = DAT_80032844;
  iVar2 = DAT_80031e3c * 0x30;
  *(short *)(&DAT_80031cc4 + iVar2) = (short)x;
  *(short *)(&DAT_80031cc6 + iVar2) = (short)y;
  *(short *)(&DAT_80031cc8 + iVar2) = (short)w;
  *(short *)(&DAT_80031cca + iVar2) = (short)h;
  *(int *)(&DAT_80031cd8 + iVar2) = n;
  *(undefined4 *)(&DAT_80031ce4 + iVar2) = 0;
  *(undefined1 **)(&DAT_80031ce0 + iVar2) = &DAT_80032aac + iVar1;
  *(undefined **)(&DAT_80031cdc + iVar2) = &DAT_80032eac + iVar1 * 0x10;
  **(undefined1 **)(&DAT_80031ce0 + iVar2) = 0;
  p = *(SPRT_8 **)(&DAT_80031cdc + DAT_80031e3c * 0x30);
  iVar1 = 0;
  if (0 < n) {
    do {
      SetSprt8(p);
      iVar1 = iVar1 + 1;
      p->clut = DAT_80036eb0;
      p = p + 1;
    } while (iVar1 < n);
  }
  iVar1 = DAT_80031e3c;
  DAT_80032844 = n + DAT_80032844;
  DAT_80031e3c = DAT_80031e3c + 1;
  return iVar1;
}

// cc: unknown
int FntPrint(char *param_1,byte *param_2,size_t param_3)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  undefined in_a3;
  undefined4 unaff_s0;
  undefined4 unaff_s1;
  undefined4 unaff_s2;
  undefined4 unaff_s3;
  byte *pbVar4;
  undefined4 unaff_s4;
  undefined4 unaff_s5;
  undefined4 unaff_retaddr;
  char *local_res0;
  undefined in_stack_fffffdd8;
  undefined in_stack_fffffddc;
  undefined in_stack_fffffde0;
  undefined in_stack_fffffde4;
  undefined in_stack_fffffde8;
  undefined in_stack_fffffdec;
  
  if ((((-1 < (int)param_1) && (pbVar4 = param_2, local_res0 = param_1, (int)param_1 < DAT_80031e3c)
       ) || (local_res0 = DAT_80031e40, pbVar4 = (byte *)param_1,
            *(int *)(&DAT_80031ce0 + (int)DAT_80031e40 * 0x30) != 0)) &&
     (iVar1 = (int)local_res0 * 0x30,
     *(int *)(&DAT_80031ce4 + iVar1) <= *(int *)(&DAT_80031cd8 + iVar1))) {
    bVar2 = *pbVar4;
    while( true ) {
      if (bVar2 == 0) {
        *(undefined1 *)(*(int *)(&DAT_80031ce0 + iVar1) + *(int *)(&DAT_80031ce4 + iVar1)) = 0;
        return *(int *)(&DAT_80031ce4 + iVar1);
      }
      if (bVar2 == 0x25) {
        pbVar4 = pbVar4 + 1;
        bVar2 = *pbVar4;
        uVar3 = (uint)bVar2;
        if (uVar3 != 0x25) {
          iVar1 = FONT_OBJ_82C(param_1,uVar3,param_3,uVar3 == 0x30);
          return iVar1;
        }
      }
      param_1 = *(char **)(&DAT_80031ce4 + iVar1);
      *(char **)(&DAT_80031ce4 + iVar1) = param_1 + 1;
      param_1[*(int *)(&DAT_80031ce0 + iVar1)] = bVar2;
      pbVar4 = pbVar4 + 1;
      if (*(int *)(&DAT_80031cd8 + iVar1) < *(int *)(&DAT_80031ce4 + iVar1)) break;
      bVar2 = *pbVar4;
    }
    iVar1 = FONT_OBJ_A78((char)param_1,bVar2,(char)param_3,in_a3,in_stack_fffffdd8,in_stack_fffffddc
                         ,in_stack_fffffde0,in_stack_fffffde4,in_stack_fffffde8,in_stack_fffffdec,
                         unaff_s0,unaff_s1,unaff_s2,unaff_s3,unaff_s4,unaff_s5,unaff_retaddr);
    return iVar1;
  }
  iVar1 = FONT_OBJ_A78((char)param_1,(char)param_2,(char)param_3,in_a3,in_stack_fffffdd8,
                       in_stack_fffffddc,in_stack_fffffde0,in_stack_fffffde4,in_stack_fffffde8,
                       in_stack_fffffdec,unaff_s0,unaff_s1,unaff_s2,unaff_s3,unaff_s4,unaff_s5,
                       unaff_retaddr);
  return iVar1;
}

// cc: unknown
u_short GetClut(int x,int y)

{
  return (ushort)(y << 6) | (ushort)(x >> 4) & 0x3f;
}

// cc: unknown
undefined4 GetRCnt(ushort param_1)

{
  undefined4 uVar1;
  
  if (param_1 < 3) {
    uVar1 = COUNTER_OBJ_D0();
    return uVar1;
  }
  return 0;
}

// cc: unknown
u_short GetTPage(int tp,int abr,int x,int y)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = GetGraphType();
  if (iVar1 != 1) {
    iVar1 = GetGraphType();
    if (iVar1 != 2) {
      return (ushort)((tp & 3U) << 7) | (ushort)((abr & 3U) << 5) | (ushort)((int)(y & 0x100U) >> 4)
             | (ushort)((int)(x & 0x3ffU) >> 6) | (ushort)((y & 0x200U) << 2);
    }
  }
  uVar2 = PRIM_OBJ_A4();
  return (u_short)uVar2;
}

// cc: unknown
long GetVideoMode(void)

{
  return DAT_800317e8;
}

// cc: unknown
void GsClearOt(ushort offset,ushort point,GsOT *otp)

{
  otp->offset = (uint)offset;
  otp->point = (uint)point;
  otp->tag = (GsOT_TAG *)((int)&otp->org[-1].p + (4 << (otp->length & 0x1f)));
  ClearOTagR((u_long *)otp->org,1 << (otp->length & 0x1f));
  return;
}

// cc: unknown
void GsDrawOt(GsOT *ot)

{
  DrawOTag((u_long *)ot->tag);
  return;
}

// cc: unknown
int GsGetActiveBuff(void)

{
  return (int)DAT_WORLD__801cd86c;
}

// cc: unknown
void GsGetTimInfo(ulong *im,GsIMAGE *tim)

{
  ushort uVar1;
  uint uVar2;
  uint *puVar3;
  
  uVar2 = *im;
  tim->pmode = uVar2;
  if ((uVar2 >> 3 & 1) != 0) {
    puVar3 = im + 1;
    uVar2 = *puVar3 & 0xfffffffc;
    tim->cx = (short)im[2];
    tim->cy = *(short *)((int)im + 10);
    tim->cw = (ushort)im[3];
    uVar1 = *(ushort *)((int)im + 0xe);
    tim->clut = im + 4;
    tim->ch = uVar1;
    tim->px = *(short *)((int)puVar3 + uVar2 + 4);
    tim->py = *(short *)((int)puVar3 + uVar2 + 6);
    tim->pw = *(ushort *)((int)puVar3 + uVar2 + 8);
    uVar1 = *(ushort *)((int)puVar3 + uVar2 + 10);
    tim->pixel = (ulong *)((int)puVar3 + uVar2 + 0xc);
    tim->ph = uVar1;
    GS_122_OBJ_DC();
    return;
  }
  tim->px = (short)im[2];
  tim->py = *(short *)((int)im + 10);
  tim->pw = (ushort)im[3];
  uVar1 = *(ushort *)((int)im + 0xe);
  tim->pixel = im + 4;
  tim->ph = uVar1;
  return;
}

// cc: unknown
void GsInit3D(void)

{
  DAT_WORLD__801cd508 = (undefined2)(DAT_WORLD__801cd74c / 2);
  DAT_WORLD__801cd50a = (undefined2)(DAT_WORLD__801cd760 / 2);
  GsSetDrawBuffOffset();
  DAT_WORLD__801cd854 = 10;
  DAT_WORLD__801cd83c = 0;
  DAT_WORLD__801cd7dc = 0x3fff;
  return;
}

// cc: unknown
void GsSetDrawBuffClip(void)

{
  DAT_WORLD__801cd67c = DAT_WORLD__801cd808;
  DAT_WORLD__801cd67e = DAT_WORLD__801cd80a;
  DAT_WORLD__801cd678 = DAT_WORLD__801cd804 + (&DAT_WORLD__801cd1dc)[DAT_WORLD__801cd86c];
  DAT_WORLD__801cd67a = DAT_WORLD__801cd806 + (&DAT_WORLD__801cd1e0)[DAT_WORLD__801cd86c];
  PutDrawEnv((DRAWENV *)&DAT_WORLD__801cd678);
  return;
}

// cc: unknown
void GsSetDrawBuffOffset(void)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  
  if (DAT_WORLD__801cd880 != 0) {
    DAT_WORLD__801cd6f0 = 0;
    DAT_WORLD__801cd6ec = 0;
    DAT_WORLD__801cd680 = DAT_WORLD__801cd508 + (&DAT_WORLD__801cd1dc)[DAT_WORLD__801cd86c];
    DAT_WORLD__801cd682 = DAT_WORLD__801cd50a + (&DAT_WORLD__801cd1e0)[DAT_WORLD__801cd86c];
    PutDrawEnv((DRAWENV *)&DAT_WORLD__801cd678);
    GS_002_OBJ_10C();
    return;
  }
  psVar3 = &DAT_WORLD__801cd1dc;
  iVar5 = (int)DAT_WORLD__801cd508;
  if (DAT_WORLD__801cd86c == 0) {
    psVar3 = &DAT_WORLD__801cd1de;
  }
  sVar1 = *psVar3;
  psVar3 = &DAT_WORLD__801cd1e0;
  iVar4 = (int)DAT_WORLD__801cd50a;
  if (DAT_WORLD__801cd86c == 0) {
    psVar3 = &DAT_WORLD__801cd1e2;
  }
  sVar2 = *psVar3;
  PutScreentoGTE(iVar5 + sVar1,iVar4 + sVar2);
  DAT_WORLD__801cd6ec = (short)(iVar5 + sVar1);
  DAT_WORLD__801cd6f0 = (short)(iVar4 + sVar2);
  return;
}

// cc: unknown
void GsSortBoxFill(GsBOXF *bp,GsOT *ot,ushort pri)

{
  uchar uVar1;
  int *piVar2;
  ulong uVar3;
  
  piVar2 = DAT_WORLD__801cd518;
  uVar3 = bp->attribute;
  if (-1 < (int)uVar3) {
  // Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if setlen(p, 2).
    DAT_WORLD__801cd518[1] = (int)uVar3 >> 0x11 & 0x180U | (int)uVar3 >> 0x17 & 0x60U | 0xe1000200;
    *(uchar *)(piVar2 + 2) = bp->r;
    *(uchar *)((int)piVar2 + 9) = bp->g;
    uVar1 = bp->b;
    *(byte *)((int)piVar2 + 0xb) = (byte)((int)uVar3 >> 0x1d) & 2 | 0x60;
    *(uchar *)((int)piVar2 + 10) = uVar1;
    *(short *)(piVar2 + 3) = bp->x + DAT_WORLD__801cd6ec;
    *(short *)((int)piVar2 + 0xe) = bp->y + DAT_WORLD__801cd6f0;
    *(ushort *)(piVar2 + 4) = bp->w;
    *(ushort *)((int)piVar2 + 0x12) = bp->h;
    DAT_WORLD__801cd518 = WORLD_ps_sort_sprite_bg(piVar2,(int)ot,(uint)pri,4);
  }
  return;
}

// cc: unknown
void GsSortFastSprite(GsSPRITE *_29,GsOT *ot,ushort pri)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  ulong uVar6;
  GsOT_TAG *pGVar7;
  GsOT_TAG GVar8;
  uint uVar9;
  
  uVar9 = _29->attribute;
  if (((-1 < (int)uVar9) && (_29->w != 0)) && (_29->h != 0)) {
  // Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if setlen(p, 2).
    uVar4 = _29->y;
    uVar5 = _29->x;
    GVar8 = (GsOT_TAG)((uint)DAT_WORLD__801cd518 & 0xffffff);
    DAT_WORLD__801cd518[1] =
         _29->tpage & 0x1f | uVar9 >> 0x11 & 0x180 | 0xe1000200 | uVar9 >> 0x17 & 0x60;
    bVar1 = _29->b;
    bVar2 = _29->g;
    bVar3 = _29->r;
    DAT_WORLD__801cd518[3] =
         (uint)uVar5 + (uint)DAT_WORLD__801cd6ec & 0xffff |
         ((uint)uVar4 + (uint)DAT_WORLD__801cd6f0) * 0x10000;
    DAT_WORLD__801cd518[2] =
         uVar9 >> 5 & 0x2000000 | (uVar9 & 0x40) << 0x12 | 0x64000000 | (uint)bVar1 << 0x10 |
         (uint)bVar2 << 8 | (uint)bVar3;
    uVar4._0_1_ = _29->u;
    uVar4._1_1_ = _29->v;
    DAT_WORLD__801cd518[4] = (uint)uVar4 | (int)_29->cy << 0x16 | ((int)_29->cx & 0x3f0U) << 0xc;
    DAT_WORLD__801cd518[5] = *(int *)&_29->w;
    pGVar7 = ot->org;
    uVar6 = ot->offset;
    *DAT_WORLD__801cd518 = (int)pGVar7[pri - uVar6] + 0x5000000;
    DAT_WORLD__801cd518 = DAT_WORLD__801cd518 + 6;
    pGVar7[pri - uVar6] = GVar8;
  }
  return;
}

// cc: unknown
void GsSortFlipSprite(GsSPRITE *_29,GsOT *ot,ushort pri)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  
  piVar8 = DAT_WORLD__801cd518;
  uVar11 = _29->attribute;
  if (((-1 < (int)uVar11) && (_29->w != 0)) && (_29->h != 0)) {
    uVar13 = ((int)_29->x + (int)DAT_WORLD__801cd6ec) - (int)_29->mx;
    iVar12 = ((int)_29->y + (int)DAT_WORLD__801cd6f0) - (int)_29->my;
    if ((uVar11 & 0x800000) != 0) {
      _D_SP2_OBJ_C4();
      return;
    }
    bVar1 = _29->u;
    uVar6 = _29->w;
    if ((uVar11 & 0x400000) != 0) {
      _D_SP2_OBJ_104();
      return;
    }
    bVar2 = _29->v;
    uVar7 = _29->h;
    bVar3 = _29->b;
    bVar4 = _29->g;
    bVar5 = _29->r;
    DAT_WORLD__801cd518[2] = uVar13 & 0xffff | iVar12 * 0x10000;
    uVar10 = (uint)bVar1 + (uint)(byte)uVar6 & 0xff;
    piVar8[1] = uVar11 >> 5 & 0x2000000 | (uVar11 & 0x40) << 0x12 | 0x2c000000 | (uint)bVar3 << 0x10
                | (uint)bVar4 << 8 | (uint)bVar5;
    piVar8[3] = (uint)CONCAT11(bVar2,bVar1) | (int)_29->cy << 0x16 | ((int)_29->cx & 0x3f0U) << 0xc;
    uVar9 = ((uint)bVar2 + (uint)(byte)uVar7 & 0xff) << 8;
    piVar8[4] = uVar13 + _29->w & 0xffff | iVar12 * 0x10000;
    piVar8[5] = uVar10 | (uint)bVar2 << 8 | (_29->tpage & 0x1f) << 0x10 | uVar11 >> 1 & 0x1800000 |
                uVar11 >> 7 & 0x600000;
    uVar6 = _29->h;
    piVar8[7] = bVar1 | uVar9;
    piVar8[6] = uVar13 & 0xffff | (iVar12 + (uint)uVar6) * 0x10000;
    uVar6 = _29->w;
    uVar7 = _29->h;
    piVar8[9] = uVar10 | uVar9;
    piVar8[8] = uVar13 + uVar6 & 0xffff | (iVar12 + (uint)uVar7) * 0x10000;
    DAT_WORLD__801cd518 = WORLD_ps_sort_sprite_bg(piVar8,(int)ot,(uint)pri,9);
  }
  return;
}

// cc: unknown
void GsSortLine(GsLINE *lp,GsOT *ot,ushort pri)

{
  uchar uVar1;
  int *piVar2;
  short sVar3;
  short sVar4;
  ulong uVar5;
  
  piVar2 = DAT_WORLD__801cd518;
  uVar5 = lp->attribute;
  if (-1 < (int)uVar5) {
  // Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if setlen(p, 2).
    DAT_WORLD__801cd518[1] = (int)uVar5 >> 0x17 & 0x60U | 0xe1000200;
    *(uchar *)(piVar2 + 2) = lp->r;
    *(uchar *)((int)piVar2 + 9) = lp->g;
    uVar1 = lp->b;
    *(byte *)((int)piVar2 + 0xb) = (byte)((int)uVar5 >> 0x1d) & 2 | 0x40;
    *(uchar *)((int)piVar2 + 10) = uVar1;
    sVar4 = DAT_WORLD__801cd6f0;
    sVar3 = DAT_WORLD__801cd6ec;
    *(short *)(piVar2 + 3) = lp->x0 + DAT_WORLD__801cd6ec;
    *(short *)((int)piVar2 + 0xe) = lp->y0 + sVar4;
    *(short *)(piVar2 + 4) = lp->x1 + sVar3;
    *(short *)((int)piVar2 + 0x12) = lp->y1 + sVar4;
    DAT_WORLD__801cd518 = WORLD_ps_sort_sprite_bg(piVar2,(int)ot,(uint)pri,4);
  }
  return;
}

// cc: unknown
void GsSortPoly(void *pp,GsOT *ot,ushort pri)

{
  int *piVar1;
  byte bVar2;
  short sVar3;
  byte bVar4;
  byte bVar5;
  int *piVar6;
  
  sVar3 = DAT_WORLD__801cd6ec;
  piVar6 = DAT_WORLD__801cd518;
  bVar5 = 4;
  bVar2 = *(byte *)((int)pp + 7);
  DAT_WORLD__801cd518[1] = *(int *)((int)pp + 4);
  *(short *)(piVar6 + 2) = *(short *)((int)pp + 8) + sVar3;
  *(short *)((int)piVar6 + 10) = *(short *)((int)pp + 10) + DAT_WORLD__801cd6f0;
  if ((bVar2 & 4) != 0) {
    piVar1 = (int *)((int)pp + 0xc);
    pp = (void *)((int)pp + 4);
    bVar5 = 5;
    piVar6[3] = *piVar1;
    piVar6 = piVar6 + 1;
  }
  if ((bVar2 & 0x10) != 0) {
    piVar1 = (int *)((int)pp + 0xc);
    pp = (void *)((int)pp + 4);
    bVar5 = bVar5 + 1;
    piVar6[3] = *piVar1;
    piVar6 = piVar6 + 1;
  }
  *(short *)(piVar6 + 3) = *(short *)((int)pp + 0xc) + DAT_WORLD__801cd6ec;
  *(short *)((int)piVar6 + 0xe) = *(short *)((int)pp + 0xe) + DAT_WORLD__801cd6f0;
  if ((bVar2 & 4) != 0) {
    piVar1 = (int *)((int)pp + 0x10);
    pp = (void *)((int)pp + 4);
    bVar5 = bVar5 + 1;
    piVar6[4] = *piVar1;
    piVar6 = piVar6 + 1;
  }
  if ((bVar2 & 0x10) != 0) {
    piVar1 = (int *)((int)pp + 0x10);
    pp = (void *)((int)pp + 4);
    bVar5 = bVar5 + 1;
    piVar6[4] = *piVar1;
    piVar6 = piVar6 + 1;
  }
  *(short *)(piVar6 + 4) = *(short *)((int)pp + 0x10) + DAT_WORLD__801cd6ec;
  *(short *)((int)piVar6 + 0x12) = *(short *)((int)pp + 0x12) + DAT_WORLD__801cd6f0;
  if ((bVar2 & 4) != 0) {
    piVar1 = (int *)((int)pp + 0x14);
    pp = (void *)((int)pp + 4);
    bVar5 = bVar5 + 1;
    piVar6[5] = *piVar1;
    piVar6 = piVar6 + 1;
  }
  if ((bVar2 & 8) != 0) {
    bVar4 = bVar5;
    if ((bVar2 & 0x10) != 0) {
      piVar1 = (int *)((int)pp + 0x14);
      pp = (void *)((int)pp + 4);
      bVar4 = bVar5 + 1;
      piVar6[5] = *piVar1;
      piVar6 = piVar6 + 1;
    }
    *(short *)(piVar6 + 5) = *(short *)((int)pp + 0x14) + DAT_WORLD__801cd6ec;
    bVar5 = bVar4 + 1;
    *(short *)((int)piVar6 + 0x16) = *(short *)((int)pp + 0x16) + DAT_WORLD__801cd6f0;
    if ((bVar2 & 4) != 0) {
      bVar5 = bVar4 + 2;
      piVar6[6] = *(int *)((int)pp + 0x18);
    }
  }
  DAT_WORLD__801cd518 = WORLD_ps_sort_sprite_bg(DAT_WORLD__801cd518,(int)ot,(uint)pri,bVar5);
  return;
}

// cc: unknown
void GsSortSprite(GsSPRITE *_29,GsOT *ot,ushort pri)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  short sVar6;
  short sVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  int *piVar11;
  int iVar12;
  uint uVar13;
  SVECTOR *_2;
  uint uVar14;
  SVECTOR *_3;
  SVECTOR *v2;
  int iVar15;
  SVECTOR *v3;
  undefined4 unaff_s0;
  undefined4 unaff_s1;
  uint uVar16;
  undefined4 unaff_s2;
  undefined4 unaff_s3;
  undefined4 unaff_s4;
  undefined4 unaff_retaddr;
  undefined4 in_stack_ffffff60;
  long *sxy0;
  undefined4 in_stack_ffffff64;
  long *sxy1;
  undefined4 in_stack_ffffff68;
  long *sxy2;
  undefined4 in_stack_ffffff6c;
  long *sxy3;
  undefined4 in_stack_ffffff70;
  long *p;
  undefined4 in_stack_ffffff74;
  long *flag;
  MATRIX local_88;
  SVECTOR local_68;
  long in_stack_ffffffa0;
  long in_stack_ffffffa4;
  long in_stack_ffffffa8;
  short in_stack_ffffffb0;
  short in_stack_ffffffb2;
  short in_stack_ffffffb4;
  short in_stack_ffffffb8;
  short in_stack_ffffffba;
  short in_stack_ffffffbc;
  short in_stack_ffffffc0;
  short in_stack_ffffffc2;
  short in_stack_ffffffc4;
  short in_stack_ffffffc8;
  short in_stack_ffffffca;
  short in_stack_ffffffcc;
  int in_stack_ffffffd0;
  int in_stack_ffffffd4;
  int in_stack_ffffffd8;
  int in_stack_ffffffdc;
  long lStack_20;
  long lStack_1c;
  
  piVar11 = DAT_WORLD__801cd518;
  uVar16 = _29->attribute;
  if ((int)uVar16 < 0) {
    return;
  }
  if (_29->w == 0) {
    return;
  }
  uVar14 = 0;
  if (_29->h == 0) {
    return;
  }
  iVar12._0_2_ = _29->scalex;
  iVar12._2_2_ = _29->scaley;
  uVar13 = uVar16 >> 0x1b & 1;
  if (iVar12 == 0x10001000) {
    if (_29->rotate != 0) goto _D_SP0_OBJ_94;
    uVar14 = (uint)((uVar16 & 0xc00000) == 0);
  }
  uVar13 = uVar13 | uVar14;
_D_SP0_OBJ_94:
  if (uVar13 != 0) {
  // Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if setlen(p, 2).
    sVar6 = _29->x;
    sVar7 = _29->y;
    DAT_WORLD__801cd518[1] =
         _29->tpage & 0x1f | uVar16 >> 0x11 & 0x180 | 0xe1000200 | uVar16 >> 0x17 & 0x60;
    iVar15 = (int)DAT_WORLD__801cd6ec;
    iVar12 = (int)DAT_WORLD__801cd6f0;
    piVar11[2] = uVar16 >> 5 & 0x2000000 | (uVar16 & 0x40) << 0x12 | 0x64000000 |
                 (uint)_29->b << 0x10 | (uint)_29->g << 8 | (uint)_29->r;
    piVar11[3] = (sVar6 + iVar15) - (int)_29->mx & 0xffffU |
                 ((sVar7 + iVar12) - (int)_29->my) * 0x10000;
    uVar9._0_1_ = _29->u;
    uVar9._1_1_ = _29->v;
    piVar11[4] = (uint)uVar9 | (int)_29->cy << 0x16 | ((int)_29->cx & 0x3f0U) << 0xc;
    _D_SP0_OBJ_4C0(piVar11,(int)ot,(uint)pri,5,(char)in_stack_ffffff60,(char)in_stack_ffffff64,
                   (char)in_stack_ffffff68,(char)in_stack_ffffff6c,(char)in_stack_ffffff70,
                   (char)in_stack_ffffff74,unaff_s0,unaff_s1,unaff_s2,unaff_s3,unaff_s4,
                   unaff_retaddr);
    return;
  }
  if (_29->rotate != 0) {
    local_68.vx = 0;
    local_68.vy = 0;
    local_68.vz = (short)((ulonglong)((longlong)_29->rotate * 0xb60b60b7) >> 0x28) -
                  (short)(_29->rotate >> 0x1f);
    RotMatrix(&local_68,&local_88);
    iVar15._0_2_ = _29->scalex;
    iVar15._2_2_ = _29->scaley;
    if (iVar15 != 0x10001000) {
      ScaleMatrix(&local_88,(VECTOR *)&stack0xffffffa0);
    }
    FUN_8001d158();
    FUN_8001cf48((int *)&local_88,(int *)&stack0xffffffa0);
    SetRotMatrix(&local_88);
    SetTransMatrix(&local_88);
    _2 = (SVECTOR *)&stack0xffffffb0;
    _3 = (SVECTOR *)&stack0xffffffb8;
    v2 = (SVECTOR *)&stack0xffffffc0;
    v3 = (SVECTOR *)&stack0xffffffc8;
    sxy0 = (long *)&stack0xffffffd0;
    sxy1 = (long *)&stack0xffffffd4;
    sxy2 = (long *)&stack0xffffffd8;
    sxy3 = (long *)&stack0xffffffdc;
    p = &lStack_20;
    flag = &lStack_1c;
    RotTransPers4(_2,_3,v2,v3,sxy0,sxy1,sxy2,sxy3,p,flag);
    if ((uVar16 & 0x800000) == 0) {
      bVar1 = _29->u;
      uVar9 = _29->w;
      if ((uVar16 & 0x400000) == 0) {
        bVar2 = _29->v;
        uVar10 = _29->h;
        bVar3 = _29->b;
        bVar4 = _29->g;
        bVar5 = _29->r;
        piVar11[2] = in_stack_ffffffd0;
        piVar11[1] = uVar16 >> 5 & 0x2000000 | (uVar16 & 0x40) << 0x12 | 0x2c000000 |
                     (uint)bVar3 << 0x10 | (uint)bVar4 << 8 | (uint)bVar5;
        sVar6 = _29->cy;
        sVar7 = _29->cx;
        piVar11[4] = in_stack_ffffffd4;
        piVar11[3] = (uint)CONCAT11(bVar2,bVar1) | (int)sVar6 << 0x16 | ((int)sVar7 & 0x3f0U) << 0xc
        ;
        uVar8 = _29->tpage;
        piVar11[6] = in_stack_ffffffd8;
        uVar14 = (((uint)bVar2 + (uint)(byte)uVar10) - 1 & 0xff) << 8;
        piVar11[7] = bVar1 | uVar14;
        piVar11[8] = in_stack_ffffffdc;
        uVar13 = ((uint)bVar1 + (uint)(byte)uVar9) - 1 & 0xff;
        piVar11[9] = uVar13 | uVar14;
        piVar11[5] = uVar13 | (uint)bVar2 << 8 | (uVar8 & 0x1f) << 0x10 | uVar16 >> 1 & 0x1800000 |
                     uVar16 >> 7 & 0x600000;
        DAT_WORLD__801cd518 = WORLD_ps_sort_sprite_bg(piVar11,(int)ot,(uint)pri,9);
        return;
      }
      _D_SP0_OBJ_3C8((char)_2,(char)_3,(char)v2,(char)v3,(char)sxy0,(char)sxy1,(char)sxy2,(char)sxy3
                     ,(char)p,(char)flag,in_stack_ffffffd0,in_stack_ffffffd4,in_stack_ffffffd8,
                     in_stack_ffffffdc);
      return;
    }
    _D_SP0_OBJ_388();
    return;
  }
  local_88.m[0]._0_4_ = DAT_WORLD__801cd764;
  local_88.m._4_4_ = DAT_WORLD__801cd768;
  local_88.m[1]._2_4_ = DAT_WORLD__801cd76c;
  local_88.m[2]._0_4_ = DAT_WORLD__801cd770;
  local_88._16_4_ = DAT_WORLD__801cd774;
  local_88.trx = DAT_WORLD__801cd778;
  local_88.try = DAT_WORLD__801cd77c;
  local_88.trz = DAT_WORLD__801cd780;
  _D_SP0_OBJ_240((char)DAT_WORLD__801cd778,100,(char)pri,0,in_stack_ffffff60,in_stack_ffffff64,
                 in_stack_ffffff68,in_stack_ffffff6c,in_stack_ffffff70,in_stack_ffffff74,
                 in_stack_ffffffa0,in_stack_ffffffa4,in_stack_ffffffa8,in_stack_ffffffb0,
                 in_stack_ffffffb2,in_stack_ffffffb4,in_stack_ffffffb8,in_stack_ffffffba,
                 in_stack_ffffffbc,in_stack_ffffffc0,in_stack_ffffffc2,in_stack_ffffffc4,
                 in_stack_ffffffc8,in_stack_ffffffca,in_stack_ffffffcc);
  return;
}

// cc: unknown
void InitGeom(void)

{
  undefined4 unaff_retaddr;
  
  DAT_8002b8a8 = unaff_retaddr;
  _patch_gte();
  setCopReg(0,Status,Status | 0x40000000,0);
  gte_ldZSF3(0x155);
  gte_ldZSF4(0x100);
  gte_ldH(1000);
  gte_ldDQA(0xffffef9e);
  gte_ldDQB(0x1400000);
  gte_ldOFX(0);
  gte_ldOFY(0);
  return;
}

// cc: unknown
void InitHeap(ulong *param_1,ulong param_2)

{
  (*(code *)&LAB_000000a0)();
  return;
}

// cc: unknown
u_short LoadClut(u_long *clut,int x,int y)

{
  u_short uVar1;
  RECT local_18;
  
  local_18.w = 0x100;
  local_18.x = (short)x;
  local_18.y = (short)y;
  local_18.h = 1;
  SYS_LoadImage(&local_18,clut);
  uVar1 = GetClut(x,y);
  return uVar1;
}

// cc: unknown
uint LoadClut2(void *param_1,int param_2,uint param_3)

{
  u_short uVar1;
  RECT local_18;
  
  local_18.w = 0x10;
  local_18.x = (short)param_2;
  local_18.y = (short)param_3;
  local_18.h = 1;
  SYS_LoadImage(&local_18,param_1);
  uVar1 = GetClut(param_2,param_3);
  return (uint)uVar1;
}

// cc: unknown
u_short LoadTPage(u_long *pix,int tp,int abr,int x,int y,int w,int h)

{
  u_short uVar1;
  uint uVar2;
  RECT local_20;
  
  local_20.x = (short)x;
  local_20.h = (short)h;
  local_20.y = (short)y;
  if (tp == 1) {
    local_20.w = (short)(w / 2);
    uVar1 = EXT_OBJ_A8();
    return uVar1;
  }
  if (tp < 2) {
    if (tp != 0) {
      uVar2 = EXT_OBJ_AC(&local_20);
      return (u_short)uVar2;
    }
    if (w < 0) {
      w = w + 3;
    }
    local_20.w = (short)(w >> 2);
    uVar1 = EXT_OBJ_A8();
    return uVar1;
  }
  if (tp != 2) {
    uVar2 = EXT_OBJ_AC(&local_20);
    return (u_short)uVar2;
  }
  local_20.w = (short)w;
  SYS_LoadImage(&local_20,pix);
  uVar1 = GetTPage(2,abr,x,y);
  return uVar1;
}

// cc: unknown
int MoveImage(RECT *rect,int x,int y)

{
  int iVar1;
  
  checkRECT(s_MoveImage_80010810,rect);
  iVar1 = -1;
  if (rect->w != 0) {
    if (rect->h == 0) {
      iVar1 = SYS_OBJ_834();
      return iVar1;
    }
    DAT_80032948 = y << 0x10 | x & 0xffffU;
    DAT_80032944._0_2_ = rect->x;
    DAT_80032944._2_2_ = rect->y;
    DAT_8003294c._0_2_ = rect->w;
    DAT_8003294c._2_2_ = rect->h;
    iVar1 = (**(code **)(PTR_PTR_8003288c + 8))
                      (*(undefined4 *)(PTR_PTR_8003288c + 0x18),&DAT_8003293c,0x14,0);
  }
  return iVar1;
}

// cc: unknown
MATRIX * MulMatrix(MATRIX *m0,MATRIX *m1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m0->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m0->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  *(uint *)(m0->m[0] + 2) = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m0->m[1] + 1) = iVar4 << 0x10 | uVar5 & 0xffff;
  gte_stIR3();
  return m0;
}

// cc: unknown
MATRIX * MulMatrix0(MATRIX *m0,MATRIX *m1,MATRIX *m2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m2->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m2->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  *(uint *)(m2->m[0] + 2) = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m2->m[1] + 1) = iVar4 << 0x10 | uVar5 & 0xffff;
  gte_stIR3();
  return m2;
}

// cc: unknown
MATRIX * MulMatrix2(MATRIX *m0,MATRIX *m1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  gte_ldR11R12(*(undefined4 *)m0->m[0]);
  gte_ldR13R21(*(undefined4 *)(m0->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m0->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m0->m[2]);
  gte_ldR33(*(undefined4 *)(m0->m[2] + 2));
  gte_ldVXY0((uint)(ushort)m1->m[0][0] | *(uint *)(m1->m[0] + 2) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)m1->m[2]);
  gte_rtv0_b();
  uVar1 = gte_stIR1();
  iVar2 = gte_stIR2();
  uVar3 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][1] | *(int *)(m1->m[1] + 1) << 0x10);
  gte_ldVZ0((int)m1->m[2][1]);
  gte_rtv0_b();
  iVar4 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar6 = gte_stIR3();
  gte_ldVXY0((uint)(ushort)m1->m[0][2] | *(uint *)(m1->m[1] + 1) & 0xffff0000);
  gte_ldVZ0(*(undefined4 *)(m1->m[2] + 2));
  gte_rtv0_b();
  *(uint *)m1->m[0] = iVar4 << 0x10 | uVar1 & 0xffff;
  *(uint *)m1->m[2] = iVar6 << 0x10 | uVar3 & 0xffff;
  uVar1 = gte_stIR1();
  iVar4 = gte_stIR2();
  *(uint *)(m1->m[0] + 2) = uVar1 & 0xffff | iVar2 << 0x10;
  *(uint *)(m1->m[1] + 1) = iVar4 << 0x10 | uVar5 & 0xffff;
  gte_stIR3();
  return m1;
}

// cc: unknown
long OpenEvent(ulong Event,long EventType,long Mode,func *func__)

{
  long lVar1;
  
  lVar1 = (*(code *)&SUB_000000b0)();
  return lVar1;
}

// cc: unknown
int OpenTIM(u_long *addr)

{
  DAT_80036ff4 = addr;
  return 0;
}

// cc: unknown
int OpenTMD(u_long *tmd,int obj_no)

{
  DAT_80037004 = get_tmd_addr(tmd,obj_no,&DAT_80037000,&DAT_80036ff8,&DAT_80036ffc);
  return DAT_80037004;
}

// cc: unknown
void PadInit(int mode)

{
  button_invert_mask = 0xffffffff;
  DAT_800370b0 = mode;
  ResetCallback();
  PAD_init();
  ChangeClearPAD();
  return;
}

// cc: unknown
void PadStop(void)

{
  StopPAD();
  return;
}

// cc: unknown
DISPENV * PutDispEnv(DISPENV *env)

{
  short sVar1;
  bool bVar2;
  DISPENV *pDVar3;
  long lVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  
  uVar13 = 0x8000000;
  if (1 < DAT_80032896) {
    pDVar3 = (DISPENV *)(*(code *)PTR_printf_80032890)(s_PutDispEnv__08x_____80010894,env);
    return pDVar3;
  }
  if (DAT_80032894 - 1 < 2) {
    get_dx((short *)env);
    pDVar3 = (DISPENV *)SYS_OBJ_CFC();
    return pDVar3;
  }
  (**(code **)(PTR_PTR_8003288c + 0x10))
            (((ushort)(env->disp).y & 0x3ff) << 10 | (ushort)(env->disp).x & 0x3ff | 0x5000000);
  if ((((DAT_80032908 == (env->screen).x) && (DAT_8003290a == (env->screen).y)) &&
      (DAT_8003290c == (env->screen).w)) && (DAT_8003290e == (env->screen).h)) goto SYS_OBJ_F54;
  lVar4 = GetVideoMode();
  sVar1 = (env->screen).x;
  env->pad0 = (u_char)lVar4;
  iVar5 = sVar1 * 10;
  uVar9 = iVar5 + 0x260;
  iVar7 = (int)(env->screen).y;
  uVar11 = iVar7 + 0x13;
  if (env->pad0 == '\0') {
    uVar11 = iVar7 + 0x10;
  }
  iVar6 = (int)(env->screen).w;
  if (iVar6 != 0) {
    pDVar3 = (DISPENV *)SYS_OBJ_DE8(iVar7,uVar9,uVar9 + iVar6 * 10);
    return pDVar3;
  }
  uVar10 = iVar5 + 0xc60;
  iVar5 = (int)(env->screen).h;
  uVar12 = uVar11 + iVar5;
  if (iVar5 == 0) {
    uVar12 = uVar11 + 0xf0;
  }
  uVar8 = 500;
  if ((499 < (int)uVar9) && (uVar8 = uVar9, 0xcda < (int)uVar9)) {
    uVar8 = 0xcda;
  }
  uVar9 = uVar8 + 0x50;
  if (((int)(uVar8 + 0x50) <= (int)uVar10) && (uVar9 = uVar10, 0xcda < (int)uVar10)) {
    uVar9 = 0xcda;
  }
  if ((int)uVar11 < 0x10) {
    uVar11 = 0x10;
  }
  else {
    if (env->pad0 == '\0') {
      if ((int)uVar11 < 0x101) {
        pDVar3 = (DISPENV *)SYS_OBJ_E9C(uVar11,uVar8,uVar9);
        return pDVar3;
      }
    }
    else if ((int)uVar11 < 0x137) {
      pDVar3 = (DISPENV *)SYS_OBJ_E9C(uVar11,uVar8,uVar9);
      return pDVar3;
    }
    uVar11 = 0x100;
    if (env->pad0 != '\0') {
      pDVar3 = (DISPENV *)SYS_OBJ_E9C(0x136,uVar8,uVar9);
      return pDVar3;
    }
  }
  uVar10 = uVar11 + 2;
  if ((int)(uVar11 + 2) <= (int)uVar12) {
    if (env->pad0 == '\0') {
      uVar10 = uVar12;
      if ((int)uVar12 < 0x103) goto code_r0x80025130;
    }
    else if ((int)uVar12 < 0x139) {
      pDVar3 = (DISPENV *)SYS_OBJ_EF8(uVar11,uVar8,uVar9);
      return pDVar3;
    }
    uVar10 = 0x102;
    if (env->pad0 != '\0') {
      pDVar3 = (DISPENV *)SYS_OBJ_EF8(uVar11,uVar8,uVar9);
      return pDVar3;
    }
  }
code_r0x80025130:
  (**(code **)(PTR_PTR_8003288c + 0x10))((uVar9 & 0xfff) << 0xc | uVar8 & 0xfff | 0x6000000);
  (**(code **)(PTR_PTR_8003288c + 0x10))((uVar10 & 0x3ff) << 10 | uVar11 | 0x7000000);
SYS_OBJ_F54:
  iVar5._0_1_ = env->isinter;
  iVar5._1_1_ = env->isrgb24;
  iVar5._2_1_ = env->pad0;
  iVar5._3_1_ = env->pad1;
  if ((((DAT_80032910 != iVar5) || (DAT_80032900 != (env->disp).x)) ||
      (DAT_80032902 != (env->disp).y)) ||
     ((DAT_80032904 != (env->disp).w || (DAT_80032906 != (env->disp).h)))) {
    lVar4 = GetVideoMode();
    env->pad0 = (u_char)lVar4;
    if (env->pad0 == '\x01') {
      uVar13 = 0x8000008;
    }
    if (env->isrgb24 != '\0') {
      uVar13 = uVar13 | 0x10;
    }
    if (env->isinter != '\0') {
      uVar13 = uVar13 | 0x20;
    }
    if (DAT_80032897 != '\0') {
      uVar13 = uVar13 | 0x80;
    }
    sVar1 = (env->disp).w;
    if (0x118 < sVar1) {
      if (sVar1 < 0x161) {
        pDVar3 = (DISPENV *)SYS_OBJ_1088();
        return pDVar3;
      }
      if (sVar1 < 0x191) {
        pDVar3 = (DISPENV *)SYS_OBJ_1088();
        return pDVar3;
      }
      if (sVar1 < 0x231) {
        pDVar3 = (DISPENV *)SYS_OBJ_1088();
        return pDVar3;
      }
      uVar13 = uVar13 | 3;
    }
    sVar1 = (env->disp).h;
    bVar2 = sVar1 < 0x121;
    if (env->pad0 == '\0') {
      bVar2 = sVar1 < 0x101;
    }
    if (!bVar2) {
      uVar13 = uVar13 | 0x24;
    }
    (**(code **)(PTR_PTR_8003288c + 0x10))(uVar13);
  }
  memcpy((uchar *)&DAT_80032900,(uchar *)env,0x14);
  return env;
}

// cc: unknown
DRAWENV * PutDrawEnv(DRAWENV *env)

{
  undefined *puVar1;
  DRAWENV *pDVar2;
  
  if (1 < DAT_80032896) {
    pDVar2 = (DRAWENV *)(*(code *)PTR_printf_80032890)(s_PutDrawEnv__08x_____80010860,env);
    return pDVar2;
  }
  SetDrawEnv(&env->dr_env,env);
  puVar1 = PTR_PTR_8003288c;
  (env->dr_env).tag = (env->dr_env).tag | 0xffffff;
  (**(code **)(puVar1 + 8))(*(undefined4 *)(puVar1 + 0x18),&env->dr_env,0x40,0);
  memcpy(&DAT_800328a4,(uchar *)env,0x5c);
  return env;
}

// cc: unknown
TIM_IMAGE * ReadTIM(TIM_IMAGE *timimg)

{
  int iVar1;
  TIM_IMAGE *pTVar2;
  
  iVar1 = get_tim_addr(DAT_80036ff4,&timimg->mode);
  if (iVar1 != -1) {
    DAT_80036ff4 = DAT_80036ff4 + iVar1;
    pTVar2 = (TIM_IMAGE *)TMD_OBJ_64();
    return pTVar2;
  }
  return (TIM_IMAGE *)0x0;
}

// cc: unknown
TMD_PRIM * ReadTMD(TMD_PRIM *tmdprim)

{
  ushort uVar1;
  ushort uVar2;
  SVECTOR *pSVar3;
  SVECTOR *pSVar4;
  int iVar5;
  SVECTOR *pSVar6;
  TMD_PRIM *pTVar7;
  
  iVar5 = unpack_packet(DAT_80037000,&tmdprim->id);
  pSVar4 = DAT_80036ffc;
  pSVar3 = DAT_80036ff8;
  pTVar7 = (TMD_PRIM *)0x0;
  if (-1 < iVar5) {
    pSVar6 = DAT_80036ffc + tmdprim->norm0;
    tmdprim->v_ofs = DAT_80036ff8;
    tmdprim->n_ofs = pSVar4;
    uVar1 = tmdprim->norm0;
    (tmdprim->n0).vx = pSVar6->vx;
    uVar2 = tmdprim->norm0;
    (tmdprim->n0).vy = pSVar4[uVar1].vy;
    uVar1 = tmdprim->norm1;
    (tmdprim->n0).vz = pSVar4[uVar2].vz;
    uVar2 = tmdprim->norm1;
    (tmdprim->n1).vx = pSVar4[uVar1].vx;
    uVar1 = tmdprim->norm1;
    (tmdprim->n1).vy = pSVar4[uVar2].vy;
    uVar2 = tmdprim->norm2;
    (tmdprim->n1).vz = pSVar4[uVar1].vz;
    uVar1 = tmdprim->norm2;
    (tmdprim->n2).vx = pSVar4[uVar2].vx;
    uVar2 = tmdprim->norm2;
    (tmdprim->n2).vy = pSVar4[uVar1].vy;
    uVar1 = tmdprim->norm3;
    (tmdprim->n2).vz = pSVar4[uVar2].vz;
    DAT_80037000 = (uint *)(iVar5 + (int)DAT_80037000);
    (tmdprim->n3).vx = pSVar4[uVar1].vx;
    uVar1 = tmdprim->norm3;
    (tmdprim->n3).vy = pSVar4[tmdprim->norm3].vy;
    uVar2 = tmdprim->vert0;
    (tmdprim->n3).vz = pSVar4[uVar1].vz;
    uVar1 = tmdprim->vert0;
    (tmdprim->x0).vx = pSVar3[uVar2].vx;
    uVar2 = tmdprim->vert0;
    (tmdprim->x0).vy = pSVar3[uVar1].vy;
    uVar1 = tmdprim->vert1;
    (tmdprim->x0).vz = pSVar3[uVar2].vz;
    uVar2 = tmdprim->vert1;
    (tmdprim->x1).vx = pSVar3[uVar1].vx;
    uVar1 = tmdprim->vert1;
    (tmdprim->x1).vy = pSVar3[uVar2].vy;
    uVar2 = tmdprim->vert2;
    (tmdprim->x1).vz = pSVar3[uVar1].vz;
    uVar1 = tmdprim->vert2;
    (tmdprim->x2).vx = pSVar3[uVar2].vx;
    uVar2 = tmdprim->vert2;
    (tmdprim->x2).vy = pSVar3[uVar1].vy;
    uVar1 = tmdprim->vert3;
    (tmdprim->x2).vz = pSVar3[uVar2].vz;
    (tmdprim->x3).vx = pSVar3[uVar1].vx;
    uVar1 = tmdprim->vert3;
    (tmdprim->x3).vy = pSVar3[tmdprim->vert3].vy;
    (tmdprim->x3).vz = pSVar3[uVar1].vz;
    pTVar7 = tmdprim;
  }
  return pTVar7;
}

// cc: unknown
int ResetCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_InterruptCallbackArray_80031784 + 0xc))();
  return iVar1;
}

// cc: unknown
int ResetGraph(int mode)

{
  int iVar1;
  
  if (((mode & 7U) != 0) && ((mode & 7U) != 3)) {
    if (1 < DAT_80032896) {
      iVar1 = (*(code *)PTR_printf_80032890)(s_ResetGraph__d_____80010718);
      return iVar1;
    }
    iVar1 = (**(code **)(PTR_PTR_8003288c + 0x34))(1);
    return iVar1;
  }
  // WARNING: Subroutine does not return
  printf(s_ResetGraph_jtb__08x_env__08x_800106f8,&PTR_s__Id__sys_c_v_1_120_1996_05_01_12_8003284c,
         &DAT_80032894);
}

// cc: unknown
undefined4 ResetRCnt(uint param_1)

{
  undefined4 uVar1;
  
  if ((param_1 & 0xffff) < 3) {
    *(undefined2 *)(PTR_TMR_DOTCLOCK_VAL_80031c9c + (param_1 & 0xffff) * 0x10) = 0;
    uVar1 = COUNTER_OBJ_170();
    return uVar1;
  }
  return 0;
}

// cc: unknown
int RestartCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_InterruptCallbackArray_80031784 + 0x18))();
  return iVar1;
}

// cc: unknown
MATRIX * RotMatrix(SVECTOR *r,MATRIX *m)

{
  short sVar1;
  MATRIX *pMVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  
  if (r->vx < 0) {
    pMVar2 = (MATRIX *)FGO_01_OBJ_64((int)r,(undefined2 *)m);
    return pMVar2;
  }
  iVar6 = (int)(short)*(int *)(&DAT_8002bee8 + ((int)r->vx & 0xfffU) * 4);
  iVar3 = *(int *)(&DAT_8002bee8 + ((int)r->vx & 0xfffU) * 4) >> 0x10;
  if (-1 < r->vy) {
    sVar8 = (short)*(int *)(&DAT_8002bee8 + ((int)r->vy & 0xfffU) * 4);
    iVar9 = -(int)sVar8;
    iVar4 = *(int *)(&DAT_8002bee8 + ((int)r->vy & 0xfffU) * 4) >> 0x10;
    sVar1 = r->vz;
    m->m[0][2] = sVar8;
    m->m[1][2] = (short)(-(iVar4 * iVar6) >> 0xc);
    sVar8 = (short)(iVar4 * iVar3 >> 0xc);
    if (-1 < sVar1) {
      m->m[2][2] = sVar8;
      iVar7 = (int)(short)*(int *)(&DAT_8002bee8 + ((int)sVar1 & 0xfffU) * 4);
      iVar5 = *(int *)(&DAT_8002bee8 + ((int)sVar1 & 0xfffU) * 4) >> 0x10;
      m->m[0][0] = (short)(iVar5 * iVar4 >> 0xc);
      m->m[0][1] = (short)(-(iVar7 * iVar4) >> 0xc);
      iVar4 = iVar5 * iVar9 >> 0xc;
      m->m[1][0] = (short)(iVar7 * iVar3 >> 0xc) - (short)(iVar4 * iVar6 >> 0xc);
      m->m[2][0] = (short)(iVar7 * iVar6 >> 0xc) + (short)(iVar4 * iVar3 >> 0xc);
      iVar9 = iVar7 * iVar9 >> 0xc;
      m->m[1][1] = (short)(iVar5 * iVar3 >> 0xc) + (short)(iVar9 * iVar6 >> 0xc);
      m->m[2][1] = (short)(iVar5 * iVar6 >> 0xc) - (short)(iVar9 * iVar3 >> 0xc);
      return m;
    }
    m->m[2][2] = sVar8;
    pMVar2 = (MATRIX *)FGO_01_OBJ_160(r,(undefined2 *)m);
    return pMVar2;
  }
  pMVar2 = (MATRIX *)FGO_01_OBJ_CC((int)r,(undefined2 *)m);
  return pMVar2;
}

// cc: unknown
void RotTrans(SVECTOR *_2,VECTOR *_3,long *flag)

{
  long gte_flag;
  
  gte_ldv0(_2);
  copFunction(2,0x480012);
  gte_stlvnl(_3);
  gte_flag = gte_stFLAG();
  *flag = gte_flag;
  return;
}

// cc: unknown
long RotTransPers(SVECTOR *_2,long *sxy,long *p,long *flag)

{
  int iVar1;
  long lVar2;
  
  gte_ldv0(_2);
  gte_rtps_b();
  gte_stsxy(sxy);
  gte_stdp(p);
  lVar2 = gte_stFLAG();
  iVar1 = gte_stSZ3();
  *flag = lVar2;
  return iVar1 >> 2;
}

// cc: unknown
long RotTransPers3(SVECTOR *_2,SVECTOR *_3,SVECTOR *v2,long *sxy0,long *sxy1,long *sxy2,long *p,
                  long *flag)

{
  int iVar1;
  undefined4 uVar2;
  long *r0;
  undefined4 *puVar3;
  undefined1 auStackX_0 [16];
  
  gte_ldv3(_2,_3,v2);
  gte_rtpt_b();
  r0 = *(long **)((int)register0x00000074 + 0x18);
  puVar3 = *(undefined4 **)((int)register0x00000074 + 0x1c);
  gte_stsxy3(sxy0,*(long **)((int)register0x00000074 + 0x10),
             *(long **)((int)register0x00000074 + 0x14));
  gte_stdp(r0);
  uVar2 = gte_stFLAG();
  iVar1 = gte_stSZ3();
  *puVar3 = uVar2;
  return iVar1 >> 2;
}

// cc: unknown
long RotTransPers4(SVECTOR *_2,SVECTOR *_3,SVECTOR *v2,SVECTOR *v3,long *sxy0,long *sxy1,long *sxy2,
                  long *sxy3,long *p,long *flag)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  long *r0;
  uint *puVar4;
  undefined1 auStackX_0 [16];
  
  gte_ldv3(_2,_3,v2);
  gte_rtpt_b();
  gte_stsxy3(*(long **)((int)register0x00000074 + 0x10),*(long **)((int)register0x00000074 + 0x14),
             *(long **)((int)register0x00000074 + 0x18));
  uVar2 = gte_stFLAG();
  gte_ldv0(v3);
  gte_rtps_b();
  r0 = *(long **)((int)register0x00000074 + 0x20);
  puVar4 = *(uint **)((int)register0x00000074 + 0x24);
  gte_stsxy(*(long **)((int)register0x00000074 + 0x1c));
  gte_stdp(r0);
  uVar3 = gte_stFLAG();
  iVar1 = gte_stSZ3();
  *puVar4 = uVar3 | uVar2;
  return iVar1 >> 2;
}

// cc: unknown
void RotTransSV(SVECTOR *_2,SVECTOR *_3,long *flag)

{
  undefined4 uVar1;
  long lVar2;
  undefined4 uVar3;
  
  gte_ldv0(_2);
  copFunction(2,0x480012);
  uVar1 = gte_stIR1();
  uVar3 = gte_stIR2();
  gte_stIR3();
  _3->vx = (short)uVar1;
  _3->vy = (short)uVar3;
  lVar2 = gte_stFLAG();
  *flag = lVar2;
  return;
}

// cc: unknown
MATRIX * ScaleMatrix(MATRIX *m,VECTOR *v)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = *(int *)m->m[0];
  iVar4 = v->vx;
  iVar5 = v->vy;
  iVar6 = v->vz;
  iVar2 = *(int *)(m->m[0] + 2);
  *(uint *)m->m[0] =
       (short)iVar1 * iVar4 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar5 >> 0xc) << 0x10;
  iVar1 = *(int *)(m->m[1] + 1);
  *(uint *)(m->m[0] + 2) =
       (short)iVar2 * iVar6 >> 0xc & 0xffffU | ((iVar2 >> 0x10) * iVar4 >> 0xc) << 0x10;
  iVar2 = *(int *)m->m[2];
  *(uint *)(m->m[1] + 1) =
       (short)iVar1 * iVar5 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar6 >> 0xc) << 0x10;
  uVar3 = *(undefined4 *)(m->m[2] + 2);
  *(uint *)m->m[2] =
       (short)iVar2 * iVar4 >> 0xc & 0xffffU | ((iVar2 >> 0x10) * iVar5 >> 0xc) << 0x10;
  *(int *)(m->m[2] + 2) = (short)uVar3 * iVar6 >> 0xc;
  return m;
}

// cc: unknown
MATRIX * ScaleMatrixL(MATRIX *m,VECTOR *v)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = *(int *)m->m[0];
  iVar4 = v->vx;
  iVar5 = v->vy;
  iVar6 = v->vz;
  iVar2 = *(int *)(m->m[0] + 2);
  *(uint *)m->m[0] =
       (short)iVar1 * iVar4 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar4 >> 0xc) << 0x10;
  iVar1 = *(int *)(m->m[1] + 1);
  *(uint *)(m->m[0] + 2) =
       (short)iVar2 * iVar4 >> 0xc & 0xffffU | ((iVar2 >> 0x10) * iVar5 >> 0xc) << 0x10;
  iVar2 = *(int *)m->m[2];
  *(uint *)(m->m[1] + 1) =
       (short)iVar1 * iVar5 >> 0xc & 0xffffU | ((iVar1 >> 0x10) * iVar5 >> 0xc) << 0x10;
  uVar3 = *(undefined4 *)(m->m[2] + 2);
  *(uint *)m->m[2] =
       (short)iVar2 * iVar6 >> 0xc & 0xffffU | ((iVar2 >> 0x10) * iVar6 >> 0xc) << 0x10;
  *(int *)(m->m[2] + 2) = (short)uVar3 * iVar6 >> 0xc;
  return m;
}

// cc: unknown
DISPENV * SetDefDispEnv(DISPENV *env,int x,int y,int w,int h)

{
  (env->disp).x = (short)x;
  (env->disp).y = (short)y;
  (env->disp).w = (short)w;
  (env->screen).x = 0;
  (env->screen).y = 0;
  (env->screen).w = 0;
  (env->screen).h = 0;
  env->isrgb24 = '\0';
  env->isinter = '\0';
  env->pad1 = '\0';
  env->pad0 = '\0';
  (env->disp).h = (short)h;
  return env;
}

// cc: unknown
DRAWENV * SetDefDrawEnv(DRAWENV *env,int x,int y,int w,int h)

{
  long lVar1;
  DRAWENV *pDVar2;
  int iVar3;
  
  lVar1 = GetVideoMode();
  (env->clip).x = (short)x;
  (env->clip).y = (short)y;
  (env->clip).w = (short)w;
  (env->tw).x = 0;
  (env->tw).y = 0;
  (env->tw).w = 0;
  (env->tw).h = 0;
  env->r0 = '\0';
  env->g0 = '\0';
  env->b0 = '\0';
  env->dtd = '\x01';
  (env->clip).h = (short)h;
  if (lVar1 != 0) {
    pDVar2 = (DRAWENV *)EXT_OBJ_234();
    return pDVar2;
  }
  env->dfe = h < 0x101;
  env->ofs[0] = (short)x;
  env->ofs[1] = (short)y;
  iVar3 = GetGraphType();
  if (iVar3 != 1) {
    GetGraphType();
  }
  env->tpage = 10;
  env->isbg = '\0';
  return env;
}

// cc: unknown
void SetDispMask(int mask)

{
  undefined4 uVar1;
  
  if (1 < DAT_80032896) {
    (*(code *)PTR_printf_80032890)(s_SetDispMask__d_____800107a0,mask);
    return;
  }
  if (mask == 0) {
    memset((uchar *)&DAT_80032900,0xff,0x14);
  }
  uVar1 = 0x3000001;
  if (mask != 0) {
    uVar1 = 0x3000000;
  }
  (**(code **)(PTR_PTR_8003288c + 0x10))(uVar1);
  return;
}

// cc: unknown
void SetDrawEnv(DR_ENV *dr_env,DRAWENV *env)

{
  ushort uVar1;
  ushort uVar2;
  u_long uVar3;
  ushort uVar4;
  short sVar5;
  uint uVar6;
  char cVar7;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar6 = get_cs((env->clip).x,(env->clip).y);
  dr_env->code[0] = uVar6;
  uVar6 = get_ce((env->clip).w + (env->clip).x + -1,(env->clip).y + (env->clip).h + -1);
  dr_env->code[1] = uVar6;
  uVar6 = get_ofs((int)env->ofs[0],(int)env->ofs[1]);
  dr_env->code[2] = uVar6;
  uVar6 = get_mode((uint)env->dfe,(uint)env->dtd,(uint)env->tpage);
  dr_env->code[3] = uVar6;
  uVar6 = get_tw((byte *)&env->tw);
  dr_env->code[4] = uVar6;
  dr_env->code[5] = 0xe6000000;
  cVar7 = '\a';
  if (env->isbg != '\0') {
    uVar1 = (env->clip).x;
    uVar3 = *(u_long *)&env->clip;
    uVar2 = (env->clip).w;
    sVar5 = (env->clip).h;
    uVar4 = 0;
    if ((-1 < (short)uVar2) && (uVar4 = uVar2, DAT_80032898 + -1 < (int)(short)uVar2)) {
      uVar4 = (ushort)(DAT_80032898 + -1);
    }
    if (sVar5 < 0) {
      sVar5 = 0;
    }
    else if (DAT_8003289a + -1 < (int)sVar5) {
      SYS_OBJ_1454();
      return;
    }
    local_14 = CONCAT22(sVar5,uVar4);
    if (((uVar1 & 0x3f) != 0) || ((uVar4 & 0x3f) != 0)) {
      local_18 = CONCAT22((env->clip).y - env->ofs[1],uVar1 - env->ofs[0]);
      dr_env->code[6] = (uint)env->b0 << 0x10 | (uint)env->g0 << 8 | 0x60000000 | (uint)env->r0;
      dr_env->code[7] = local_18;
      dr_env->code[8] = local_14;
      SYS_OBJ_1570();
      return;
    }
    cVar7 = '\n';
    dr_env->code[6] = (uint)env->b0 << 0x10 | (uint)env->g0 << 8 | 0x2000000 | (uint)env->r0;
    dr_env->code[7] = uVar3;
    dr_env->code[8] = local_14;
  }
  *(char *)((int)&dr_env->tag + 3) = cVar7 + -1;
  return;
}

// cc: unknown
void SetLineF2(LINE_F2 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 3;
  // Probable PsyQ macro: setLineF2()
  p->code = '@';
  return;
}

// cc: unknown
void SetLineF3(LINE_F3 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 5;
  // Probable PsyQ macro: setLineF3()
  p->code = 'H';
  p->pad = 0x55555555;
  return;
}

// cc: unknown
void SetLineF4(LINE_F4 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 6;
  // Probable PsyQ macro: setLineF4()
  p->code = 'L';
  p->pad = 0x55555555;
  return;
}

// cc: unknown
void SetLineG2(LINE_G2 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 4;
  // Probable PsyQ macro: setLineG2()
  p->code = 'P';
  return;
}

// cc: unknown
void SetLineG3(LINE_G3 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 7;
  // Probable PsyQ macro: setLineG3()
  p->code = 'X';
  p->pad = 0x55555555;
  return;
}

// cc: unknown
void SetLineG4(LINE_G4 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 9;
  // Probable PsyQ macro: setLineG4()
  p->code = '\\';
  p->pad = 0x55555555;
  return;
}

// cc: unknown
void SetPolyF3(POLY_F3 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 4;
  // Probable PsyQ macro: setPolyF3()
  p->code = ' ';
  return;
}

// cc: unknown
void SetPolyF4(POLY_F4 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 5;
  // Probable PsyQ macro: setPolyF4()
  p->code = '(';
  return;
}

// cc: unknown
void SetPolyFT3(POLY_FT3 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 7;
  // Probable PsyQ macro: setPolyFT3()
  p->code = '$';
  return;
}

// cc: unknown
void SetPolyFT4(POLY_FT4 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 9;
  // Probable PsyQ macro: setPolyFT4()
  p->code = ',';
  return;
}

// cc: unknown
void SetPolyG3(POLY_G3 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 6;
  // Probable PsyQ macro: setPolyG3()
  p->code = '0';
  return;
}

// cc: unknown
void SetPolyG4(POLY_G4 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 8;
  // Probable PsyQ macro: setPolyG4()
  p->code = '8';
  return;
}

// cc: unknown
void SetPolyGT3(POLY_GT3 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 9;
  // Probable PsyQ macro: setPolyGT3()
  p->code = '4';
  return;
}

// cc: unknown
void SetPolyGT4(POLY_GT4 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 0xc;
  // Probable PsyQ macro: setPolyGT4()
  p->code = '<';
  return;
}

// cc: unknown
undefined4 SetRCnt(uint class,undefined2 param_2,uint mode)

{
  undefined *puVar1;
  undefined4 uVar2;
  ushort uVar3;
  uint uVar4;
  
  puVar1 = PTR_TMR_DOTCLOCK_VAL_80031c9c;
  uVar4 = class & 0xffff;
  uVar3 = 0x48;
  if (2 < uVar4) {
    uVar2 = COUNTER_OBJ_98();
    return uVar2;
  }
  *(undefined2 *)(PTR_TMR_DOTCLOCK_VAL_80031c9c + uVar4 * 0x10 + 4) = 0;
  *(undefined2 *)(puVar1 + uVar4 * 0x10 + 8) = param_2;
  if (uVar4 < 2) {
    if ((mode & 0x10) != 0) {
      uVar3 = 0x49;
    }
    if ((mode & 1) == 0) {
      uVar2 = COUNTER_OBJ_74();
      return uVar2;
    }
  }
  else if ((uVar4 == 2) && ((mode & 1) == 0)) {
    uVar3 = 0x248;
  }
  if ((mode & 0x1000) != 0) {
    uVar3 = uVar3 | 0x10;
  }
  *(ushort *)(PTR_TMR_DOTCLOCK_VAL_80031c9c + uVar4 * 0x10 + 4) = uVar3;
  return 1;
}

// cc: unknown
void SetRotMatrix(MATRIX *m)

{
  gte_ldR11R12(*(undefined4 *)m->m[0]);
  gte_ldR13R21(*(undefined4 *)(m->m[0] + 2));
  gte_ldR22R23(*(undefined4 *)(m->m[1] + 1));
  gte_ldR31R32(*(undefined4 *)m->m[2]);
  gte_ldR33(*(undefined4 *)(m->m[2] + 2));
  return;
}

// cc: unknown
void SetSprt(SPRT *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 4;
  // Probable PsyQ macro: setSprt()
  p->code = 'd';
  return;
}

// cc: unknown
void SetSprt16(SPRT_16 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 3;
  // Probable PsyQ macro: setSprt16()
  p->code = '|';
  return;
}

// cc: unknown
void SetSprt8(SPRT_8 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 3;
  // Probable PsyQ macro: setSprt8()
  p->code = 't';
  return;
}

// cc: unknown
void SetTile(TILE *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 3;
  // Probable PsyQ macro: setTile()
  p->code = '`';
  return;
}

// cc: unknown
void SetTile1(TILE_1 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 2;
  // Probable PsyQ macro: setTile1()
  p->code = 'h';
  return;
}

// cc: unknown
void SetTile16(TILE_16 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 2;
  // Probable PsyQ macro: setTile8()
  p->code = 'x';
  return;
}

// cc: unknown
void SetTile8(TILE_8 *p)

{
  *(undefined1 *)((int)&p->tag + 3) = 2;
  // Probable PsyQ macro: setTile16()
  p->code = 'p';
  return;
}

// cc: unknown
void SetTransMatrix(MATRIX *m)

{
  gte_ldtr(m->trx,m->try,m->trz);
  return;
}

// cc: unknown
long SetVideoMode(long mode)

{
  long lVar1;
  
  lVar1 = DAT_800317e8;
  DAT_800317e8 = mode;
  return lVar1;
}

// cc: unknown
long SpuClearReverbWorkArea(long mode)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  long lVar5;
  uint uVar6;
  uint in_a2;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int local_28;
  
  local_28 = 0;
  if ((uint)mode < 10) {
    iVar4 = FUN_80019f88((&DAT_8002adac)[mode]);
    iVar3 = DAT_8002ad60;
    if (iVar4 == 0) {
      if (mode != 0) {
        iVar4 = (&DAT_8002adac)[mode];
        uVar8 = 0x10000 - iVar4 << (VolumeExpFactor & 0x1f);
        uVar9 = iVar4 << (VolumeExpFactor & 0x1f);
        bVar1 = DAT_8002ad60 == 1;
        if (bVar1) {
          DAT_8002ad60 = 0;
        }
        bVar2 = true;
        if (SPUCallbackFunc != 0) {
          local_28 = SPUCallbackFunc;
          SPUCallbackFunc = 0;
        }
        do {
          if (uVar8 < 0x401) {
            bVar2 = false;
            uVar7 = uVar8;
          }
          else {
            uVar7 = 0x400;
          }
          uVar6 = uVar9;
          SPUTransferControl(2,uVar9,in_a2);
          SPUTransferControl(1,uVar6,in_a2);
          SPUTransferControl(3,0x8002a93c,uVar7);
          uVar8 = uVar8 - 0x400;
          uVar9 = uVar9 + 0x400;
          WaitEvent(SCUS_SPU_Okay_Done);
          in_a2 = uVar7;
        } while (bVar2);
        if (bVar1) {
          DAT_8002ad60 = iVar3;
        }
        if (local_28 != 0) {
          SPUCallbackFunc = local_28;
        }
        return 0;
      }
      lVar5 = S_CRWA_OBJ_9C();
      return lVar5;
    }
  }
  lVar5 = S_CRWA_OBJ_174();
  return lVar5;
}

// cc: unknown
void SpuFree(ulong addr)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < MaxAllocCount) {
    puVar1 = SPUMemManageTableTop;
    do {
      if ((*puVar1 & 0x40000000) != 0) break;
      iVar2 = iVar2 + 1;
      if (*puVar1 == addr) {
        *puVar1 = addr | 0x80000000;
        S_M_F_OBJ_64();
        return;
      }
      puVar1 = puVar1 + 2;
    } while (iVar2 < MaxAllocCount);
  }
  _spu_gcSPU();
  return;
}

// cc: unknown
void SpuGetReverbModeParam(SpuReverbAttr *attr)

{
  attr->mode = DAT_8002a8f4;
  attr->delay = DAT_8002a8fc;
  attr->feedback = DAT_8002a900;
  (attr->depth).left = DAT_8002a8f8;
  (attr->depth).right = DAT_8002a8fa;
  return;
}

// cc: unknown
long SpuInitMalloc(long num,char *top)

{
  uint uVar1;
  long lVar2;
  
  uVar1 = VolumeExpFactor;
  if (num < 1) {
    lVar2 = S_M_INIT_OBJ_4C();
    return lVar2;
  }
  top[0] = '\x10';
  top[1] = '\x10';
  top[2] = '\0';
  top[3] = '@';
  DAT_8002ada4 = 0;
  MaxAllocCount = num;
  SPUMemManageTableTop = top;
  *(int *)(top + 4) = (0x10000 << (uVar1 & 0x1f)) + -0x1010;
  return num;
}

// cc: unknown
long SpuMalloc(long size)

{
  uint uVar1;
  uint uVar2;
  long lVar3;
  uint *puVar4;
  int iVar5;
  
  iVar5 = 0;
  if (DAT_8002a8e8 == 0) {
    uVar2 = S_M_M_OBJ_54();
    return uVar2;
  }
  if ((size & ~DAT_8002ad74) != 0) {
    size = size + DAT_8002ad74;
  }
  uVar1 = VolumeExpFactor & 0x1f;
  uVar2 = VolumeExpFactor & 0x1f;
  if ((*SPUMemManageTableTop & 0x40000000) != 0) {
    lVar3 = S_M_M_OBJ_12C();
    return lVar3;
  }
  _spu_gcSPU();
  puVar4 = SPUMemManageTableTop;
  if (0 < MaxAllocCount) {
    do {
      if (((*puVar4 & 0x40000000) != 0) ||
         (((*puVar4 & 0x80000000) != 0 && ((uint)((size >> uVar1) << uVar2) <= puVar4[1])))) {
        lVar3 = S_M_M_OBJ_12C();
        return lVar3;
      }
      iVar5 = iVar5 + 1;
      puVar4 = puVar4 + 2;
    } while (iVar5 < MaxAllocCount);
  }
  return -1;
}

// cc: unknown
ulong SpuRead(uchar *addr,ulong size)

{
  uint in_a2;
  
  if (0x7eff0 < size) {
    size = 0x7eff0;
  }
  BeginTransfertoSPU((uint)addr,size,in_a2);
  if (SPUCallbackFunc == 0) {
    DAT_8002ad78 = 0;
  }
  return size;
}

// cc: unknown
long SpuReadDecodedData(SpuDecodedData *d_data,long flag)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  
  if (flag == 5) {
    bVar1 = S_RDD_OBJ_40(d_data,0,0x20);
    return CONCAT31(extraout_var_00,bVar1);
  }
  if (flag != 6) {
    bVar1 = S_RDD_OBJ_3C(d_data,0);
    return CONCAT31(extraout_var,bVar1);
  }
  bVar1 = S_RDD_OBJ_40((SpuDecodedData *)d_data->voice1,0x100,0x20);
  return CONCAT31(extraout_var_01,bVar1);
}

// cc: unknown
void SpuSetCommonAttr(SpuCommonAttr *attr)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  
  uVar3 = 0;
  uVar5 = attr->mask;
  bVar1 = uVar5 == 0;
  uVar4 = 0;
  if (bVar1) {
LAB_8001b0c4:
    switch((attr->mvolmode).left) {
    default:
switchD_8001b0e8_caseD_0:
      uVar3 = (attr->mvol).left;
      uVar2 = 0;
      break;
    case 1:
      uVar2 = 0x8000;
      break;
    case 2:
      uVar2 = 0x9000;
      break;
    case 3:
      uVar2 = 0xa000;
      break;
    case 4:
      uVar2 = 0xb000;
      break;
    case 5:
      uVar2 = 0xc000;
      break;
    case 6:
      uVar2 = 0xd000;
      break;
    case 7:
      uVar2 = 0xe000;
    }
    if (uVar2 != 0) {
      uVar3 = (attr->mvol).left;
      if ((short)uVar3 < 0x80) {
        if ((short)uVar3 < 0) {
          uVar3 = 0;
        }
      }
      else {
        uVar3 = 0x7f;
      }
    }
    *(ushort *)(SPUIOPortAddr + 0x180) = uVar3 & 0x7fff | uVar2;
  }
  else if ((uVar5 & 1) != 0) {
    if ((uVar5 & 4) != 0) goto LAB_8001b0c4;
    goto switchD_8001b0e8_caseD_0;
  }
  if (bVar1) {
LAB_8001b18c:
    switch((attr->mvolmode).right) {
    default:
      goto switchD_8001b1b0_caseD_0;
    case 1:
      uVar3 = 0x8000;
      break;
    case 2:
      uVar3 = 0x9000;
      break;
    case 3:
      uVar3 = 0xa000;
      break;
    case 4:
      uVar3 = 0xb000;
      break;
    case 5:
      uVar3 = 0xc000;
      break;
    case 6:
      uVar3 = 0xd000;
      break;
    case 7:
      uVar3 = 0xe000;
    }
  }
  else {
    if ((uVar5 & 2) == 0) goto LAB_8001b23c;
    if ((uVar5 & 8) != 0) goto LAB_8001b18c;
switchD_8001b1b0_caseD_0:
    uVar4 = (attr->mvol).right;
    uVar3 = 0;
  }
  if (uVar3 != 0) {
    uVar4 = (attr->mvol).right;
    if ((short)uVar4 < 0x80) {
      if ((short)uVar4 < 0) {
        uVar4 = 0;
      }
    }
    else {
      uVar4 = 0x7f;
    }
  }
  *(ushort *)(SPUIOPortAddr + 0x182) = uVar4 & 0x7fff | uVar3;
LAB_8001b23c:
  if ((bVar1) || ((uVar5 & 0x40) != 0)) {
    *(short *)(SPUIOPortAddr + 0x1b0) = (attr->cd).volume.left;
  }
  if ((bVar1) || ((uVar5 & 0x80) != 0)) {
    *(short *)(SPUIOPortAddr + 0x1b2) = (attr->cd).volume.right;
  }
  if ((bVar1) || ((uVar5 & 0x400) != 0)) {
    *(short *)(SPUIOPortAddr + 0x1b4) = (attr->ext).volume.left;
  }
  if ((bVar1) || ((uVar5 & 0x800) != 0)) {
    *(short *)(SPUIOPortAddr + 0x1b6) = (attr->ext).volume.right;
  }
  if ((bVar1) || ((uVar5 & 0x100) != 0)) {
    if ((attr->cd).reverb == 0) {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) & 0xfffb;
    }
    else {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) | 4;
    }
    *(ushort *)(SPUIOPortAddr + 0x1aa) = uVar3;
  }
  if ((bVar1) || ((uVar5 & 0x200) != 0)) {
    if ((attr->cd).mix == 0) {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) & 0xfffe;
    }
    else {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) | 1;
    }
    *(ushort *)(SPUIOPortAddr + 0x1aa) = uVar3;
  }
  if ((bVar1) || ((uVar5 & 0x1000) != 0)) {
    if ((attr->ext).reverb == 0) {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) & 0xfff7;
    }
    else {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) | 8;
    }
    *(ushort *)(SPUIOPortAddr + 0x1aa) = uVar3;
  }
  if ((bVar1) || ((uVar5 & 0x2000) != 0)) {
    if ((attr->ext).mix == 0) {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) & 0xfffd;
    }
    else {
      uVar3 = *(ushort *)(SPUIOPortAddr + 0x1aa) | 2;
    }
    *(ushort *)(SPUIOPortAddr + 0x1aa) = uVar3;
  }
  return;
}

// cc: unknown
long SpuSetNoiseClock(long n_clock)

{
  uint uVar1;
  
  if (n_clock < 0) {
    uVar1 = S_SNC_OBJ_24(n_clock,0);
    return uVar1;
  }
  if (0x3f < n_clock) {
    n_clock = 0x3f;
  }
  *(ushort *)(SPUIOPortAddr + 0x1aa) =
       *(ushort *)(SPUIOPortAddr + 0x1aa) & 0xc0ff | (ushort)((n_clock & 0x3fU) << 8);
  return n_clock;
}

// cc: unknown
ulong SpuSetNoiseVoice(long on_off,ulong voice_bit)

{
  uint uVar1;
  
  uVar1 = FUN_80019b80(on_off,voice_bit,0xca,0xcb);
  return uVar1;
}

// cc: unknown
ulong SpuSetPitchLFOVoice(long on_off,ulong voice_bit)

{
  uint uVar1;
  
  uVar1 = FUN_80019b80(on_off,voice_bit,200,0xc9);
  return uVar1;
}

// cc: unknown
long SpuSetReverb(long on_off)

{
  long lVar1;
  int iVar2;
  
  if (on_off == 0) {
    DAT_8002a8e4 = 0;
    lVar1 = S_SR_OBJ_B0();
    return lVar1;
  }
  if (on_off != 1) {
    lVar1 = S_SR_OBJ_B4();
    return lVar1;
  }
  if ((DAT_8002a8e8 != 1) && (iVar2 = FUN_80019f88(DAT_8002a8ec), iVar2 != 0)) {
    DAT_8002a8e4 = 0;
    lVar1 = S_SR_OBJ_B0();
    return lVar1;
  }
  DAT_8002a8e4 = on_off;
  *(ushort *)(SPUIOPortAddr + 0x1aa) = *(ushort *)(SPUIOPortAddr + 0x1aa) | 0x80;
  return DAT_8002a8e4;
}

// cc: unknown
long SpuSetReverbDepth(SpuReverbAttr *attr)

{
  uint uVar1;
  
  uVar1 = attr->mask;
  if ((uVar1 == 0) || ((uVar1 & 2) != 0)) {
    *(short *)(SPUIOPortAddr + 0x184) = (attr->depth).left;
    DAT_8002a8f8 = (attr->depth).left;
  }
  if ((uVar1 == 0) || ((uVar1 & 4) != 0)) {
    *(short *)(SPUIOPortAddr + 0x186) = (attr->depth).right;
    DAT_8002a8fa = (attr->depth).right;
  }
  return 0;
}

// cc: unknown
long SpuSetReverbModeParam(SpuReverbAttr *attr)

{
  undefined1 uVar1;
  int iVar2;
  long lVar3;
  undefined *puVar4;
  undefined1 in_a1;
  undefined1 in_a2;
  undefined1 *puVar5;
  undefined1 in_a3;
  undefined4 unaff_s0;
  undefined4 unaff_s1;
  undefined4 unaff_s2;
  undefined4 unaff_s3;
  uint uVar6;
  undefined4 unaff_s4;
  undefined4 unaff_s5;
  undefined4 unaff_s6;
  undefined4 unaff_s7;
  undefined4 unaff_s8;
  undefined4 unaff_retaddr;
  undefined4 uVar7;
  undefined2 in_stack_ffffff84;
  undefined2 in_stack_ffffff86;
  undefined1 in_stack_ffffff88;
  undefined1 in_stack_ffffff8c;
  undefined1 in_stack_ffffff90;
  undefined1 in_stack_ffffff94;
  undefined2 in_stack_ffffff98;
  undefined2 in_stack_ffffff9a;
  undefined2 in_stack_ffffff9c;
  undefined2 in_stack_ffffff9e;
  undefined2 in_stack_ffffffa4;
  undefined2 in_stack_ffffffa6;
  undefined2 in_stack_ffffffb8;
  undefined2 in_stack_ffffffbc;
  undefined2 in_stack_ffffffbe;
  
  uVar6 = attr->mask;
  uVar7 = 0;
  if ((uVar6 == 0) || ((uVar6 & 1) != 0)) {
    uVar6 = attr->mode;
    if ((uVar6 & 0x100) != 0) {
      uVar6 = uVar6 & 0xfffffeff;
    }
    if (uVar6 < 10) {
      attr = (SpuReverbAttr *)(&DAT_8002adac)[uVar6];
      iVar2 = FUN_80019f88((int)attr);
      if (iVar2 == 0) {
        puVar5 = &stack0xffffff80;
        iVar2 = 0x43;
        DAT_8002a8ec = (&DAT_8002adac)[uVar6];
        puVar4 = &DAT_8002adfc + uVar6 * 0x44;
        do {
          uVar1 = *puVar4;
          puVar4 = puVar4 + 1;
          iVar2 = iVar2 + -1;
          *puVar5 = uVar1;
          puVar5 = puVar5 + 1;
        } while (iVar2 != -1);
        DAT_8002a8f4 = uVar6;
        if (uVar6 != 7) {
          if (uVar6 != 8) {
            lVar3 = S_SRMP_OBJ_170();
            return lVar3;
          }
          DAT_8002a900 = 0;
          DAT_8002a8fc = 0x7f;
          lVar3 = S_SRMP_OBJ_180((char)DAT_8002a8ec,0xff,(char)puVar5,0xff,uVar7,in_stack_ffffff84,
                                 in_stack_ffffff88,in_stack_ffffff8c,in_stack_ffffff90,
                                 in_stack_ffffff94,in_stack_ffffff86,in_stack_ffffff98,
                                 in_stack_ffffff9a,in_stack_ffffff9c,in_stack_ffffff9e,
                                 in_stack_ffffffa4,in_stack_ffffffa6,in_stack_ffffffb8,
                                 in_stack_ffffffbc,in_stack_ffffffbe);
          return lVar3;
        }
        DAT_8002a900 = 0x7f;
        DAT_8002a8fc = 0x7f;
        lVar3 = S_SRMP_OBJ_180((char)DAT_8002a8ec,0xff,(char)puVar5,0xff,uVar7,in_stack_ffffff84,
                               in_stack_ffffff88,in_stack_ffffff8c,in_stack_ffffff90,
                               in_stack_ffffff94,in_stack_ffffff86,in_stack_ffffff98,
                               in_stack_ffffff9a,in_stack_ffffff9c,in_stack_ffffff9e,
                               in_stack_ffffffa4,in_stack_ffffffa6,in_stack_ffffffb8,
                               in_stack_ffffffbc,in_stack_ffffffbe);
        return lVar3;
      }
    }
    lVar3 = S_SRMP_OBJ_4DC((char)attr,in_a1,in_a2,in_a3,(char)uVar7,(char)in_stack_ffffff84,
                           in_stack_ffffff88,in_stack_ffffff8c,in_stack_ffffff90,in_stack_ffffff94,
                           unaff_s0,unaff_s1,unaff_s2,unaff_s3,unaff_s4,unaff_s5,unaff_s6,unaff_s7,
                           unaff_s8,unaff_retaddr);
    return lVar3;
  }
  if ((uVar6 & 8) != 0) {
    if (((int)DAT_8002a8f4 < 9) && (6 < (int)DAT_8002a8f4)) {
      puVar5 = &stack0xffffff80;
      iVar2 = 0x43;
      puVar4 = &DAT_8002adfc + DAT_8002a8f4 * 0x44;
      do {
        uVar1 = *puVar4;
        puVar4 = puVar4 + 1;
        iVar2 = iVar2 + -1;
        *puVar5 = uVar1;
        puVar5 = puVar5 + 1;
      } while (iVar2 != -1);
      DAT_8002a8fc = attr->delay;
      lVar3 = S_SRMP_OBJ_2AC();
      return lVar3;
    }
    DAT_8002a8fc = 0;
  }
  if ((uVar6 & 0x10) != 0) {
    if (((int)DAT_8002a8f4 < 9) && (6 < (int)DAT_8002a8f4)) {
      puVar5 = &stack0xffffff80;
      iVar2 = 0x43;
      puVar4 = &DAT_8002adfc + DAT_8002a8f4 * 0x44;
      do {
        uVar1 = *puVar4;
        puVar4 = puVar4 + 1;
        iVar2 = iVar2 + -1;
        *puVar5 = uVar1;
        puVar5 = puVar5 + 1;
      } while (iVar2 != -1);
      lVar3 = S_SRMP_OBJ_340();
      return lVar3;
    }
    DAT_8002a900 = 0;
  }
  if ((uVar6 & 2) != 0) {
    *(short *)(SPUIOPortAddr + 0x184) = (attr->depth).left;
    DAT_8002a8f8 = (attr->depth).left;
  }
  if ((uVar6 & 4) != 0) {
    *(short *)(SPUIOPortAddr + 0x186) = (attr->depth).right;
    DAT_8002a8fa = (attr->depth).right;
    lVar3 = S_SRMP_OBJ_45C((char)attr,in_a1,in_a2,in_a3,0,(char)in_stack_ffffff84,in_stack_ffffff88,
                           in_stack_ffffff8c,in_stack_ffffff90,in_stack_ffffff94,0);
    return lVar3;
  }
  return 0;
}

// cc: unknown
ulong SpuSetReverbVoice(long on_off,ulong voice_bit)

{
  uint uVar1;
  
  uVar1 = FUN_80019b80(on_off,voice_bit,0xcc,0xcd);
  return uVar1;
}

// cc: unknown
SpuTransferCallbackProc SpuSetTransferCallback(SpuTransferCallbackProc func)

{
  SpuTransferCallbackProc pSVar1;
  
  pSVar1 = SPUCallbackFunc;
  if (func != SPUCallbackFunc) {
    SPUCallbackFunc = func;
  }
  return pSVar1;
}

// cc: unknown
long SpuSetTransferMode(long mode)

{
  long lVar1;
  
  if ((mode != 0) && (mode == 1)) {
    lVar1 = S_STM_OBJ_1C(1);
    return lVar1;
  }
  DAT_8002a8e0 = mode;
  DAT_8002ad60 = 0;
  return 0;
}

// cc: unknown
void SpuTransferCallbackFunc(void)

{
  // Removes all CD transfer mode encoded instructions
  SuzukiInstrHalf = SuzukiInstrHalf & ~(SPUReading|SPUWriting|SPUTransfering);
  return;
}

// cc: unknown
ulong SpuWrite(uchar *addr,ulong size)

{
  uint in_a2;
  
  if (0x7eff0 < size) {
    size = 0x7eff0;
  }
  FUN_800190d4((undefined2 *)addr,size,in_a2);
  if (SPUCallbackFunc == 0) {
    DAT_8002ad78 = 0;
  }
  return size;
}

// cc: unknown
bool SsGetMute(uint param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = begin_open_VFX(param_1);
  return CONCAT31(extraout_var,bVar1) != 0;
}

// cc: unknown
void SsUtReverb(int VoiceResetFlag)

{
  undefined2 *puVar1;
  int iVar2;
  
  ResetCallback();
  HardResetSPU(VoiceResetFlag);
  if (VoiceResetFlag == 0) {
    iVar2 = 0x17;
    puVar1 = &DAT_8002a93a;
    do {
      *puVar1 = 0xc000;
      iVar2 = iVar2 + -1;
      puVar1 = puVar1 + -1;
    } while (-1 < iVar2);
  }
  Initialise_SPU_Event();
  DAT_8002a8e4 = 0;
  DAT_8002a8e8 = 0;
  DAT_8002a8f4 = 0;
  DAT_8002a8f8 = 0;
  DAT_8002a8fa = 0;
  DAT_8002a8fc = 0;
  DAT_8002a900 = 0;
  DAT_8002a8ec = DAT_8002adac;
  SetVoiceVolumeLeftRight(0xd1,DAT_8002adac,0);
  MaxAllocCount = 0;
  DAT_8002ada4 = 0;
  SPUMemManageTableTop = 0;
  DAT_8002a8e0 = 0;
  DAT_8002ad60 = 0;
  DAT_8002a8dc = 0;
  DAT_8002a908 = 0;
  DAT_8002a904 = 0;
  DAT_8002ad3c = 0;
  return;
}

// cc: unknown
void SsUtReverbOff(void)

{
  SsUtReverb(0);
  return;
}

// cc: unknown
void SsUtReverbOn(void)

{
  SsUtReverb(1);
  return;
}

// cc: unknown
bool StartRCnt(uint param_1)

{
  *(uint *)(PTR_I_STAT_80031c98 + 4) =
       *(uint *)(PTR_I_STAT_80031c98 + 4) | *(uint *)(&DAT_80031ca0 + (param_1 & 0xffff) * 4);
  return (param_1 & 0xffff) < 3;
}

// cc: unknown
int StopCallback(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_InterruptCallbackArray_80031784 + 0x10))();
  return iVar1;
}

// cc: unknown
void StopPAD(void)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
undefined4 StopRCnt(uint param_1)

{
  *(uint *)(PTR_I_STAT_80031c98 + 4) =
       ~*(uint *)(&DAT_80031ca0 + (param_1 & 0xffff) * 4) & *(uint *)(PTR_I_STAT_80031c98 + 4);
  return 1;
}

// cc: unknown
int StoreImage(RECT *rect,u_long *p)

{
  int iVar1;
  
  checkRECT(s_StoreImage_80010804,rect);
  iVar1 = (**(code **)(PTR_PTR_8003288c + 8))(*(undefined4 *)(PTR_PTR_8003288c + 0x1c),rect,8,p);
  return iVar1;
}

// cc: unknown
void TermPrim(void *p)

{
  *(uint *)p = *(uint *)p | 0xffffff;
  return;
}

// cc: unknown
void TestEvent(ulong Event)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
int VSync(int mode)

{
  uint result;
  int iVar1;
  uint uVar2;
  
  result = *(int *)PTR_TMR_HRETRACE_VAL_800306f0 - DAT_800306f4;
  if (mode < 0) {
    iVar1 = VSYNC_OBJ_130();
    return iVar1;
  }
  if (mode != 1) {
    if (0 < mode) {
      iVar1 = VSYNC_OBJ_84(mode);
      return iVar1;
    }
    iVar1 = 0;
    if (0 < mode) {
      iVar1 = mode + -1;
    }
    v_wait(DAT_800306f8,iVar1);
    uVar2 = *(uint *)PTR_GPU_REG1_800306ec;
    v_wait(DAT_800317b8 + 1,1);
    if (((uVar2 & 0x80000) != 0) && (-1 < (int)(uVar2 ^ *(uint *)PTR_GPU_REG1_800306ec))) {
      do {
      } while (((uVar2 ^ *(uint *)PTR_GPU_REG1_800306ec) & 0x80000000) == 0);
    }
    DAT_800306f8 = DAT_800317b8;
    DAT_800306f4 = *(int *)PTR_TMR_HRETRACE_VAL_800306f0;
  }
  return result & 0xffff;
}

// cc: unknown
int VSyncCallback(f *f)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_InterruptCallbackArray_80031784 + 0x14))(0,f);
  return iVar1;
}

// cc: unknown
int VSyncCallbacks(int ch,f *f)

{
  int iVar1;
  
  iVar1 = (**(code **)(PTR_InterruptCallbackArray_80031784 + 0x14))();
  return iVar1;
}

// cc: unknown
void WaitEvent(ulong Event)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
void _96_remove(void)

{
  (*(code *)&LAB_000000a0)();
  return;
}

// cc: unknown
void _SpuDataCallback(void)

{
  DMACallback();
  return;
}
