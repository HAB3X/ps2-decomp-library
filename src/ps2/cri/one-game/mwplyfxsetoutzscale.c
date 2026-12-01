/* mwplyfxsetoutzscale: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void mwPlyFxSetOutZscale(MWPLY mwply, Sint32 z_scale) {
    SFX sfx;
    
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E2011918: mwPlyFxSetOutZscale: handle is invalid.");
        return;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_SetOutZscale(sfx, z_scale);
}
