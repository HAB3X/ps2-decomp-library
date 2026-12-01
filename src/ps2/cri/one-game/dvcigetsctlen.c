/* dvcigetsctlen: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// 100% matching!
Sint32 dvCiGetSctLen(void *obj)
{
    return 2048;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s32 dvCiGetSctLen(void) {
    return 0x800;
}
