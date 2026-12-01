/* mwplyfxgetoutbufsize: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void mwPlyFxGetOutBufSize(MWPLY mwply, Sint32* width,  Sint32* height) {
    SFX sfx;
    
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E2011917: mwPlyFxGetOutBufSize: handle is invalid.");
        return;
    }
    
    sfx = MWSFSFX_GetSfxHn(mwply);
    SFX_GetOutBufSize(sfx, width, height);
}
