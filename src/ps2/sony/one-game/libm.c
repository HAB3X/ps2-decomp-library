/* libm: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -g2
void acosf() {
    __ieee754_acosf();
}

// cc: ee-gcc2.96 -O2 -g2
void atan2f() {
    __ieee754_atan2f();
}

// cc: ee-gcc2.96 -O2 -g2
void fmodf() {
    __ieee754_fmodf();
}

// cc: ee-gcc2.96 -O2 -g2
void powf() {
    __ieee754_powf();
}

// cc: ee-gcc2.96 -O2 -g2
void sqrt() {
    __ieee754_sqrt();
}

// cc: ee-gcc2.96 -O2 -g2
void sqrtf() {
    __ieee754_sqrtf();
}
