/* libpkt: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-3.0-011126 -O3,p -inline on -Cpp_exceptions off -lang=c++
void sceGifPkInit(void* pk, void* buf) {
    *(void**)((u8*)pk + 0) = buf;
    *(u32*)((u8*)pk + 8) = 0;
    *(void**)((u8*)pk + 4) = buf;
}

// cc: mwcps2-3.0-011126 -O3,p -inline on -Cpp_exceptions off -lang=c++
void sceVif1PkInit(void* pk, void* buf) {
    *(void**)((u8*)pk + 0) = buf;
    *(u32*)((u8*)pk + 8) = 0;
    *(void**)((u8*)pk + 4) = buf;
}
