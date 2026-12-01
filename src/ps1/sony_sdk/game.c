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

// cc: MASPSX
s32 MemCard_BuildHeader(void) {
    u8 *p;
    s32 i;
    D_800E1880_h.magic[0] = 'S';
    D_800E1880_h.magic[1] = 'C';
    D_800E1880_h.type = 0x11;
    D_800E1880_h.blocks = 1;
    memcpy(D_800E1880_h.title, D_800A38F8_h, 21);
    for (i = 11, p = (u8 *)&D_800E1880_h + i; i >= 0; i--, p--) { p[0x44] = 0; }
    D_800E1880_h.f_50 = 1;
    D_800E1880_h.tag[0] = 'C';
    D_800E1880_h.tag[1] = 'R';
    D_800E1880_h.tag[2] = 'D';
    D_800E1880_h.tag[3] = '0';
    D_800E1880_h.f_56 = 0;
    D_800E1880_h.f_57 = 0;
    D_800E1880_h.f_58 = 0;
    D_800E1880_h.f_5C = 0;
    D_800E1880_h.pal = D_800A6AB0_h;
    D_800E1880_h.icon = D_800A6AD0_h;
    D_800E1980_h = D_800A6B50_h;
    return 0;
}

// cc: MASPSX
s32 MemCard_BuildSaveHeader(void) {
    g_MemCardImage.magic[0] = 'S';
    g_MemCardImage.magic[1] = 'C';
    g_MemCardImage.type = 0x11;
    g_MemCardImage.title = MemCard_PocketTitle;
    g_MemCardImage.blocks = 3;
    g_MemCardImage.clut = MemCard_IconClut;
    g_MemCardImage.icon = MemCard_IconImage;
    return 0;
}

// cc: MASPSX
void MemCard_Callback(s32 ev, s32 res) {
    switch (ev) {
    case 1:
        switch ((u32)res) {
        case 0:
            g_MemCard.f_0 = 0;
            break;
        case 1:
            g_MemCard.f_0 = -7;
            break;
        case 2:
            MemCard_Retry();
            break;
        case 3:
            if (g_MemCard.f_4 == 4) {
                MemCard_Request(0, 0);
            } else if (g_MemCard.f_4 == 0xB) {
                MemCard_Request(0xA, 0);
            } else {
                MemCard_Request(0x11, 0);
            }
            break;
        }
        break;
    case 2:
        switch (res) {
        case 0:
            g_MemCard.f_0 = 0;
            break;
        case 1:
            g_MemCard.f_0 = -7;
            break;
        case 2:
            MemCard_Retry();
            break;
        case 3:
            if (g_MemCard.f_4 == 0) {
                MemCard_Request(1, 0);
            } else if (g_MemCard.f_4 == 0xA) {
                MemCard_Request(0xC, 0);
            } else {
                g_MemCard.f_0 = 0;
            }
            break;
        case 4:
            g_MemCard.f_0 = -8;
            break;
        }
        break;
    case 3:
    case 5:
        switch (res) {
        case 0:
            g_MemCard.f_0 = 0;
            MemCardClose();
            break;
        case 1:
            g_MemCard.f_0 = -7;
            break;
        case 2:
            MemCard_Retry();
            break;
        case 3:
            if (g_MemCard.f_4 == 1) {
                MemCard_Request(1, 0);
            } else {
                MemCard_Request(0xC, 0);
            }
            break;
        case 4:
            break;
        case 5:
            g_MemCard.f_0 = -5;
            break;
        }
        break;
    case 4:
    case 6:
        switch (res) {
        case 0:
            g_MemCard.f_0 = 0;
            MemCardClose();
            break;
        case 1:
            g_MemCard.f_0 = -7;
            break;
        case 2:
            MemCard_Retry();
            break;
        case 3:
            MemCard_Request(1, 0);
            break;
        case 4:
            break;
        case 5:
            g_MemCard.f_0 = -5;
            break;
        }
        break;
    }
}

