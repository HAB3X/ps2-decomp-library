/* mwplysfdfinish: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
Sint32 mwPlySfdFinish(void) {
    SFD_Finish();
    return OK;
}
