/* sftim: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -g2 -G0
extern Sint32 sftim_a_sample;
extern Sint32 sftim_as_pts;

Sint32 SFTIM_GetAudioStartSample(SFTIM sftim, Sint32 sample_frequency) {
    Sint32 audio_start_sample;
    
    if (sftim->audio_sample_presentation_timestamp < 0) {
        return -1;
    }
    audio_start_sample = UTY_MulDiv(sftim->audio_sample_presentation_timestamp, sample_frequency, 22500);
    sftim_as_pts = sftim->audio_sample_presentation_timestamp;
    sftim_a_sample = audio_start_sample;
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    /* 0x0 */ Uint32 field_0x0;
    /* 0x4 */ Uint32 field_0x4;
    /* 0x8 */ Sint32 video_sample_rate_hz;
} SfdTime;

void SFTIM_Init(SfdTime* time, Sint32 sample_rate_hz) {
    time->field_0x0 = 0;
    do { time->video_sample_rate_hz = sample_rate_hz; } while(0);
    time->field_0x4 = 0;
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
    /* 0x8  */ undefined4 field_0x8;
    /* 0xC  */ undefined4 field_0xC;
    /* 0x10 */ undefined4 field_0x10;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
} SfdTimeCode;

void SFTIM_InitTcode(SfdTimeCode* tcode) {
    tcode->field_0x0 = 0;
    tcode->field_0x4 = 0;
    tcode->field_0x8 = 0;
    tcode->field_0xC = 0;
    tcode->field_0x10 = 0;
    tcode->field_0x14 = 0;
    tcode->field_0x18 = 0;
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
    /* 0x8  */ undefined4 field_0x8;
    /* 0xC  */ undefined4 field_0xC;
    /* 0x10 */ undefined4 field_0x10;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
} SfdTimeCode;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ SfdTimeCode time_code;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
} SfdTtu;

void SFTIM_InitTcode(SfdTimeCode* tcode);

void SFTIM_InitTtu(SfdTtu* ttu, s32 arg1) {
    ttu->field_0x0 = 0;
    SFTIM_InitTcode(&ttu->time_code);
    ttu->field_0x20 = arg1;
    ttu->field_0x24 = 1;
}

// cc: ee-gcc2.96 -O2
typedef struct {
	char _pad[0xCB8];
	/* 0xCB8  */ SF_TIM_OBJ sftim;
} SF_PLY_OBJ;

void SFTIM_SetSpeed(SF_PLY_OBJ* sfd, Sint32 speed) {
    sfd->sftim.speed = speed;
}

// cc: ee-gcc2.96 -O2 -g2
void SFTIM_SetStartTime(SFTIM sftim, Sint32 start_sample, Sint32 sample_frequency) {
    sftim->start_sample = start_sample;    
    sftim->sample_frequency = sample_frequency;
}
