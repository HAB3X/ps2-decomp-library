/* o2: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc2.7.2
s32 CdCheckStatusAndRead(void) {
    u8 sp10;
    s32 var_v0;

    if (D_80070518 != 0) {
        D_80070528 = 1;
        UpdateCdAudioPlayback();
        return 1;
    }
    if (D_8006DF10[0] != 0) {
        var_v0 = 1;
        if (D_8006DF14 >= D_8006DF18) {
            sp10 = 0x80;
            func_8005EAC8();
            CdExecuteCommandWithRetryAsync(0xE, &sp10, 0);
            SetGlobalBC04((s32) &func_80015818);
            do {

            } while (CdSync(1, NULL) != 2);
            CdExecuteCommandWithRetryAsync(2, &D_8006DF08, 0);
            D_8006DF14 = 0;
            func_80061208(D_8006DF04, D_8006DF0C, 0x80);
            return 1;
        }
        return var_v0;
    }
    var_v0 = CdSync(1, NULL) != 2;
    return var_v0;
}

// cc: gcc2.7.2
void CdSubsystemInitializationAndFirstRead(void) {
    char sp10;

    sp10 = 0x80;
    func_8005EAC8();
    CdExecuteCommandWithRetryAsync(0xE, &sp10, 0);
    SetGlobalBC04(&func_80015818);
    D_8006DF00 = 0x1F4;
    StartAsyncCdReadStream(0x1F4, D_80013114, 0x800, 0);
    MemCpy16Byte(&D_800722C0, D_80013114, 0x620);
}

// cc: gcc2.7.2
int CdSync(int mode, unsigned char *result)
{
    return CdSyncWithInterruptHandler(mode, result);
}

// cc: gcc2.7.2
int GteWorldToScreenTransform(int *output, const int *world, int shift)
{
    register unsigned int address asm("$7");
    register int x asm("$1");
    register int y asm("$2");
    register int z asm("$3");
    register int w3 asm("$8");
    register int w4 asm("$9");
    address = (unsigned int)D_8006E0E0;
    asm("" : "=r"(address) : "0"(address));
    x = *(int *)(address + 0); y = *(int *)(address + 4); z = *(int *)(address + 8);
    w3 = *(int *)(address + 12); w4 = *(int *)(address + 16);
    GTE_SET_ROTATION_WORDS(x, y, z, w3, w4);
    GTE_ZERO_TRANSLATION();
    w4 = *(int *)(address + 0x28);
    w3 = *(int *)(address + 0x30);
    address = *(unsigned int *)(address + 0x2C);
    x = world[0]; y = world[1]; z = world[2];
    x -= w4; x >>= shift;
    GTE_LOAD_V0_Z(x);
    y = (int)address - y; y >>= shift;
    z = w3 - z; z >>= shift;
    z <<= 16; y &= 0xFFFF; y |= z;
    GTE_RTPS_PACKED_XY(y);
    GTE_READ_SCREEN_MAC3(x, z);
    y = x << 16; y >>= 16; x >>= 16; z <<= shift;
    output[0] = y; output[1] = x; output[2] = z;
    return y;
}

// cc: gcc2.7.2
void SpuInitialize(void)
{
    func_80056CD8(0);
}
