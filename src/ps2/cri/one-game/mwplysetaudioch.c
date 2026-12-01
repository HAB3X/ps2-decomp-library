/* mwplysetaudioch: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void mwPlySetAudioCh(MWPLY mwply, Sint32 channel) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E1122616 mwPlySetAudioCh: handle is invalid.");
        return;
    }
    
    if (SFD_SetAudioCh(mwply->sfply, channel) != OK) {
        MWSFSVM_Error("E10911A mwPlySetAudioCh: Invalid ch no.");
        return;
    }
}
