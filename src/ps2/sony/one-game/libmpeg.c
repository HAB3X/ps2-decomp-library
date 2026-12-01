/* libmpeg: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-3.0-011126 -O3,p -inline on -Cpp_exceptions off -lang=c++
s32 sceMpegDelete(void) {
    return 1;
}
