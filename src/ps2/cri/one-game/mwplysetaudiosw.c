/* mwplysetaudiosw: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
typedef enum {
	SFD_COND_BPIC_SKIP			= 0x4,
	SFD_COND_AUDO_SW			= 0x6,
	SFD_COND_EMPTY_BPIC_SKIP 	= 0x7,
	SFD_COND_SYNC_MODE			= 0xF,
	SFD_COND_VHZ				= 0x1B,
	SFD_COND_VIDEO_CHANNEL		= 0x1D,
	SFD_COND_AUDIO_CHANNEL		= 0x1E,
	SFD_COND_DEC_EXEC_CB		= 0x24,
	SFD_COND_DEC_SKIP_CB		= 0x25,
	SFD_COND_NEVER_SKIP			= 0x27,
	SFD_COND_FRM_TIMING			= 0x2C,
	SFD_COND_LIMIT_TIME 		= 0x36,
} SfdCond;


void mwPlySetAudioSw(MWPLY mwply, Sint32 audio_sw) {
    if (!MWSFD_IsEnableHndl()) {
        MWSFSVM_Error("E1122617 mwPlySetAudioSw: handle is invalid.");
        return;
    }
    SFD_SetCond(mwply->sfply, SFD_COND_AUDO_SW, audio_sw);
}
