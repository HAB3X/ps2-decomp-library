/* psxsdk: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-3.6
static __inline__ void CD_callback(void) {
    s32 interrupt;
    u8 temp_s1;

    temp_s1 = *libcd_CDRegister0 & 3;

    while (1) {
        interrupt = getintr();
        if (interrupt == 0) {
            break;
        }

        if ((interrupt & 4) && CD_cbready != 0) {
            CD_cbready(Intr.ready, CD_resultReady);
        }
        if ((interrupt & 2) && CD_cbsync != 0) {
            CD_cbsync(Intr.sync, CD_resultSync);
        }
    }
    *libcd_CDRegister0 = temp_s1;
}

// cc: psyq-3.6
static __inline__ s32 CD_getAlarm(void) {
    if (((CdAlarm *)&Alarm)->timeoutVSync < VSync(-1) ||
        ((CdAlarm *)&Alarm)->pollCount++ > 0x3C0000) {
        puts(sCdTimeoutPrefix);
        printf(sCdTimeoutFormat, ((CdAlarm *)&Alarm)->commandName,
               CD_comstr[CD_com], CD_intrstr[Intr.sync],
               CD_intrstr[Intr.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: psyq-3.6
static __inline__ void CD_memcpy(void *_dst, void *_src, u32 _size) {
    char *pDst = (char *)_dst;
    char *pSrc = (char *)_src;

    if (pDst == 0) {
        return;
    }

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

// cc: psyq-3.6
static __inline__ void CD_setAlarm(char *name) {
    /* schedule a timeout 960 vblanks from now */
    ((CdAlarm *)&Alarm)->timeoutVSync = VSync(-1) + 960;
    ((CdAlarm *)&Alarm)->pollCount = 0;
    ((CdAlarm *)&Alarm)->commandName = name;
}

// cc: PSYQ41
void COUNTER_OBJ_94(void) {
}

// cc: PSYQ41
void COUNTER_OBJ_CC(void) {
}

// cc: psyq-3.6
int CdGetToc2(int session, CdlLOC *table) {
    u8 param[4];
    u8 result[8];
    s32 first;
    s32 last;
    s32 n;
    s32 i;
    u32 a;
    u32 b;
    CdlCB old;

    param[0] = 1;
    old = CdSyncCallback(0);
    if (CdControlB(CdlGetTN, 0, result) != 0) {
        a = result[1];
        b = result[2];
        first = (a >> 4) * 10 + (a & 0xF);
        last = (b >> 4) * 10 + (b & 0xF);
        if (CD_debug >= 2) {
            printf(sCdGetToc2TrackFormat, first, last);
        }
        param[0] = 0;
        if (CdControlB(CdlGetTD, param, result) != 0) {
            table[0].minute = result[1];
            table[0].second = result[2];
            table[0].sector = 0;
            i = 1;
            if (first <= last) {
                do {
                    param[0] = ((first / 10) << 4) + (first % 10) +
                               ((first << 4) & 0xF);
                    if (CdControlB(CdlGetTD, param, result) == 0) {
                        goto fail;
                    }
                    table[i].minute = result[1];
                    table[i].second = result[2];
                    table[i].sector = 0;
                    i++;
                    first++;
                } while (first <= last);
            }
            n = i - 1;
            if (CD_debug >= 2) {
                for (i = 0; i <= n; i++) {
                    printf(sCdGetToc2TimeFormat, table[i].minute,
                           table[i].second);
                }
            }
            CdSyncCallback(old);
            return n;
        }
    }
fail:
    if (CD_debug != 0) {
        printf(sCdGetToc2ErrorMessage);
    }
    CdSyncCallback(old);
    return 0;
}

// cc: PSYQ41
void EVENT_OBJ_84(void) {
    DeliverEvent(0xF0000003, 0x20);
}

// cc: PSYQ41
void EVENT_OBJ_AC(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: PSYQ41
void GEO_01_OBJ_98(void) {
}

// cc: PSYQ41
void INTR_DMA_OBJ_270(void) {
}

// cc: PSYQ41
void INTR_VB_OBJ_C4(s32 a0, s32 a1) {
    if (a1 != D_8005D56C[a0]) {
        D_8005D56C[a0] = a1;
    }
}

// cc: PSYQ41
s32 ISO9660_OBJ_2D8(char *a0, char *a1) {
    return strncmp(a0, a1, 12) == 0;
}

// cc: PSYQ41
s32 LIBPRESS_OBJ_5F4(void) {
    return *D_8005DB10;
}

// cc: psyq-3.6
void MemsetBytes(unsigned char *dest, unsigned char value, int count) {
    int remaining;

    remaining = count - 1;
    if (remaining != -1) {
        do {
            *dest = value;
            remaining--;
            dest++;
        } while (remaining != -1);
    }
}

// cc: psyq-3.6
void NormalColor3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "nct");
}

// cc: psyq-3.6
void NormalColorCol_nom(SVECTOR *v0, CVECTOR *col) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $6, 0($a1)\n\t"
                     "nop\n\t"
                     "nccs");
}

