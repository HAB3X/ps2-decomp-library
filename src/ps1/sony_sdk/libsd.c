/* libsd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.8.1-psx
void SdSetTableSize(void* arg0, s32 arg1, s32 arg2) {}

// cc: gcc-2.8.1-psx
s32 SdSpuMalloc(s32 size)
{
    s32 i;
    s32 bytesToNextAlloc;
    u32 addr;

    addr = 0x1010;

    if (sd_spu_alloc[0].addr_0 == 0)
    {
        if (addr + size < 0x80000 - sd_reverb_area_size[sd_reverb_mode])
        {
            sd_spu_alloc[0].addr_0 = addr;
            sd_spu_alloc[0].size_4 = size;

            sd_alloc_sort();
            return addr;
        }

        return -1;
    }

    for (i = 0; i < 16; i++)
    {
        if (sd_spu_alloc[i].size_4 == 0)
        {
            if ((addr + size) < (0x80000 - sd_reverb_area_size[sd_reverb_mode]))
            {
                sd_spu_alloc[i].addr_0 = addr;
                sd_spu_alloc[i].size_4 = size;
                sd_alloc_sort();
                return addr;
            }

            return -1u;
        }

        if (sd_spu_alloc[i + 1].size_4 != 0)
        {
            bytesToNextAlloc = sd_spu_alloc[i + 1].addr_0 - (addr + sd_spu_alloc[i].size_4);

            // If there's enough free space between this block and the next alloc to fit `size` bytes, allocate new block in that gap.
            if (bytesToNextAlloc >= size)
            {
                bytesToNextAlloc = sd_spu_alloc[i].size_4; // Not sure why it replaces the var here...

                for (; i < 16; i++)
                {
                    if (sd_spu_alloc[i].size_4 != 0)
                    {
                        continue;
                    }
                    sd_spu_alloc[i].addr_0 = addr + bytesToNextAlloc; // Set addr to end of this alloc (blockStart + blockSize)
                    sd_spu_alloc[i].size_4 = size;
                    break;
                }

                if (i != 0x10)
                {
                    sd_alloc_sort();
                    return addr;
                }

                return -1u;
            }
        }

        addr = sd_spu_alloc[i].addr_0 + sd_spu_alloc[i].size_4;
    }

    sd_alloc_sort();
    return addr;
}

// cc: gcc-2.8.1-psx
void chan_press(u8 chan, u8 c1) {}

// cc: gcc-2.8.1-psx
void control_change(u8 chan, u8 c1, u8 c2)
{
    s32   vol_flag;
    u32   port;
    MIDI* p;
    s32   stat;
    s32   i;
    s32   vc;

    p        = &smf_midi[chan];
    vol_flag = 0;
    port     = 0;

    switch (c1)
    {
        case 0x0:
            p->bank_change_5A = c2;
            break;

        case 0x1:
            if (p->mod_mode_20 < 0x40)
            {
                p->mod_2        = c2;
                p->mod_limit_1E = c2 << 1;
                if (p->mod_speed_18 != 0 && p->mod_limit_1E != 0)
                {
                    p->mod_add_1A = ((p->mod_limit_1E * 4) / p->mod_speed_18);
                }
                else
                {
                    p->mod_depth_1C = 0;
                    for (i = 0; i < sd_reserved_voice; i++)
                    {
                        if (smf_port[i].midi_ch_3 == chan)
                        {
                            pitch_calc(&smf_port[i], 1);
                        }
                    }
                }

                if (!c2 || p->mod_add_1A == 0)
                {
                    p->mod_depth_1C = 0;
                    for (i = 0; i < sd_reserved_voice; i++)
                    {
                        if (smf_port[i].midi_ch_3 == chan)
                        {
                            pitch_calc(&smf_port[i], 1);
                        }
                    }
                }
            }
            else
            {
                p->mod_2        = c2;
                p->mod_speed_18 = c2;
                if (p->mod_speed_18 != 0 && p->mod_limit_1E != 0)
                {
                    p->mod_add_1A = (p->mod_limit_1E / p->mod_speed_18) * 2;
                }
                else
                {
                    p->mod_depth_1C = 0;
                    for (i = 0; i < sd_reserved_voice; i++)
                    {
                        if (smf_port[i].midi_ch_3 == chan)
                        {
                            pitch_calc(&smf_port[i], 1);
                        }
                    }
                }

                if (!c2 || p->mod_add_1A == 0)
                {
                    p->mod_depth_1C = 0;
                    for (i = 0; i < sd_reserved_voice; i++)
                    {
                        if (smf_port[i].midi_ch_3 == chan)
                        {
                            pitch_calc(&smf_port[i], 1);
                        }
                    }
                }
            }

            set_midi_info(SD_MIDI_MOD, chan, p->mod_2);
            break;

        case 0x2:
            if (p->mod_mode_20 < 0x40)
            {
                p->mod_speed_18 = c2;
            }
            else
            {
                p->mod_limit_1E = c2 << 1;
            }
            break;

        case 0x3:
            p->mod_mode_20 = c2;
            break;

        case 0x4:
            p->bend_mode_10 = c2;
            break;

        case 0x5:
            p->porta_28 = c2;
            break;

        case 0x7:
            p->mvol_3 = c2;
            vol_flag  = 1;
            set_midi_info(SD_MIDI_VOL, chan, p->mvol_3);
            break;

        case 0xA:
            if (c2)
            {
                p->pan_1 = c2;
            }
            else
            {
                p->pan_1 = 1;
            }

            vol_flag = 1;
            set_midi_info(SD_MIDI_PAN, chan, p->pan_1);
            break;

        case 0xB:
            p->express_5 = c2;
            vol_flag     = 1;
            set_midi_info(SD_MIDI_EXP, chan, p->express_5);
            break;

        case 0xC:
            p->vol_mode_11 = c2;
            vol_flag       = 1;
            break;

        case 0xD:
            p->rdms_57 = c2;
            for (vc = 0; vc < sd_reserved_voice; vc++)
            {
                if (chan == smf_port[vc].midi_ch_3)
                {
                    smf_port[vc].rdms_43 = p->rdms_57;
                }
            }
            break;

        case 0xE:
            p->rdmdm_59 = c2;

            for (vc = 0; vc < sd_reserved_voice; vc++)
            {
                if (chan == smf_port[vc].midi_ch_3)
                {
                    smf_port[vc].rdmdm_45 = p->rdmdm_59;
                }
            }
            break;

        case 0xF:
            p->wide_flag_21 = c2;
            break;

        case 0x10:
            p->key_pan_22 = c2;
            break;

        case 0x14:
            p->vibhs_39 = c2 << 1;
            break;

        case 0x15:
            p->vibcad_3B = c2;
            break;

        case 0x16:
            p->vibdm_3E   = c2 << 4;
            p->vibd_3C    = c2 << 4;
            p->vibcs_3A   = 0;
            p->vibcadw_34 = 1;
            break;

        case 0x17:
            p->vibcs_3A = c2;
            if (c2 != 0)
            {
                if (p->vibdm_3E != 0)
                {
                    p->vibad_40 = p->vibdm_3E / c2;
                    if (p->vibad_40 == 0)
                    {
                        p->vibad_40 = 1;
                    }
                }
            }
            break;

        case 0x19:
            p->trehs_51 = c2 << 1;
            break;

        case 0x1A:
            p->trecad_53 = c2;
            break;

        case 0x1B:
            p->tredm_4A   = c2 << 7;
            p->tred_48    = c2 << 7;
            p->trecs_52   = 0;
            p->trecadw_44 = 1;
            break;

        case 0x1C:
            p->trecs_52 = c2;
            if (c2 != 0)
            {
                if (p->tredm_4A != 0)
                {
                    p->tread_4C = p->tredm_4A / c2;
                    if (p->tread_4C == 0)
                    {
                        p->tread_4C = 1;
                    }
                }
            }
            break;

        case 0x1E:
            smf_song[chan >> 4].midi_master_vol_538 = c2;
            seq_master_vol_set(chan >> 4);
            break;

        case 0x40:
            for (vc = 0; vc < sd_reserved_voice; vc++)
            {
                if (chan == smf_port[vc].midi_ch_3)
                {
                    if (c2 < 0x40)
                    {
                        for (i = 0; i < sd_reserved_voice; i++)
                        {
                            if (smf_port[i].midi_ch_3 == chan && smf_port[i].pedal_1B != 0 && smf_port[i].velo_1A & 0x80)
                            {
                                port |= spu_ch_tbl[i];

                                do
                                {
                                    SpuSetKey(SPU_OFF, spu_ch_tbl[i]);
                                    stat = SpuGetKeyStatus(spu_ch_tbl[i]);
                                }
                                while (stat != SPU_OFF_ENV_ON && stat != SPU_OFF);

                                smf_port[i].pedal_1B = 0;
                                smf_port[i].stat_16  = 0;
                            }
                        }
                        smf_port[vc].pedal_1B = 0;
                    }
                    else
                    {
                        smf_port[vc].pedal_1B = 1;
                    }
                }
            }

            if (c2 < 0x40)
            {
                smf_midi[chan].pedal_6 = 0;
            }
            else
            {
                smf_midi[chan].pedal_6 = 1;
            }
            break;

        case 0x5B:
            p->rev_depth_24 = c2 & 0x7F;
            break;

        case 0x6:
            p->data_entry_27 = c2;

            if (p->nrpn_msb_26 != 0x14 && p->nrpn_msb_26 != 0x1E)
            {
                smf_data_entry(p, chan);
            }
            break;

        case 0x62:
            p->nrpn_lsb_25 = c2;
            break;

        case 0x63:
            p->nrpn_msb_26 = c2;
            break;

        case 0x76:
            if (c2 < 0x40)
            {
                if (c2 <= 0x20)
                {
                    smf_song[chan >> 4].mf_seq_beat_51C   = 0;
                    smf_song[chan >> 4].smf_beat_stat_52E = c2;
                }
                else
                {
                    smf_song[chan >> 4].smf_beat_stat_52E = c2 - 0x21;
                }
            }
            else
            {
                smf_song[chan >> 4].smf_control_stat_52F = c2;
            }
            break;

        case 0x77:
            tone_adsr_back(smf_song[chan >> 4].sd_seq_vab_id_508);
            break;

        case 0x78:
        case 0x79:
        case 0x7B:
            sound_seq_off(chan >> 4);
            break;

        case 0x7E:
            p->mode_12 = c2;
            break;
    }

    if (port != 0)
    {
        do
        {
            SpuSetKey(SPU_OFF, port);
            stat = SpuGetKeyStatus(port);
        }
        while (stat != SPU_OFF_ENV_ON && stat != SPU_OFF);
    }

    if (vol_flag != 0)
    {
        for (vc = 0; vc < sd_reserved_voice; vc++)
        {
            if (chan == smf_port[vc].midi_ch_3 && smf_port[vc].stat_16 != 0)
            {
                volume_calc(&smf_port[vc], &smf_midi[chan]);
                smf_vol_set(chan, vc, smf_port[vc].l_vol_C, smf_port[vc].r_vol_E);
            }
        }
    }
}

// cc: gcc-2.8.1-psx
void control_code_set(s32 seq_access_num) {}

// cc: gcc-2.8.1-psx
void key_off(u8 chan, u8 c1, u8 c2)
{
    s32 stat;
    s32 vo;
    u32 voices;

    voices = 0;

    for (vo = 0; vo < sd_reserved_voice; vo++)
    {
        if (chan == smf_port[vo].midi_ch_3 && c1 == smf_port[vo].note_6)
        {
            if (smf_port[vo].pedal_1B == 0)
            {
                adsr_set(vo, &smf_port[vo]);
                voices |= spu_ch_tbl[vo];

                do
                {
                    SpuSetKey(SPU_OFF, spu_ch_tbl[vo]);
                    stat = SpuGetKeyStatus(spu_ch_tbl[vo]);
                }
                while (stat != SPU_OFF_ENV_ON && stat != SPU_OFF);

                smf_port[vo].stat_16 = 0;
            }
            else
            {
                smf_port[vo].velo_1A |= 1 << 7;
            }
        }
    }

    if (voices != 0)
    {
        do
        {
            SpuSetKey(SPU_OFF, voices);
            stat = SpuGetKeyStatus(voices);
        }
        while (stat != SPU_OFF_ENV_ON && stat != SPU_OFF);
    }
}

// cc: gcc-2.8.1-psx
void key_press(u8 chan, u8 c1, u8 c2) {}

// cc: gcc-2.8.1-psx
void metaevent(SMF* p, u8 type)
{
    u32 tempo;
    u32 len;
    u32 a;

    switch (type)
    {
        case 0x2F:
            p->mf_eof_flag_20 = 1;
            egetc(p);
            break;

        case 0x51:
            if (smf_song[smf_file_no].smf_seq_flag_52C == SMF_MODE)
            {
                tempo = read32bit(p) & 0xFFFFFF;
            }
            else
            {
                tempo = egetc(p) << 0x10;
                tempo = tempo | (egetc(p) << 8);
                tempo = tempo | egetc(p);
            }

            tempo = 60000000 / tempo;
            tempo = (100 * tempo) / 115;

            if (tempo > 255)
            {
                tempo = 255;
            }

            switch (smf_song[smf_file_no].mf_division_528)
            {
                case 60:
                case 24:
                    tempo = tempo / 2;
                    break;

                case 30:
                    tempo = tempo / 4;
                    break;
            }

            for (a = 0; a < smf_song[smf_file_no].mf_tracks_526; a++)
            {
                smf_song[smf_file_no].tracks_0[a].mf_tempo2_16 = tempo;
                smf_song[smf_file_no].tracks_0[a].mf_tempo_14  = tempo;
            }
            break;

        case 0x54:
            egetc(p);
            egetc(p);
            egetc(p);
            egetc(p);
            egetc(p);
            egetc(p);
            break;

        case 0x58:
            egetc(p);
            read32bit(p);
            break;

        case 0x59:
            egetc(p);
            egetc(p);
            egetc(p);
            break;

        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        default:
            len = readvarinum(p);
            len_add(p, len);
            break;
    }
}

// cc: gcc-2.8.1-psx
void pitch_bend(u8 chan, s32 c1, u8 c2)
{
    smf_midi[chan].pbend_7 = c2 & 0x7F;
    set_midi_info(SD_MIDI_BEND, chan, c2);
}

// cc: gcc-2.8.1-psx
void smf_data_entry(MIDI* p, u8 chan)
{
    SpuReverbAttr rev_attr; // Used in `AUDIO.IRX` but unused here.
    VagAtr*       vp;
    s32           i;

    if (p->nrpn_msb_26 == 0x10 && p->nrpn_lsb_25 < 0xE)
    {
        for (i = 0; i < 16; i++)
        {
            vp = get_vab_tone(p, i, chan);
            switch (p->nrpn_lsb_25)
            {
                case 0:
                    break;

                case 1:
                    vp->mode = p->data_entry_27;
                    break;

                case 2:
                    vp->min = p->data_entry_27;
                    break;

                case 3:
                    vp->max = p->data_entry_27;
                    break;

                case 4:
                    vp->adsr1 = (vp->adsr1 & 0xFF) | ((0x7F - p->data_entry_27) << 8);
                    break;

                case 5:
                    vp->adsr1 = (vp->adsr1 & 0xFF) | ((0x7F - p->data_entry_27) << 8) | 0x8000;
                    break;

                case 6:
                    vp->adsr1 = (vp->adsr1 & 0xFF0F) | ((p->data_entry_27 * 2) & 0xF0);
                    break;

                case 7:
                    vp->adsr1 = (vp->adsr1 & 0xFFF0) | ((p->data_entry_27 >> 3));
                    break;

                case 8:
                    vp->adsr2 = (vp->adsr2 & 0x603F) | ((0x7F - p->data_entry_27) << 6);
                    break;

                case 9:
                    vp->adsr2 = (vp->adsr2 & 0x603F) | ((0x7F - p->data_entry_27) << 6) | 0x8000;
                    break;

                case 10:
                    vp->adsr2 = (vp->adsr2 & 0xFFC0) | ((0x7F - p->data_entry_27) >> 3);
                    break;

                case 11:
                    vp->adsr2 = (vp->adsr2 & 0xFFC0) | ((0x7F - p->data_entry_27) >> 3) | 0x20;
                    break;

                case 12:
                    if (p->data_entry_27 <= 0x40)
                    {
                        vp->adsr2 |= 0x4000;
                    }
                    else
                    {
                        vp->adsr2 &= 0xBFFF;
                    }
                    break;

                case 13:
                    vp->adsr1 = vp->reserved[0];
                    vp->adsr2 = vp->reserved[1];
                    break;
            }
        }
    }
    else
    {
        vp = get_vab_tone(p, p->nrpn_msb_26 & 0xF, chan);
        switch (p->nrpn_lsb_25)
        {
            case 0:
                break;

            case 1:
                vp->mode = p->data_entry_27;
                break;

            case 2:
                vp->min = p->data_entry_27;
                break;

            case 3:
                vp->max = p->data_entry_27;
                break;

            case 4:
                vp->adsr1 = (vp->adsr1 & 0xFF) | ((0x7F - p->data_entry_27) << 8);
                break;

            case 5:
                vp->adsr1 = (vp->adsr1 & 0xFF) | ((0x7F - p->data_entry_27) << 8) | 0x8000;
                break;

            case 6:
                vp->adsr1 = (vp->adsr1 & 0xFF0F) | ((p->data_entry_27 * 2) & 0xF0);
                break;

            case 7:
                vp->adsr1 = (vp->adsr1 & 0xFFF0) | (p->data_entry_27 >> 3);
                break;

            case 8:
                vp->adsr2 = (vp->adsr2 & 0x603F) | ((0x7F - p->data_entry_27) << 6);
                break;

            case 9:
                vp->adsr2 = (vp->adsr2 & 0x603F) | ((0x7F - p->data_entry_27) << 6) | 0x8000;
                break;

            case 10:
                vp->adsr2 = (vp->adsr2 & 0xFFC0) | ((0x7F - p->data_entry_27) >> 3);
                break;

            case 11:
                vp->adsr2 = (vp->adsr2 & 0xFFC0) | ((0x7F - p->data_entry_27) >> 3) | 0x20;
                break;

            case 12:
                if (p->data_entry_27 <= 0x40)
                {
                    vp->adsr2 |= 0x4000;
                }
                else
                {
                    vp->adsr2 &= 0xBFFF;
                }
                break;

            case 13:
                vp->adsr1 = vp->reserved[0];
                vp->adsr2 = vp->reserved[1];
                return;

            case 23:
                p->before_note_13 = p->data_entry_27;
                break;
        }
    }
}

// cc: gcc-2.8.1-psx
u8 track_head_read(SMF* p)
{
    p->mf_data_loc_0 = readMTrk(p->mf_data_loc_0);
    if (p->mf_data_loc_0 == NO_VALUE)
    {
        return 1;
    }

    p->mf_track_length_8 = read32bit(p);
    p->mf_repeat_ptr_10  = p->mf_data_loc_0;
    p->mf_track_size_C   = p->mf_data_loc_0 + p->mf_track_length_8;
    return 0;
}

// cc: gcc-2.8.1-psx
void vol_calc(void) {}
