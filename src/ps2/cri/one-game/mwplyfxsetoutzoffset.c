/* mwplyfxsetoutzoffset: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void mwPlyFxSetOutZoffset(MWPLY mwply, Sint32 z_offset) {
    SFX sfx;
    
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E2011920: mwPlyFxSetOutZoffset: handle is invalid.");
        return;
    }

    sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_SetOutZoffset(sfx, z_offset);
}