// cc: psyq-3.6
void NormalColorDpq3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *bk,
                         long dq) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "lwc2 $6, 0($a3)\n\t"
                     "lwc2 $8, 0x10($sp)\n\t"
                     "nop\n\t"
                     "ncdt");
}

// cc: psyq-3.6
void NormalColorDpq_nom(SVECTOR *v0, CVECTOR *bk, long dq) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $6, 0($a1)\n\t"
                     "mtc2 $a2, $8\n\t"
                     "nop\n\t"
                     "ncds");
}

// cc: psyq-3.6
void NormalColor_nom(SVECTOR *v0) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "nop\n\t"
                     "ncs");
}

// cc: psyq-3.6
void ReadLightMatrix(MATRIX *m) {
    __asm__("cfc2 $t0, $8\n\t"
            "cfc2 $t1, $9\n\t"
            "cfc2 $t2, $10\n\t"
            "cfc2 $t3, $11\n\t"
            "cfc2 $t4, $12\n\t"
            "sw $t0, 0($a0)\n\t"
            "sw $t1, 4($a0)\n\t"
            "sw $t2, 8($a0)\n\t"
            "sw $t3, 12($a0)\n\t"
            "sw $t4, 16($a0)\n\t"
            "cfc2 $t0, $13\n\t"
            "cfc2 $t1, $14\n\t"
            "cfc2 $t2, $15\n\t"
            "sw $t0, 20($a0)\n\t"
            "sw $t1, 24($a0)\n\t"
            "sw $t2, 28($a0)");
}

// cc: psyq-3.6
void ReadRotMatrix(MATRIX *m) {
    __asm__("cfc2 $t0, $0\n\t"
            "cfc2 $t1, $1\n\t"
            "cfc2 $t2, $2\n\t"
            "cfc2 $t3, $3\n\t"
            "cfc2 $t4, $4\n\t"
            "sw $t0, 0($a0)\n\t"
            "sw $t1, 4($a0)\n\t"
            "sw $t2, 8($a0)\n\t"
            "sw $t3, 12($a0)\n\t"
            "sw $t4, 16($a0)\n\t"
            "cfc2 $t0, $5\n\t"
            "cfc2 $t1, $6\n\t"
            "cfc2 $t2, $7\n\t"
            "sw $t0, 20($a0)\n\t"
            "sw $t1, 24($a0)\n\t"
            "sw $t2, 28($a0)");
}

// cc: psyq-3.6
long RotAverage3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "rtpt\n\t"
                     "cfc2 $v0, $31\n\t"
                     "avsz3");
}

// cc: psyq-3.6
long RotAverageNclip3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "rtpt\n\t"
                     "cfc2 $v0, $31\n\t"
                     "avsz3\n\t"
                     "nclip");
}

// cc: psyq-3.6
long RotAverageNclipColorCol3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2,
                                  SVECTOR *n0, SVECTOR *n1, SVECTOR *n2,
                                  CVECTOR *c0) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "rtpt\n\t"
                     "cfc2 $v0, $31\n\t"
                     "avsz3\n\t"
                     "nclip\n\t"
                     "lwc2 $0, 0($a3)\n\t"
                     "lwc2 $1, 4($a3)\n\t"
                     "lw $t0, 0x10($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $2, 0($t0)\n\t"
                     "lwc2 $3, 4($t0)\n\t"
                     "lw $t0, 0x14($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $4, 0($t0)\n\t"
                     "lwc2 $5, 4($t0)\n\t"
                     "lw $t0, 0x18($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $6, 0($t0)\n\t"
                     "nop\n\t"
                     "ncct");
}

// cc: psyq-3.6
long RotAverageNclipColorDpq3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2,
                                  SVECTOR *n0, SVECTOR *n1, SVECTOR *n2,
                                  CVECTOR *c0) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "rtpt\n\t"
                     "cfc2 $v0, $31\n\t"
                     "avsz3\n\t"
                     "nclip\n\t"
                     "lwc2 $0, 0($a3)\n\t"
                     "lwc2 $1, 4($a3)\n\t"
                     "lw $t0, 0x10($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $2, 0($t0)\n\t"
                     "lwc2 $3, 4($t0)\n\t"
                     "lw $t0, 0x14($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $4, 0($t0)\n\t"
                     "lwc2 $5, 4($t0)\n\t"
                     "lw $t0, 0x18($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $6, 0($t0)\n\t"
                     "nop\n\t"
                     "ncdt");
}

// cc: psyq-3.6
long RotColorDpq3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *n0,
                      SVECTOR *n1, SVECTOR *n2, CVECTOR *c0) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "rtpt\n\t"
                     "cfc2 $v0, $31\n\t"
                     "lwc2 $0, 0($a3)\n\t"
                     "lwc2 $1, 4($a3)\n\t"
                     "lw $t0, 0x10($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $2, 0($t0)\n\t"
                     "lwc2 $3, 4($t0)\n\t"
                     "lw $t0, 0x14($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $4, 0($t0)\n\t"
                     "lwc2 $5, 4($t0)\n\t"
                     "lw $t0, 0x18($sp)\n\t"
                     "nop\n\t"
                     "lwc2 $6, 0($t0)\n\t"
                     "nop\n\t"
                     "ncdt");
}

