/* mwplyfxgetoutzscale: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
Sint32 mwPlyFxGetOutZscale(MWPLY mwply) {
    SFX sfx;
    
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E2011919: mwPlyFxGetOutZscale: handle is invalid.");
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetOutZscale(sfx);
}
