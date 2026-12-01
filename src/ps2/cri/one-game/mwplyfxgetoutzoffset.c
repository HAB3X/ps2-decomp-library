/* mwplyfxgetoutzoffset: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
Sint32 mwPlyFxGetOutZoffset(MWPLY mwply) {
    SFX sfx;
    
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E2011921: mwPlyFxGetOutZoffset: handle is invalid.");
        return 0;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    return SFX_GetOutZoffset(sfx);
}