// cc: psyq-3.6
long RotColorDpq_nom(SVECTOR *v0, SVECTOR *n0, CVECTOR *c0) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "nop\n\t"
                     "rtps\n\t"
                     "cfc2 $v0, $31\n\t"
                     "lwc2 $0, 0($a1)\n\t"
                     "lwc2 $1, 4($a1)\n\t"
                     "lwc2 $6, 0($a2)\n\t"
                     "nop\n\t"
                     "ncds");
}

// cc: psyq-3.6
long RotNclip3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "rtpt\n\t"
                     "cfc2 $v0, $31\n\t"
                     "nclip");
}

// cc: psyq-3.6
long RotTransPers4_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "lwc2 $2, 0($a1)\n\t"
                     "lwc2 $3, 4($a1)\n\t"
                     "lwc2 $4, 0($a2)\n\t"
                     "lwc2 $5, 4($a2)\n\t"
                     "nop\n\t"
                     "rtpt\n\t"
                     "cfc2 $v0, $31\n\t"
                     "mfc2 $v1, $12\n\t"
                     "lwc2 $0, 0($a3)\n\t"
                     "lwc2 $1, 4($a3)\n\t"
                     "nop\n\t"
                     "rtps");
}

// cc: psyq-3.6
void RotTrans_nom(SVECTOR *v0) {
    __asm__ volatile("lwc2 $0, 0($a0)\n\t"
                     "lwc2 $1, 4($a0)\n\t"
                     "nop\n\t"
                     "mvmva 1, 0, 0, 0, 0");
}

// cc: PSYQ41
void SPU_OBJ_948(void) {
}

// cc: PSYQ41
void SPU_OBJ_9EC(void) {
}

// cc: PSYQ41
void SPU_OBJ_A28(void) {
}

// cc: PSYQ41
void SYS_OBJ_108(void) {
}

// cc: PSYQ41
void SYS_OBJ_13C(void) {
}

// cc: PSYQ41
s32 SYS_OBJ_18F8(void) {
    return *D_8005EAF4;
}

// cc: PSYQ41
void SYS_OBJ_21CC(s32 a0, s32 a1, s32 a2) {
    SYS_OBJ_21F0(a0, a1, 0, a2);
}

// cc: PSYQ41
void SYS_OBJ_2B9C(void) {
}

// cc: PSYQ41
void S_M_UTIL_OBJ_78(void) {
}

// cc: psyq-3.6
void SpuSetCommonAttrDraft(SpuCommonAttr *attr) {
    s32 mask;
    s32 isDefault;
    s32 level;
    s32 volume;
    u16 volLeft;
    u16 volRight;
    s32 modeLeft;
    s32 modeRight;
    s32 modeCode;
    u16 value;
    volatile u16 *control;
    mask = attr->mask;
    isDefault = (mask == 0);
    volLeft = 0;
    volRight = 0;
    modeLeft = 0;
    modeRight = 0;
    if (isDefault || (mask & 1)) {
        if (isDefault || (mask & 4)) {
            modeCode = (s16)attr->mvolmode.left;
            switch (modeCode) {
            case 1:
                modeLeft = 0x8000;
                break;
            case 2:
                modeLeft = 0x9000;
                break;
            case 3:
                modeLeft = 0xA000;
                break;
            case 4:
                modeLeft = 0xB000;
                break;
            case 5:
                modeLeft = 0xC000;
                break;
            case 6:
                modeLeft = 0xD000;
                break;
            case 7:
                modeLeft = 0xE000;
                break;
            case 0:
            default:
                volLeft = attr->mvol.left;
                modeLeft = 0;
                break;
            }
        } else {
            volLeft = attr->mvol.left;
            modeLeft = 0;
        }
        if (modeLeft != 0) {
            if (*(s16 *)&attr->mvol.left >= 0x80) {
                volLeft = 0x7F;
            } else if (*(s16 *)&attr->mvol.left < 0) {
                volLeft = 0;
            } else {
                volLeft = *(s16 *)&attr->mvol.left;
            }
            volume = volLeft & 0x7FFF;
        } else {
            volume = volLeft & 0x7FFF;
        }
        control = D_800A26ACCommon2[0];
        control[0x180 / 2] = volume | modeLeft;
    }
    if (isDefault || (mask & 2)) {
        if (isDefault || (mask & 8)) {
            modeCode = (s16)attr->mvolmode.right;
            switch (modeCode) {
            case 1:
                modeRight = 0x8000;
                break;
            case 2:
                modeRight = 0x9000;
                break;
            case 3:
                modeRight = 0xA000;
                break;
            case 4:
                modeRight = 0xB000;
                break;
            case 5:
                modeRight = 0xC000;
                break;
            case 6:
                modeRight = 0xD000;
                break;
            case 7:
                modeRight = 0xE000;
                break;
            case 0:
            default:
                volRight = attr->mvol.right;
                modeRight = 0;
                break;
            }
        } else {
            volRight = attr->mvol.right;
            modeRight = 0;
        }
        if (modeRight != 0) {
            if (*(s16 *)&attr->mvol.right >= 0x80) {
                volRight = 0x7F;
            } else if (*(s16 *)&attr->mvol.right < 0) {
                volRight = 0;
            } else {
                volRight = *(s16 *)&attr->mvol.right;
            }
            volume = volRight & 0x7FFF;
        } else {
            volume = volRight & 0x7FFF;
        }
        control = D_800A26ACCommon2[0];
        control[0x182 / 2] = volume | modeRight;
    }
    if (isDefault || (mask & 0x40))
        D_800A26ACCommon2[0][0x1B0 / 2] = attr->cd.volume.left;
    if (isDefault || (mask & 0x80))
        D_800A26ACCommon2[0][0x1B2 / 2] = attr->cd.volume.right;
    if (isDefault || (mask & 0x100)) {
        if (attr->cd.reverb == 0) {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value &= 0xFFFB;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        } else {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value |= 4;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        }
    }
    if (isDefault || (mask & 0x200)) {
        if (attr->cd.mix == 0) {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value &= 0xFFFE;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        } else {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value |= 1;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        }
    }
    if (isDefault || (mask & 0x400))
        D_800A26ACCommon2[0][0x1B4 / 2] = attr->ext.volume.left;
    if (isDefault || (mask & 0x800))
        D_800A26ACCommon2[0][0x1B6 / 2] = attr->ext.volume.right;
    if (isDefault || (mask & 0x1000)) {
        if (attr->ext.reverb == 0) {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value &= 0xFFF7;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        } else {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value |= 8;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        }
    }
    if (isDefault || (mask & 0x2000)) {
        if (attr->ext.mix == 0) {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value &= 0xFFFD;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        } else {
            value = D_800A26ACCommon2[0][0x1AA / 2];
            value |= 2;
            D_800A26ACCommon2[0][0x1AA / 2] = value;
        }
    }
}

