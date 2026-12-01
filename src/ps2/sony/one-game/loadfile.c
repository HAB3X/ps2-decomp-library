/* loadfile: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-3.0b52-030722 -O3,p -sym on -sdatathreshold 0
extern void *memset(void *ptr, int x, size_t n);
extern int sprintf(char *str, const char *string,...); 

void SifLoadModule(void) {
    char acStack_80 [128];
    char acStack_100 [128];
    char acStack_180 [128];
    char acStack_200 [128];
    char acStack_280 [128];
    char acStack_300 [128];
    char acStack_380 [128];
    char acStack_400 [128];
    char acStack_480 [128];
    char acStack_500 [128];
    char acStack_580 [128];
    char acStack_600 [128];    
    char acStack_680 [128];
    char acStack_700 [128];

    memset(acStack_80, 0, 0x80);
    sprintf(acStack_80, "%s%s", GetRootPath(), "iop\\sio2man.irx;1");
    StringCorrectPath4Disc(acStack_80, 1);
    if (sceSifLoadModule(acStack_80, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_100, 0, 0x80);
    sprintf(acStack_100, "%s%s", GetRootPath(), "iop\\padman.irx;1");
    StringCorrectPath4Disc(acStack_100, 1);
    if (sceSifLoadModule(acStack_100, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_180, 0, 0x80);
    sprintf(acStack_180, "%s%s", GetRootPath(), "iop\\libsd.irx;1");
    StringCorrectPath4Disc(acStack_180, 1);
    if (sceSifLoadModule(acStack_180, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_200, 0, 0x80);
    sprintf(acStack_200, "%s%s", GetRootPath(), "iop\\sdrdrv.irx;1");
    StringCorrectPath4Disc(acStack_200, 1);
    if (sceSifLoadModule(acStack_200, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_280, 0, 0x80);
    sprintf(acStack_280, "%s%s", GetRootPath(), "iop\\cdvdstm.irx;1");
    StringCorrectPath4Disc(acStack_280, 1);
    if (sceSifLoadModule(acStack_280, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_300, 0, 0x80);
    sprintf(acStack_300, "%s%s", GetRootPath(), "iop\\modmidi.irx;1");
    StringCorrectPath4Disc(acStack_300, 1);
    if (sceSifLoadModule(acStack_300, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_380, 0, 0x80);
    sprintf(acStack_380, "%s%s", GetRootPath(), "iop\\modhsyn.irx;1");
    StringCorrectPath4Disc(acStack_380, 1);
    if (sceSifLoadModule(acStack_380, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_400, 0, 0x80);
    sprintf(acStack_400, "%s%s", GetRootPath(), "iop\\mcman.irx;1");
    StringCorrectPath4Disc(acStack_400, 1);
    if (sceSifLoadModule(acStack_400, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_480, 0, 0x80);
    sprintf(acStack_480, "%s%s", GetRootPath(), "iop\\mcserv.irx;1");
    StringCorrectPath4Disc(acStack_480, 1);
    if (sceSifLoadModule(acStack_480, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_500, 0, 0x80);
    sprintf(acStack_500, "%s%s", GetRootPath(), "iop\\modsein.irx;1");
    StringCorrectPath4Disc(acStack_500, 1);
    if (sceSifLoadModule(acStack_500, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_580, 0, 0x80);
    sprintf(acStack_580, "%s%s", GetRootPath(), "iop\\fssd.irx;1");
    StringCorrectPath4Disc(acStack_580, 1);
    if (sceSifLoadModule(acStack_580, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_600, 0, 0x80);
    sprintf(acStack_600, "%s%s", GetRootPath(), "iop\\fssdsyth.irx;1");
    StringCorrectPath4Disc(acStack_600, 1);
    if (sceSifLoadModule(acStack_600, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_680, 0, 0x80);
    sprintf(acStack_680, "%s%s", GetRootPath(), "iop\\fsmfstrm.irx;1");
    StringCorrectPath4Disc(acStack_680, 1);
    if (sceSifLoadModule(acStack_680, 0, "") < 0) {
        exit(0);
    }
    memset(acStack_700, 0, 0x80);
    sprintf(acStack_700, "%s%s", GetRootPath(), "iop\\fssdivag.irx;1");
    StringCorrectPath4Disc(acStack_700, 1);
    if (sceSifLoadModule(acStack_700, 0, "") < 0) {
        exit(0);
    }
}
