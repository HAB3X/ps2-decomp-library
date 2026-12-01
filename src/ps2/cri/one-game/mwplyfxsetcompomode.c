/* mwplyfxsetcompomode: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0
void mwPlyFxSetCompoMode(MWPLY mwply, Sint32 compo_mode) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E201214: mwPlyFxSetCompoMode: handle is invalid.");
        return;
    }
    
    if (mwply->alpha_inf_sj == NULL) {
        if (compo_mode == MWSFD_COMPO_Z) {
            MWSFSVM_Error("E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation.");
            return;
        }
        if (compo_mode == MWSFD_COMPO_AUTO) {
            MWSFSVM_Error("E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation.");
            return;
        }
    }
    MWSFSFX_SetCompoMode(mwply, compo_mode);
}