// cc: psyq-3.6
s32 SpuSetMute(s32 onOff) {
    switch (onOff) {
    case 0:
        D_800A26AC[0][0xD5] |= 0x4000;
        break;
    case 1:
        D_800A26AC[0][0xD5] &= 0xBFFF;
        break;
    }
    return onOff;
}

// cc: psyq-3.6
u8 SpuVmAllocVoice(s32 arg0) {
    u8 var_t2;
    u16 var_t0;
    u16 var_t3;
    u8 cur_voice;
    u8 channel;
    u8 var_t1;
    u16 prior;

    channel = 99;
    var_t3 = -1;
    var_t2 = 0;
    var_t0 = 0;
    prior = _svm_cur.prior;
    var_t1 = 99;
    for (cur_voice = 0; cur_voice < spuVmMaxVoice; cur_voice++) {
        if (_svm_voice[cur_voice].unk1B == 0 &&
            _svm_voice[cur_voice].unk6 == 0) {
            channel = cur_voice;
            break;
        }
        if (_svm_voice[cur_voice].unk18 < prior) {
            prior = _svm_voice[cur_voice].unk18;
            var_t1 = cur_voice;
            var_t3 = _svm_voice[cur_voice].unk6;
            var_t0 = _svm_voice[cur_voice].unk2;
            var_t2 = 1;
        } else if (_svm_voice[cur_voice].unk18 == prior) {
            var_t2 += 1;
            if (_svm_voice[cur_voice].unk6 < var_t3) {
                var_t0 = _svm_voice[cur_voice].unk2;
                var_t3 = _svm_voice[cur_voice].unk6;
                var_t1 = cur_voice;
            } else if (_svm_voice[cur_voice].unk6 == var_t3) {
                if (var_t0 < _svm_voice[cur_voice].unk2) {
                    var_t0 = _svm_voice[cur_voice].unk2;
                    var_t1 = cur_voice;
                }
            }
        }
    }
    if (channel == 99) {
        if (var_t2 == 0) {
            channel = spuVmMaxVoice;
        } else {
            channel = var_t1;
        }
    }
    if (channel < spuVmMaxVoice) {
        for (cur_voice = 0; cur_voice < spuVmMaxVoice; cur_voice++) {
            _svm_voice[cur_voice].unk2++;
        }
        _svm_voice[channel].unk2 = 0;
        _svm_voice[channel].unk18 = _svm_cur.prior;
        if (_svm_voice[channel].unk1B == 2) {
            SpuSetNoiseVoice(0, 0xFFFFFF);
        }
    }
    return channel;
}

