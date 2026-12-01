/* mwplysetvideoch: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void mwPlySetVideoCh(MWPLY mwply, Sint32 channel) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E2080601 mwPlySetVideoCh: handle is invalid.");
        return;
    }
    if (SFD_SetVideoCh(mwply->sfply, channel) != OK) {
        MWSFSVM_Error("E2080602 mwPlySetVideoCh: Invalid ch no.");
        return;
    }
}
