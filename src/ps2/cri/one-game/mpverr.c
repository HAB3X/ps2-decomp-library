/* mpverr: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0
void MPVERR_InitErrInf(MWERR mwerr);
extern MWERR mpverrinf;

void MPVERR_Init(void) {
    MPVERR_InitErrInf(&mpverrinf);
}

// cc: ee-gcc2.96 -O2 -g2
typedef void (*MwErrorHandler)(void*, Char8*);

typedef struct {
    MwErrorHandler error_handler;
    MWPLY mwply;
    Sint32 error_code;
    Uint32 field_0xC;
    Uint32 field_0x10;
} MWERR_OBJ;

typedef MWERR_OBJ *MWERR;

void MPVERR_InitErrInf(MWERR mwerr) {
    mwerr->error_handler = NULL;
    mwerr->mwply = NULL;
    mwerr->error_code = 0;
    mwerr->field_0xC = 0;
    mwerr->field_0x10 = 0;
}