// cc: psyq-3.6
s32 SpuVmKeyOffVoice(s16 arg0, s16 vabId, s16 prog, u16 note) {
    u16 bitsUpper;
    u16 bitsLower;
    u8 voice;
    s32 count;
    u16 tempVoice;

    count = 0;
    for (voice = 0; voice < spuVmMaxVoice; voice++) {
        if ((_svm_voice[voice].note == note) &&
            (_svm_voice[voice].prog == prog) &&
            (_svm_voice[voice].unkE == arg0) &&
            (_svm_voice[voice].vabId == vabId)) {
            if (_svm_voice[voice].unk0 == 0xFF) {
                _svm_voice[voice].unk1B = 0;
                _svm_voice[voice].unk4 = 0;
                _svm_spuBase[202] = 0;
                _svm_spuBase[203] = 0;
            } else {
                _svm_cur.voice = voice;
                tempVoice = GetSvmVoice();
                if (tempVoice < 0x10) {
                    bitsLower = 1 << tempVoice;
                    bitsUpper = 0;
                } else {
                    bitsLower = 0;
                    bitsUpper = 1 << (tempVoice - 0x10);
                }

                _svm_voice[tempVoice].unk1B = 0;
                _svm_voice[tempVoice].unk4 = 0;
                _svm_voice[tempVoice].unk0 = 0;

                _svm_okof1 |= bitsLower;
                _svm_okof2 |= bitsUpper;

                _svm_okon1 &= ~_svm_okof1;
                _svm_okon2 &= ~_svm_okof2;
            }
            count++;
        }
    }
    return count;
}

// cc: psyq-3.6
s16 SpuVmPBVoiceDraft(s16 voice, s16 seq_sep_no, s16 vabId, s16 program,
                      u16 amount) {
    struct SpuVoice {
        s16 unk0;
        s16 unk2;
        s16 unk04;
        u16 unk6;
        s16 unk8;
        char unka;
        char unkb;
        s16 note;
        s16 unke;
        s16 unk10;
        s16 prog;
        s16 tone;
        s16 vabId;
        s16 unk18;
        u8 pad[1];
        u8 unk1b;
        s16 tail[12];
    };
    extern u8 D_800AD3BC[];
    extern u8 D_800B9DCB[];
    extern u16 D_800B9DDE[];
    extern u8 D_800B9DD0[];
    extern u16 D_800AD224[];
    extern u8 D_800AD3C8[];
    extern u8 D_800AD3CA[];
    extern u8 D_800AD3CE[];
    extern u8 D_800AD3D0[];
    extern u8 D_800AD3D2[];
    extern u8 D_800AD3A4[];
    extern s32 D_800B9950[];
    extern s32 note2pitch2();
    struct SpuVoice *voiceData;
    s16 temp_t1;
    u16 temp_v1;
    u16 pbend;
    u16 temp_a1;
    u16 note;

    voiceData = (struct SpuVoice *)D_800AD3BC;
    temp_t1 = amount - 0x40;
    if (*(s16 *)(D_800AD3CA + voice * 52) == seq_sep_no &&
        *(s16 *)(D_800AD3D2 + voice * 52) == vabId &&
        *(s16 *)(D_800AD3CE + voice * 52) == program) {
        temp_a1 = *(u16 *)(D_800AD3C8 + voice * 52);
        temp_v1 = *(u16 *)(D_800AD3D0 + voice * 52) + (D_800B9DCB[0] * 0x10);
        if (temp_t1 > 0) {
            do {
                note = *(u16 *)(D_800AD3C8 + voice * 52) +
                       ((temp_t1 *
                         *(u8 *)((s32)D_800B9950[0] + temp_v1 * 32 + 0xD)) /
                        0x3F);
            } while (0);
            pbend =
                ((temp_t1 * *(u8 *)((s32)D_800B9950[0] + temp_v1 * 32 + 0xD)) %
                 0x3F) *
                2;
        } else {
            note = temp_a1;
            if (temp_t1 < 0) {
                note = ((temp_t1 *
                         *(u8 *)((s32)D_800B9950[0] + temp_v1 * 32 + 0xC)) /
                        0x40);
                note = (temp_a1 + note) - 1;
                pbend = (((temp_t1 *
                           *(u8 *)((s32)D_800B9950[0] + temp_v1 * 32 + 0xC)) %
                          0x40) *
                         2) +
                        0x7F;
            } else {
                pbend = 0;
            }
        }
        D_800B9DD0[0] = D_800AD3D0[voice * 52];
        D_800B9DDE[0] = voice;
        D_800AD224[voice * 8 + 2] = note2pitch2(note, pbend);
        D_800AD3A4[voice] |= 4;
        return 1;
    }
    return 0;
}

// cc: psyq-3.6
static __inline__ u8 SpuVmSelectTones(u8 *toneList, u8 *vagList) {
    extern u8 D_800B9DC4[];
    extern u8 D_800B9DC6[];
    extern u8 D_800B9DCB[];
    extern u8 D_800B9950[];
    extern u8 keyToneCountRead[] asm("D_800B9DC4");
    u8 *toneAttr;
    s32 count;
    s32 selected;
    s32 oldCount;
    u8 tone;

    count = 0;
    tone = 0;
    if (tone >= keyToneCountRead[0]) {
        goto done;
    }
findTone:
    toneAttr = (u8 *)(((D_800B9DCB[0] * 16 + tone) << 5) + *(s32 *)D_800B9950);
    if (toneAttr[6] <= D_800B9DC6[0] && toneAttr[7] >= D_800B9DC6[0]) {
        selected = (u8)count;
        oldCount = count;
        count++;
        vagList[selected] = toneAttr[0x16];
        toneList[(u8)oldCount] = tone;
    }
    do {
        tone++;
        if (tone < D_800B9DC4[0]) {
            goto findTone;
        }
    } while (0);
done:
    return count;
}

