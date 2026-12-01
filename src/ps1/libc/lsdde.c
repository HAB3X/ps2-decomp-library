/* lsdde: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq_2258
int atoi(char *c)
{
  uint uVar1;
  byte bVar2;
  byte *pbVar3;
  byte *pbVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  iVar7 = 1;
  uVar5 = 10;
  iVar6 = 0;
  if (c == (char *)0x0) {
    iVar7 = ATOI_OBJ_11C();
    return iVar7;
  }
  do {
    pbVar3 = (byte *)c;
    c = (char *)(pbVar3 + 1);
  } while (((&Rendering_Unk66841)[*pbVar3] & 8) != 0);
  bVar2 = *pbVar3;
  if (bVar2 == 0x2d) {
    do {
      pbVar3 = pbVar3 + 1;
      iVar7 = -iVar7;
    } while (*pbVar3 == 0x2d);
    bVar2 = *pbVar3;
  }
  pbVar4 = pbVar3;
  if (bVar2 == 0x30) {
    pbVar4 = pbVar3 + 1;
    bVar2 = *pbVar4;
    if (bVar2 == 0x58) {
ATOI_OBJ_D8:
      iVar7 = ATOI_OBJ_EC();
      return iVar7;
    }
    if (bVar2 < 0x59) {
      if (bVar2 != 0x42) {
        iVar7 = ATOI_OBJ_EC();
        return iVar7;
      }
    }
    else if (bVar2 != 0x62) {
      uVar5 = 8;
      if (bVar2 != 0x78) goto code_r0x80050a34;
      goto ATOI_OBJ_D8;
    }
    pbVar4 = pbVar3 + 2;
    uVar5 = 2;
  }
code_r0x80050a34:
  while( true ) {
    bVar2 = *pbVar4;
    pbVar4 = pbVar4 + 1;
    uVar1 = todigit(bVar2);
    if (uVar5 <= uVar1) break;
    iVar6 = iVar6 * uVar5 + uVar1;
  }
  return iVar6 * iVar7;
}

// cc: psyq_2258
long atol(char *c)
{
  int iVar1;
  iVar1 = atoi(c);
  return iVar1;
}
