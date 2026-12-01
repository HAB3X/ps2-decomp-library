/* game: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
static inline void CdInitState(void) {
    u8 result[8];
    s32 param;

    param = 0;
    CdControlB(0xE, (u8 *)&param, result);
    CdControlB(1, NULL, result);
    g_cd_watch_inited = 1;
    g_cd_idle_timeout = 300;
    g_cd_error_timeout = 600;
    g_cd_last_shell_open = result[0] & 0x10;
}

// cc: ASPSX
static inline s32 CdPollStatus(void) {
    u8 result[8];
    u8 param[4];
    s32 tries;

    tries = 60;
    param[0] = 0;
    param[1] = 0;
    param[2] = 0;
    param[3] = 0;
    while (1) {
        CdControlB(0x15, param, result);
        if (!(result[0] & 1)) {
            break;
        }
        if (result[1] & 0x40) {
            return 1;
        }
        if (result[0] & 0x10) {
            return 0x10;
        }
        if (tries == 0) {
            return 0;
        }
        tries--;
    }
    return 2;
}

// cc: ASPSX
static inline void CdPurgeInline(void) {
    CdlLOC loc;
    s32 sector;

    sector = g_cd_slots[g_cd_cur_slot].sector;
    g_cd_last_sector = 0;
    g_cd_start_sector = sector;
    CdIntToPos(sector, &loc);
    CdControlF(2, (u8 *)&loc);
    g_cd_read_remaining = g_cd_slots[g_cd_cur_slot].size;
    g_cd_read_dest = g_cd_slots[g_cd_cur_slot].dest;
}

// cc: ASPSX
static inline s32 CdSearchInline(char *name, s32 *size) {
    CdlFILE file;

    if (CdSearchFile(&file, name) != NULL) {
        *size = file.size;
        return CdPosToInt(&file.pos);
    }
    return -1;
}

// cc: ASPSX
static inline void CdSeekInline(s32 state) {
    CdlLOC loc;
    s32 sector;

    sector = g_cd_slots[g_cd_cur_slot].sector;
    g_cd_read_state = state;
    g_cd_last_sector = 0;
    g_cd_start_sector = sector;
    CdIntToPos(sector, &loc);
    CdControlF(2, (u8 *)&loc);
    g_cd_read_remaining = g_cd_slots[g_cd_cur_slot].size;
    g_cd_read_dest = g_cd_slots[g_cd_cur_slot].dest;
}
