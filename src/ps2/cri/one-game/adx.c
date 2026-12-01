/* adx: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADX_DecodeInfo(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk) 
{
    Sint32 temp;
    
    if (ibuflen < 16) 
    {
        return -1;
    }
    
    temp = (Uint8)ibuf[1] | ((Uint8)ibuf[0] << 8);
    
    if (temp != 0x8000) 
    {
        return -2;
    }
    
    *dlen = ((Uint8)ibuf[3] | ((Uint8)ibuf[2] << 8)) + 4;
    
    *code = ibuf[4];
    
    *blksize = ibuf[5];
    
    *bps = ibuf[6];
    
    *nch = ibuf[7];
    
    *sfreq = ((Uint8)ibuf[8] << 24) | ((Uint8)ibuf[9] << 16) | ((Uint8)ibuf[10] << 8) | (Uint8)ibuf[11];
    
    *total_nsmpl = ((Uint8)ibuf[12] << 24) | ((Uint8)ibuf[13] << 16) | ((Uint8)ibuf[14] << 8) | (Uint8)ibuf[15];

    *nsmpl_blk = ((*blksize - 2) * 8) / *bps;

    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define BSWAP_U32(_val) ((Uint32)(((_val & 0xFF000000) >> 24) | ((_val << 24) & 0xFF000000) | (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00))))
#define BSWAP_S32(_val) ((Sint32)(((_val & 0xFF000000) >> 24) | ((_val << 24) & 0xFF000000) | (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00))))

#define BSWAP_U16(_val) ((Uint16)((((_val & 0xFF00) >> 8)) | (((_val & 0xFF) << 8) & 0xff00)))
#define BSWAP_S16(_val) ((Sint16)((((_val & 0xFF00) >> 8)) | (((_val & 0xFF) << 8) & 0xff00)))

#define READ_S32(_p, _off) (Sint32)(((_p)[_off + 0] << 0x18) | ((_p)[_off + 1] << 0x10) | ((_p)[_off + 2] << 0x08) | ((_p)[_off + 3] << 0x00))
#define READ_U16(_p, _off) (Uint16)(((_p)[_off + 0] << 0x08) | ((_p)[_off + 1] << 0x00))
#define READ_S16(_p, _off) (Sint16)(((_p)[_off + 0] << 0x08) | ((_p)[_off + 1] << 0x00))
#define offsetof(type, member) ((size_t) &((type *)0)->member)

typedef struct {
    Uint16 magic;
    Sint16 copyright_offset;
    Uint8 encoding_type;
    Uint8 block_size;
    Uint8 sample_bitdepth;
    Uint8 channel_count;
    Sint32 sample_rate;
    Sint32 total_samples;
} ADXHeader;

Sint32 ADX_DecodeInfo(
    ADXHeader* hdr, 
    Sint32 arg1, 
    Sint16* audio_offset, 
    Sint8* encoding_type, 
    Sint8* sample_bitdepth, 
    Sint8* block_size, 
    Sint8* channel_count, 
    Sint32* sample_rate,
    Sint32* total_samples,  // sp + 0
    Sint32* samples_per_block  // sp + 8
) {
    if (arg1 < 16) {
        return -1;
    }

    if (READ_U16((Uint8*)hdr, offsetof(ADXHeader, magic)) != 0x8000) {
        return -2;
    }

    *audio_offset = READ_S16((Uint8*)hdr, offsetof(ADXHeader, copyright_offset)) + 4;
    *encoding_type = hdr->encoding_type;
    *block_size = hdr->block_size;
    *sample_bitdepth = hdr->sample_bitdepth;
    *channel_count = hdr->channel_count;
    *sample_rate = READ_S32((Uint8*)hdr, offsetof(ADXHeader, sample_rate));
    *total_samples = READ_S32((Uint8*)hdr, offsetof(ADXHeader, total_samples));

    if (*sample_bitdepth == 0) {
        *samples_per_block = 0;
    } else {
        *samples_per_block = (*block_size - 2) * 8 / *sample_bitdepth;
    }
    
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2 -Wunused
#define READ16(_p, _off) (((Uint8 *)_p)[_off * 2 + 1] | ((((Uint16 *)_p)[_off] << 8) & ~0xFF))
#define REORDER32(_val) ((Uint32)_val >> 24) | (_val << 24) | (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00))

#define BSWAP_U32(_val) ((Uint32)(((_val & 0xFF000000) >> 24) | ((_val << 24) & 0xFF000000) | (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00))))
#define BSWAP_S32(_val) ((Sint32)(((_val & 0xFF000000) >> 24) | ((_val << 24) & 0xFF000000) | (((_val << 8) & 0xFF0000) | ((_val >> 8) & 0xFF00))))

#define BSWAP_U16(_val) ((Uint16)((((_val & 0xFF00) >> 8)) | ((_val << 8) & 0xff00)))
#define BSWAP_S16(_val) ((Sint16)((((_val & 0xFF00) >> 8)) | ((_val << 8) & 0xff00)))

#define READ_MAGIC(_p) (((_p)[0] << 0x18) | ((_p)[1] << 0x10) | ((_p)[3] << 0x00) | ((_p)[2] << 0x08))

typedef struct {
    char pad0[0x10];
} ADX_UNK;

Sint32 ADX_DecodeInfoAinf(Uint8* hdr, Sint32 arg1, Sint32* arg2, ADX_UNK* arg3, Sint16* arg4, Sint16* arg5) {
    Uint8 version;
    Sint8 flags;
    Sint32 temp_a2;
    Sint32 temp_t1;
    Sint32 err;
    Uint32 magic;

    *arg2 = 0;
    err = ADX_DecodeInfoExVer(hdr, arg1, &version, &flags);

    if (err != 0) {
        return err;
    }

    temp_a2 = 0x3C;

    if (version == 4) {
        temp_a2 = 0x48;
    }
    
    if (arg1 < temp_a2) {
        return -1;
    }

    if (BSWAP_U16(((Uint16*)hdr)[0]) != 0x8000) {
        return -2;    
    }

    if (BSWAP_S16(((Sint16*)hdr)[1]) < (temp_a2 - 4)) {
        return -1;
    }

    temp_t1 = (version != 4) ? 0x14 : 0x20;
    temp_t1 += 4;

    magic = hdr[temp_t1 + 0] << 0x18 |
            hdr[temp_t1 + 1] << 0x10 |
            hdr[temp_t1 + 2] << 0x08 |
            hdr[temp_t1 + 3] << 0x00;
    temp_t1 += 4;
    
    // 'AINF' magic
    if (magic != 0x41494E46) {
        return -2;
    }

    *arg2 = BSWAP_S32(((Sint32*)(hdr + temp_t1))[0]);
    temp_t1 += 4;

    memcpy(arg3, hdr + temp_t1, sizeof(ADX_UNK));
    temp_t1 += sizeof(ADX_UNK);

    *arg4 = BSWAP_S16(((Sint16*)(hdr + temp_t1))[0]);
    temp_t1 += 4;

    arg5[0] = BSWAP_S16(((Sint16*)(hdr + temp_t1))[0]);
    temp_t1 += 2;
    
    arg5[1] = BSWAP_S16(((Sint16*)(hdr + temp_t1))[0]);
    temp_t1 += 2;

    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
#define BSWAP_U16_EX(_val) (Uint16)(((_val & 0xFF00) >> 8) | ((_val << 8) & 0xFF00)) 

const Float32 AdxQtblFloat0[256] = 
{ 
          0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,
          0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f, 
      65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,
      65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,
     131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,
     131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,
     196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,
     196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,
     262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,
     262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,
     327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,
     327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,
     393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,
     393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,
     458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,
     458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,
    -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f,
    -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f,
    -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f,
    -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f,
    -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f,
    -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f,
    -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f,
    -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f,
    -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f,
    -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f,
    -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f,
    -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f,
    -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f,
    -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f,
     -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,
     -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f
};

const Float32 AdxQtblFloat1[256] = 
{
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f
};

// 100% matching!
Sint32 ADX_DecodeMonoFloat(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 k0, Sint16 k1)
{
	Sint32 qsig;
	Sint32 dt16;
	Float32 gain;
	Float32 kf0;
	Float32 kf1;
	Float32 d0_l;
	Float32 d1_l;
	Float32 qsigf;
	Sint32 sno;
	Sint32 blkno2;
	Uint8 *ibufdt;
	Sint16 code;
    Float32 dt_l;

    ibufdt = (Uint8*)ibuf;
    
    d0_l = dly_l[0] * 65536;
    d1_l = dly_l[1] * 65536;
    
    kf0 = (k0 * 16) / 65536.0f;
    kf1 = (k1 * 16) / 65536.0f;
    
    for (blkno2 = 0; blkno2 < nblk; blkno2++) 
    {
        code = BSWAP_U16_EX(*(Uint16*)ibufdt);
        
        if ((code & 0x8000)) 
        {
            return blkno2;
        }
        
        gain = (code & 0x1FFF) + 1;
        
        ibufdt += 2;
        
        for (sno = 0; sno < 32; sno += 2)
        {
            qsig = *ibufdt++;
            
            qsigf = AdxQtblFloat0[qsig];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt16 = d0_l;
            
            *obuf_l++ = dt16 >> 16;
            
            qsigf = AdxQtblFloat1[qsig];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt16 = d0_l;
            
            *obuf_l++ = dt16 >> 16;
        }
    }
    
    dly_l[0] = (Sint32)d0_l >> 16;
    dly_l[1] = (Sint32)d1_l >> 16;
    
    return nblk;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 ADX_DecodeSteFloatAsMono(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1);                     
Sint32 ADX_DecodeSteFloatAsSte(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1);                     
Sint32 adx_decode_output_mono_flag;

// 100% matching!
Sint32 ADX_DecodeSteFloat(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1)
{
    if (adx_decode_output_mono_flag == 0)
    {
        return ADX_DecodeSteFloatAsSte(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
    }
    
    return ADX_DecodeSteFloatAsMono(ibuf, nblk, obuf_l, dly_l, obuf_r, dly_r, k0, k1);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
#define BSWAP_U16_EX(_val) (Uint16)(((_val & 0xFF00) >> 8) | ((_val << 8) & 0xFF00)) 

const Float32 AdxQtblFloat0[256];
const Float32 AdxQtblFloat1[256];

// 100% matching!
Sint32 ADX_DecodeSteFloatAsMono(Sint8 *ibuf, Sint32 nblk, Sint16 *obuf_l, Sint16 *dly_l, Sint16 *obuf_r, Sint16 *dly_r, Sint16 k0, Sint16 k1) 
{
	Sint32 qsig;
	Sint32 qsig_r;
	Sint32 dt16;
	Float32 gain;
	Float32 gain_r;
	Float32 kf0;
	Float32 kf1;
	Float32 d0_l;
	Float32 d1_l;
	Float32 d0_r;
	Float32 d1_r;
	Float32 qsigf;
	Float32 qsigf_r;
	Sint32 sno;
	Sint32 blkno2;
	Uint8 *ibufdt;
	Uint8 *ibufdt_r;
	Sint16 code;
    Float32 dt_l;
    Float32 dt_r;

    d0_l = dly_l[0] * 65536;
    d1_l = dly_l[1] * 65536;
    
    d0_r = dly_r[0] * 65536;
    d1_r = dly_r[1] * 65536;
    
    kf0 = (k0 * 16) / 65536.0f;
    kf1 = (k1 * 16) / 65536.0f;
    
    ibufdt_r = (Uint8*)ibuf;
    
    for (blkno2 = 0; blkno2 < (nblk / 2); blkno2++) 
    {
        ibufdt = ibufdt_r;
        
        ibufdt_r += 18;
        
        code = BSWAP_U16_EX(*(Uint16*)ibufdt);
        
        if ((code & 0x8000)) 
        {
            return blkno2 * 2;
        }
        
        gain = (code & 0x1FFF) + 1;
        
        code = BSWAP_U16_EX(*(Uint16*)ibufdt_r);
        
        if ((code & 0x8000))
        {
            return blkno2 * 2;
        }

        gain_r = (code & 0x1FFF) + 1;
        
        ibufdt += 2;
        ibufdt_r += 2;
        
        for (sno = 0; sno < 32; sno += 2)
        {
            qsig = *ibufdt++;
            qsigf = AdxQtblFloat0[qsig];
            
            qsig_r = *ibufdt_r++;
            qsigf_r = AdxQtblFloat0[qsig_r];

            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            
            d1_r = d0_r;
            d0_r = dt_r;
            
            dt16 = (Sint32)((d0_l + d0_r) * 0.7f) >> 16;
            
            *obuf_l++ = *obuf_r++ = dt16;
            
            qsigf = AdxQtblFloat1[qsig];
            qsigf_r = AdxQtblFloat1[qsig_r];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            
            d1_l = d0_l;
            d0_l = dt_l;
            
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            
            d1_r = d0_r;
            d0_r = dt_r;
            
            dt16 = (Sint32)((d0_l + d0_r) * 0.7f) >> 16;
            
            *obuf_l++ = *obuf_r++ = dt16;
        }
    }
    
    dly_l[0] = (Sint32)d0_l >> 16;
    dly_l[1] = (Sint32)d1_l >> 16;
    
    dly_r[0] = (Sint32)d0_r >> 16;
    dly_r[1] = (Sint32)d1_r >> 16;
    
    return nblk;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
#define BSWAP_U16_EX(_val) (Uint16)(((_val & 0xFF00) >> 8) | ((_val << 8) & 0xFF00)) 

/* rdata 40 */ extern const Float32 AdxQtblFloat0[256];
/* rdata 440 */ extern const Float32 AdxQtblFloat1[256];

