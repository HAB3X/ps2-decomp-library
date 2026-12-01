/* psxsdk: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PSYQ41
void COUNTER_OBJ_94(void) {
}

// cc: PSYQ41
void COUNTER_OBJ_CC(void) {
}

// cc: PSYQ41
void CdDataSync(void) { CD_datasync(); }

// cc: PSYQ41
void CdFlush(void) { CD_flush(); }

// cc: PSYQ41
s32 CdGetSector(void *a0, s32 a1) {
    return CD_getsector(a0, a1) == 0;
}

// cc: PSYQ41
s32 CdGetSector2(void *a0, s32 a1) {
    return CD_getsector2(a0, a1) == 0;
}

// cc: PSYQ41
u8 CdLastCom(void) {
    return D_8005D685;
}

// cc: PSYQ41
u8 *CdLastPos(void) {
    return &D_8005D680;
}

// cc: PSYQ41
s32 CdMix(s32 *a0) {
    CD_vol(a0);
    return 1;
}

// cc: PSYQ41
u8 CdMode(void) {
    return D_8005D684;
}

// cc: PSYQ41
void CdReady(void) { CD_ready(); }

// cc: PSYQ41
u8 CdStatus(void) {
    return D_8005D674;
}

// cc: PSYQ41
u16 CheckCallback() { return D_8005C4C6; }

// cc: PSYQ41
void DMACallback() { D_8005D54C->f1(); }

// cc: PSYQ41
void DecDCTout(void) { LIBPRESS_OBJ_440(); }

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
u8 GetGraphDebug(void) {
    return D_8005E9EE;
}

// cc: PSYQ41
u16 GetIntrMask(void) {
    return *D_8005D554;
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
void InterruptCallback() { D_8005D54C->f2(); }

// cc: PSYQ41
s32 LIBPRESS_OBJ_5F4(void) {
    return *D_8005DB10;
}

// cc: PSYQ41
void ResetCallback() { D_8005D54C->f3(); }

// cc: PSYQ41
void RestartCallback() { D_8005D54C->f6(); }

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

// cc: PSYQ41
void SpuGetReverbModeType(s32 *mode) {
    *mode = D_80056640;
}

// cc: PSYQ41
void StopCallback() { D_8005D54C->f4(); }

// cc: PSYQ41
void VSyncCallbacks() { D_8005D54C->f5(); }
