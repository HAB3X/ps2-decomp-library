/* save: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void CardReadAndSetMode(s32 param) {
    ClearMemoryCardSwEvents(param);
    while (_card_clear((u8)param) == 0) {}
    WaitMemoryCardSwEvent();
    ClearMemoryCardHwEvents();
    _card_load((u8)param);
    WaitMemoryCardHwEvent();
}

// cc: unknown
s32 CardReadStatusPair(s32 high, s32 low) {
    s32 cmd;
    s32 ret;
    s32 event;

    cmd = (high * 16) + low;

    _card_info(cmd);
    event = WaitMemoryCardHwEvent();

    switch (event) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = -3;
        break;
    case 3:
        ret = -1;
        break;
    case 4:
        ret = 2;
        ClearMemoryCardSwEvents();
        _card_clear(cmd);
        WaitMemoryCardSwEvent();
        break;
    default:
        ret = -3;
        break;
    }

    if (ret == -1 || ret == -3) {
        return ret;
    }

    ClearMemoryCardHwEvents();
    _card_load(cmd);
    event = WaitMemoryCardHwEvent();

    switch (event) {
    case 1:
        return ret;
    case 2:
        ret = -3;
        break;
    case 3:
        ret = -1;
        break;
    case 4:
        ret = -2;
        break;
    default:
        ret = -3;
        break;
    }

    return ret;
}

// cc: unknown
void CardSeekParam(s32 param) {
    ClearMemoryCardHwEvents(param);
    _card_info((u8)param);
    WaitMemoryCardHwEvent();
}

// cc: maspsx
void MemCard_SetDialogActive(int active) {
    if (active == 0) {
        g_MemCardDialogState = 0;
        MemCard_CloseAll();
        g_GameState.flags &= 0xFFFF3FFF;
    } else if (g_MemCardDialogState == 0) {
        g_MemCardDialogState = 1;
        g_GameState.flags |= 0xC000;
    }
}