Sint32 ADX_DecodeSteFloatAsSte(/* a0 4 */ Sint8 *ibuf, /* t7 15 */ Sint32 nblk, /* a2 6 */ Sint16 *obuf_l, /* t5 13 */ Sint16 *dly_l, /* t0 8 */ Sint16 *obuf_r, /* t6 14 */ Sint16 *dly_r, /* t2 10 */ Sint16 k0, /* t3 11 */ Sint16 k1) {
	/* a0 4 */ Sint32 qsig;
	/* v1 3 */ Sint32 qsig_r;
	/* v1 3 */ Sint32 dt16;
	/* f15 53 */ Float32 gain;
	/* f12 50 */ Float32 gain_r;
	/* f13 51 */ Float32 kf0;
	/* f14 52 */ Float32 kf1;
	/* f8 46 */ Float32 d0_l;
	/* f11 49 */ Float32 d1_l;
	/* f9 47 */ Float32 d0_r;
	/* f10 48 */ Float32 d1_r;
	/* f4 42 */ Float32 qsigf;
	/* f7 45 */ Float32 qsigf_r;
	/* a3 7 */ Sint32 sno;
	/* t4 12 */ Sint32 blkno2;
	/* a1 5 */ Uint8 *ibufdt;
	/* t2 10 */ Uint8 *ibufdt_r;
	/* a0 4 */ Sint16 code; Float32 dt_l, dt_r;

    d0_l = dly_l[0] * 0x10000;
    d1_l = dly_l[1] * 0x10000;
    d0_r = dly_r[0] * 0x10000;
    d1_r = dly_r[1] * 0x10000;
    kf0 = k0 * 0x10 / 65536.0f;
    kf1 = k1 * 0x10 / 65536.0f;
    
    ibufdt_r = ibuf;
    for (blkno2 = 0; blkno2 < nblk / 2; blkno2++) {
        ibufdt = ibufdt_r;
        ibufdt_r += 0x12;
        
        code = BSWAP_U16_EX(((Uint16*)ibufdt)[0]);
        if (code & 0x8000) return blkno2 * 2;
        
        gain = (code & 0x1fff) + 1;
        
        code = BSWAP_U16_EX(((Uint16*)ibufdt_r)[0]);
        if (code & 0x8000) return blkno2 * 2;

        gain_r = (code & 0x1fff) + 1;
        
        ibufdt += 2;
        ibufdt_r += 2;
        for (sno = 0; sno < 0x20; sno += 2) {
            qsig = *ibufdt++;
            qsigf = AdxQtblFloat0[qsig];
            
            qsig_r = *ibufdt_r++;
            qsigf_r = AdxQtblFloat0[qsig_r];

            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            d1_l = d0_l;
            d0_l = dt_l;
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            d1_r = d0_r;
            d0_r = dt_r;
            
            dt16 = d0_l;
            *obuf_l++ = dt16 >> 0x10;
            dt16 = d0_r;
            *obuf_r++ = dt16 >> 0x10;

            qsigf = AdxQtblFloat1[qsig];
            qsigf_r = AdxQtblFloat1[qsig_r];
            
            dt_l = (kf0 * d0_l) + (kf1 * d1_l) + (qsigf * gain);
            d1_l = d0_l;
            d0_l = dt_l;
            dt_r = (kf0 * d0_r) + (kf1 * d1_r) + (qsigf_r * gain_r);
            d1_r = d0_r;
            d0_r = dt_r;
            dt16 = d0_l;
            *obuf_l++ = dt16 >> 0x10;
            dt16 = d0_r;
            *obuf_r++ = dt16 >> 0x10;
        }
    }
    dly_l[0] = ((Sint32)d0_l) >> 0x10;
    dly_l[1] = ((Sint32)d1_l) >> 0x10;
    dly_r[0] = ((Sint32)d0_r) >> 0x10;
    dly_r[1] = ((Sint32)d1_r) >> 0x10;
    
    return nblk;
}

