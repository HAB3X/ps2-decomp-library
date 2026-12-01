/* adxm: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 adxm_init_level;

Sint32 ADXM_IsSetupThrd() {
    return adxm_init_level != 0;
}