// cc: MASPSX
s32 MemCard_Request(s32 cmd, s32 unused) {
    s32 c;
    s32 r;

    switch (cmd) {
    case 7:
        Save_InitSlots(((u8 *)&g_MemCardImage));
        break;
    case 0:
    case 10:
    case 17:
        MemCardSync(0, &c, &r);
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        MemCardAccept(0);
        break;
    case 4:
    case 11:
    case 16:
        if (MemCardSync(1, &c, &r) < 0) {
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
            MemCardExist(0);
        }
        break;
    case 1:
        Save_InitSlots(((u8 *)&g_MemCardImage));
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        MemCardReadFile(0, MemCard_SaveFileName, ((u8 *)&g_MemCardImage), 0, 0x2000);
        break;
    case 12:
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        MemCardReadFile(0, MemCard_PocketFileName, ((u8 *)&g_MemCardImage), 0, 0x180);
        break;
    case 5:
        MemCardSync(0, &c, &r);
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        switch (MemCardCreateFile(0, MemCard_SaveFileName, 1)) {
        case 0:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 0;
            break;
        case 1:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -7;
            break;
        case 2:
            MemCard_Retry();
            break;
        case 4:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -8;
            break;
        case 6:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -6;
            break;
        case 7:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -4;
            break;
        }
        if (((struct S_D_800E3880_80010000 *)&g_MemCard)->status != 0) {
            return -1;
        }
        MemCard_BuildHeader();
        MemCardWriteFile(0, MemCard_SaveFileName, ((u8 *)&g_MemCardImage), 0, 0x100);
        break;
    case 2:
        MemCardSync(0, &c, &r);
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        MemCard_BuildHeader();
        MemCardWriteFile(0, MemCard_SaveFileName, ((u8 *)&g_MemCardImage), 0, 0x2000);
        break;
    case 13:
        MemCardSync(0, &c, &r);
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        switch (MemCardCreateFile(0, MemCard_PocketFileName, 0xC)) {
        case 0:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 0;
            break;
        case 1:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -7;
            break;
        case 2:
            MemCard_Retry();
            break;
        case 4:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -8;
            break;
        case 6:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -6;
            break;
        case 7:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -4;
            break;
        }
        if (((struct S_D_800E3880_80010000 *)&g_MemCard)->status != 0) {
            return -1;
        }
        MemCardWriteFile(0, MemCard_PocketFileName, ((struct S_D_800E3880_80010000 *)&g_MemCard)->buf, 0, 0x18000);
        break;
    case 14:
        MemCardSync(0, &c, &r);
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        MemCardWriteFile(0, MemCard_PocketFileName, ((struct S_D_800E3880_80010000 *)&g_MemCard)->buf, 0, 0x18000);
        break;
    case 15:
        MemCardSync(0, &c, &r);
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        MemCardWriteFile(0, MemCard_PocketFileName, ((struct S_D_800E3880_80010000 *)&g_MemCard)->buf, 0, 0x180);
        break;
    case 3:
        MemCardSync(0, &c, &r);
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->cmd = cmd;
        ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 1;
        switch (MemCardFormat(0)) {
        case 0:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = 0;
            break;
        case 1:
            ((struct S_D_800E3880_80010000 *)&g_MemCard)->status = -7;
            break;
        case 2:
            MemCard_Retry();
            break;
        default:
            break;
        }
        break;
    case 8:
        MemCardSync(0, &c, &r);
        MemCardCallback(MemCard_Callback);
        break;
    case 9:
        MemCardSync(0, &c, &r);
        MemCardCallback(0);
        break;
    }
    return 0;
}

// cc: MASPSX
s32 MemCard_Retry(void) {
    u16 temp_v0;

    temp_v0 = g_MemCard.f_8 + 1;
    g_MemCard.f_8 = temp_v0;
    if ((s16) temp_v0 >= 6) {
        g_MemCard.f_0 = -1;
        g_MemCard.f_8 = 0U;
    } else {
        MemCard_Request(g_MemCard.f_4, 0);
    }
    return 0;
}

// cc: MASPSX
void MemCard_Start(void) {
    MemCardInit(0);
    MemCardStart();
    D_800E3888 = 0;
}

// cc: MASPSX
void MemCard_Stop(void) {
    MemCardStop();
    MemCardEnd();
}
