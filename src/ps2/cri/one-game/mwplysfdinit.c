/* mwplysfdinit: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -g2 -G0
typedef struct {
    /* 0x0 */ void* tr_entry;
    /* 0x4 */ void* sfd_handles_heap;
    /* 0x8 */ Sint32 max_handles;
    /* 0xC */ Sint32 video_frequency;
} SfdInitPrm; // Size: 0x10

extern void* MWSFLIB_SfdErrFunc;
extern SfdInitPrm mwsfd_initsfdpara;

Sint32 mwPlySfdInit(Sint32 video_frequency) {
    Sint32 result;
    SfdInitPrm iprm = mwsfd_initsfdpara;
    iprm.video_frequency = video_frequency;

    if (SFD_IsVersionCompatible("1.820", 0x8398) != TRUE) {
        MWSFSVM_Error("E011081 mwPlySfdInit: Not compatible SFD Version.");
        return NG;
    }
    
    if (SFD_Init(&iprm) != OK) {
        return MWSFLIB_SetErrCode(-0x12D);
    }
    
    result = SFD_SetErrFn(NULL, &MWSFLIB_SfdErrFunc, NULL);
    if (result != OK) {
        result = MWSFLIB_SetErrCode(-0x12F);
    }
    return result;
}