// cc: mwcps2-3.0b52-030722 -O0,p -sdatathreshold 128 -sym on -str readonly -fl divbyzerocheck
s32 adx_now_playend() {
    bgm_exe.state = ADXT_GetStat(adxt);

    if (bgm_exe.state == ADXT_STAT_PLAYEND) {
        return 1;
    }

    return 0;
}

// cc: mwcps2-3.0b52-030722 -O0,p -sdatathreshold 128 -sym on -str readonly -fl divbyzerocheck
extern ADXT adxt;

s32 adx_now_playing() {
    bgm_exe.state = ADXT_GetStat(adxt);

    if ((bgm_exe.state == 3) || (bgm_exe.state == 4)) {
        return 1;
    }

    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
const Float32 AdxQtblFloat[16] = 
{
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f    
};
const Float32 AdxQtblFloat0[256] = 
{ 
          0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,
          0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f,       0.0f, 
      65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,
      65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,   65536.0f,
     131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,
     131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,  131072.0f,
     196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,
     196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,  196608.0f,
     262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,
     262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,  262144.0f,
     327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,
     327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,  327680.0f,
     393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,
     393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,  393216.0f,
     458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,
     458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,  458752.0f,
    -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f,
    -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f, -524288.0f,
    -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f,
    -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f, -458752.0f,
    -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f,
    -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f, -393216.0f,
    -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f,
    -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f, -327680.0f,
    -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f,
    -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f, -262144.0f,
    -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f,
    -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f, -196608.0f,
    -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f,
    -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f, -131072.0f,
     -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,
     -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f,  -65536.0f
};
const Float32 AdxQtblFloat1[256] = 
{
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f,
          0.0f,   65536.0f,  131072.0f,  196608.0f,  262144.0f,  327680.0f,  393216.0f,  458752.0f,
    -524288.0f, -458752.0f, -393216.0f, -327680.0f, -262144.0f, -196608.0f, -131072.0f,  -65536.0f
};

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
Sint32 ADX_ScanInfoCode(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen)
{
	Sint16 code;
	Sint32 ptr;
	Sint32 minptr;

    minptr = 0x7FFFFFFF;
    
    code = 0x80;
    
    for (ptr = 0; ptr < (ibuflen - 1); ptr += 2) 
    {
        if (*(Sint16*)&ibuf[ptr] == code) 
        {
            minptr = (ptr < minptr) ? ptr : minptr;
            break;
        }
    }
    
    if (minptr != 0x7FFFFFFF) 
    {
        *dlen = minptr;
        
        return 0;
    } 
    else 
    {
        *dlen = 0;
        
        return -1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 adx_decode_output_mono_flag;

// 100% matching!
void ADX_SetDecodeSteAsMonoSw(Sint32 flag)
{
    adx_decode_output_mono_flag = flag;
}
