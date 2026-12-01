/* dra_psp: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void CdSoundCommand4(void) {
    switch (g_CdSoundCommandStep) {
    case 0:
        D_801390A0 = 1;
        g_CurrentXaConfigId = g_QueuedXaBgmId;
        if (g_QueuedXaBgmId < 0x3D) {
            g_CdSoundCommand16 = 0;
        }
        D_80139014 = g_XaMusicConfigs[g_CurrentXaConfigId].unk230;
        if (D_80139014 == 2) {
            D_8013AE90 = g_XaMusicConfigs[g_CurrentXaConfigId].unk228 + 20;
        } else {
            D_8013AE90 = g_XaMusicConfigs[g_CurrentXaConfigId].unk228;
        }
        g_CdVolume = g_XaMusicVolume =
            g_XaMusicConfigs[g_CurrentXaConfigId].volume;
        g_CdSoundCommandStep++;
        break;

    case 1:
        D_psp_09236910 = func_psp_09141668(g_CurrentXaConfigId);
        g_CdSoundCommandStep++;
        break;

    case 2:
        if (func_psp_0892A7E0(D_psp_09236910) & 2) {
            g_CdSoundCommandStep++;
        }
        if (func_psp_0892A7E0(D_psp_09236910) & 8) {
            g_CdSoundCommandStep = 0xFF;
        }
        break;

    case 3:
        D_8013AEF4 = VSync(-1);
        func_psp_09140588(g_CurrentXaConfigId);
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;

    default:
        D_801390A0 = g_CdSoundCommandStep = 0;
        AdvanceCdSoundCommandQueue();
        break;
    }
}
