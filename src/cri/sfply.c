/* sfply: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sfply_ChkCondDfl(void)
{
    if (D_004598E0 == 0x5A5A5A5A) return;
    func_0034DD70(0, 0xFF000201);
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_StatStop(char *p) {
    int v = *(int *)(p + 0x4C);
    int r = *(int *)(p + 0x48);
    switch (v) {
    case 2:
    case 3:
    case 4:
    case 6:
        r = 2;
        break;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_StatPrep(int *a0) {
    int ret = a0[0x12];
    int sel = a0[0x13];
    if (sfply_IsPrepEnd(a0) == 0) {
        return ret;
    }
    sfply_AdjustPrepEnd(a0);
    switch (sel) {
        case 2:
            ret = 2;
            break;
        case 4:
        case 6:
            if (sfply_IsStartSync(a0) != 0) {
                sfply_TrStart(a0);
                ret = 4;
                break;
            }
            /* fallthrough */
        case 3:
            ret = 3;
            break;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_StatStby(int o) {
    int r = *(int*)(o + 0x48);
    switch (*(int*)(o + 0x4C)) {
    case 2: r = 2; break;
    case 3: r = 3; break;
    case 4:
    case 6:
        if (sfply_IsStartSync(o)) {
            sfply_TrStart(o);
            r = 4;
        }
        break;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_StatPlay(int a0) {
    int mode, ret;
    if (sfply_ChkFin(a0) != 0) {
        return *(int *)(a0 + 0x48);
    }
    if (sfply_ChkBpa(a0) != 0) {
        return *(int *)(a0 + 0x48);
    }
    mode = *(int *)(a0 + 0x4C);
    ret = *(int *)(a0 + 0x48);
    if (mode >= 2) {
        if (mode >= 5) {
            if (mode == 6) {
                ret = 6;
            }
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_IsAnyoneTerm(void *p)
{
    unsigned int i;

    if (GetArrayElemA0C_35A1C8(p, 5) != 0) {
        if (Obj35C0_GetIndexed_1F34_C368(p, 6) != 0) return 1;
    }
    if (GetArrayElemA0C_35A1C8(p, 6) != 0) {
        if (Obj35C0_GetIndexed_1F34_C368(p, 7) != 0) return 1;
    }
    for (i = 0; i < 8; i++) {
        if (SFBUF_GetTermFlg(p, i) != 0) return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_Fin(SfdPly *h) {
    int ok = sfply_TrStop(h);
    if (ok == 0) {
        h->reqStat = 6;
    }
    return ok;
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_SearchFreeHn(void){int i;for(i=0;i<8;i++){if(D_003EE2C4[i]==0)return i;}return -1;}

// cc: ee-gcc2.96 -O2 -G0
void sfply_InitMvInf(MvInf *mv)
{
    UTY_MemsetDword(mv, 0, 0x10);
    mv->f0 = 0;
    mv->f4 = 0;
    mv->f8 = 0;
    mv->fc = 0;
    mv->f10 = 0;
    mv->f14 = 0;
    mv->f18 = 0;
    mv->f1c = 1;
    mv->f20 = 0;
    mv->f24 = -1;
    mv->f28 = -1;
    mv->f2c = -1;
}

// cc: ee-gcc2.96 -O2 -G0
void sfply_TrStart(void *h)
{
    SFTRN_CallTrtTrif(h, 7, 6, 0, 0);
    do { } while (0);
}

// cc: ee-gcc2.96 -O2 -G0
int sfply_TrStop(int *a0) {
    int r;
    int *s0;
    s0 = a0;
    r = 0;
    if (*(int*)((char*)s0 + 0x48) != 4) {
        goto set_fields;
    }
    r = SFTRN_CallTrtTrif(s0, 7, 7, 0, 0);
    if (r != 0) {
        return r;
    }
set_fields:
    *(int*)((char*)s0 + 0x48) = 1;
    *(int*)((char*)s0 + 0x4C) = 1;
    return 0;
}
