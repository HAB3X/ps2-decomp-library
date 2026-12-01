/* misc: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void * bcopy(uchar *param_1,uchar *param_2,int param_3)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(code *)&LAB_000000a0)();
  return pvVar1;
}

// cc: unknown
void * bzero(uchar *param_1,int param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(code *)&LAB_000000a0)();
  return pvVar1;
}

// cc: unknown
int close(int __fd)

{
  int iVar1;
  
  iVar1 = (*(code *)&SUB_000000b0)();
  return iVar1;
}

// cc: unknown
__off_t lseek(int __fd,__off_t __offset,int __whence)

{
  __off_t _Var1;
  
  _Var1 = (*(code *)&SUB_000000b0)();
  return _Var1;
}

// cc: unknown
void * memchr(uchar *param_1,uchar param_2,int param_3)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(code *)&LAB_000000a0)();
  return pvVar1;
}

// cc: unknown
void * memcpy(uchar *param_1,uchar *param_2,int param_3)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(code *)&LAB_000000a0)();
  return pvVar1;
}

// cc: unknown
void * memmove(uchar *param_1,uchar *param_2,int param_3)

{
  bool bVar1;
  uchar uVar2;
  void *pvVar3;
  uchar *puVar4;
  int iVar5;
  uchar *puVar6;
  
  if (param_1 < param_2) {
    for (; 0 < param_3; param_3 = param_3 + -1) {
      uVar2 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar2;
      param_1 = param_1 + 1;
    }
  }
  else {
    iVar5 = param_3 + -1;
    if (0 < param_3) {
      puVar6 = param_1 + iVar5;
      puVar4 = param_2 + iVar5;
      do {
        uVar2 = *puVar4;
        puVar4 = puVar4 + -1;
        *puVar6 = uVar2;
        bVar1 = 0 < iVar5;
        puVar6 = puVar6 + -1;
        iVar5 = iVar5 + -1;
      } while (bVar1);
      pvVar3 = (void *)MEMMOVE_OBJ_64(param_1);
      return pvVar3;
    }
  }
  return param_1;
}

// cc: unknown
void * memset(uchar *param_1,uchar param_2,int param_3)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(code *)&LAB_000000a0)();
  return pvVar1;
}

// cc: unknown
int open(char *__file,int __oflag,...)

{
  int iVar1;
  
  iVar1 = (*(code *)&SUB_000000b0)();
  return iVar1;
}

// cc: unknown
int printf(char *fmt,...)

{
  int iVar1;
  
  iVar1 = (*(code *)&LAB_000000a0)();
  return iVar1;
}

// cc: unknown
void puts(char *param_1)

{
  (*(code *)&SUB_000000b0)();
  return;
}

// cc: unknown
int rand(void)

{
  int iVar1;
  
  iVar1 = (*(code *)&LAB_000000a0)();
  return iVar1;
}

// cc: unknown
ssize_t read(int __fd,void *__buf,size_t __nbytes)

{
  ssize_t sVar1;
  
  sVar1 = (*(code *)&SUB_000000b0)();
  return sVar1;
}

// cc: unknown
int setjmp(__jmp_buf_tag *__env)

{
  int iVar1;
  
  iVar1 = (*(code *)&LAB_000000a0)();
  return iVar1;
}

// cc: unknown
int sprintf(char *buffer,char *fmt,...)

{
  uint *puVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  void *pvVar6;
  int *piVar7;
  undefined1 uVar8;
  char *pcVar9;
  int *piVar10;
  byte *pbVar11;
  uchar *puVar12;
  byte bVar13;
  uint uVar14;
  undefined1 uVar15;
  uint in_a2;
  int iVar16;
  undefined1 uVar17;
  char *in_a3;
  undefined4 unaff_s0;
  uint uVar18;
  undefined4 unaff_s1;
  byte *pbVar19;
  undefined4 unaff_s2;
  int iVar20;
  undefined4 unaff_s3;
  undefined4 unaff_s4;
  undefined4 unaff_s5;
  undefined4 unaff_s6;
  undefined4 unaff_retaddr;
  uint local_res8;
  char *local_resc;
  undefined1 in_stack_fffffdc8;
  undefined1 in_stack_fffffdcc;
  undefined1 in_stack_fffffdd0;
  undefined1 in_stack_fffffdd4;
  undefined1 in_stack_fffffdd8;
  undefined1 in_stack_fffffddc;
  byte bStack_39;
  byte bVar21;
  undefined2 uVar22;
  uint *puVar23;
  
  iVar20 = 0;
  bVar13 = *fmt;
  puVar1 = &local_res8;
  local_res8 = in_a2;
  local_resc = in_a3;
  while (uVar14 = (uint)bVar13, uVar14 != 0) {
    uVar17 = SUB41(in_a3,0);
    if (uVar14 != 0x25) {
SPRINTF_OBJ_764:
      buffer[iVar20] = (char)uVar14;
      iVar20 = iVar20 + 1;
      puVar23 = puVar1;
      goto code_r0x80022b40;
    }
    uVar15 = 0x23;
    uVar3 = DAT_80031cb0;
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            while( true ) {
              pcVar2 = fmt + 1;
              uVar14 = (uint)(byte)fmt[1];
              if (uVar14 != 0x2d) break;
              uVar3 = uVar3 | 1;
              fmt = pcVar2;
            }
            if (uVar14 != 0x2b) break;
            uVar3 = uVar3 | 2;
            fmt = pcVar2;
          }
          if (uVar14 != 0x20) break;
          uVar3 = CONCAT22((short)(uVar3 >> 0x10),CONCAT11(fmt[1],(byte)uVar3));
          fmt = pcVar2;
        }
        if (uVar14 != 0x23) break;
        uVar3 = uVar3 | 4;
        fmt = pcVar2;
      }
      if (uVar14 != 0x30) break;
      uVar3 = uVar3 | 8;
      fmt = pcVar2;
    }
    iVar4 = DAT_80031cb4;
    if (uVar14 == 0x2a) {
      iVar20 = SPRINTF_OBJ_1C0((int)fmt,(uint)(byte)fmt[2],0x23,uVar17,in_stack_fffffdc8,
                               in_stack_fffffdcc,in_stack_fffffdd0,in_stack_fffffdd4,
                               in_stack_fffffdd8,in_stack_fffffddc,DAT_80031cb8,puVar1 + 1,fmt + 2);
      return iVar20;
    }
    while (uVar14 - 0x30 < 10) {
      iVar4 = iVar4 * 10 + -0x30 + uVar14;
      uVar14 = (uint)(byte)pcVar2[1];
      pcVar2 = pcVar2 + 1;
    }
    pcVar9 = fmt;
    fmt = pcVar2;
    iVar5 = DAT_80031cb8;
    if (uVar14 == 0x2e) {
      uVar14 = (uint)(byte)pcVar2[1];
      pcVar9 = pcVar2;
      if (uVar14 == 0x2a) {
        iVar20 = SPRINTF_OBJ_260((int)pcVar2,(uint)(byte)pcVar2[2],0x23,uVar17,in_stack_fffffdc8,
                                 in_stack_fffffdcc,in_stack_fffffdd0,in_stack_fffffdd4,
                                 in_stack_fffffdd8,in_stack_fffffddc,uVar3,*puVar1);
        return iVar20;
      }
      while (fmt = pcVar9 + 1, uVar14 - 0x30 < 10) {
        iVar5 = iVar5 * 10 + -0x30 + uVar14;
        uVar14 = (uint)(byte)pcVar9[2];
        pcVar9 = fmt;
      }
      pcVar9 = pcVar2;
      if (-1 < iVar5) {
        uVar3 = uVar3 | 0x10;
      }
    }
    pbVar19 = &stack0xffffffc8;
    if ((uVar3 & 1) != 0) {
      uVar3 = uVar3 & 0xfffffff7;
    }
    bVar13 = (byte)uVar14;
    uVar8 = SUB41(pcVar9,0);
    bVar21 = (byte)uVar3;
    uVar22 = (undefined2)(uVar3 >> 0x10);
    switch(uVar14) {
    case 0x4c:
      iVar20 = SPRINTF_OBJ_2A4((int)pcVar9,(uint)(byte)fmt[1]);
      return iVar20;
    default:
      if (uVar14 == 0x25) goto SPRINTF_OBJ_764;
      goto SPRINTF_OBJ_824;
    case 99:
      iVar20 = SPRINTF_OBJ_770(uVar8,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                               in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                               in_stack_fffffddc,uVar3,iVar4);
      return iVar20;
    case 100:
    case 0x69:
      piVar10 = (int *)*puVar1;
      if ((uVar3 & 0x20) != 0) {
        piVar10 = (int *)(int)(short)piVar10;
      }
      if ((int)piVar10 < 0) {
        iVar20 = SPRINTF_OBJ_388((int *)-(int)piVar10,bVar13,0x23,uVar17,in_stack_fffffdc8,
                                 in_stack_fffffdcc,in_stack_fffffdd0,in_stack_fffffdd4,
                                 in_stack_fffffdd8,in_stack_fffffddc,
                                 CONCAT22(uVar22,CONCAT11(0x2d,bVar21)),iVar4,iVar5);
        return iVar20;
      }
      if ((uVar3 & 2) != 0) {
        iVar20 = SPRINTF_OBJ_388(piVar10,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                                 in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                                 in_stack_fffffddc,CONCAT22(uVar22,CONCAT11(0x2b,bVar21)),iVar4,
                                 iVar5);
        return iVar20;
      }
      goto code_r0x800226c4;
    case 0x68:
      iVar20 = SPRINTF_OBJ_2EC((int)pcVar9,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                               in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                               in_stack_fffffddc,uVar3,fmt);
      return iVar20;
    case 0x6c:
      iVar20 = SPRINTF_OBJ_2EC((int)pcVar9,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                               in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                               in_stack_fffffddc,uVar3,fmt);
      return iVar20;
    case 0x6e:
      if ((uVar3 & 0x20) != 0) {
        *(short *)*puVar1 = (short)iVar20;
        iVar20 = SPRINTF_OBJ_804(uVar8,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                                 in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                                 in_stack_fffffddc,uVar3,iVar4,iVar5,unaff_s0,unaff_s1,unaff_s2,
                                 unaff_s3,unaff_s4,unaff_s5,unaff_s6,unaff_retaddr,fmt);
        return iVar20;
      }
      *(int *)*puVar1 = iVar20;
      iVar20 = SPRINTF_OBJ_804(uVar8,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                               in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                               in_stack_fffffddc,uVar3,iVar4,iVar5,unaff_s0,unaff_s1,unaff_s2,
                               unaff_s3,unaff_s4,unaff_s5,unaff_s6,unaff_retaddr,fmt);
      return iVar20;
    case 0x6f:
      puVar23 = puVar1 + 1;
      uVar14 = *puVar1;
      if ((uVar3 & 0x20) != 0) {
        uVar14 = uVar14 & 0xffff;
      }
      if ((uVar3 & 0x10) == 0) {
        if ((uVar3 & 8) != 0) {
          iVar5 = iVar4;
        }
        if (iVar5 < 1) {
          iVar5 = 1;
        }
      }
      uVar18 = 0;
      for (; uVar14 != 0; uVar14 = uVar14 >> 3) {
        pbVar19 = pbVar19 + -1;
        *pbVar19 = ((byte)uVar14 & 7) + 0x30;
        uVar18 = uVar18 + 1;
      }
      if ((((uVar3 & 4) != 0) && (uVar18 != 0)) && (*pbVar19 != 0x30)) {
        pbVar19 = pbVar19 + -1;
        *pbVar19 = 0x30;
        uVar18 = uVar18 + 1;
      }
      if ((int)uVar18 < iVar5) {
        do {
          pbVar19 = pbVar19 + -1;
          *pbVar19 = 0x30;
          uVar18 = uVar18 + 1;
        } while ((int)uVar18 < iVar5);
        iVar20 = SPRINTF_OBJ_770(0,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                                 in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                                 in_stack_fffffddc,uVar3,iVar4);
        return iVar20;
      }
      break;
    case 0x70:
      iVar5 = 8;
      uVar3 = uVar3 | 0x50;
    case 0x58:
      iVar20 = SPRINTF_OBJ_590(pcVar9,uVar14,0x23,s_0123456789ABCDEF_8001047c,in_stack_fffffdc8,
                               in_stack_fffffdcc,in_stack_fffffdd0,in_stack_fffffdd4,
                               in_stack_fffffdd8,in_stack_fffffddc,uVar3,iVar4,iVar5,puVar1);
      return iVar20;
    case 0x73:
      puVar23 = puVar1 + 1;
      pbVar19 = (byte *)*puVar1;
      if ((uVar3 & 4) == 0) {
        if ((uVar3 & 0x10) == 0) {
          strlen((char *)pbVar19);
          iVar20 = SPRINTF_OBJ_770((char)pbVar19,(char)uVar14,uVar15,uVar17,in_stack_fffffdc8,
                                   in_stack_fffffdcc,in_stack_fffffdd0,in_stack_fffffdd4,
                                   in_stack_fffffdd8,in_stack_fffffddc,uVar3,iVar4);
          return iVar20;
        }
        uVar17 = 0;
        pbVar11 = pbVar19;
        pvVar6 = memchr(pbVar19,'\0',iVar5);
        uVar18 = (int)pvVar6 - (int)pbVar19;
        if (pvVar6 == (void *)0x0) {
          iVar20 = SPRINTF_OBJ_770((char)pbVar11,uVar17,(char)iVar5,(char)in_a3,in_stack_fffffdc8,
                                   in_stack_fffffdcc,in_stack_fffffdd0,in_stack_fffffdd4,
                                   in_stack_fffffdd8,in_stack_fffffddc,uVar3,iVar4);
          return iVar20;
        }
      }
      else {
        uVar18 = (uint)*pbVar19;
        pbVar19 = pbVar19 + 1;
        if (((uVar3 & 0x10) != 0) && (iVar5 < (int)uVar18)) {
          iVar20 = SPRINTF_OBJ_770(uVar8,bVar13,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                                   in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                                   in_stack_fffffddc,uVar3,iVar4);
          return iVar20;
        }
      }
      break;
    case 0x75:
      piVar10 = (int *)*puVar1;
      uVar18 = uVar3 & 0x20;
      uVar3 = CONCAT22(uVar22,(ushort)bVar21);
      if (uVar18 != 0) {
        piVar10 = (int *)((uint)piVar10 & 0xffff);
      }
code_r0x800226c4:
      puVar23 = puVar1 + 1;
      bVar13 = (byte)(uVar3 >> 8);
      if ((uVar3 & 0x10) == 0) {
        if (((uVar3 & 8) != 0) && (iVar5 = iVar4, bVar13 != 0)) {
          iVar5 = iVar4 + -1;
        }
        if (iVar5 < 1) {
          iVar5 = 1;
        }
      }
      uVar18 = 0;
      if (piVar10 != (int *)0x0) {
        uVar14 = 0xcccccccd;
        do {
          pbVar19 = pbVar19 + -1;
          uVar18 = uVar18 + 1;
          piVar7 = (int *)((uint)piVar10 / 10);
          *pbVar19 = (char)piVar10 + (char)piVar7 * -10 + 0x30;
          piVar10 = piVar7;
        } while (piVar7 != (int *)0x0);
      }
      for (; (int)uVar18 < iVar5; uVar18 = uVar18 + 1) {
        pbVar19 = pbVar19 + -1;
        *pbVar19 = 0x30;
      }
      if (bVar13 != 0) {
        pbVar19[-1] = bVar13;
        iVar20 = SPRINTF_OBJ_770(0,(char)uVar14,0x23,uVar17,in_stack_fffffdc8,in_stack_fffffdcc,
                                 in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                                 in_stack_fffffddc,uVar3,iVar4);
        return iVar20;
      }
      break;
    case 0x78:
      in_a3 = s_0123456789abcdef_80010490;
      puVar23 = puVar1 + 1;
      uVar14 = *puVar1;
      if ((uVar3 & 0x20) != 0) {
        uVar14 = uVar14 & 0xffff;
      }
      if ((uVar3 & 0x10) == 0) {
        iVar16 = 0x23;
        if (((uVar3 & 8) != 0) && (iVar16 = iVar4, iVar5 = iVar4, (uVar3 & 4) != 0)) {
          iVar5 = iVar4 + -2;
        }
        uVar15 = (undefined1)iVar16;
        if (iVar5 < 1) {
          iVar5 = 1;
        }
      }
      uVar18 = 0;
      for (; uVar14 != 0; uVar14 = uVar14 >> 4) {
        pbVar19 = pbVar19 + -1;
        uVar18 = uVar18 + 1;
        *pbVar19 = s_0123456789abcdef_80010490[uVar14 & 0xf];
      }
      for (; (int)uVar18 < iVar5; uVar18 = uVar18 + 1) {
        pbVar19 = pbVar19 + -1;
        *pbVar19 = 0x30;
      }
      if ((uVar3 & 4) != 0) {
        pbVar19[-1] = bVar13;
        pbVar19[-2] = 0x30;
        iVar20 = SPRINTF_OBJ_770(0,bVar13,uVar15,0x90,in_stack_fffffdc8,in_stack_fffffdcc,
                                 in_stack_fffffdd0,in_stack_fffffdd4,in_stack_fffffdd8,
                                 in_stack_fffffddc,uVar3,iVar4);
        return iVar20;
      }
    }
    puVar12 = (uchar *)(buffer + iVar20);
    if (((int)uVar18 < iVar4) && ((uVar3 & 1) == 0)) {
      pcVar2 = buffer + iVar20;
      do {
        *pcVar2 = ' ';
        pcVar2 = pcVar2 + 1;
        iVar4 = iVar4 + -1;
        iVar20 = iVar20 + 1;
      } while ((int)uVar18 < iVar4);
      puVar12 = (uchar *)(buffer + iVar20);
    }
    memmove(puVar12,pbVar19,uVar18);
    iVar20 = iVar20 + uVar18;
    if ((int)uVar18 < iVar4) {
      pcVar2 = buffer + iVar20;
      do {
        *pcVar2 = ' ';
        pcVar2 = pcVar2 + 1;
        uVar18 = uVar18 + 1;
        iVar20 = iVar20 + 1;
      } while ((int)uVar18 < iVar4);
    }
code_r0x80022b40:
    bVar13 = fmt[1];
    puVar1 = puVar23;
    fmt = fmt + 1;
  }
SPRINTF_OBJ_824:
  buffer[iVar20] = '\0';
  return iVar20;
}

// cc: unknown
void srand(uint param_1)

{
  (*(code *)&LAB_000000a0)();
  return;
}

// cc: unknown
char * strcat(char *param_1,char *param_2)

{
  char *pcVar1;
  
  pcVar1 = (char *)(*(code *)&LAB_000000a0)();
  return pcVar1;
}

// cc: unknown
int strcmp(char *param_1,char *param_2)

{
  int iVar1;
  
  iVar1 = (*(code *)&LAB_000000a0)();
  return iVar1;
}

// cc: unknown
char * strcpy(char *param_1,char *param_2)

{
  char *pcVar1;
  
  pcVar1 = (char *)(*(code *)&LAB_000000a0)();
  return pcVar1;
}

// cc: unknown
int strlen(char *param_1)

{
  int iVar1;
  
  iVar1 = (*(code *)&LAB_000000a0)();
  return iVar1;
}

// cc: unknown
ssize_t write(int __fd,void *__buf,size_t __n)

{
  ssize_t sVar1;
  
  sVar1 = (*(code *)&SUB_000000b0)();
  return sVar1;
}
