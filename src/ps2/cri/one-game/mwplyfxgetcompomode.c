/* mwplyfxgetcompomode: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0
Sint32 mwPlyFxGetCompoMode(MWPLY mwply) {
    SFX sfx;
    
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E2011915: mwPlyFxGetCompoMode: handle is invalid.");
        return MWSFD_COMPO_AUTO;
    }
    
    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetCompoMode(sfx);
}