// cc: psyq-3.6
s32 SpuVmSetVolImpl(s16 seq_sep_no, s16 vabId, s16 prog, u16 arg3, u16 arg4) {
    struct SeqStruct *score =
        &D_800BDE3C[seq_sep_no & 0xFF][(seq_sep_no & 0xFF00) >> 8];
    s32 var_s2;
    u8 voice;
    s32 new_var;
    u32 voll, volr;
    u32 voll_t, volr_t;
    s32 mvol_scaled;
    u8 temp;
    s16 new_var2;

    var_s2 = 0;
    SpuVmVSetUp(vabId, prog);
    _svm_cur.vagIdx16 = seq_sep_no;
    for (voice = 0; voice < spuVmMaxVoice; voice++) {
        new_var2 = prog;
        if ((_svm_voice[voice].unkE == seq_sep_no) &&
            (_svm_voice[voice].prog == new_var2) &&
            (_svm_voice[voice].vabId == vabId)) {
            if (score->vol[score->channel] != arg3 &&
                score->vol[score->channel] == 0) {
                score->vol[score->channel] = 1;
            }
            new_var = (_svm_voice[voice].unk8 * arg3) / 0x7F;
            mvol_scaled = _svm_vh->mvol * 0x3FFF;
            voll_t = ((new_var * mvol_scaled) / 0x7F) / 0x7F;
            voll_t =
                ((voll_t * _svm_pg[new_var2].mvol *
                  _svm_tn[_svm_voice[voice].tone + (new_var2 * 0x10)].vol) /
                 0x7F) /
                0x7F;
            volr_t = voll_t;

            voll_t = (voll_t * score->leftVolume) / 0x7F;
            volr_t = (volr_t * score->rightVolume) / 0x7F;

            temp = _svm_tn[_svm_voice[voice].tone].pan;
            if (temp < 0x40) {
                voll = voll_t;
                volr = (volr_t * temp) / 0x3F;
            } else {
                voll = (voll_t * (0x7F - temp)) / 0x3F;
                volr = volr_t;
            }
            temp = _svm_pg[_svm_voice[voice].unk10].mpan;
            if (temp < 0x40) {
                volr = (volr * temp) / 0x3F;
            } else {
                voll = (voll * (0x7F - temp)) / 0x3F;
            }
            do {
                do {
                    temp = arg4;
                } while (0);
            } while (0);
            if (temp < 0x40) {
                volr = (volr * temp) / 0x3F;
            } else {
                voll = (voll * (0x7F - temp)) / 0x3F;
            }
            if (_svm_stereo_mono == 1) {
                if (voll < volr) {
                    voll = volr;
                } else {
                    volr = voll;
                }
            }
            voll = (voll * voll) / 0x3FFF;
            volr = (volr * volr) / 0x3FFF;
            _svm_sreg_buf[voice * 8 + 0] = voll;
            _svm_sreg_buf[voice * 8 + 1] = volr;
            _svm_sreg_dirty[voice] |= 3;
            var_s2++;
        }
    }
    return var_s2;
}

// cc: psyq-3.6
static __inline__ int SsDataEntryLow7(u8 data) {
    return data & 0x7F;
}

// cc: psyq-3.6
void SsSetMarkCallback(s16 arg0, s16 arg1, s32 arg2) {
    s32 shifted;
    s32(*rows)[16];
    s32 *row;

    shifted = arg0 << 16;
    rows = D_800BDF0C;
    row = (s32 *)((shifted >> 10) + (s32)rows);
    row[arg1] = arg2;
}

// cc: psyq-3.6
void SsSetTempo(s16 access, s16 sequence, s16 tempo) {
    struct SeqStruct *score = &D_800BDE3C[access][sequence];

    score->unk8C = tempo;
    if ((score->unk4A * score->unk8C * 10) < (VBLANK_MINUS * 60)) {
        score->unk70 = score->unk6E =
            (VBLANK_MINUS * 600) / (score->unk4A * score->unk8C);
    } else {
        score->unk6E = -1;
        score->unk70 = (score->unk4A * score->unk8C * 10) / (VBLANK_MINUS * 60);
        if ((VBLANK_MINUS * 30) <
            (score->unk4A * score->unk8C * 10) % (VBLANK_MINUS * 60)) {
            score->unk70++;
        }
    }
    score->unk72 = score->unk70;
}

