/* mwsftag: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g3
void mwSfdDestroy(MWPLY);

SJ SJRBF_Create(Sint8*, Sint32, Sint32);

SJ MWSFTAG_CreateAinfSj(MWPLY mwply) {
    SJ sj;
    
    if (!MWSFTAG_IsUseAinfSj(&mwply->cprm)) {
        return NULL;
    }
    
    sj = SJRBF_Create(mwply->alpha_info_buf, mwply->alpha_info_buf_size, 0);
    if (sj != NULL) {
        return sj;
    }
    
    MWSFSVM_Error("E201211 mwPlyCreate: can\'t create AddInfSJ");
    mwSfdDestroy(mwply);
    return NULL;
}

// cc: ee-gcc2.96 -O2
void MWSFTAG_DestroyAinfSj(MWPLY mwply) {
    if (mwply->alpha_inf_sj) {
        mwply->alpha_inf_sj->vtbl->Destroy(mwply->alpha_inf_sj);
    }
}

// cc: ee-gcc2.96 -O2
Bool mwsftag_IsPlayM1V(MWPLY mwply) {
    return mwply->cprm.ftype == MWSFD_FTYPE_MPV;
}
