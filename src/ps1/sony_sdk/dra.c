/* dra: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void CdFadeOut1(void) {
    switch (g_CdSoundCommandStep) {
    case 0:
        if (g_PlayingXaBgmId == 0) {
            SetMaxVolume();
            AdvanceCdSoundCommandQueue();
            break;
        }
        D_801390A0 = 1;
        g_CdVolume -= 0x20;
        if (g_CdVolume < 0) {
            g_CdVolume = 0;
        }
        SetCdVolume(0, g_CdVolume, g_CdVolume);
        if (g_CdVolume == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 1:
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);
        g_CdSoundCommandStep++;
        /* fallthrough */
    case 2:
        if (DoCdCommand(CdlPause, NULL, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 3:
        g_PlayingXaBgmId = 0;
        SetMaxVolume();
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;

    default:
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}

// cc: cc1-psx-26
void CdFadeOut2(void) {
    switch (g_CdSoundCommandStep) {
    case 0:
        if (g_PlayingXaBgmId == 0) {
            AdvanceCdSoundCommandQueue();
            break;
        }
        D_801390A0 = 1;
        g_CdVolume -= 0x20;
        if (g_CdVolume < 0) {
            g_CdVolume = 0;
        }
        SetCdVolume(0, g_CdVolume, g_CdVolume);
        if (g_CdVolume == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 1:
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);
        g_CdSoundCommandStep++;
        /* fallthrough */
    case 2:
        if (DoCdCommand(CdlPause, NULL, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 3:
        g_PlayingXaBgmId = 0;
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;

    default:
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}

// cc: cc1-psx-26
void CdSoundCommand10(void) {
    switch (g_CdSoundCommandStep) {
    case 0:
        D_801390A0 = 1;
        g_XaFadeCounter = 0;
        g_CdSoundCommandStep++;
        break;

    case 1:
        g_XaFadeCounter++;
        if (g_volumeL > 0) {
            g_volumeL =
                g_volumeR -
                (g_volumeR * g_XaVolumeMultiplier * g_XaFadeCounter) / 0x200;
            if (g_volumeL < 0) {
                g_volumeL = 0;
            }
        } else {
            g_volumeL = 0;
        }
        SsSetMVol(g_volumeL, g_volumeL);
        if (g_volumeL == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 2:
        SetReverbDepth(0);
        StopSeq();
        AddCdSoundCommand(CD_SOUND_COMMAND_FADE_OUT_1);
        D_800BD1C4 = 3;
        g_CdSoundCommandStep++;
        break;

    case 3:
        D_800BD1C4--;
        if (D_800BD1C4 == 0) {
            SetReleaseRate2();
            D_8013B61C = 0;
            D_801390A0 = g_CdSoundCommandStep = 0;
            AdvanceCdSoundCommandQueue();
        }
        break;

    default:
        D_8013B61C = 0;
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}

// cc: cc1-psx-26
void CdSoundCommand12(void) {
    s32 temp_a2;
    s32 i;
    s32 var_t0;

    switch (g_CdSoundCommandStep) {
    case 0:
        if (g_CdSoundCommand16 >= 2) {
            g_CdSoundCommand16 = 0;
        }
        if (g_PlayingXaBgmId == 0) {
            D_8013980C = 0;
            AdvanceCdSoundCommandQueue();
        } else {
            D_801390A0 = 1;
            g_CdSoundCommandStep++;
        }
        break;

    case 1:
        if (g_CdVolume > 0) {
            g_CdVolume -= 0xC;
        }
        if (g_CdVolume <= 0) {
            g_CdVolume = 0;
        }
        SetCdVolume(0, g_CdVolume, g_CdVolume);
        if (g_CdVolume == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 2:
        if (DoCdCommand(CdlGetlocL, NULL, D_8013B688) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 3:
        temp_a2 = VSync(-1);
        for (i = 0; i < 8; i++) {
            D_8013B5F4[g_CdSoundCommand16].cdLoc[i] = D_8013B688[i];
        }
        var_t0 = D_8013AE90 - (temp_a2 - D_8013AEF4);
        if (var_t0 <= 0) {
            var_t0 = 1;
        }
        D_8013B5F4[g_CdSoundCommand16].unk8 = var_t0;
        D_8013B5F4[g_CdSoundCommand16].unkc = g_PlayingXaBgmId;
        D_8013B5F4[g_CdSoundCommand16].unke = D_80139014;
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);
        if (DoCdCommand(CdlPause, NULL, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 4:
        g_CdSoundCommand16++;
        g_PlayingXaBgmId = 0;
        D_801390A0 = 0;
        D_8013980C = 0;
        g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;

    default:
        D_8013980C = 0;
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}

// cc: cc1-psx-26
void CdSoundCommand6(void) {
    u32 cd_pos;

    switch (g_CdSoundCommandStep) {
    case 0:
        D_801390A0 = 1;
        D_8013845C = g_QueuedXaBgmId;
        cd_pos = g_XaMusicConfigs[g_QueuedXaBgmId + 1].filter_channel_id +
                 g_XaMusicConfigs[g_QueuedXaBgmId + 1].cd_addr;
        cd_pos += CD_PREGAP_BLOCKS + g_CurCdPos;
        MakeCdLoc(cd_pos, &D_8013B640);
        g_CdSoundCommandStep++;
        /* fallthrough */
    case 1:
        if (DoCdCommand(CdlSetloc, &D_8013B640, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 2:
        if (DoCdCommand(CdlReadN, NULL, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 3:
#if VERSION == VER_JP12
        if (DoCdCommandF(CdlNop, NULL, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 4:
        CdSync(CdlNop, g_CdCommandResult);
        if (*g_CdCommandResult & CdlStatSeek) {
            g_CdSoundCommandStep--;
        } else {
            g_CdSoundCommandStep++;
        }
        break;

    case 5:
#else
        if (DoCdCommand(CdlNop, NULL, g_CdCommandResult) == 0) {
            if ((*g_CdCommandResult & CdlStatSeek) == 0) {
                g_CdSoundCommandStep++;
            }
        }
        break;

    case 4:
#endif
        D_8013AEF4 = VSync(-1);
        D_8013AE90 = g_XaMusicConfigs[D_8013845C + 1].unk228;
        SetReverbDepth(g_ReverbDepth);
        g_PlayingXaBgmId = D_8013845C;
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;

    default:
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}

// cc: cc1-psx-26
void CdSoundCommand8(void) {
    switch (g_CdSoundCommandStep) {
    case 0:
        D_801390A0 = 1;
        g_XaFadeCounter = 0;
        g_CdSoundCommandStep++;
        break;

    case 1:
        g_XaFadeCounter++;
        if (g_CdVolume > 0) {
            g_CdVolume =
                g_XaMusicVolume -
                (g_XaMusicVolume * g_XaVolumeMultiplier * g_XaFadeCounter) /
                    0x200;
            if (g_CdVolume < 0) {
                g_CdVolume = 0;
            }
        } else {
            g_CdVolume = 0;
        }
        SetCdVolume(0, g_CdVolume, g_CdVolume);
        if (g_CdVolume == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 2:
        AddCdSoundCommand(CD_SOUND_COMMAND_FADE_OUT_2);
        D_8013B61C = 0;
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;

    default:
        D_8013B61C = 0;
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}

// cc: cc1-psx-26
bool CdSoundCommandQueueEmpty(void) { return g_CdSoundCommandQueuePos == 0; }

// cc: cc1-psx-26
void CdSoundStartXaPlayback(void) {
    s32 i;

    switch (g_CdSoundCommandStep) {
    case 0:
        if (g_CdSoundCommand16 == 0 || g_CdSoundCommand16 > 2) {
            D_8013980C = 0;
            AdvanceCdSoundCommandQueue();
            break;
        }
        if (g_PlayingXaBgmId != 0) {
            D_8013980C = 0;
            AdvanceCdSoundCommandQueue();
            break;
        }
        D_801390A0 = 1;
        for (i = 0; i < 8; i++) {
            D_8013B688[i] = D_8013B5F4[g_CdSoundCommand16 - 1].cdLoc[i];
        }
        g_PlayingXaBgmId = D_8013B5F4[g_CdSoundCommand16 - 1].unkc;
        g_XaMusicVolume = g_XaMusicConfigs[g_PlayingXaBgmId].volume;
        g_CdVolume = 0;
        SetCdVolume(0, 0, 0);
        g_CdParam[0] = CdlModeSF | CdlModeRT | CdlModeSpeed; // XA playback
        g_CdSoundCommandStep++;
        break;

    case 1:
        if (DoCdCommand(CdlSetmode, g_CdParam, NULL) == 0) {
            g_CdParam[0] = g_XaMusicConfigs[g_PlayingXaBgmId].filter_file;
            g_CdParam[1] =
                g_XaMusicConfigs[g_PlayingXaBgmId].filter_channel_id & 0xF;
            g_CdSoundCommandStep++;
        }
        break;

    case 2:
        if (DoCdCommand(CdlSetfilter, g_CdParam, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 3:
        if (DoCdCommand(CdlSetloc, D_8013B688, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 4:
        if (DoCdCommand(CdlReadN, NULL, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 5:
#if VERSION == VER_JP12
        if (DoCdCommandF(CdlNop, NULL, NULL) == 0) {
            g_CdSoundCommandStep++;
        }
        break;

    case 6:
        CdSync(CdlNop, g_CdCommandResult);
        if (*g_CdCommandResult & CdlStatSeek) {
            g_CdSoundCommandStep--;
        } else {
            g_CdSoundCommandStep++;
        }
        break;

    case 7:
#else
        if (DoCdCommand(CdlNop, NULL, g_CdCommandResult) == 0) {
            if ((*g_CdCommandResult & CdlStatSeek) == 0) {
                g_CdSoundCommandStep++;
            }
        }
        break;

    case 6:
#endif
        D_8013AEF4 = VSync(-1);
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
        D_8013AE90 = D_8013B5F4[g_CdSoundCommand16 - 1].unk8;
        D_80139014 = D_8013B5F4[g_CdSoundCommand16 - 1].unke;
        g_CdSoundCommandStep++;
        break;

#if VERSION == VER_JP12
    case 8:
#else
    case 7:
#endif
        if (g_CdVolume < g_XaMusicVolume) {
            g_CdVolume += 12;
        }
        if (g_CdVolume >= g_XaMusicVolume) {
            g_CdVolume = g_XaMusicVolume;
            g_CdSoundCommandStep++;
        }
        SetCdVolume(0, g_CdVolume, g_CdVolume);
        break;

#if VERSION == VER_JP12
    case 9:
#else
    case 8:
#endif
        g_CdSoundCommand16--;
        D_801390A0 = 0;
        D_8013980C = 0;
        g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;

    default:
        D_8013980C = 0;
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}

// cc: cc1-psx-26
static s32 MemCardInitAndFormat(void) {
    u32 nPort = g_MemCardRStepSub;
    s32 state = g_MemCardRStep;

    switch (state) {
    case 0:
        MemcardInit();
        g_MemCardRetryCount = 4;
        g_MemCardRStep++;
        break;

    case 1:
        if (MemcardFormat(nPort, 0) != 1) {
            if (--g_MemCardRetryCount == -1) {
                return -1;
            }
        } else {
            return 1;
        }
        break;
    }

    return 0;
}

// cc: cc1-psx-26
static void MemCardSetPort(s32 nPort) {
    g_MemCardRStep = 0;
    g_MemCardRStepSub = nPort;
}

// cc: cc1-psx-26
void VSyncHandler(void) {
    RECT* rect;

    D_800A04F4++;
    D_800A04F8 = (D_800A04F4 / 4) % 32;
    nullsub_10();
    if (D_800A04F0) {
        return;
    }

    switch (D_800A04EC) {
    case 0:
        break;
    case 2:
        D_80136460[D_800A04FC * 2] |= 0xFF00;
        rect = &D_800A0500;
        if (g_CurrentBuffer->disp.disp.x == 0) {
            rect = &D_800A0508;
        }
        LoadImage(rect, D_80136460);
        if (D_800A04FC < VSYNC_UNK_LEN) {
            D_800A04FC++;
        }
        break;
    case 1:
    case 3:
        D_800A04FC = 0;
        D_800A04EC++;
        break;
    case 4:
        D_80136460[D_800A04FC * 2] |= 0x00FF;
        rect = &D_800A0500;
        if (g_CurrentBuffer->disp.disp.x == 0) {
            rect = &D_800A0508;
        }
        LoadImage(rect, D_80136460);
        if (D_800A04FC < VSYNC_UNK_LEN) {
            D_800A04FC++;
        }
        break;
    }
    D_800A04F0 = 0;
}