// cc: psyq-3.6
s16 SsUtKeyOnVImpl(s16 voice, s16 vabId, s16 prog, s16 tone, u16 note, u16 fine,
                   s16 voll, s16 volr) {
    s32 tone2;

    if (_snd_ev_flag == 1) {
        return -1;
    }
    _snd_ev_flag = 1;
    if (voice < 0 || voice >= 24) {
        _snd_ev_flag = 0;
        return -1;
    }
    if (SpuVmVSetUp(vabId, prog)) {
        _snd_ev_flag = 0;
        return -1;
    }
    _svm_cur.vagIdx16 = 0x21;
    _svm_cur.note = note;
    _svm_cur.field3 = fine;
    _svm_cur.vagIdx = tone;

    if (voll == volr) {
        _svm_cur.field5 = 0x40;
        _svm_cur.voll = voll;
    } else if (volr < voll) {
        _svm_cur.field5 = (volr * 0x40) / voll;
        _svm_cur.voll = voll;
    } else {
        _svm_cur.field5 = 0x7F - ((voll * 0x40) / volr);
        _svm_cur.voll = volr;
    }

    _svm_cur.mvol = _svm_pg[prog].mvol;
    _svm_cur.mpan = _svm_pg[prog].mpan;
    _svm_cur.field0 = _svm_pg[prog].tones;

    tone2 = _svm_cur.vagIdx + (_svm_cur.fakeProgram * 0x10);
    _svm_cur.prior = _svm_tn[tone2].prior;
    _svm_cur.voiceIdx = _svm_tn[tone2].vag;
    _svm_cur.vol = _svm_tn[tone2].vol;
    _svm_cur.pan = _svm_tn[tone2].pan;
    _svm_cur.centre = _svm_tn[tone2].center;
    _svm_cur.shift = _svm_tn[tone2].shift;
    _svm_cur.seqSepNo = _svm_tn[tone2].mode;
    _svm_cur.mode = _svm_tn[tone2].min;
    _svm_cur.field13 = _svm_tn[tone2].max;

    if (_svm_cur.voiceIdx == 0) {
        _snd_ev_flag = 0;
        return -1;
    }

    _svm_cur.voice = voice;
    _svm_voice[voice].unkE = 0x21;
    _svm_voice[voice].vabId = vabId;
    _svm_voice[voice].unk10 = _svm_cur.fakeProgram;
    _svm_voice[voice].prog = prog;
    _svm_voice[voice].unk0 = _svm_cur.voiceIdx;
    _svm_voice[voice].tone = _svm_cur.vagIdx;
    _svm_voice[voice].note = note;
    _svm_voice[voice].unk1B = 1;
    _svm_voice[voice].unk2 = 0;
    SpuVmDoAllocate();
    if (_svm_cur.voiceIdx == 0xFF) {
        vmNoiseOn((u8)voice);
    } else {
        SpuVmKeyOnNow(1, (u16)note2pitch2(note, fine));
    }
    _snd_ev_flag = 0;
    return voice;
}

// cc: psyq-3.6
s16 SsUtSetReverbTypeS16(s16 arg0) {
    s16 var_v1;
    s32 var_a1;

    var_a1 = 0;
    var_v1 = arg0;
    if (arg0 < 0) {
        var_a1 = 1;
        var_v1 = -arg0;
    }

    if ((u16)var_v1 < 10) {
        _svm_rattr.mask = 1;
        if (var_a1 != 0) {
            _svm_rattr.mode = var_v1 | 0x100;
        } else {
            _svm_rattr.mode = var_v1;
        }
        if (var_v1 == 0) {
            SpuSetReverb(0);
        }
        SpuSetReverbModeParam(&_svm_rattr);
        return var_v1;
    }
    return -1;
}

// cc: psyq-3.6
s16 SsVabOpenHeadMode(u8 *addr, s16 vabid, s16 arg2, u32 sbaddr) {
    s32 vagLens[256];
    s32 i;
    s32 var_s0;
    s16 vabId_2;
    u16 temp_v1;
    u16 *ptr_vag_off_table;
    u32 magic;
    u32 spuAllocMem;
    u8 num_vags;
    ProgAtr *pProgTable;
    u8 *var_a2;
    VabHdr *vab_hdr_2;
    vabId_2 = 0x10;
    if (_spu_getInTransfer() == 1) {
        return -1;
    }
    _spu_setInTransfer(1);
    if (vabid >= 0x10) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (vabid == -1) {
        for (i = 0; i < 16; i++) {
            if (_svm_vab_used[i] == 0) {
                _svm_vab_used[i] = 1;
                vabId_2 = i;
                _svm_vab_count++;
                break;
            }
        }
    } else {
        var_a2 = _svm_vab_used;
        if (var_a2[vabid] == 0) {
            _svm_vab_used[vabid] = 1;
            vabId_2 = vabid;
            _svm_vab_count++;
        }
    }
    if (vabId_2 >= 0x10) {
        _spu_setInTransfer(0);
        return -1;
    }
    var_a2 = addr;
    _svm_vab_vh[vabId_2] = var_a2;

    var_a2 = var_a2 + 0x20;
    vab_hdr_2 = addr;
    magic = vab_hdr_2->form;
    if ((magic >> 8) != ('V' << 0x10 | 'A' << 0x8 | 'B')) {
        _svm_vab_used[vabId_2] = 0;
        _spu_setInTransfer(0);
        _svm_vab_count -= 1;
        return -1;
    }
    if ((magic & 0xFF) == 'p') {
        if (vab_hdr_2->ver >= 5) {
            kMaxPrograms = 0x80;
        } else {
            kMaxPrograms = 0x40;
        }
    } else {
        kMaxPrograms = 0x40;
    }
    if (vab_hdr_2->ps <= kMaxPrograms) {
        _svm_vab_pg[vabId_2] = var_a2;
        pProgTable = var_a2;
        var_a2 = var_a2 + (kMaxPrograms * 0x10);
        var_s0 = 0;
        for (i = 0; i < kMaxPrograms; i++) {
            pProgTable[i].reserved1 = var_s0;
            if (pProgTable[i].tones != 0) {
                var_s0++;
            }
        }
        var_s0 = 0;
        _svm_vab_tn[vabId_2] = var_a2;
        ptr_vag_off_table = var_a2 + (vab_hdr_2->ps << 9);
        num_vags = vab_hdr_2->vs;
        for (i = 0; i < 256; i++) {
            if (num_vags >= i) {
                temp_v1 = *ptr_vag_off_table;
                if (vab_hdr_2->ver >= 5) {
                    vagLens[i] = temp_v1 * 8;
                } else {
                    vagLens[i] = temp_v1 * 4;
                }
                var_s0 += vagLens[i];
            }
            ptr_vag_off_table++;
        }

        _svm_brr_start_addr[vabId_2] = ptr_vag_off_table;
        spuAllocMem = sbaddr;
        if (arg2 == 0) {
            spuAllocMem = SpuMalloc(var_s0);
            if (spuAllocMem == -1) {
                _svm_vab_used[vabId_2] = 0;
                _spu_setInTransfer(0);
                _svm_vab_count -= 1;
                return -1;
            }
        }
        if ((spuAllocMem + var_s0) > 0x80000U) {
        end:
            _svm_vab_used[vabId_2] = 0;

            _spu_setInTransfer(0);
            _svm_vab_count -= 1;
            return -1;
        }
        _svm_vab_start[vabId_2] = spuAllocMem;
        var_s0 = 0;
        for (i = 0; i <= num_vags; i++) {
            var_s0 += vagLens[i];
            if (!(i & 1)) {
                pProgTable[i / 2].reserved2 = (spuAllocMem + var_s0) >> 3;
            } else {
                pProgTable[i / 2].reserved3 = (spuAllocMem + var_s0) >> 3;
            }
        }

        _svm_vab_total[vabId_2] = var_s0;
        _svm_vab_used[vabId_2] = 2;
    } else {
        goto end;
    }
    return vabId_2;
}

