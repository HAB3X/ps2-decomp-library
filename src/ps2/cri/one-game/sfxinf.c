/* sfxinf: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
Sint32 SFXINF_GetStmInf(void) {
    return 0x11;
}
