/* sfh: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
Bool SFH_AnalyHdrComment(SfhObj* sfh, SfhComment* comment) {
    Bool is_ok;
    SfhComment* data = &sfh->header_data->comment;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        memset(comment, 0, sizeof(SfhComment) + 1);
        *comment = *data;
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyByteRate(SfhObj* sfh, Sint32* byte_rate) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        if (sfh->sfm_version < 0x6E) {
            return FALSE;
        }
        *byte_rate = *(Sint32*)(data + 0x4);
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
void* SFH_AnlyElemBitRate(Sfh sfh, Uint8 stream_id, Sint32* elem_bit_rate) {
    Sint32 bit_rate;
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_VIDEO) {
            return FALSE;
        }
        bit_rate = STM_HDR_VID(stream_hdr)->bit_rate;
        *elem_bit_rate = ((bit_rate ^ 0xFFFF) == 0) ? 0 : bit_rate;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyElemChNum(Sfh sfh, Uint8 stream_id, Sint32* elem_ch_num) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_AUDIO) {
            return FALSE;
        }
        *elem_ch_num = STM_HDR_AUD(stream_hdr)->channel_num;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
#define STREAM_HEADER_AUDIO(stream_hdr) ((SFD_AUDIO_STREAM_HEADER*)stream_hdr)

Bool SFH_AnlyElemCodecAud(Sfh sfh, Uint8 stream_id, Sint32* codec_aud) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_AUDIO) {
            return FALSE;
        }
        *codec_aud = STREAM_HEADER_AUDIO(stream_hdr)->codec;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
void* SFH_AnlyElemCodecVid(Sfh sfh, Uint8 stream_id, Sint32* codec_vid) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_VIDEO) {
            return FALSE;
        }
        *codec_vid = STM_HDR_VID(stream_hdr)->codec;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyElemFname(Sfh sfh, Uint8 stream_id, SfhFname* fname) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        memset(fname, 0, sizeof(SfhFname) + 1);
        *fname = stream_hdr->filename;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyElemLayer(Sfh sfh, Uint8 stream_id, Sint32* elem_layer) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_AUDIO) {
            return FALSE;
        }
        if (STM_HDR_AUD(stream_hdr)->codec != 1) {
            return FALSE;
        }
        *elem_layer = STM_HDR_AUD(stream_hdr)->layer;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyElemPicRate(Sfh sfh, Uint8 stream_id, Sint32* elem_pic_rate) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_VIDEO) {
            return FALSE;
        }
        *elem_pic_rate = getPicRate(STM_HDR_VID(stream_hdr)->pic_rate_type);
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
void* SFH_AnlyElemPicSz(Sfh sfh, Uint8 stream_id, Sint32* pic_width, Sint32* pic_height) {
    SfhPicDimensions* pic_size;
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_VIDEO) {
            return FALSE;
        }
        pic_size = &STM_HDR_VID(stream_hdr)->size;
        *pic_width = pic_size->width;
        *pic_width = (*pic_width << 4) | (pic_size->wh >> 4);
        *pic_height = pic_size->wh;
        *pic_height = (*pic_height << 8) |pic_size->height;
        *pic_height &= 0xFFF;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyElemSmpHz(Sfh sfh, Uint8 stream_id, Sint32* elem_sample_hz) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_AUDIO) {
            return FALSE;
        }
        *elem_sample_hz = STM_HDR_AUD(stream_hdr)->sample_hz;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyElemTimStmp(Sfh sfh, Uint8 stream_id, SfhTimestamp* timstmp) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        memset(timstmp, 0, sizeof(SfhTimestamp) + 1);
        *timstmp = stream_hdr->timestamp;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyFtrColType(Sfh sfh, Uint8 stream_id, Sint32* ftr_col_type) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        *ftr_col_type = STM_HDR_VID(stream_hdr)->col_type;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyFtrExpand(Sfh sfh, Uint8 stream_id, Sint32* ftr_expand) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        *ftr_expand = STM_HDR_VID(stream_hdr)->ftr_expand;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
#define SFH_FTR_FIX_FLAG 0x1

Bool SFH_AnlyFtrFixFlg(Sfh sfh, Uint8 stream_id, Sint32* ftr_fix_flg) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        *ftr_fix_flg = STM_HDR_VID(stream_hdr)->flags & SFH_FTR_FIX_FLAG;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyFtrFxType(Sfh sfh, Uint8 stream_id, Sint32* ftr_fx_type) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        if (sfh->sfm_version <= 209) {
            return FALSE;
        }
        *ftr_fx_type = STM_HDR_VID(stream_hdr)->fx_type;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyFtrGopM(Sfh sfh, Uint8 stream_id, Sint32* ftr_gop_m) {
    Sint32 gop_m;
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        gop_m = STM_HDR_VID(stream_hdr)->gop_m;
        *ftr_gop_m = gop_m;
        if (gop_m >= 0x40)
            *ftr_gop_m = -1;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyFtrGopN(Sfh sfh, Uint8 stream_id, Sint32* ftr_gop_n) {
    Sint32 gop_n;
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        gop_n = STM_HDR_VID(stream_hdr)->gop_n;
        *ftr_gop_n = gop_n;
        if (gop_n >= 0x40)
            *ftr_gop_n = -1;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyFtrPicType(Sfh sfh, Uint8 stream_id, Sint32* ftr_pic_type) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        *ftr_pic_type = STM_HDR_VID(stream_hdr)->pic_type;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
#define SFH_FTR_SHC_FIX_FLAG 0x10

Bool SFH_AnlyFtrShcFixFlg(Sfh sfh, Uint8 stream_id, Sint32* ftr_shc_fix_flg) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (!isEnableVidFtr(stream_id, stream_hdr)) {
            return FALSE;
        }
        *ftr_shc_fix_flg = (STM_HDR_VID(stream_hdr)->flags & SFH_FTR_SHC_FIX_FLAG) >> 4;
        return TRUE;
    }
    return stream_hdr;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyHdrSiz(SfhObj* sfh, Sint32* hdr_size) {
    Bool is_ok;
    Sint32* data = sfh->header_data + 0x80;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *hdr_size = *data;
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    char buffer[0x20];
} SfhToolInfo;

Bool SFH_AnlyHdrToolInf(SfhObj* sfh, SfhToolInfo* tool_inf) {
    Bool is_ok;
    SfhToolInfo* data = sfh->header_data + 0x60;
    is_ok = isEffectiveObj(sfh);
    if (is_ok) {
        is_ok = TRUE;
        memset(tool_inf, 0, sizeof(SfhToolInfo) + 1);
        *tool_inf = *data;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    char buffer[0x20];
} SfhToolInfo;


Bool SFH_AnlyHdrToolVer(SfhObj* sfh, Sint32 major_version, Sint32 minor_version) {
    SfhToolInfo tool_inf;
    char pad[0x10]; // Maybe part of SfhToolInfo
    Bool is_ok;

    is_ok = SFH_AnlyHdrToolInf(sfh, &tool_inf);
    if (is_ok) {
        is_ok = getToolVer(&tool_inf, major_version, minor_version) != 0;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyMaxFrmNum(SfhObj* sfh, Sint32* max_frm_num) {
    Bool is_ok;
    SFD_ELEM_HEADER* hdr_elem = &sfh->header_data->hdr_elem;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *max_frm_num = hdr_elem->max_frame_num;
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyMaxPlyLenAud(SfhObj* sfh, Sint32* max_ply_len_aud) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *max_ply_len_aud = *(Sint32*)(data + 0x8);
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyMaxPlyLenVid(SfhObj* sfh, Sint32* max_ply_len_vid) {
    Bool is_ok;
    SFD_ELEM_HEADER* hdr_elem = &sfh->header_data->hdr_elem;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *max_ply_len_vid = hdr_elem->max_ply_len_video;
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyNumElemAud(SfhObj* sfh, Sint32* num_elem_aud) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_aud = *(Uint8*)(data + 0x1);
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyNumElemPrv(SfhObj* sfh, Sint32* num_elem_prv) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_prv = *(Uint8*)(data + 0x3);
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyNumElemTot(SfhObj* sfh, Sint32* num_elem_tot) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_tot = *(Uint8*)(data);
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
Bool SFH_AnlyNumElemVid(SfhObj* sfh, Sint32* num_elem_vid) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_vid = *(Uint8*)(data + 0x2);
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyPackSiz(SfhObj* sfh, Sint32* pack_size) {
    Bool is_ok;
    SFD_PACKET_HEADER* hdr_pket = &sfh->header_data->hdr_pket;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *pack_size = hdr_pket->pack_size;
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyPackType(SfhObj* sfh, Sint32* pack_type) {
    Bool is_ok;
    SFD_PACKET_HEADER* hdr_pket = &sfh->header_data->hdr_pket;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *pack_type = hdr_pket->pack_type;
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlyPketSizLen(SfhObj* sfh, Sint32* pket_size_len) {
    Bool is_ok;
    SFD_PACKET_HEADER* hdr_pket = &sfh->header_data->hdr_pket;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *pket_size_len = hdr_pket->pack_size_len;
        return TRUE;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
typedef struct {
    char buffer[0xC];
} SfhFname;

Bool SFH_AnlySfdFname(SfhObj* sfh, SfhFname* fname) {
    Bool is_ok;
    SfhFname* data;

    data = sfh->header_data + 0x40;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        is_ok = TRUE;
        memset(fname, 0, sizeof(SfhFname) + 1);
        *fname = *data;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFH_AnlySfdTimStmp(SfhObj* sfh, SfhTimestamp* timstmp) {
    Bool is_ok;
    SFD_HEADER* hdr;
    SfhTimestamp* timestamp_data;

    hdr = sfh->header_data;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        is_ok = TRUE;
        memset(timstmp, 0, sizeof(SfhTimestamp) + 1);
        timestamp_data = &hdr->timestamp;
        *timstmp = *timestamp_data;
    }
    return is_ok;
}

// cc: ee-gcc2.96 -O2
Bool SFH_CheckStructSiz(Sfh sfh) {
    return sfh == 2;
}

// cc: ee-gcc2.96 -O2
extern char SFH_sbver_str[];

char* SFH_GetSbverStr(void) {
    return &SFH_sbver_str;
}