// cc: psyq-3.6
void func_80074C98(void) {
    DeliverEvent(0xF0000003, 0x20);
}

// cc: psyq-3.6
void func_80074CC0(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: psyq-3.6
void func_80074CE8(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: psyq-3.6
void func_80087CC0(void) {
    _SpuInit(0);
}

// cc: psyq-3.6
void memclr_80077BBC(void *ptr, size_t size) {
    int *end;
    end = (int *)ptr;
    while (size--) {
        *end++ = 0;
    }
}

// cc: psyq-3.6
void memclr_80077E64(void *ptr, size_t size) {
    int *end;
    end = (int *)ptr;
    while (size--) {
        *end++ = 0;
    }
}

// cc: psyq-3.6
static __inline__ void spuMemcpy(void *_dst, void *_src, u32 _size) {
    char *pDst = (char *)_dst;
    char *pSrc = (char *)_src;

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

// cc: psyq-3.6
char *strtok(char *s, char *delim) {
    u8 c;
    char *spanp;
    s32 found;
    char *tok;

    if (s == 0 && (s = _strtokLast) == 0) {
        return 0;
    }
    while ((c = *s++) != 0) {
        found = 0;
        for (spanp = delim; *spanp != 0; spanp++) {
            if (*spanp == c) {
                found = 1;
                break;
            }
        }
        if (!found) {
            break;
        }
    }
    if (c == 0) {
        _strtokLast = 0;
        return 0;
    }
    tok = s - 1;
    c = *s++;
    while (c != 0) {
        spanp = delim;
        if (*spanp != 0) {
            do {
                if (*spanp++ == c) {
                    s[-1] = 0;
                    _strtokLast = s;
                    return tok;
                }
            } while (*spanp != 0);
        }
        c = *s++;
    }
    _strtokLast = 0;
    return tok;
}

// cc: psyq-3.6
void vmNoiseOn2Impl(u8 voice, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    u16 i;
    u16 bitsUpper;
    u16 bitsLower;

    _svm_sreg_buf[voice * 8 + 0] = arg1;
    _svm_sreg_buf[voice * 8 + 1] = arg2;
    _svm_sreg_dirty[voice] |= 3;

    if (voice < 0x10) {
        bitsLower = 1 << voice;
        bitsUpper = 0;
    } else {
        bitsLower = 0;
        bitsUpper = 1 << (voice - 0x10);
    }

    _svm_voice[voice].unk4 = 0xA;
    for (i = 0; i < spuVmMaxVoice; i++) {
        _svm_voice[i].unk1B &= 1;
    }
    _svm_voice[voice].unk1B = 2;
    _svm_voice[voice].unk2 = 0;

    _svm_okon1 |= bitsLower;
    _svm_okon2 |= bitsUpper;

    _svm_okof1 &= ~_svm_okon1;
    _svm_okof2 &= ~_svm_okon2;
    _svm_spuBase[0x194 / 2] = bitsLower;
    _svm_spuBase[0x196 / 2] = bitsUpper;
}
