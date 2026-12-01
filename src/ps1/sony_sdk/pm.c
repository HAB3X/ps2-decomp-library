/* pm: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
int CdRom_LoadBootAudio(void) {
    int status;
    u16 *range;
    int retry;

    g_GameState.scene_audio.tracks.keys[0][1] = -1;
    g_GameState.scene_audio.tracks.keys[0][0] = -1;
    g_GameState.scene_audio.tracks.keys[1][1] = -1;
    g_GameState.scene_audio.tracks.keys[1][0] = -1;
    g_GameState.scene_audio.tracks.banks[1] = -1;
    g_GameState.scene_audio.tracks.banks[0] = -1;
    g_GameState.flags &= -0xF1;
    Akao_Cmd_F0();

retry_first:
    range = g_SceneInitLbaTbl0;
    retry = -1;
    do {
        status = CdRom_ReadSectors(g_DiscLoadState.baseLba + range[0], 0, g_MdecOverlayLoadBase, range[1] - range[0]);
    } while (status == retry);

    while ((status = CdRom_PollReady()) != 0) {
        if (status == -1) {
            goto retry_first;
        }
    }

    EnterCriticalSection();
    FlushCache();
    ExitCriticalSection();

retry_second:
    range = &g_BootDisplayDataLbaTbl;
    retry = -1;
    do {
        status = CdRom_ReadSectors(g_DiscLoadState.baseLba + range[0], 0, g_CdLoadAreaBase, range[1] - range[0]);
    } while (status == retry);

    while ((status = CdRom_PollReady()) != 0) {
        if (status == -1) {
            goto retry_second;
        }
    }

    EnterCriticalSection();
    FlushCache();
    ExitCriticalSection();
    return 0;
}
