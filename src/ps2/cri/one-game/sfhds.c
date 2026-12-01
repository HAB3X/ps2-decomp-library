/* sfhds: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void SFHDS_Finish(void) {
    SFH_Finish();
}

// cc: ee-gcc2.96 -O2
void SFHDS_FinishFhd(SFHDS sfhds) {
    sfhds->status = 0;
    sfhds->byte_rate = 0;
    sfhds->header_data_size = 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g3
Sint32 SFHDS_GetColType(SF_PLY_OBJ* sfd) {
    SFHDS_VIDEO_INFO* vid_inf = &sfd->file_header.video;

    if (sfd->file_header.status == 0) {
        return -1;
    }
    
    if (vid_inf->has_ftr_info != 0) {
        return vid_inf->ftr_col_type;
    }
    
    return -1;
}

// cc: ee-gcc2.96 -O2 -G0 -g3
Sint32 SFHDS_GetMuxVerNum(SF_PLY_OBJ* sfd) {
    SFHDS_Fhd* fhdr = &sfd->file_header;
    if (sfd->file_header.status == 0) {
        return 0;
    }
    return (fhdr->major_version * 100) + fhdr->minor_version;
}

// cc: ee-gcc2.96 -O2
Sint32 SFHDS_GetPketLenField(void) {
    return 2;
}

// cc: ee-gcc2.96 -O2
#define MAX_SFHDS_OBJ 32
extern SfhObj sfhds_sfhlib_work[MAX_SFHDS_OBJ];

void SFHDS_Init(void) {
    SFH_Init(MAX_SFHDS_OBJ, &sfhds_sfhlib_work);
}

// cc: ee-gcc2.96 -O2
typedef struct {
    Sint32 status;
    Sint32 major_version;
    Sint32 minor_version;
    Sint32 byte_rate;
    Sint32 header_size;
    Sint32 pack_type;
    Sint32 packet_size_len;
    Sint32 packet_size;
    Sint32 num_elem_total;
    Sint32 num_audio_channels;
    Sint32 num_video_channels;
    Sint32 num_elem_prv;
    Sint32 max_ply_len_aud;
    Sint32 max_ply_len_vid;
    Sint32 max_num_frames;
    Sint32 stream_0xBD;
    Sint32 stream_0xBF;
    Sint32 audio_stream_id;
    Sint32 video_stream_id;
    Sint32 audio_codec;
    Sint32 audio_layer;
    Sint32 audio_channel_num;
    Sint32 audio_sample_hz;
    Sint32 video_codec;
    Sint32 video_bit_rate;
    Sint32 video_pic_width;
    Sint32 video_pic_height;
    Sint32 video_pic_rate;
    Sint32 has_ftr_info;
    Sint32 ftr_col_type;
    Sint32 ftr_pic_type;
    Sint32 ftr_fix_flag;
    Sint32 ftr_shc_fix_flag;
    Sint32 ftr_expand;
    Sint32 ftr_gop_n;
    Sint32 ftr_gop_m;
    Sint32 header_data_size;
    Sint32 header_data;
} SFHDS_Fhd;

typedef SFHDS_Fhd *SFHDS;

void SFHDS_InitFhd(SFHDS sfhds) {
    sfhds->status = 0;
    sfhds->major_version = 0;
    sfhds->minor_version = 0;
    sfhds->byte_rate = 0;
    sfhds->header_data_size = 0;
}
