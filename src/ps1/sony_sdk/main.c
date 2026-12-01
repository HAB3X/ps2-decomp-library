/* main: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
static void CdCmd_UnusedStub1(void)
{
}

// cc: MASPSX
static void CdCmd_UnusedStub2(void)
{
}

// cc: gcc 2.8.1
void SpuGetReverbModeType(s32 *a) {
    *a = s_spuReverbMode;
}

// cc: gcc 2.8.1
s32 func_80014544(void) {
    return *s_gpuStatusReg;
}

// cc: gcc 2.8.1
void func_80014D3C(void) {
}

// cc: gcc 2.8.1
void func_8001A084(Unk8001A084 *a) {
    a->prevCmd = a->cmd;
    a->cmd = 0;
}

// cc: gcc 2.8.1
void func_8001BCCC(Unk8001A084 *a) {
    a->cmd = 0x45;
    a->cmdArgs = 0;
    a->cmdHasArg = 0;
}

// cc: gcc 2.8.1
void func_8001BCE0(Unk8001A084 *a, u8 b) {
    a->cmd = 0x4C;
    a->cmdArgs = (s32)&a->cmdArg;
    a->cmdArg = b;
    a->cmdHasArg = 1;
}

// cc: gcc 2.8.1
void func_8001BD00(Unk8001A084 *a, u8 b) {
    a->cmd = 0x46;
    a->cmdArgs = (s32)&a->cmdArg;
    a->cmdArg = b;
    a->cmdHasArg = 1;
}

// cc: gcc 2.8.1
void func_8001BD20(Unk8001A084 *a, u8 b) {
    a->cmd = 0x47;
    a->cmdArgs = (s32)&a->cmdArg;
    a->cmdArg = b;
    a->cmdHasArg = 1;
}

// cc: gcc 2.8.1
void func_8001BD40(Unk8001A084 *a) {
    a->cmd = 0x4B;
    a->cmdArgs = 0;
    a->cmdHasArg = 0;
}

// cc: gcc 2.8.1
s32 func_8001E698(char *a, char *b) {
    return strncmp(a, b, 12) == 0;
}

// cc: psyq.
void func_80029118(void) {
}

// cc: MASPSX
void handleSoftFloatTrap(void) {
}

// cc: MASPSX
double sqrtDouble(double x) {
    double r;
    double s;

    if (x <= 0) {
        return 0;
    }
    if (x > 1.0) {
        r = x;
    } else {
        r = 1.0;
    }
    do {
        s = r;
        r = (x / s + s) * 0.5;
    } while (r < s);
    return s;
}
