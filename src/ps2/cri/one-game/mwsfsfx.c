/* mwsfsfx: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
Sint32 MWSFSFX_CalcHnWorkSiz() {
    return 0x181F;
}

// cc: ee-gcc2.96 -O2
SFX MWSFSFX_Create(void* sfx_work, Sint32 sfx_work_size) {
    return SFX_Create(sfx_work, sfx_work_size);
}

// cc: ee-gcc2.96 -O2
void MWSFSFX_Destroy() {
    SFX_Destroy();
}

// cc: ee-gcc2.96 -O2
void MWSFSFX_Finish() {
    SFX_Finish();
}

// cc: ee-gcc2.96 -O2
SFX MWSFSFX_GetSfxHn(MWPLY mwply) {
    return mwply->sfx;
}

// cc: ee-gcc2.96 -O2
void MWSFSFX_SetColAdj(MWPLY mwply, void* col_adj) {
    SFX_SetColAdj(mwply->sfx, col_adj);
}

// cc: ee-gcc2.96 -O2
void MWSFSFX_SetCompoMode(MWPLY mwply, Sint32 compo_mode) {
    SFX sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_SetCompoMode(sfx, compo_mode);
}

// cc: ee-gcc2.96 -O2
void MWSFSFX_SetSfxHn(MWPLY mwply, SFX sfx) {
    mwply->sfx = sfx;
}

// cc: ee-gcc2.96 -O2
void mwsfsfx_SfxErrCbFn(void* obj, Char8* msg) {
    MWSFSVM_Error(msg);
}
