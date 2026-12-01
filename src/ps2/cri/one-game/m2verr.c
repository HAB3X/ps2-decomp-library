/* m2verr: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0
extern MWERR_OBJ m2verrinf;

void M2VERR_Init(void) {
    M2VERR_InitErrInf(&m2verrinf);
}

// cc: ee-gcc2.96 -O2 -G0
void M2VERR_InitErrInf(MWERR mwerr) {
    mwerr->error_handler = NULL;
    mwerr->obj = NULL;
    mwerr->error_code = 0;
    mwerr->field_0xC = 0;
    mwerr->field_0x10 = 0;
}
