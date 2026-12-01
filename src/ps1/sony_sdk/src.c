/* src: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.7.2-psx
void BZERO_OBJ_28(void) {
}

// cc: psyq-3.6
s32 CardCheckStatus(s32 slot, u8 returnOnBusy) {
    s32 channel;
    u32 retries;
    s32 status;

    channel = ((slot & 0xFF) != 0) * 0x10;
    retries = 0;
again:
    _card_info(channel);
    status = CardPollStatusEvents();
    switch (status) {
    case 0:
        return 0;
    case 3:
        CardTestTransferEvents();
        _card_clear(channel);
        status = CardWaitForEvent();
        if (returnOnBusy != 0) {
            return 3;
        }
        if (status == 0) {
            return 3;
        }
    }
    retries++;
    if ((retries & 0xFF) < 8) {
        goto again;
    }
    return status & 0xFF;
}

// cc: psyq-3.6
void CardCloseEvents(void) {
    EnterCriticalSection();
    CloseEvent(D_800A3824);
    CloseEvent(D_800A3828);
    CloseEvent(D_800A382C);
    CloseEvent(D_800A3834);
    CloseEvent(D_800A38C8);
    CloseEvent(D_800A38CC);
    CloseEvent(D_800A38D0);
    CloseEvent(D_800A38D4);
    ExitCriticalSection();
}

// cc: psyq-3.6
void CardCloseFile(s32 handle) {
    if (handle != -1)
        close(handle);
}

// cc: PsyQ 3.6
int CardContentStatus(void)
{
    return CheckCardEvents();
}

// cc: psyq-3.6
s32 CardCountOtherFileBlocks(s32 slot, char *excludedName) {
    s32 zero;
    struct DIRENTRY entries[15];
    s32 count;
    u32 total;
    s32 i;
    struct DIRENTRY *entry;

    if ((slot & 0xFF) == 0) {
        count = CardScanDirectory(gMemoryCardDevice1, entries);
    } else {
        count = CardScanDirectory(gMemoryCardDevice2, entries);
    }
    i = 0;
    zero = 0;
    total = zero;
    if (count > zero) {
        entry = entries;
        do {
            if (strcmp(entry->name, excludedName) != 0) {
                total += entry->size;
            }
            i++;
            entry++;
        } while (i < count);
    }
    return (total >> 13) & 0xFF;
}

// cc: psyq-3.6
u8 CardDeleteFile(char *filePath) {
    return delete(filePath);
}

// cc: psyq-3.6
s32 CardDisableEvents(void) {
    s32 enabled;
    s16 result;

    EnterCriticalSection();
    enabled = DisableEvent(D_800A3824);
    enabled = enabled != 0;
    result = enabled;
    if (DisableEvent(D_800A3828) == 0) {
        result = 0;
    }
    if (DisableEvent(D_800A382C) == 0) {
        result = 0;
    }
    if (DisableEvent(D_800A3834) == 0) {
        result = 0;
    }
    if (DisableEvent(D_800A38C8) == 0) {
        result = 0;
    }
    if (DisableEvent(D_800A38CC) == 0) {
        result = 0;
    }
    if (DisableEvent(D_800A38D0) == 0) {
        result = 0;
    }
    if (DisableEvent(D_800A38D4) == 0) {
        result = 0;
    }
    ExitCriticalSection();
    return result;
}

// cc: psyq-3.6
void CardEnableAndTestEvents(void) {
    CardEnableEvents();
    CardTestEvents();
    CardTestTransferEvents();
}

// cc: psyq-3.6
s32 CardEnableEvents(void) {
    s32 enabled;
    s16 result;

    EnterCriticalSection();
    enabled = EnableEvent(D_800A3824);
    enabled = enabled != 0;
    result = enabled;
    if (EnableEvent(D_800A3828) == 0) {
        result = 0;
    }
    if (EnableEvent(D_800A382C) == 0) {
        result = 0;
    }
    if (EnableEvent(D_800A3834) == 0) {
        result = 0;
    }
    if (EnableEvent(D_800A38C8) == 0) {
        result = 0;
    }
    if (EnableEvent(D_800A38CC) == 0) {
        result = 0;
    }
    if (EnableEvent(D_800A38D0) == 0) {
        result = 0;
    }
    if (EnableEvent(D_800A38D4) == 0) {
        result = 0;
    }
    ExitCriticalSection();
    return result;
}

// cc: psyq-3.6
s32 CardFindFirstFile(char *path, struct DIRENTRY *entry) {
    return firstfile(path, entry) == entry;
}

// cc: psyq-3.6
s32 CardFindSavedDriverRecord(char *name) {
    s32 i;

    if (D_800A3A58 == 0) {
        return 0xFF;
    }
    i = 0;
    while (i < D_800A3A58) {
        if (strcmp(name, D_800A35F4[i].name) == 0) {
            return i & 0xFF;
        }
        i++;
    }
    return 0xFF;
}

// cc: psyq-3.6
s32 CardFormat(s32 slot) {
    if (!(slot & 0xFF))
        return format(gMemoryCardDevice1) & 0xFF;
    else
        return format(gMemoryCardDevice2) & 0xFF;
}

// cc: psyq-3.6
u8 CardGetOtherFileBlocks(void) {
    return CardCountOtherFileBlocks(gCardSlot, gCardFileName);
}

// cc: psyq-3.6
void CardInit(void) {
    CardOpenEvents();
    InitCARD(1);
    _card_auto(0);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
}

// cc: psyq-3.6
static __inline__ MenuObj *CardInitRecordCell(MenuObj *obj, s32 value,
                                              u8 center) {
    s32 depth;
    MenuText *text;

    depth = obj->orderingDepth;
    text = obj->primitive;
    text->font = 2;
    text->scale = 3;
    text->text = value;
    text->center = center;
    text->otz = depth;
    obj->orderingDepth = depth;
    return obj->next;
}

// cc: psyq-3.6
s32 CardLoadNameList(u8 requestedSlot) {
    u8 slot;
    u8 status;
    u32 count;
    u8 sectors;
    s32 i;
    char *src;
    char path[0x40];
    struct DIRENTRY entry;

    slot = requestedSlot == 0xFF ? 0 : requestedSlot;
    D_800A3968 = 0;
    gCardMenuMessage = 0;
    status = CardCheckStatus(slot, 0);
    D_800A3938 = status;
    if (status == 1) {
        gCardMenuMessage = 1;
        return 0;
    }
    if (status == 2) {
        if (requestedSlot == 0xFF) {
            status = CardCheckStatus(1, 0);
            D_800A3938 = status;
        }
        switch (D_800A3938) {
        case 1:
            gCardMenuMessage = 1;
            return 0;
        case 2:
            gCardMenuMessage = 2;
            return 1;
        case 0:
        case 3:
            gCardSlot = 1;
            break;
        }
    } else {
        gCardSlot = slot;
    }
    status = func_80059F0C(gCardSlot);
    D_800A3938 = status;
    if (gCardSlot == 0) {
        memcpy(path, gMemoryCardPort0PathPrefix, 6);
    } else {
        memcpy(path, gMemoryCardPort1PathPrefix, 6);
    }
    strcat(path, gCardFileName);
    if ((CardFindFirstFile(path, &entry) & 0xFF) == 0) {
        return 1;
    }
    if ((CardReadSectors(&entry, 0x1A, 1, gCardSlot, (s32)D_800A3A0C) & 0xFF) ==
        0) {
        gCardMenuMessage = 7;
        return 0;
    }
    D_800A3968 = *(s32 *)D_800A3A0C;
    count = D_800A3968;
    if (count >= 0x10) {
        D_800A3968 = 0;
        gCardMenuMessage = 0xB;
        if ((CardDeleteFile(path) & 0xFF) == 0) {
            gCardMenuMessage = 0xC;
        }
        return 0;
    }
    sectors = (count * 0x13C + 0x83) >> 7;
    if ((CardReadSectors(&entry, 0x1A, sectors, gCardSlot, (s32)D_800A3A0C) &
         0xFF) != 0) {
        src = D_800A3A0C + 4;
        for (i = 0; i < D_800A3968; i++) {
            strcpy(D_800B0A2C + i * 0x10, src + i * 0x13C);
        }
    } else {
        gCardMenuMessage = 7;
        return 0;
    }
    return 1;
}

// cc: psyq-3.6
s32 CardLoadSaveTable(u8 updateDriverRecords) {
    u8 slot;
    u8 status;
    u16 c;
    s32 i;
    u8 *row;
    char path[0x40];
    struct DIRENTRY entry;

    D_800A3A58 = 0;
    gCardMenuMessage = 0;
    if (gCardSlot == 0xFF) {
        slot = 0;
    } else {
        slot = gCardSlot;
    }
    status = CardCheckStatus(slot, 0);
    D_800A3938 = status;
    if (status == 1) {
        gCardMenuMessage = 1;
        return 0;
    }
    if (status == 2) {
        if (gCardSlot == 0xFF) {
            status = CardCheckStatus(1, 0);
            D_800A3938 = status;
        }
        switch (D_800A3938) {
        case 1:
            gCardMenuMessage = 1;
            return 0;
        case 2:
            gCardMenuMessage = 2;
            return 1;
        case 0:
        case 3:
            gCardSlot = 1;
            break;
        }
    } else {
        gCardSlot = slot;
    }
    status = func_80059F0C(gCardSlot);
    D_800A3938 = status;
    if (gCardSlot == 0) {
        memcpy(path, gMemoryCardPort0PathPrefix, 6);
    } else {
        memcpy(path, gMemoryCardPort1PathPrefix, 6);
    }
    strcat(path, gCardFileName);
    if ((CardFindFirstFile(path, &entry) & 0xFF) == 0) {
        return 1;
    }
    if ((CardReadSectors(&entry, 4, 1, gCardSlot, (s32)D_800A366C) & 0xFF) ==
        0) {
        return 1;
    }
    c = *(u8 *)D_800A3978;
    if ((u8)c == 0xFF) {
        return 1;
    }
    if (c != 0 && (c < 0x20 || c > 0x5A)) {
        gCardMenuMessage = 0xB;
        if ((CardDeleteFile(path) & 0xFF) == 0) {
            gCardMenuMessage = 0xC;
        }
        return 0;
    }
    D_800A35B0 = (s32)D_800A366C;
    if ((CardReadSectors(&entry, 5, 0x15, gCardSlot, (s32)D_800A366C + 0x80) &
         0xFF) != 0) {
        D_800A3A58 = 0;
        D_800A3604 = (char *)D_800A35B0;
        D_800A35F4 = (DriverRecord *)((char *)D_800A35B0 + 0xC);
        row = (u8 *)D_800A35F4;
        for (i = 0; i < 12; i++) {
            if ((u8)(row[0] + 1) >= 2) {
                D_800A3A58++;
            }
            row += 0xE8;
        }
        if (updateDriverRecords != 0) {
            func_8006B464();
        }
    } else {
        gCardMenuMessage = 7;
        return 0;
    }
    return 1;
}

// cc: psyq-3.6
void CardMenuAppendTrackName(void) {
    if (D_800A358C < D_800A3968) {
        strcpy(D_800B0A2C + D_800A358C * 16,
               gTrackShortNames[gSelectedTrack[0]]);
    }
}

// cc: psyq-3.6
void CardMenuBuildFileList(void) {
    s32 i;
    s32 x;
    s32 y;
    s32 h;
    MenuObj *prev;
    MenuObj *node;
    u8 *pkt;
    MenuObj *obj;

    MenuFontSet(2, 2);
    y = 0x3C;
    x = MenuStringWidth(D_8009A4C0[0]);
    x = (0x78 - x) / 2;
    prev = MenuCreateTextObject(x, 0x43);
    prev->orderingDepth = 7;
    prev->drawOffsetX = x;
    i = 0;
    *(MenuObj **)D_800A3A10Obj = prev;
    MenuSetTextObject(prev, 2, 2, D_8009A4C0[0], 0, prev->orderingDepth);
    do {
        node = MenuCreateTexturedRect(0, y, 0x78, 0x18, 9, 1, 0);
        prev->next = node;
        pkt = node->primitive;
        node->velocityX = 2;
        node->x = -0x78;
        node->velocityY = 0;
        switch (i) {
        case 0:
            h = 0;
            break;
        case 1:
        case 2:
            h = 0xC;
            break;
        case 3:
            h = 0x18;
            break;
        }
        MenuSetTexturedQuad(pkt, 9, 0, h, (u16)node->width, (u16)node->height);
        i += 1;
        y += node->height;
        prev = node;
    } while (i < 4);
    y = 0x3C;
    i = 0;
    do {
        obj = (u8 *)MenuCreateFlatRect(0, y, 0x78, 0x60, 0, 0x20, 0x20, 0x40, 1,
                                       1);
        obj->x = -0x78;
        obj->velocityX = 2;
        obj->orderingDepth = 0xA;
        prev->next = obj;
        prev = obj;
        i += 1;
    } while (i < 2);
    y = 0x55;
    i = 0;
    do {
        obj = (u8 *)MenuCreateTextObject(0, y);
        obj->orderingDepth = 2;
        MenuSetTextObject(obj, 2, 2, (s32)(D_800B0A2C + i * 0x10), 0,
                          obj->orderingDepth);
        obj->drawOffsetX = 0xB;
        obj->velocityX = 2;
        obj->x = -0x6E;
        if (i == 0) {
            D_800A3908[0] = obj;
        }
        prev->next = obj;
        prev = obj;
        i += 1;
        y += 9;
    } while (i < 7);
    i = 0;
    D_800A358C = D_800A3968;
    do {
        s32 width;
        s32 height;
        s32 red;
        s32 green;
        s32 blue;

        if (i == 0) {
            height = 9;
            width = 0x64;
            red = 0;
            green = 0;
            blue = 0xFF;
            y = 0x54;
        } else {
            height = 2;
            width = 8;
            red = 0xC0;
            green = 0xC0;
            blue = 0xC0;
            y = 0x5E;
        }
        obj = (u8 *)MenuCreateFlatRect(0, y, width, height, 0, red, green, blue,
                                       i == 0, 1);
        if (i == 0) {
            D_800A377C[0] = obj;
        }
        prev->next = obj;
        obj->velocityX = 2;
        obj->orderingDepth = 3;
        if (i != 0) {
            obj->orderingDepth = -1;
        }
        prev = obj;
        i += 1;
        obj->drawOffsetX = 0xA;
        obj->x = -0x6E;
    } while (i < 2);
    D_800A3770 = 0;
}

// cc: psyq-3.6
s32 CardMenuCheckTrackNameCapacity(void) {
    if (D_800A358C < D_800A3968) {
        gCardMenuMessage = 16;
        return 1;
    } else {
        return 0;
    }
}

// cc: psyq-3.6
void CardMenuClearNameCharacters(s32 arg) {
    u8 *base;
    u8 *tbl;
    u8 i;
    s32 offset;

    i = 0;
    offset = arg & 0xFF;
    tbl = D_800BBA24;
    base = tbl + offset * 4;
    do {
        base[i] = 0x20;
        D_800A3860[0][i] = 0x20;
        i += 1;
    } while (i < 4);
}

// cc: psyq-3.6
void CardMenuCreateRecordTable(u8 track) {
    extern char *D_8009A474[];
    extern s8 D_800A3944;
    extern s8 D_800A39DC;
    extern MenuObj *D_800A3870;
    extern u8 D_800A3894;
    extern MenuObj *D_800A37D4;
    extern s16 MenuStringWidth(u8 * text);
    extern MenuObj *MenuCreateFlatRect(s32, s32, s32, s32, s32, s32, s32, s32,
                                       s32, s32);
    extern MenuObj *MenuCreateTextObject(s32, s32);
    extern s32 D_8009A478[];
    extern s16 D_8009B1AC[];
    extern s16 D_8009B1BA[];
    extern s32 D_8009A48C[];
    extern u8 D_800A3A58Lui asm("D_800A3A58Absolute");
    extern MenuObj *D_800A3900Obj asm("D_800A3900.NON_MATCHING");
    /* Sized, so [0] goes through $gp; [page] needs the lui alias. */
    extern MenuObj *D_800A360C[2];
    extern MenuObj *D_800A360CArr[] asm("D_800A360C.NON_MATCHING");
    extern MenuObj *D_800A3858Arr[] asm("D_800A3858.NON_MATCHING");
    extern MenuObj *D_800A3918Arr[] asm("D_800A3918.NON_MATCHING");
    MenuObj *tail;
    MenuObj *obj;
    s32 i;
    s32 j;
    s32 page;
    s32 y;
    s32 w;
    s32 colX;
    s32 x;
    char buf[0x40];

    i = 0;
    do {
        tail =
            MenuCreateFlatRect(0, 0x27, 0x140, 0xC8, 0, 0x10, 0x10, 0x10, 1, 1);
        if (i == 0) {
            D_800A3900Obj = tail;
        } else {
            D_800A3900Obj->next = tail;
        }
        tail->orderingDepth = 0x3FD;
        i++;
    } while (i < 2);

    if (D_800A3A58Lui == 0) {
        tail = MenuCreateTextObject(0x64, 0x66);
        D_800A360C[0] = tail;
        tail->drawOffsetX = 0;
        tail->orderingDepth = 0x32;
        {
            s32 str;
            MenuText *pkt;
            str = D_8009A48C[0];
            pkt = tail->primitive;
            pkt->font = 2;
            pkt->scale = 3;
            pkt->text = str;
            pkt->center = 0;
            pkt->otz = 0x32;
            tail->orderingDepth = 0x32;
        }
        return;
    }

    for (page = 0; page < 2; page++) {
        tail = MenuCreateTextObject(0, 0x2A);
        D_800A360CArr[page] = tail;
        MenuFontSetS32(2, 3);
        strcpy(buf, D_8009A474[0]);
        strcat(buf, gTrackShortNames[track]);
        w = (s16)MenuStringWidth(buf);
        x = (0x140 - w) / 2;
        tail->x = x;
        tail->targetX = x;
        tail->orderingDepth = 0x32;
        tail->red = 0x80;
        tail->green = 0x80;
        tail->blue = 0xC0;
        {
            s32 hdr;
            s32 str;
            MenuText *pkt;
            hdr = tail->orderingDepth;
            str = (s32)D_8009A474[0];
            pkt = tail->primitive;
            pkt->font = 2;
            pkt->scale = 3;
            pkt->text = str;
            pkt->center = 0;
            pkt->otz = hdr;
            tail->orderingDepth = hdr;
        }
        w = (s16)MenuStringWidth(D_8009A474[0]);
        obj = MenuCreateTextObject(tail->x + w, 0x2A);
        obj->drawOffsetX = obj->x;
        obj->orderingDepth = 0x32;
        obj->red = 0x80;
        obj->green = 0x80;
        obj->blue = 0xC0;
        {
            s32 str;
            MenuText *pkt;
            s32 hdr;
            str = (s32)gTrackShortNames[track];
            pkt = obj->primitive;
            hdr = obj->orderingDepth;
            pkt->font = 2;
            pkt->scale = 3;
            pkt->text = str;
            pkt->center = 0;
            pkt->otz = hdr;
            obj->orderingDepth = hdr;
        }
        tail->next = obj;
        tail = obj;

        /* Column headings, alternating between two rows and colours. */
        for (i = 0; i < 5; i++) {
            colX = D_8009B1BA[i];
            if (!(i & 1)) {
                y = 0x39;
            } else {
                y = 0x48;
            }
            obj = MenuCreateTextObject(colX, y);
            obj->drawOffsetX = colX;
            obj->orderingDepth = 0x32;
            if (i & 1) {
                obj->red = 0xFF;
                obj->green = 0x80;
                obj->blue = 0x40;
            } else {
                obj->red = 0xC8;
                obj->green = 0x40;
                obj->blue = 0x20;
            }
            {
                s32 str;
                MenuText *pkt;
                s32 hdr;
                str = D_8009A478[i];
                pkt = obj->primitive;
                hdr = obj->orderingDepth;
                pkt->font = 2;
                pkt->scale = 3;
                pkt->text = str;
                pkt->center = 0;
                pkt->otz = hdr;
                obj->orderingDepth = hdr;
            }
            tail->next = obj;
            tail = obj;
        }

        /* One row of six cells per saved record. */
        y = 0;
        for (i = 0; i < D_800A3A58Lui; i++, y += 15) {
            for (j = 0; j < 6; j++) {
                obj = MenuCreateTextObject(D_8009B1AC[j], y);
                if (i == 0 && j == 0) {
                    D_800A3858Arr[page] = obj;
                } else {
                    tail->next = obj;
                }
                obj->drawOffsetX = obj->x;
                obj->orderingDepth = 0;
                switch (j) {
                case 1:
                case 2:
                case 3:
                case 4:
                    obj->kind = 5;
                    if (j & 1) {
                        obj->red = 0xC8;
                        obj->green = 0x40;
                        obj->blue = 0x20;
                    } else {
                        obj->red = 0xFF;
                        obj->green = 0x80;
                        obj->blue = 0x40;
                    }
                    break;
                case 5:
                    obj->kind = 6;
                    obj->red = 0xC8;
                    obj->green = 0x40;
                    obj->blue = 0x20;
                    break;
                }
                {
                    u8 flag;
                    MenuText *pkt;
                    s32 hdr;
                    flag = (j != 0 && j != 5);
                    pkt = obj->primitive;
                    hdr = obj->orderingDepth;
                    pkt->font = 2;
                    pkt->scale = 3;
                    pkt->text = 0;
                    pkt->center = flag;
                    pkt->otz = hdr;
                    obj->orderingDepth = hdr;
                }
                tail = obj;
            }
            if (i == D_800A3A58Lui - 1) {
                D_800A3918Arr[page] = tail;
            }
        }
    }

    func_80067F34(0, track);
    D_800A3944 = 0;
    D_800A39DC = 0;
    D_800A3870 = 0;
    D_800A3894 = track;
    D_800A37D4 = D_800A360C[0];
    MenuSetAllObjectOrderingDepths(1000);
}

// cc: psyq-3.6
void CardMenuCreateStandingsTable(void) {
    extern s16 D_800B9B84[];
    extern char D_800B9B54[];
    extern char *D_8009A490[];
    extern char *D_8009A494[];
    extern s32 D_8009B1D4[];
    extern s8 D_800A374C[];
    extern MenuObj *D_800A3900;
    extern MenuObj *sMenuHead[2] asm("D_800A360C");
    extern MenuObj *sMenuList[2] asm("D_800A3858");
    extern MenuObj *D_800A3918;
    MenuObj *obj;
    MenuObj *tail;
    MenuObj *mine;
    MenuText *pkt;
    struct {
        char buf[0x3F];
        u8 previous;
        u8 order[24];
    } rows;
    char pad[0x30];
    s32 value;
    s32 flag;
    s32 h;
    s32 m;
    s32 best;
    s16 bestScore;
    s16 cur;
    u8 tmp;
    s32 y;
    s32 i;
    s32 j;
    s32 one;
    s32 two;
    s32 three;
    /* Keep these address loads inside the row loop. */
    register s16 *scores asm("s6");
    u8 *previousBase;
    u8 *previous;
    s32 rowScore;
    for (i = 0; i < 2; i++) {
        tail =
            MenuCreateFlatRect(0, 0x27, 0x140, 0xC8, 0, 0x10, 0x10, 0x10, 1, 1);
        if (i == 0) {
            D_800A3900 = tail;
        } else {
            D_800A3900->next = tail;
        }
        tail->orderingDepth = 0x3FD;
    }

    one = 1;
    tail = MenuCreateTextObject(0, 0x2A);
    sMenuHead[0] = tail;
    MenuFontSetS32(2, 3);
    h = (0x140 - MenuStringWidth(D_8009A490[0])) / 2;
    tail->x = h;
    tail->targetX = h;
    tail->orderingDepth = 0x32;
    MenuSetText(tail, (s32)D_8009A490[0], 0, 2, 3);
    if (D_800B9B84[0] == 0) {
        obj = MenuCreateTextObject(
            MenuTextCenterOffset(0x140, (s32)D_8009A494[0]), 0x66);
        obj->drawOffsetX = 0;
        obj->orderingDepth = 0x32;
        MenuSetText(obj, (s32)D_8009A494[0], 0, 2, 3);
        sMenuList[0] = obj;
    } else {
        for (i = 23; i >= 0; i--) {
            rows.order[i] = i;
        }

        for (i = 0; i < 23; i++) {
            cur = D_800B9B84[rows.order[i]];
            bestScore = 0;
            for (j = i + 1; j < 24; j++) {
                if (bestScore < D_800B9B84[rows.order[j]]) {
                    bestScore = D_800B9B84[rows.order[j]];
                    best = j;
                }
            }

            if (bestScore > cur) {
                tmp = rows.order[i];
                rows.order[i] = rows.order[best];
                rows.order[best] = tmp;
            }
        }

        two = 2;
        three = 3;
        y = 0;
        for (i = 0; i < 24; i++) {
            j = 0;
            previousBase = (u8 *)&rows + 0x3F;
            previous = previousBase + i;
            scores = D_800B9B84;
            for (; j < 4; j++) {
                /* Keep the list tail live across the object call. */
                asm("" : : "r"(tail));
                obj = MenuCreateTextObject(D_8009B1D4[j], y);
                if ((i == 0) && (j == 0)) {
                    sMenuList[0] = obj;
                } else {
                    tail->next = obj;
                }
                obj->orderingDepth = 0;
                flag = one;
                if (j != flag) {
                    obj->kind = 5;
                }
                flag = 0;
                if (j == one)
                    goto nameColumn;
                if (j < 2) {
                    if (j == 0)
                        goto rankColumn;
                    goto setColumnText;
                }
                if (j == two)
                    goto pointsColumn;
                if (j == three)
                    goto gapColumn;
                goto setColumnText;
            rankColumn:
                value = 1;
                if (i != 0) {
                    value = i + 1;
                    if (scores[rows.order[i]] == scores[*previous]) {
                        value = 0;
                    }
                }
                flag = 1;
                goto setColumnText;
            nameColumn:
                value = (s32)gDriverNames[rows.order[i]];
                if (strcmp((char *)value, D_800B9B54) == 0) {
                    D_800A374C[0] = i;
                    mine = obj;
                    if ((i != 0) &&
                        (scores[rows.order[i]] == scores[*previous])) {
                        rowScore = scores[rows.order[i]];
                        for (m = i - 1; m >= 0; m--) {
                            if (rowScore != scores[rows.order[m]]) {
                                break;
                            }
                        }

                        if (m < 0) {
                            D_800A374C[0] = 0;
                        } else {
                            D_800A374C[0] = m + 1;
                        }
                    }
                }
                goto setColumnText;
            pointsColumn:
                value = scores[rows.order[i]];
                flag = 1;
                goto setColumnText;
            gapColumn:
                flag = 1;
                if (i == 0) {
                    value = 0;
                } else {
                    value = scores[rows.order[i]] - scores[rows.order[0]];
                }
            setColumnText:

                tail = obj;
                MenuSetText(obj, value, flag, two, three);
            }

            if (i == 23) {
                D_800A3918 = obj;
            }
            y += 0xF;
        }

        obj =
            MenuCreateFlatRect(0, mine->y - 2, 0x140, 0xF, 0, 0, 0, 0xFF, 1, 1);
        obj->orderingDepth = mine->orderingDepth + 2;
        tail->next = obj;
    }
    MenuSetAllObjectOrderingDepths(0x3E8);
}

// cc: psyq-3.6
void CardMenuFreeResources(void) {
    if (D_800A336C != 0)
        HeapFree(D_800A336C);
    D_800A336C = 0;
    D_800A3370 = 0;
    D_800A3374 = 0;
    D_800A3378Small = 0;
}

// cc: psyq-3.6
void CardMenuLoadResources(void) {
    s32 block;

    block = (s32)FileLoadOffsetTable(0xB, (void **)gPadType + 3, 0);
    D_800A336C = (void *)block;
    if (block != 0) {
        D_800A3370 = block + D_800A3A30->unk0;
        D_800A3374 = block + D_800A3A30->unk4;
        D_800A3378Small = block + D_800A3A30->unk8;
        func_800641EC();
    }
}

// cc: psyq-3.6
void CardMenuMoveRecordToFront(s32 recordIndex) {
    DriverRecord buf;
    s32 n;

    if ((recordIndex & 0xFF) == 0) {
        return;
    }
    buf = D_800A35F4[recordIndex & 0xFF];
    n = (recordIndex & 0xFF) - 1;
    while (n >= 0) {
        D_800A35F4[n + 1] = D_800A35F4[n];
        n--;
    }
    D_800A35F4[0] = buf;
}

// cc: psyq-3.6
void CardMenuSaveSettings(void) {
    s32 i;

    D_800A3604Vol[0] = D_800A3073[-3] << 7 | D_800A306CAbsoluteU8[0] << 6 |
                       gCdAnnouncerAbsoluteU8[0] << 5 |
                       D_800A306FAbsoluteU8[0] << 2 | D_800A306EAbsoluteU8[0];
    D_800A3604Vol[0xB] =
        D_800A3073[2] << 2 | D_800A3072AbsoluteU8[0] << 1 | D_800A3073[-2] & 1;
    D_800A3604Vol[1] = gCdVolumeAbsolute[0];
    D_800A3604Vol[2] = gMusicVolumeAbsolute3[0];
    D_800A3604Vol[3] = D_800A3078[0];
    for (i = 0; i < 6; i++) {
        (D_800A3604Vol + i)[4] = D_800A331CAbsolute[i];
    }
    D_800A3604Vol[0xA] = D_800A37D0[0];
}

// cc: psyq-3.6
void CardMenuSetColorNodeLayout(s32 low, s32 high, s32 color) {
    MenuObj *node;
    node = D_800A3A10[0];
    while (node != NULL) {
        node->unk5 = color;
        node->velocityX = color;
        node->x = node->drawOffsetX + low;
        node->targetX = node->drawOffsetX + high;
        node = node->next;
    }
}

// cc: psyq-3.6
void CardMenuSetDriverIndexFromName(s32 playerIndex) {
    char *label;
    s32 mask;
    s32 index;

    index = 0;
    mask = playerIndex & 0xFF;
    do {
        label = gDriverNames[index];
        if (strcmp(D_800BB9B4 + mask * 0x18, label) == 0) {
            gPlayerDriver[mask] = index;
            return;
        }
        index += 1;
    } while (index < 0x18);
}

// cc: psyq-3.6
void CardMenuSetSaveDataPointers(void) {
    D_800A366C = (char *)SAVE_DATA_BASE;
    D_800A3978 = (char *)SAVE_DRIVER_RECORDS;
    D_800A3A0C = (char *)SAVE_SLOTS;
    D_800A35F4 = (DriverRecord *)SAVE_DRIVER_RECORDS;
    D_800A3604 = (char *)SAVE_DATA_BASE;
}

// cc: psyq-3.6
void CardMenuShowMessage(s32 arg0) {
    u8 *obj;
    u8 *field20;
    u8 *end;
    u8 menuId;
    s32 val;
    s32 val2;
    obj = D_800A3908[0];
    menuId = gCardMenuMessage;
    field20 = ((MenuObj *)obj)->primitive;
    if (menuId == 0x1C) {
        if (gCardSlot != 0) {
            menuId = 0x1D;
        } else {
            menuId = 0x1C;
        }
    } else if (menuId == 0x1E) {
        if (gCardSlot != 0) {
            menuId = 0x1F;
        } else {
            menuId = 0x1E;
        }
    } else if (menuId == 0xD) {
        if (gCardSlot != 0) {
            menuId = 0x1A;
        } else {
            menuId = 0x19;
        }
    }
    if (gPadType[0] == 2) {
        ((MenuText *)field20)->text = D_8009AB80[menuId];
    } else {
        ((MenuText *)field20)->text = D_8009AB00[menuId];
    }
    if ((arg0 & 0xFF) == 0) {
        obj = (u8 *)((MenuObj *)obj)->next;
        if (obj != D_800A377C[0]) {
            end = D_800A377C[0];
            do {
                val = ((MenuObj *)obj)->orderingDepth;
                if (val > 0) {
                    ((MenuObj *)obj)->orderingDepth =
                        -((MenuObj *)obj)->orderingDepth;
                }
                obj = (u8 *)((MenuObj *)obj)->next;
            } while (obj != end);
        }
        val2 = D_800A377C[0]->orderingDepth;
        if (val2 > 0) {
            val2 = -val2;
        } else if (val2 == 0) {
            val2 = -0xFF;
        }
        D_800A377C[0]->orderingDepth = val2;
    }
    D_800A3770 = 1;
}

// cc: psyq-3.6
void CardMenuWriteSaveSlot(void) {
    s32 isCurrent;
    isCurrent = D_800A358C < D_800A3968;
    strcpy(D_800B9B44, &D_800B0A2C[D_800A358C * 16]);
    CardEnableAndTestEvents();
    if ((CardWriteSaveSlot(D_800B9B44, isCurrent, D_800A358C) & 0xFF) == 1) {
        gCardMenuMessage = 0x11;
    }
    CardTestAndDisableEvents();
}

// cc: psyq-3.6
void CardOpenEvents(void) {
    s32 event;

    EnterCriticalSection();
    D_800A3824 = OpenEvent(0xF4000001, 4, 0x2000, 0);
    event = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    D_800A3828 = event;
    if (event == -1) {
        event = 0;
    }
    event = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    D_800A382C = event;
    if (event == -1) {
        event = 0;
    }
    event = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    D_800A3834 = event;
    if (event == -1) {
        event = 0;
    }
    event = OpenEvent(0xF0000011, 4, 0x2000, 0);
    D_800A38C8 = event;
    if (event == -1) {
        event = 0;
    }
    event = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    D_800A38CC = event;
    if (event == -1) {
        event = 0;
    }
    event = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    D_800A38D0 = event;
    if (event == -1) {
        event = 0;
    }
    D_800A38D4 = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    ExitCriticalSection();
}

// cc: psyq-3.6
s32 CardOpenFile(char *path, s32 flags) {
    if (flags == 0x200) {
        flags = 0x10200;
    }
    return open(path, flags);
}

// cc: psyq-3.6
s32 CardPollStatusEvents(void) {
    u32 i;

    i = 0;
    do {
        i++;
        if (TestEvent(D_800A3824) == 1) {
            return 0;
        }
        if (TestEvent(D_800A3828) == 1) {
            return 1;
        }
        if (TestEvent(D_800A382C) == 1) {
            return 2;
        }
        if (TestEvent(D_800A3834) == 1) {
            return 3;
        }
    } while (i < 0x40000);
    return 1;
}

// cc: psyq-3.6
s32 CardProbeSlots(void) {
    s32 count;
    s32 i;
    s8 result;
    s32 status;

    count = 0;
    i = 0;
    do {
        result = CardCheckStatus((u8)i, 0);
        D_800A3938 = result;
        status = result & 0xFF;
        if (status == 1) {
            gCardMenuMessage = status;
            return 0;
        }
        if (status != 2) {
            count++;
            gCardSlot = i;
        }
        i++;
    } while ((u8)i < 2);
    if ((count & 0xFF) == 2) {
        gCardSlot = 0;
    }
    gCardMenuMessage = 0;
    return count & 0xFF;
}

// cc: psyq-3.6
s32 CardReadSectors(struct DIRENTRY *entry, s32 firstSector, s32 sectorCount,
                    s32 slot, s32 buffer) {
    s32 channel;
    s32 sector;
    s32 offset;
    s32 retries;
    s32 end;
    s32 limit;
    channel = ((slot & 0xFF) != 0) * 0x10;
    sectorCount = sectorCount & 0xFF;
    if (buffer == 0)
        goto success;
    retries = offset = 0;
    sector = (firstSector & 0xFF) + entry->head;
    limit = (sector & 0xFFFF) + sectorCount;
    if ((sector & 0xFFFF) >= limit)
        goto success;
    end = limit;
    do {
        CardTestTransferEvents();
        _new_card();
        _card_read(channel, sector & 0xFFFF, buffer + offset);
        if (CardWaitForEvent() == 0) {
            sector += 1;
            offset += 0x80;
            retries = 0;
        } else if ((u32)(retries & 0xFF) < 0xBU) {
            retries += 1;
        } else {
            return 0;
        }
    } while ((sector & 0xFFFF) < end);
success:
    return 1;
}

// cc: psyq-3.6
s32 CardResolveSlot(void) {
    u8 slot;
    u8 status;

    gCardMenuMessage = 0;
    if (gCardSlot == 0xFF) {
        slot = 0;
    } else {
        slot = gCardSlot;
    }
    status = CardCheckStatus(slot, 0);
    D_800A3938 = status;
    if (status == 1) {
        gCardMenuMessage = 1;
        return 0;
    }
    if (status == 2) {
        if (gCardSlot == 0xFF) {
            status = CardCheckStatus(1, 0);
            D_800A3938 = status;
        }
        switch (D_800A3938) {
        case 1:
            gCardMenuMessage = 1;
            return 0;
        case 2:
            gCardMenuMessage = 2;
            return 0;
        case 0:
        case 3:
            gCardSlot = 1;
            break;
        }
    } else {
        gCardSlot = slot;
    }
    status = func_80059F0C(gCardSlot);
    D_800A3938 = status;
    if (status == 2) {
        gCardMenuMessage = 2;
        return 0;
    }
    if (status == 1) {
        gCardMenuMessage = 3;
        return 0;
    }
    if (status == 3) {
        gCardMenuMessage = 0xD;
        return 0;
    }
    return 1;
}

// cc: psyq-3.6
s32 CardScanDirectory(char *path, struct DIRENTRY *entry) {
    char buffer[128];
    struct DIRENTRY *cursor;
    s32 count;

    strcpy(buffer, path);
    strcat(buffer, gMemoryCardWildcard);
    cursor = entry;
    count = 0;
    if (firstfile(buffer, cursor) == cursor) {
        do {
            count++;
            cursor++;
        } while (nextfile(cursor) == cursor);
    }
    return count;
}

// cc: psyq-3.6
void CardStop(void) {
    extern void StopCARD(void);

    StopCARD();
    EnterCriticalSection();
    DisableEvent(D_800A3824);
    DisableEvent(D_800A3828);
    DisableEvent(D_800A382C);
    DisableEvent(D_800A3834);
    DisableEvent(D_800A38C8);
    DisableEvent(D_800A38CC);
    DisableEvent(D_800A38D0);
    DisableEvent(D_800A38D4);
    ExitCriticalSection();
    EnterCriticalSection();
    CloseEvent(D_800A3824);
    CloseEvent(D_800A3828);
    CloseEvent(D_800A382C);
    CloseEvent(D_800A3834);
    CloseEvent(D_800A38C8);
    CloseEvent(D_800A38CC);
    CloseEvent(D_800A38D0);
    CloseEvent(D_800A38D4);
    ExitCriticalSection();
}

// cc: psyq-3.6
void CardTestAndDisableEvents(void) {
    CardTestEvents();
    CardTestTransferEvents();
    CardDisableEvents();
    ChangeClearPAD(0);
}

// cc: psyq-3.6
void CardTestEvents(void) {
    TestEvent(D_800A3824);
    TestEvent(D_800A3828);
    TestEvent(D_800A382C);
    TestEvent(D_800A3834);
}

// cc: psyq-3.6
void CardTestTransferEvents(void) {
    TestEvent(D_800A38C8);
    TestEvent(D_800A38CC);
    TestEvent(D_800A38D0);
    TestEvent(D_800A38D4);
}

// cc: psyq-3.6
void CardUpdateDriverRecords(u8 arg0, s8 arg1, u8 arg2, u8 arg3) {
    DriverRecord buf;
    u8 *p;
    char *name;
    s32 i;
    s32 top;
    s32 j;
    s32 n;
    s32 value;
    s32 flags;
    u8 slot;
    u8 idx;
    u8 isNew;

    CardEnableAndTestEvents();
    if (CardResolveSlot() & 0xFF) {
        CardLoadSaveTable(0);
    }
    CardTestAndDisableEvents();
    i = arg1;
    if (i >= 0) {
        top = i;
        p = gPlayerDriver + i;
        do {
            isNew = 0;
            idx = RaceFindDriverPosition(*p);
            name = gDriverNames[*p];
            if (D_800A3A58 == 0) {
                slot = 0xFF;
            } else {
                j = 0;
                while (j < D_800A3A58) {
                    if (strcmp(name, D_800A35F4[j].name) == 0) {
                        slot = j;
                        goto found;
                    }
                    j++;
                }
                slot = 0xFF;
            }
        found:
            if (slot == 0xFF) {
                isNew = 1;
            }
            if (arg2 != 0 && top != 0) {
                value = 0x7FFFFFFF;
            } else {
                value = D_800AE1EC[idx];
            }
            if (top != 0) {
                if (arg3 != 0) {
                    flags = 2;
                } else {
                    flags = 8;
                }
            } else {
                flags = 0x18;
            }
            if (isNew) {
                func_8006ADC4(i, gDriverNames[*p], gSelectedTrack[0], idx,
                              value, arg0, D_800B0B1C[idx] == -1, flags);
            } else {
                func_8006B1CC(i, slot, gSelectedTrack[0], idx, value, arg0,
                              D_800B0B1CNM[idx] == -1, flags);
                if (slot != 0) {
                    buf = D_800A35F4[slot];
                    n = slot - 1;
                    while (n >= 0) {
                        D_800A35F4[n + 1] = D_800A35F4[n];
                        n--;
                    }
                    D_800A35F4[0] = buf;
                }
            }
            i--;
            p--;
        } while (i >= 0);
    }
    CardMenuSaveSettings();
    CardEnableAndTestEvents();
    CardResolveSlot();
    func_8006AA70();
    CardTestAndDisableEvents();
}

// cc: psyq-3.6
s32 CardWaitForEvent(void) {
    u32 tries;

    tries = 0;
    for (;;) {
        tries++;
        if (TestEvent(D_800A38C8) == 1)
            return 0;
        if (TestEvent(D_800A38CC) == 1)
            return 1;
        if (TestEvent(D_800A38D0) == 1)
            return 2;
        if (TestEvent(D_800A38D4) == 1)
            return 3;
        if (tries > 0x3FFFFU)
            return 1;
    }
}

// cc: psyq-3.6
s32 CardWriteSaveSlot(char *record, u8 overwrite, u8 index) {
    typedef struct {
        s32 words[0x4F];
    } SaveSlot;
    char path[0x40];
    struct DIRENTRY entry;
    DriverRecord blank;
    u8 sectors;
    s32 fd;
    s32 i;
    s32 j;
    u8 *p;
    SaveSlot *slots;

    gCardMenuMessage = 0;
    if ((CardCountOtherFileBlocks(gCardSlot, gCardFileName) & 0xFF) == 0xF) {
        gCardMenuMessage = 0x1E;
        return 0;
    }
    if (gCardSlot == 0) {
        memcpy(path, gMemoryCardPort0PathPrefix, 6);
    } else {
        memcpy(path, gMemoryCardPort1PathPrefix, 6);
    }
    strcat(path, gCardFileName);
    if ((CardFindFirstFile(path, &entry) & 0xFF) == 0) {
        fd = CardOpenFile(path, 0x200);
        if (fd == -1) {
            gCardMenuMessage = 5;
            return 0;
        }
        CardCloseFile(fd);
        if ((CardFindFirstFile(path, &entry) & 0xFF) == 0) {
            gCardMenuMessage = 0xA;
            return 0;
        }
        if ((CardWriteSectors(&entry, 0, 4, gCardSlot, (s32)D_8009B1E4) &
             0xFF) == 0) {
            gCardMenuMessage = 8;
            return 0;
        }
        if (D_800A3A58 == 0) {
            ((s8 *)&blank)[0] = -1;
            for (j = 0; j < 17; j++) {
                p = (u8 *)&blank + j * 0xC;
                p[0x1D] = 0;
                p[0x1E] = 0;
                p[0x1F] = 0;
                p[0x1C] = 0;
                *(s32 *)&p[0x20] = 0x7FFFFFFF;
            }
        }
        if (D_800A3978 == 0) {
            gCardMenuMessage = 0xE;
            return 0;
        }
        if (D_800A3A58 == 0) {
            D_800A366C[0] = 0;
            D_800A366C[1] = 0;
            D_800A366C[2] = 0;
            D_800A366C[3] = 0;
            for (i = 0; i < 6; i++) {
                (D_800A366C + i)[4] = 0;
            }
            D_800A366C[0xA] = 0;
            D_800A366C[0xB] = 0;
            for (i = 0; i < 12; i++) {
                *(DriverRecord *)(D_800A3978 + i * 0xE8) = blank;
                if (i == 0) {
                    ((u8 *)&blank)[0] = 0;
                }
            }
        }
        if ((CardWriteSectors(&entry, 4, 0x16, gCardSlot, (s32)D_800A366C) &
             0xFF) == 0) {
            gCardMenuMessage = 8;
            return 0;
        }
    }
    slots = (SaveSlot *)(D_800A3A0C + 4);
    if (overwrite != 0) {
        slots[index] = *(SaveSlot *)record;
    } else {
        *(s32 *)D_800A3A0C = ++D_800A3968;
        slots[D_800A3968 - 1] = *(SaveSlot *)record;
    }
    sectors = (D_800A3968 * 0x13C + 0x83) >> 7;
    if ((CardWriteSectors(&entry, 0x1A, sectors, gCardSlot, (s32)D_800A3A0C) &
         0xFF) == 0) {
        gCardMenuMessage = 8;
        return 0;
    }
    return 1;
}

// cc: psyq-3.6
s32 CardWriteSectors(struct DIRENTRY *entry, s32 firstSector, s32 sectorCount,
                     s32 slot, s32 buffer) {
    s32 sector;
    u32 retries;
    s32 offset;
    s32 end;
    s32 limit;
    s32 channel;

    offset = 0;
    retries = 0;
    sector = (firstSector & 0xFF) + entry->head;
    channel = ((slot & 0xFF) != 0) * 0x10;
    limit = (sector & 0xFFFF) + (sectorCount & 0xFF);
    if ((sector & 0xFFFF) < limit) {
        end = limit;
        do {
            CardTestTransferEvents();
            _new_card();
            _card_write(channel, sector & 0xFFFF, buffer + offset);
            if (CardWaitForEvent() == 0) {
                sector += 1;
                offset += 0x80;
                retries = 0;
            } else if ((retries & 0xFF) < 0xB) {
                retries += 1;
            } else {
                return 0;
            }
        } while ((sector & 0xFFFF) < end);
    }
    return 1;
}

// cc: ASPSX
short Card_BlockChecksums( const void *source, int length, unsigned char *out )
{
    const unsigned char *bytes = source;
    int                  count = 0;
    while ( length > CARD_CHECKSUM_BLOCK_SIZE ) {
        out[count++] = Card_ChecksumBytes( bytes, CARD_CHECKSUM_BLOCK_SIZE );
        bytes += CARD_CHECKSUM_BLOCK_SIZE;
        length -= CARD_CHECKSUM_BLOCK_SIZE;
    }
    if ( length > 0 ) {
        out[count] = Card_ChecksumBytes( bytes, length );
        ++count;
    }
    return (short)count;
}

// cc: MASPSX
s32 Card_CheckState(void) {
   s32 eventType;
   Card_ClearSwCardEvents();
   _card_info(0);
   eventType = Card_WaitForSwCardEvent();
   if ((gCardEventState == 2 && eventType == CARD_EVENT_TYPE_IOE) ||
       eventType == CARD_EVENT_TYPE_NEW) {
      /* successful retry or new card; confirm via _card_clear */
      Card_ClearHwCardEvents();
      _card_clear(0);
      Card_WaitForHwCardEvent();
   }
   if (gCardState == 0 || gCardEventState != eventType) {
      if (eventType == CARD_EVENT_TYPE_IOE || eventType == CARD_EVENT_TYPE_NEW) {
         Card_ClearSwCardEvents();
         _card_async_load_directory(0);
         eventType = Card_WaitForSwCardEvent();
         switch (eventType) {
         case CARD_EVENT_TYPE_IOE:
            gCardEventState = 0;
            gCardState = -1;
            break;
         case CARD_EVENT_TYPE_ERROR:
            gCardEventState = 1;
            gCardState = -2;
            break;
         case CARD_EVENT_TYPE_TIMEOUT:
            gCardEventState = 2;
            gCardState = -3;
            break;
         case CARD_EVENT_TYPE_NEW:
            gCardEventState = 0;
            gCardState = -4;
            break;
         }
      } else {
         gCardEventState = eventType;
         if (eventType == CARD_EVENT_TYPE_ERROR) {
            gCardState = -2;
         } else {
            gCardState = -3;
         }
      }
   }
   return gCardState;
}

// cc: ASPSX
unsigned char Card_ChecksumBytes( const unsigned char *bytes, int length )
{
    int result = CARD_CHECKSUM_SEED;
    while ( length > 0 ) {
        result = ( result + *bytes++ ) + 1;
        --length;
    }
    return result;
}

// cc: MASPSX
void Card_ClearHwCardEvents(void) {
   TestEvent(gEventHwCardIOE);
   TestEvent(gEventHwCardError);
   TestEvent(gEventHwCardTimeout);
   TestEvent(gEventHwCardNew);
}

// cc: MASPSX
void Card_ClearSwCardEvents(void) {
   TestEvent(gEventSwCardIOE);
   TestEvent(gEventSwCardError);
   TestEvent(gEventSwCardTimeout);
   TestEvent(gEventSwCardNew);
}

// cc: MASPSX
s32 Card_CountFreeBlocks(void) {
   extern struct DIRENTRY s_dirEntry;
   struct DIRENTRY *dir;
   s32 usedBlocks;
   s32 res;

   res = Card_CheckState();
   if (res != -1) {
      return res;
   }
   usedBlocks = 0;
   strcpy(gCardFilenameBufferPtr, "bu00:");
   strcat(gCardFilenameBufferPtr, "*");
   dir = firstfile(gCardFilenameBufferPtr, &s_dirEntry);
   while (dir == &s_dirEntry) {
      usedBlocks += s_dirEntry.size / BYTES_PER_BLOCK;
      dir = nextfile(&s_dirEntry);
   }
   return TOTAL_BLOCKS - usedBlocks;
}

// cc: MASPSX
s32 Card_CreateFile(u8 *filename, CardFileData_Header *hdr) {
   s32 res, blocks, fd, n;

   res = Card_CheckState();
   if (res != -1) {
      return res;
   }
   blocks = Card_CountFreeBlocks();
   if (blocks < REQUIRED_BLOCKS) {
      return -5;
   }
   fd = FileOpen(filename, O_CREAT | (REQUIRED_BLOCKS << 16));
   if (fd == -1) {
      return -2;
   }
   FileClose(fd);
   fd = FileOpen(filename, O_WRONLY);
   if (fd == -1) {
      return -2;
   }
   n = FileWrite(fd, hdr, sizeof(CardFileData_Header));
   if (n != sizeof(CardFileData_Header)) {
      FileClose(fd);
      return -2;
   }
   FileClose(fd);
   fd = FileOpen(filename, O_RDONLY);
   if (fd == -1) {
      return -2;
   }
   n = FileRead(fd, gCardFileVerifyBufferPtr, sizeof(CardFileData_Header));
   if (n != sizeof(CardFileData_Header)) {
      FileClose(fd);
      return -2;
   }
   FileClose(fd);
   res = memcmp(hdr, gCardFileVerifyBufferPtr, sizeof(CardFileData_Header));
   if (res != 0) {
      return -2;
   }
   return 0;
}

// cc: ASPSX
void Card_DeleteFile( const char *name, int port )
{
    char path[CARD_PATH_SIZE];
    strcpy( path, g_cardDevices[(short)port].prefix );
    strcat( path, name );
    delete ( path );
}

// cc: MASPSX
s32 Card_EmbedIntIntoCaption(s32 n, u8 *dest) {
   s32 i, ct;
   u8 *p;
   u8 buffer[64] = "";

   sprintf(buffer, "%d", n);
   p = &buffer[0];
   ct = 0;
   for (i = 0; i < 8; i++) {
      if (*p == ' ') {
         p++;
         continue;
      }
      if (*p == '\0') {
         break;
      }
      *(dest++) = *(p++);
      ct++;
   }
   return ct;
}

// cc: MASPSX
s32 Card_EmbedIntIntoSjisCaption(s32 n, u8 *dest) {
   s32 i, ct;
   u8 *p;
   u8 buffer[64] = "";

   sprintf(buffer, "%d", n);
   p = &buffer[0];
   ct = 0;
   if (*p == '-') {
      *(dest++) = 0x81;
      *(dest++) = 0x7c;
      p++;
      ct++;
   }
   for (i = 0; i < 8; i++) {
      if (*p == ' ') {
         p++;
         continue;
      }
      if (*p == '\0') {
         break;
      }
      *(dest++) = 0x82;
      *(dest++) = *(p++) + 0x1f;
      ct++;
   }
   return ct;
}

// cc: ASPSX
char *Card_ErrorMessage( int error )
{
    return g_cardErrorMessages[error];
}

// cc: ASPSX
char *Card_EventMessage( int event )
{
    return g_cardEventMessages[event];
}

// cc: MASPSX
s32 Card_FileExists(u8 *filename) {
   s32 res, fd;

   res = Card_CheckState();
   if (res != -1) {
      return res;
   }
   fd = FileOpen(filename, O_RDONLY);
   if (fd == -1) {
      return 0;
   }
   FileClose(fd);
   return 1;
}

// cc: ASPSX
cardDevice_t *Card_FindDevice( short port )
{
    int status[2];
    status[0] = Card_Status( g_cardDevices[0].channel );
    status[1] = Card_Status( g_cardDevices[1].channel );
    if ( port < 2 ) {
        if ( port >= 0 ) {
            int value = status[port];
            if ( value == CARD_EVENT_READY || value == CARD_EVENT_NEW_CARD )
                return &g_cardDevices[port];
            return 0;
        }
    }
    if ( status[0] == CARD_EVENT_READY || status[0] == CARD_EVENT_NEW_CARD )
        return &g_cardDevices[0];
    if ( status[1] == CARD_EVENT_READY || status[1] == CARD_EVENT_NEW_CARD )
        return &g_cardDevices[1];
    return 0;
}

// cc: ASPSX
short Card_FindFiles( struct DIRENTRY *entries, const char *pattern, short port, short *blocks )
{
    struct DIRENTRY  item;
    char             path[CARD_PATH_SIZE];
    const char      *suffix = pattern;
    struct DIRENTRY *entry = entries;
    short            count = 0;
    *blocks = 0;
    strcpy( path, g_cardDevices[port].prefix );
    strcat( path, suffix );
    if ( firstfile( path, &item ) != 0 ) {
        do {
            entry->size = item.size;
            strcpy( entry->name, item.name );
            ++count;
            ++entry;
            *blocks += (long)( (unsigned long)item.size + ( CARD_BLOCK_SIZE - 1UL ) ) / CARD_BLOCK_SIZE;
        } while ( nextfile( &item ) != 0 );
    }
    return count;
}

// cc: MASPSX
s32 Card_LoadInBattleSave(void) {
   s32 res;

   /* TBD: is this redundant? need to check if it's ever actually used;
      Maybe for preparing gRegularSave in lieu of Card_PopulateRegularSave (for reloading from
      battle start) */
   res = Card_ReadRegularSaveIntoBuf(3);
   if (res != 0) {
      return res;
   }
   res = Card_ReadInBattleSaveIntoBuf();
   if (res != 0) {
      return res;
   }
   Card_LoadInBattleSaveFromBuf();
   gState.primary = STATE_LOAD_IN_BATTLE_SAVE;
   gState.secondary = 0;
   gState.state3 = 0;
   gState.state4 = 0;
   return 0;
}

// cc: MASPSX
void Card_LoadInBattleSaveFromBuf(void) {
   // Loads some data immediately (gPartyMembers, gUnits) and saves rest into
   // gDeferredInBattleSaveData for deferred loading (80040bf8, 800183e0, 80051a84, ...)
   s32 i;

   for (i = 0; i < PARTY_CT; i++) {
      gPartyMembers[i] = gInBattleSaveDataPtr->party[i];
   }

   for (i = 0; i < UNIT_CT; i++) {
      gUnits[i] = gInBattleSaveDataPtr->units[i];
   }

   for (i = 0; i < 20; i++) {
      gDeferredInBattleSaveData.chests[i].z = gInBattleSaveDataPtr->chests[i].z;
      gDeferredInBattleSaveData.chests[i].x = gInBattleSaveDataPtr->chests[i].x;
      gDeferredInBattleSaveData.chests[i].item = gInBattleSaveDataPtr->chests[i].item;
   }
   for (i = 0; i < 10; i++) {
      gDeferredInBattleSaveData.crates[i].z = gInBattleSaveDataPtr->crates[i].z;
      gDeferredInBattleSaveData.crates[i].x = gInBattleSaveDataPtr->crates[i].x;
      gDeferredInBattleSaveData.boulders[i].z = gInBattleSaveDataPtr->boulders[i].z;
      gDeferredInBattleSaveData.boulders[i].x = gInBattleSaveDataPtr->boulders[i].x;
   }

   gDeferredInBattleSaveData.worldMapState = gInBattleSaveDataPtr->worldMapState;
   gDeferredInBattleSaveData.townState = gInBattleSaveDataPtr->townState;
   gDeferredInBattleSaveData.worldMapDestination = gInBattleSaveDataPtr->worldMapDestination;
   gDeferredInBattleSaveData.frameCounter = gInBattleSaveDataPtr->frameCounter;
   gDeferredInBattleSaveData.chapter = gInBattleSaveDataPtr->chapter;
   gDeferredInBattleSaveData.section = gInBattleSaveDataPtr->section;

   for (i = 0; i < 20; i++) {
      gDeferredInBattleSaveData.mapState[i] = gInBattleSaveDataPtr->mapState[i];
   }

   gDeferredInBattleSaveData.turn = gInBattleSaveDataPtr->turn;
   gDeferredInBattleSaveData.battle = gInBattleSaveDataPtr->battle;

   for (i = 0; i < DEPOT_CT; i++) {
      gDeferredInBattleSaveData.depot[i] = gInBattleSaveDataPtr->depot[i];
   }

   gDeferredInBattleSaveData.gold = gInBattleSaveDataPtr->gold;
   gDeferredInBattleSaveData.zoom = gInBattleSaveDataPtr->zoom;
   gDeferredInBattleSaveData.lastSelectedUnit = gInBattleSaveDataPtr->lastSelectedUnit;
   gDeferredInBattleSaveData.mono = gInBattleSaveDataPtr->mono;
   gDeferredInBattleSaveData.cameraMode = gInBattleSaveDataPtr->cameraMode;
   gDeferredInBattleSaveData.textSpeed = gInBattleSaveDataPtr->textSpeed;

   for (i = 0; i < 20; i++) {
      gDeferredInBattleSaveData.slainUnits[i].unitId = gInBattleSaveDataPtr->slainUnits[i].unitId;
      gDeferredInBattleSaveData.slainUnits[i].count = gInBattleSaveDataPtr->slainUnits[i].count;
      gDeferredInBattleSaveData.slainUnits[i].reward = gInBattleSaveDataPtr->slainUnits[i].reward;
   }

   for (i = 0; i < 12; i++) {
      gDeferredInBattleSaveData.partyMemberSlain[i] = gInBattleSaveDataPtr->partyMemberSlain[i];
   }

   gDeferredInBattleSaveData.mapCursorX = gInBattleSaveDataPtr->mapCursorX;
   gDeferredInBattleSaveData.mapCursorZ = gInBattleSaveDataPtr->mapCursorZ;
   gDeferredInBattleSaveData.cameraRotationX = gInBattleSaveDataPtr->cameraRotationX;
   gDeferredInBattleSaveData.cameraRotationY = gInBattleSaveDataPtr->cameraRotationY;
   gDeferredInBattleSaveData.debug = gInBattleSaveDataPtr->debug;
}

// cc: MASPSX
s32 Card_LoadRegularSave(u8 fileIdx) {
   s32 res = Card_ReadRegularSaveIntoBuf(fileIdx);
   if (res == 0) {
      SwapOutCodeToVram();
      Card_LoadRegularSave_Internal();
   }
   return res;
}

// cc: MASPSX
void Card_LoadRegularSaveFromBuf(void) {
   s32 i;

   for (i = 0; i < PARTY_CT; i++) {
      gPartyMembers[i] = gRegularSave.party[i];
   }
   for (i = 0; i < DEPOT_CT; i++) {
      gState.depot[i] = gRegularSave.depot[i];
   }

   gState.frameCounter = gRegularSave.frameCounter;
   gState.gold = gRegularSave.gold;
   gState.textSpeed = gRegularSave.textSpeed;
   gState.cameraMode = gRegularSave.cameraMode;
   gState.mono = gRegularSave.mono;
   gState.worldMapState = gRegularSave.worldMapState;
   gState.townState = gRegularSave.townState;
   gState.worldMapDestination = gRegularSave.worldMapDestination;
   gState.saveLocation = gRegularSave.saveLocation;
   gState.chapter = gRegularSave.chapter;
   gState.section = gRegularSave.section;
   gState.debug = gRegularSave.debug;
}

// cc: MASPSX
void Card_LoadRegularSave_Internal(void) {
   Card_LoadRegularSaveFromBuf();
   PerformAudioCommand(!gState.mono ? AUDIO_CMD_STEREO : AUDIO_CMD_MONO);

   switch (gState.saveLocation) {
   case SAVE_LOC_UNK:
      gState.primary = STATE_MOVIE;
      break;
   case SAVE_LOC_BATTLE:
      gState.primary = STATE_31;
      break;
   case SAVE_LOC_WORLD_MAP:
      gState.primary = STATE_6;
      ClearPortraitSet();
      LoadPortraits();
      break;
   case SAVE_LOC_TOWN:
      gState.primary = STATE_7;
      break;
   }

   gState.secondary = 0;
   gState.state3 = 0;
   gState.state4 = 0;
}

// cc: MASPSX
void Card_PopulateInBattleSave(void) {
   s32 i;
   Object *obj;
   u8 numChests, numCrates, numBoulders;

   for (i = 0; i < PARTY_CT; i++) {
      gInBattleSaveDataPtr->party[i] = gPartyMembers[i];
   }

   for (i = 0; i < UNIT_CT; i++) {
      if (gUnits[i].idx) {
         obj = gUnits[i].sprite;
         gUnits[i].tileX = obj->x1.s.hi;
         gUnits[i].tileZ = obj->z1.s.hi;
      }
      gInBattleSaveDataPtr->units[i] = gUnits[i];
   }

   gInBattleSaveDataPtr->worldMapState = gState.worldMapState;
   gInBattleSaveDataPtr->worldMapDestination = gState.worldMapDestination;
   gInBattleSaveDataPtr->townState = gState.townState;
   gInBattleSaveDataPtr->frameCounter = gState.frameCounter;
   gInBattleSaveDataPtr->chapter = gState.chapter;
   gInBattleSaveDataPtr->section = gState.section;

   for (i = 0; i < 20; i++) {
      gInBattleSaveDataPtr->mapState[i] = gState.mapState.bytes[i];
   }

   gInBattleSaveDataPtr->turn = gState.turn;
   gInBattleSaveDataPtr->battle = gState.mapNum;

   for (i = 0; i < DEPOT_CT; i++) {
      gInBattleSaveDataPtr->depot[i] = gState.depot[i];
   }

   gInBattleSaveDataPtr->gold = gState.gold;
   gInBattleSaveDataPtr->zoom = gState.zoom;
   gInBattleSaveDataPtr->lastSelectedUnit = gState.lastSelectedUnit;
   gInBattleSaveDataPtr->mono = gState.mono;
   gInBattleSaveDataPtr->cameraMode = gState.cameraMode;
   gInBattleSaveDataPtr->textSpeed = gState.textSpeed;

   for (i = 0; i < 20; i++) {
      gInBattleSaveDataPtr->slainUnits[i].unitId = gSlainUnits[i].unitId;
      gInBattleSaveDataPtr->slainUnits[i].count = gSlainUnits[i].count;
      gInBattleSaveDataPtr->slainUnits[i].reward = gSlainUnits[i].reward;
   }

   for (i = 0; i < 12; i++) {
      gInBattleSaveDataPtr->partyMemberSlain[i] = gPartyMemberSlain[i];
   }

   gInBattleSaveDataPtr->mapCursorX = gMapCursorX;
   gInBattleSaveDataPtr->mapCursorZ = gMapCursorZ;
   gInBattleSaveDataPtr->cameraRotationX = gCameraRotation.vx;
   gInBattleSaveDataPtr->cameraRotationY = gCameraRotation.vy;
   gInBattleSaveDataPtr->debug = gState.debug;

   for (i = 0; i < 20; i++) {
      gInBattleSaveDataPtr->chests[i].z = 99;
   }
   for (i = 0; i < 10; i++) {
      gInBattleSaveDataPtr->crates[i].z = 99;
      gInBattleSaveDataPtr->boulders[i].z = 99;
   }

   numChests = 0;
   numCrates = 0;
   numBoulders = 0;
   obj = gObjectArray;

   for (i = 0; i < OBJ_DATA_CT; i++) {
      if (obj->functionIndex == OBJF_MAP_OBJECT_CHEST) {
         gInBattleSaveDataPtr->chests[numChests].z = obj->z1.s.hi;
         gInBattleSaveDataPtr->chests[numChests].x = obj->x1.s.hi;
         gInBattleSaveDataPtr->chests[numChests++].item = obj->d.mapObj.param;
      }
      if (obj->functionIndex == OBJF_MAP_OBJECT_CRATE) {
         gInBattleSaveDataPtr->crates[numCrates].z = obj->z1.s.hi;
         gInBattleSaveDataPtr->crates[numCrates++].x = obj->x1.s.hi;
      }
      if (obj->functionIndex == OBJF_MAP_OBJECT_BOULDER) {
         gInBattleSaveDataPtr->boulders[numBoulders].z = obj->z1.s.hi;
         gInBattleSaveDataPtr->boulders[numBoulders++].x = obj->x1.s.hi;
      }
      obj++;
   }
}

// cc: MASPSX
void Card_PopulateRegularSave(void) {
   s32 i;

   for (i = 0; i < PARTY_CT; i++) {
      gRegularSave.party[i] = gPartyMembers[i];
   }
   for (i = 0; i < DEPOT_CT; i++) {
      gRegularSave.depot[i] = gState.depot[i];
   }

   gRegularSave.frameCounter = gState.frameCounter;
   gRegularSave.gold = gState.gold;
   gRegularSave.textSpeed = gState.textSpeed;
   gRegularSave.cameraMode = gState.cameraMode;
   gRegularSave.mono = gState.mono;
   gRegularSave.worldMapState = gState.worldMapState;
   gRegularSave.townState = gState.townState;
   gRegularSave.worldMapDestination = gState.worldMapDestination;
   gRegularSave.saveLocation = gState.saveLocation;
   gRegularSave.chapter = gState.chapter;
   gRegularSave.section = gState.section;
   gRegularSave.debug = gState.debug;
}

// cc: ASPSX
short Card_PresentMask( void )
{
    int present = 0;
    if ( Card_FindDevice( 0 ) )
        present |= CARD_PRESENT_PORT0;
    if ( Card_FindDevice( 1 ) )
        present |= CARD_PRESENT_PORT1;
    return present;
}

// cc: ASPSX
void Card_PrintDirectory( const char *pattern, int port )
{
    struct DIRENTRY item;
    char            path[CARD_PATH_SIZE];
    char           *buffer = path;
    strcpy( buffer, g_cardDevices[(short)port].prefix );
    strcat( buffer, pattern );
    printf( g_cardDirectoryFormat, buffer );
    if ( firstfile( buffer, &item ) != 0 ) {
        do {
            printf( g_cardEntryFormat, &item, item.size );
        } while ( nextfile( &item ) != 0 );
    }
}

// cc: ASPSX
int Card_ReadFile( const char *name, void *destination, short port )
{
    char            path[CARD_PATH_SIZE];
    unsigned char   sums[CARD_CHECKSUM_COUNT_MAX];
    cardChecksums_t stored;
    cardDevice_t   *card;
    unsigned char  *header;
    int             fd;
    int             length;
    int             size;
    short           count;
    short           i;
    card = Card_FindDevice( port );
    if ( card == 0 )
        return CARD_NO_CARD_PRESENT;
    header = Heap_Alloc( sizeof( cardHeader_t ) );
    strcpy( path, card->prefix );
    strcat( path, name );
    fd = open( path, O_RDONLY );
    if ( fd < 0 ) {
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_OPEN;
    }
    size = read( fd, header, sizeof( cardHeader_t ) );
    if ( size != sizeof( cardHeader_t ) ) {
        close( fd );
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_READ_HEADER;
    }
    size = read( fd, &stored, sizeof( cardChecksums_t ) );
    if ( size != sizeof( cardChecksums_t ) ) {
        close( fd );
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_READ_DATA_HEADER;
    }
    length = stored.length;
    size = read( fd, destination, length );
    if ( size != length ) {
        close( fd );
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_READ_DATA;
    }
    close( fd );
    Heap_Free( sizeof( cardHeader_t ) );
    count = Card_BlockChecksums( destination, size, sums );
    for ( i = 0; i < count; i++ )
        if ( sums[i] != stored.sums[i] )
            return CARD_CHECKSUM_ERROR;
    return CARD_NO_ERROR;
}

// cc: MASPSX
s32 Card_ReadFileListing(void) { return Card_ReadFileListingIntoBuf(); }

// cc: MASPSX
s32 Card_ReadFileListingInto(CardFileData_Listing *buf) {
   CardFileData_Listing *listing;
   u32 checksum;
   s32 res, size = 0x100;
   if (!Card_FileExists(gCardFilePath)) {
      return 1;
   }
   memset(gCardFileBufferPtr, '\0', size);
   listing = (CardFileData_Listing *)gCardFileBufferPtr;
   res = Card_ReadFile(gCardFilePath, gCardFileBufferPtr, size, 0);
   if (res != 0) {
      return res;
   }
   checksum = CalculateChecksum(sizeof(CardFileData_Listing) - 4, gCardFileBufferPtr + 4);
   if (listing->checksum != checksum) {
      return 2;
   } else {
      *(RawListingData *)buf = *(RawListingData *)gCardFileBufferPtr;
      return 0;
   }
}

// cc: MASPSX
s32 Card_ReadFileListingIntoBuf(void) { return Card_ReadFileListingInto(gCardFileListingPtr); }

// cc: MASPSX
s32 Card_ReadHeadOfArbitraryFile(u8 *filename, void *buf) {
   /* Reads first 128 bytes of a file; unused? */
   s32 res, fd, n;

   res = Card_CheckState();
   if (res != -1) {
      return res;
   }
   strcpy(gCardFilenameBufferPtr, "bu00:");
   strcat(gCardFilenameBufferPtr, filename);
   fd = FileOpen(gCardFilenameBufferPtr, O_RDONLY);
   if (fd == -1) {
      return -2;
   }
   n = FileRead(fd, buf, 128);
   if (n == -1) {
      FileClose(fd);
      return -2;
   }
   FileClose(fd);
   return 0;
}

// cc: ASPSX
int Card_ReadHeader( const char *name, cardHeader_t *header, short port )
{
    char          path[CARD_HEADER_PATH_SIZE];
    cardTitle_t   title;
    cardDevice_t *card;
    int           fd;
    card = Card_FindDevice( port );
    if ( card == 0 )
        return CARD_NO_CARD_PRESENT;
    strcpy( path, card->prefix );
    strcat( path, name );
    fd = open( path, O_RDONLY );
    if ( fd < 0 ) {
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_OPEN;
    }
    if ( read( fd, header, sizeof( cardHeader_t ) ) != sizeof( cardHeader_t ) ) {
        close( fd );
        return CARD_NOT_READ_HEADER;
    }
    close( fd );
    title = header->title;
    Card_SJISToASCII( &title, &header->title );
    return CARD_NO_ERROR;
}

// cc: MASPSX
s32 Card_ReadInBattleSaveInto(CardFileData_InBattleSave *buf) {
   CardFileData_InBattleSave *save;
   u32 checksum;
   s32 res, size = 0x1700;
   if (!Card_FileExists(gCardFilePath)) {
      return 1;
   }
   memset(gCardFileBufferPtr, '\0', size);
   save = (CardFileData_InBattleSave *)gCardFileBufferPtr;
   res = Card_ReadFile(gCardFilePath, gCardFileBufferPtr, size, 0x2000);
   if (res != 0) {
      return res;
   }
   checksum = CalculateChecksum(sizeof(CardFileData_InBattleSave) - 4, gCardFileBufferPtr + 4);
   if (save->checksum != checksum) {
      return 2;
   } else {
      *(RawInBattleSaveData *)buf = *(RawInBattleSaveData *)gCardFileBufferPtr;
      return 0;
   }
}

// cc: MASPSX
s32 Card_ReadInBattleSaveIntoBuf(void) { return Card_ReadInBattleSaveInto(gInBattleSaveDataPtr); }

// cc: MASPSX
s32 Card_ReadRegularSaveInto(s32 fileIdx, CardFileData_RegularSave *buf) {
   CardFileData_RegularSave *save;
   u32 checksum;
   s32 res, size = 0x380;
   if (!Card_FileExists(gCardFilePath)) {
      return 1;
   }
   memset(gCardFileBufferPtr, '\0', size);
   save = (CardFileData_RegularSave *)gCardFileBufferPtr;
   res = Card_ReadFile(gCardFilePath, gCardFileBufferPtr, size, (fileIdx + 1) * 0x400);
   if (res != 0) {
      return res;
   }
   checksum = CalculateChecksum(sizeof(CardFileData_RegularSave) - 4, gCardFileBufferPtr + 4);
   if (save->checksum != checksum) {
      return 2;
   } else {
      *(RawSaveData *)buf = *(RawSaveData *)gCardFileBufferPtr;
      return 0;
   }
}

// cc: MASPSX
s32 Card_ReadRegularSaveIntoBuf(u8 fileIdx) {
   s32 res;

   res = Card_ReadRegularSaveInto(fileIdx, gRegularSaveDataPtr);
   if (res != 0) {
      return res;
   }
   gRegularSave = *gRegularSaveDataPtr;
   return res;
}

// cc: ASPSX
int Card_Status( short channel )
{
    int result = _card_info( channel );
    if ( result == 0 )
        return CARD_EVENT_NO_CARD;
    return Card_WaitEvent();
}

// cc: MASPSX
void Card_UpdateCaption(u8 fileIdx) {
   s32 level, hours, minutes, totalSeconds, totalMinutes;
   u8 *p;
   u8 chapter, section;
   u8 unused[48];
   u8 buffer[40] = "Chap.   Sct.    L      :  ";

   // e.g. Chap. 1 Sct. 1  L5    0:06
   //      01234567890123456789012345

   level = 0;
   while (BigIntCompare(gPartyMembers[UNIT_ASH].experience, gExperienceLevels[level]) < 2) {
      level++;
   }
   if (level > 50) {
      level = 50;
   }

   chapter = gState.chapter;
   section = gState.section;
   buffer[6] = (chapter & 0xf) + ASCII_DIGIT;
   buffer[13] = (section & 0xf) + ASCII_DIGIT;
   Card_EmbedIntIntoCaption(level, &buffer[17]);

   totalSeconds = gState.frameCounter / 60;
   totalMinutes = totalSeconds / 60;
   hours = totalMinutes / 60;
   minutes = totalMinutes % 60;

   p = &buffer[20];
   if (hours > 999) {
      hours = 999;
   }
   if (hours < 10) {
      p += 2;
   } else if (hours < 100) {
      p++;
   }
   Card_EmbedIntIntoCaption(hours, p);

   p = &buffer[24];
   if (minutes < 10) {
      Card_EmbedIntIntoCaption(0, p);
      p++;
   }
   Card_EmbedIntIntoCaption(minutes, p);

   strcpy(gCardFileListingPtr->captions[fileIdx], buffer);
}

// cc: ASPSX
int Card_WaitEvent( void )
{
    for ( ;; ) {
        if ( TestEvent( g_cardEventComplete ) == 1 )
            return CARD_EVENT_READY;
        if ( TestEvent( g_cardEventError ) == 1 )
            return CARD_EVENT_FAIL;
        if ( TestEvent( g_cardEventTimeout ) == 1 )
            return CARD_EVENT_NO_CARD;
        if ( TestEvent( g_cardEventNewDevice ) == 1 )
            return CARD_EVENT_NEW_CARD;
    }
}

// cc: MASPSX
s32 Card_WaitForHwCardEvent(void) {
   while (1) {
      if (TestEvent(gEventHwCardIOE) == 1) {
         return CARD_EVENT_TYPE_IOE;
      }
      if (TestEvent(gEventHwCardError) == 1) {
         return CARD_EVENT_TYPE_ERROR;
      }
      if (TestEvent(gEventHwCardTimeout) == 1) {
         return CARD_EVENT_TYPE_TIMEOUT;
      }
      if (TestEvent(gEventHwCardNew) == 1) {
         return CARD_EVENT_TYPE_NEW;
      }
   }
}

// cc: MASPSX
s32 Card_WaitForSwCardEvent(void) {
   while (1) {
      if (TestEvent(gEventSwCardIOE) == 1) {
         return CARD_EVENT_TYPE_IOE;
      }
      if (TestEvent(gEventSwCardError) == 1) {
         return CARD_EVENT_TYPE_ERROR;
      }
      if (TestEvent(gEventSwCardTimeout) == 1) {
         return CARD_EVENT_TYPE_TIMEOUT;
      }
      if (TestEvent(gEventSwCardNew) == 1) {
         return CARD_EVENT_TYPE_NEW;
      }
   }
}

// cc: ASPSX
int Card_WriteFile( const char *name, void *data, int length, short port )
{
    char            path[CARD_PATH_SIZE];
    cardChecksums_t stored;
    cardDevice_t   *card;
    cardHeader_t   *header;
    unsigned int    total;
    unsigned int    rounded;
    int             fd;
    int             size = length;
    void           *source = data;

    card = Card_FindDevice( port );
    if ( card == 0 )
        return CARD_NO_CARD_PRESENT;
    header = Heap_Alloc( sizeof( cardHeader_t ) );
    strcpy( path, card->prefix );
    strcat( path, name );
    header->magic[0] = 'S';
    header->magic[1] = 'C';
    header->iconFlag = CARD_ICON_FLAG_ONE_FRAME;
    Card_ASCIIToSJIS( "Alien Trilogy save games        ", &header->title );
    header->clut = g_cardCLUT;
    header->icons[0] = g_cardIcon;
    header->icons[1] = g_cardIcon;
    header->icons[2] = g_cardIcon;
    total = size + sizeof( cardHeader_t ) + sizeof( cardChecksums_t );
    rounded = total / CARD_BLOCK_SIZE * CARD_BLOCK_SIZE;
    if ( total % CARD_BLOCK_SIZE )
        rounded += CARD_BLOCK_SIZE;
    header->blocks = rounded / CARD_BLOCK_SIZE;
    stored.length = size;
    Card_BlockChecksums( source, size, stored.sums );
    fd = open( path, O_WRONLY );
    if ( fd >= 0 ) {
        close( fd );
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_FILE_EXISTS;
    }
    fd = open( path, ( header->blocks << CARD_OPEN_BLOCKS_SHIFT ) | O_CREAT );
    if ( fd == -1 ) {
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_CREATE;
    }
    close( fd );
    fd = open( path, O_WRONLY );
    if ( fd == -1 ) {
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_OPEN;
    }
    if ( write( fd, header, sizeof( cardHeader_t ) ) != sizeof( cardHeader_t ) ) {
        close( fd );
        Card_DeleteFile( name, card->selector );
        Heap_Free( sizeof( cardHeader_t ) );
        return CARD_NOT_WRITE_HEADER;
    }
    Heap_Free( sizeof( cardHeader_t ) );
    if ( write( fd, &stored, sizeof( cardChecksums_t ) ) != sizeof( cardChecksums_t ) ) {
        close( fd );
        Card_DeleteFile( name, card->selector );
        return CARD_NOT_WRITE_DATA_HEADER;
    }
    if ( write( fd, source, size ) != size ) {
        close( fd );
        Card_DeleteFile( name, card->selector );
        return CARD_NOT_WRITE_DATA;
    }
    close( fd );
    return CARD_NO_ERROR;
}

// cc: MASPSX
s32 Card_WriteFileListing(void) { return Card_WriteFileListingFromBuf(); }

// cc: MASPSX
s32 Card_WriteFileListingFrom(CardFileData_Listing *buf) {
   CardFileData_Listing *listing;
   s32 res, size = 0x100;
   res = Card_FileExists(gCardFilePath);
   if (res == 0) {
      res = Card_CreateFile(gCardFilePath, &gCardFileHeader);
      if (res != 0) {
         return res;
      }
   }
   memset(gCardFileBufferPtr, '\0', size);
   *(RawListingData *)gCardFileBufferPtr = *(RawListingData *)buf;
   listing = (CardFileData_Listing *)gCardFileBufferPtr;
   listing->checksum = CalculateChecksum(sizeof(CardFileData_Listing) - 4, gCardFileBufferPtr + 4);
   return Card_WriteFile(gCardFilePath, gCardFileBufferPtr, size, 0);
}

// cc: MASPSX
s32 Card_WriteFileListingFromBuf(void) { return Card_WriteFileListingFrom(gCardFileListingPtr); }

// cc: MASPSX
s32 Card_WriteInBattleSave(void) {
   s32 res;

   gState.saveLocation = SAVE_LOC_BATTLE;

   res = Card_WriteRegularSaveFromBuf(3);
   if (res != 0) {
      return res;
   }
   Card_PopulateInBattleSave();
   return Card_WriteInBattleSaveFromBuf();
}

// cc: MASPSX
s32 Card_WriteInBattleSaveFrom(CardFileData_InBattleSave *buf) {
   CardFileData_InBattleSave *save;
   s32 res, size = 0x1700;
   res = Card_FileExists(gCardFilePath);
   if (res == 0) {
      res = Card_CreateFile(gCardFilePath, &gCardFileHeader);
      if (res != 0) {
         return res;
      }
   }
   memset(gCardFileBufferPtr, '\0', size);
   *(RawInBattleSaveData *)gCardFileBufferPtr = *(RawInBattleSaveData *)buf;
   save = (CardFileData_InBattleSave *)gCardFileBufferPtr;
   save->checksum =
       CalculateChecksum(sizeof(CardFileData_InBattleSave) - 4, gCardFileBufferPtr + 4);
   return Card_WriteFile(gCardFilePath, gCardFileBufferPtr, size, 0x2000);
}

// cc: MASPSX
s32 Card_WriteInBattleSaveFromBuf(void) { return Card_WriteInBattleSaveFrom(gInBattleSaveDataPtr); }

// cc: MASPSX
s32 Card_WriteRegularSave(u8 fileIdx) {
   Card_PopulateRegularSave();
   return Card_WriteRegularSaveFromBuf(fileIdx);
}

// cc: MASPSX
s32 Card_WriteRegularSaveFrom(s32 fileIdx, CardFileData_RegularSave *buf) {
   CardFileData_RegularSave *save;
   s32 res, size = 0x380;
   res = Card_FileExists(gCardFilePath);
   if (res == 0) {
      res = Card_CreateFile(gCardFilePath, &gCardFileHeader);
      if (res != 0) {
         return res;
      }
   }
   memset(gCardFileBufferPtr, '\0', size);
   *(RawSaveData *)gCardFileBufferPtr = *(RawSaveData *)buf;
   save = (CardFileData_RegularSave *)gCardFileBufferPtr;
   // Size/location are adjusted by 4 bytes to exclude previous checksum from calculation
   save->checksum = CalculateChecksum(sizeof(CardFileData_RegularSave) - 4, gCardFileBufferPtr + 4);
   // 1 is added to fileIdx since first 0x400 bytes are reserved for listing data
   return Card_WriteFile(gCardFilePath, gCardFileBufferPtr, size, (fileIdx + 1) * 0x400);
}

// cc: MASPSX
s32 Card_WriteRegularSaveFromBuf(u8 fileIdx) {
   return Card_WriteRegularSaveFrom(fileIdx, &gRegularSave);
}

// cc: psyq-3.6
void CdApplyMixVolume(void) {
    CdlATV vol;

    if (gCdAnnouncerAbsolute2[0] == 0) {
        vol.val0 = vol.val1 = vol.val2 = vol.val3 =
            gCdVolumeAbsolute3[0] * 125 / 100;
        CdMix(&vol);
    }
}

// cc: psyq-3.6
void CdDisableDebug(void) {
    CdSetDebug(0);
}

// cc: psyq-3.6
void CdEnablePlaybackAndSetVolume(void) {
    gCdAudioEnabledAbsolute[0] = 1;
    CdPlayAudioTrack(3);
    CdSetMixVolume(gCdVolume);
}

// cc: psyq.
char *CdLastPos_slps01144(void)
{
    return &D_8009BBEC;
}

// cc: psyq-3.6
void CdLoadFileByIndex(s32 buffer, s32 fileId) {
    u8 pad[0x40];
    u8 result[8];
    s32 value;

    if (gCdTocRead == 0) {
        CdGetToc(gCdToc);
        gCdTocRead = 1;
    }
    CdIntToPos(gDatFileTable[fileId * 3] + 0x13C, gCurrentFilePos);
    while (CdSync(1, result) == 0) {
        VSync(0);
    }
    value = gDatFileTable[fileId * 3 + 1];
    gCurrentFileId = fileId;
    gCurrentFileSize[0] = value;
    FileRead(buffer, 1, value, gCurrentFilePos);
}

// cc: psyq-3.6
void CdPlayAudioTrack(s32 arg0) {
    CdlATV vol;
    u8 filter[4];
    volatile u_char result[0x30];
    CdlLOC *lastPos;
    s32 remainder;
    CdlLOC *pos;

    if (CdGetToc(gCdToc) < 2) {
        return;
    }
    filter[0] = 5;
    if (CdControl(0xE, filter, 0) == 0) {
        return;
    }
    CdSetDebug(0);
    remainder = arg0 - arg0 / 6 * 6;
    arg0 = remainder;
    if (arg0 < 0) {
        remainder = 0;
        remainder -= arg0;
        gCdAudioTrack = remainder + 2;
    } else {
        gCdAudioTrack = remainder + 2;
    }
    pos = &gCdAudioTrackPos[0];
    CdIntToPos(0x19649, pos);
    lastPos = pos + 5;
    CdIntToPos(0x1C4B8, gCdAudioTrackPos + 1);
    CdIntToPos(0x1F278, gCdAudioTrackPos + 2);
    CdIntToPos(0x2219A, gCdAudioTrackPos + 3);
    CdIntToPos(0x250DB, gCdAudioTrackPos + 4);
    CdIntToPos(0x25EFF, lastPos);
    CdControl(2, (u_char *)(gCdAudioTrackPos + gCdAudioTrack - 2), 0);
    if (gCdAudioEnabledAbsolute[0] != 0) {
        CdControlB(3, 0, 0);
    }
    vol.val3 = 0x7F;
    vol.val2 = 0x7F;
    vol.val1 = 0x7F;
    vol.val0 = 0x7F;
    CdMix(&vol);
}

// cc: gcc-2.7.2-psx
s32 CdQueueBusy(void) {
    if (D_8006AEF8 != D_8006AEFC) {
        if (D_80076214 == 0) {
            if (D_8007620C & 0x80) {
                return 2;
            }
            if (D_8007620C & 0x20) {
                return 4;
            }
            return 1;
        }
    } else {
        D_8007620C = 0;
        if (D_80076214 == 0) {
            return 0;
        }
    }
    D_80076214 = 0;
    return 8;
}

// cc: gcc-2.7.2-psx
s32 CdReadRequest(int *cdlFile, void *dest, s32 size, s32 mode) {
    s32 sector;
    if (CdQueueBusy() != 0) {
        return 0;
    }
    if (cdReq_curSector == 0) {
        sector = *cdlFile;
    } else {
        sector = *cdlFile;
        if (sector != cdReq_curSector) {
            return 0;
        }
    }
    cdReq_dest = dest;
    cdReq_size = size;
    cdReq_cdlFile = cdlFile;
    D_800AE724 = mode;
    D_800AE720 = 0;
    cdReq_curSector = sector;
    if (mode == 0) {
        D_800AE720 = 1;
    }
    CdReadStateMachine(0);
    return cdReq_result;
}

// cc: psyq-3.6
void CdSeekToSector(s32 sector) {
    u8 pos[0x18];
    s8 filter[8];
    u8 result[8];

    CdIntToPos(sector, pos);
    do {
    } while (CdControl(2, pos, result) == 0);
    do {
    } while (CdControl(0x15, pos, result) == 0);
    CdSync(0, result);
    do {
        filter[0] = -0x80;
    } while (CdControl(0xE, filter, result) == 0);
    CdSync(0, result);
}

// cc: psyq-3.6
void CdSetMixVolume(s32 arg) {
    CdlATV vol;
    u8 value;
    value = ((arg & 0xFF) * 125) / 100;
    vol.val0 = value;
    vol.val1 = value;
    vol.val2 = value;
    vol.val3 = value;
    CdMix(&vol);
}

// cc: psyq.
unsigned char CdStatus_slps01144(void)
{
    return D_8009BBE0;
}

// cc: psyq-3.6
void CdStopIfPlaybackChanged(void) {
    u_char param[8];
    u_char result[8];

    if (gCdAudioEnabledAbsolute[0] == 0) {
        return;
    }
    if (D_800A2EC8[0] != 0) {
        return;
    }
    CdControl(1, 0, D_800AE24C);
    param[0] = 0;
    CdControl(0x11, param, result);
    if (result[0] == gCdAudioTrack) {
        return;
    }
    CdControl(2, (u_char *)&gCdToc[gCdAudioTrack], 0);
    CdControl(3, 0, 0);
}

// cc: psyq-3.6
s32 CdStreamAvailable(void) {
    return (gCdStream[0x448 / 4] << 11) -
           ((gCdStream[0x440 / 4] << 11) + gCdStream[0x444 / 4]);
}

// cc: psyq-3.6
s32 CdStreamInit(s32 *mem, s32 arg1, s32 *src, u32 count) {
    typedef struct {
        s32 w[6];
    } SixWords;
    s32 mode;
    s32 pad1;
    s32 pad2;
    s32 len;
    s32 temp;
    s32 end;
    s32 off;
    u32 i;
    s32 *srcp;
    s32 *dstp;

    len = D_800A3510;
    len <<= 11;
    len += 0x57C;
    (void)&mode;
    (void)&pad1;
    (void)&pad2;
    bzero(mem, D_800A3514 + len + D_800A3518 * 56);
    temp = (s32)mem + 0x57C;
    gCdStream = mem;
    D_800A3504 = temp;
    mem[0x570 / 4] = arg1;
    mem[0x414 / 4] = 0;
    mem[0x418 / 4] = 0;
    mem[0x41C / 4] = 0;
    mem[0x43C / 4] = 0;
    mem[0x434 / 4] = 0;
    mem[0x430 / 4] = 0;
    mem[0x42C / 4] = 0;
    mem[0x440 / 4] = 0;
    mem[0x448 / 4] = 0;
    mem[0x44C / 4] = 0;
    end = temp + D_800A3518 * 56;
    D_800A3508 = end;
    D_800A350C = end + D_800A3514;
    if (count != 0) {
        i = 0;
        srcp = src;
        off = 0;
    again:
        dstp = (s32 *)(off + D_800A3504);
        *(SixWords *)&dstp[3] = *(SixWords *)srcp;
        srcp += 6;
        off += 0x38;
        i++;
        if (i < count) {
            goto again;
        }
    }
    ((volatile s32 *)gCdStream)[0x438 / 4] = count;
    ((volatile s32 *)gCdStream)[0x424 / 4] = 0;
    ((volatile s32 *)gCdStream)[0x428 / 4] = 0;
    do {
    } while (0);
    gCdStream[0x574 / 4] = (s32)CdDataCallback(0);
    gCdStream[0x578 / 4] = (s32)CdReadCallback(0);
    func_800710D8();
    CdSync(0, 0);
    *(u8 *)&mode = CdlModeSpeed | CdlModeSize1;
    CdControlB(CdlSetmode, (u_char *)&mode, 0);
    SwEnterCriticalSection();
    gCdStream[0x410 / 4] = 0;
    gCdStream[0x408 / 4] = 0;
    ((volatile s32 *)gCdStream)[0x40C / 4] = 0;
    D_800A33B8 = (s32)CdSyncCallback(func_80070F40);
    D_800A33BC = (s32)CdReadyCallback(CdStreamReadyCallback);
    gCdStream[0x420 / 4] = 1;
    ((volatile s32 *)gCdStream)[0x41C / 4] = 1;
    SwExitCriticalSection();
    return 1;
}

// cc: psyq-3.6
void CdStreamReadyCallback(u8 intr, u8 *result) {
    CdlLOC loc[8];
    s32 *record;
    CdlLOC *loc2;
    u8 *position;
    s32 sector;
    s32 pos;
    s32 i;
    s32 used;
    s32 limit;
    s32 avail;
    s32 contiguous;
    register s32 base asm("a0");
    s32 size;
    s32 n;
    s32 test;
    register s32 availReg asm("t1");
    s32 contiguousReg;
    volatile s32 *stream;

    if (intr != CdlDataReady) {
        ++STREAM[0x424 / 4];
        return;
    }
    if ((u32)STREAM[0x424 / 4] >= 2) {
        return;
    }
    STREAM[0x424 / 4] = 0;
    if (STREAM[0x414 / 4] != 2) {
        return;
    }
    if (STREAM[0] == 0) {
        return;
    }
    if (D_800A33B0Small != 0) {
        i = 0;
        while (*D_800A33B4 & 0x1000000) {
            if (++i == 0x10001) {
                break;
            }
        }
    }
    if (STREAM[1] & 3) {
        goto error;
    }
    CdGetSector(loc, 3);
    CdDataSync(0);
    pos = CdPosToInt(loc);
    position = (u8 *)gCdStream[0x430 / 4];
    loc2 = (CdlLOC *)(position + 0xC);
    sector = ((s32 *)position)[2];
    position += 0x24;
    CdIntToPos(CdPosToInt(loc2) + sector, (CdlLOC *)position);
    if (CdPosToInt((CdlLOC *)((s32 *)gCdStream[0x430 / 4] + 9)) != pos) {
        CdGetSector((void *)gCdStream[1], 0x200);
        CdDataSync(0);
        CdGetSector(gCdStream + 0x458 / 4, 0x46);
        CdDataSync(0);
        position = (u8 *)gCdStream[0x430 / 4];
        loc2 = (CdlLOC *)(position + 0xC);
        sector = ((s32 *)position)[2];
        position += 0x24;
        CdIntToPos(CdPosToInt(loc2) + sector, (CdlLOC *)position);
        ++STREAM[0x428 / 4];
        STREAM[0x418 / 4] = 2;
        STREAM[0x414 / 4] = 1;
        position = (u8 *)gCdStream[0x430 / 4] + 0x24;
        ((s32 *)STREAM)[STREAM[0x40C / 4]++ + 2] = CdlSeekL;
        ((s32 *)STREAM)[STREAM[0x40C / 4]++ + 2] = (s32)position;
        ((s32 *)STREAM)[STREAM[0x40C / 4]++ + 2] = 0;
        STREAM[0x40C / 4] = (u32)STREAM[0x40C / 4] % 48;
        ++STREAM[0x410 / 4];
        if (STREAM[0x410 / 4] == 1) {
            while (CdControlF(CdlSeekL, position) == 0) {
            }
        }
        STREAM[0x450 / 4] = gCdStream[1];
        STREAM[0x454 / 4] = gCdStream[0];
        position = (u8 *)gCdStream[0x430 / 4] + 0x24;
        ((s32 *)STREAM)[STREAM[0x40C / 4]++ + 2] = CdlReadN;
        ((s32 *)STREAM)[STREAM[0x40C / 4]++ + 2] = (s32)position;
        ((s32 *)STREAM)[STREAM[0x40C / 4]++ + 2] = 0;
        STREAM[0x40C / 4] = (u32)STREAM[0x40C / 4] % 48;
        ++STREAM[0x410 / 4];
        if (STREAM[0x410 / 4] == 1) {
            while (CdControlF(CdlReadN, position) == 0) {
            }
        }
        return;
    }
    CdGetSector((void *)gCdStream[1], 0x200);
    CdDataSync(0);
    CdGetSector(gCdStream + 0x458 / 4, 0x46);
    CdDataSync(0);
    stream = STREAM;
    --stream[0];
    stream[1] += 0x800;
    ++((volatile s32 *)((s32 *)stream)[0x430 / 4])[2];
    ++stream[0x448 / 4];
    if (stream[0] != 0) {
        return;
    }
    record = (s32 *)stream[0x430 / 4];
    pos = stream[0];
    limit = record[0] - (((volatile s32 *)record)[2] + pos);
    used = stream[0x448 / 4] + pos;
    size = D_800A3510;
    n = used;
    n = stream[0x440 / 4] + size - n;
    contiguous = size - (u32)used % size;
    avail = n;
    availReg = avail;
    contiguousReg = contiguous;
    /* Keep the minimum operands in the retail registers. */
    test = avail < contiguous;
    if (test) {
        n = avail;
    } else {
        n = contiguous;
    }
    if (n < limit) {
        limit = n;
    }
    if (limit != 0) {
        base = record[0x30 / 4];
        do {
            if (stream[1] == base + (size << 11)) {
                stream[1] = base;
            }
        } while (0);
        STREAM[0] = limit;
        return;
    }
    stream[0] = 0;
    stream[0x414 / 4] = 0;
    return;
error:
    STREAM[0x414 / 4] = 0;
}

// cc: psyq-3.6
void CdStreamSetEnabled(s32 enable) {
    u8 mode;
    s32 enabled;

    if (enable != 0) {
        CdSync(0, 0);
        mode = CdlModeSpeed | CdlModeSize1;
        CdControlB(CdlSetmode, &mode, 0);
        SwEnterCriticalSection();
        gCdStream[0x410 / 4] = 0;
        gCdStream[0x408 / 4] = 0;
        ((volatile s32 *)gCdStream)[0x40C / 4] = 0;
        D_800A33B8 = (s32)CdSyncCallback(func_80070F40);
        D_800A33BC = (s32)CdReadyCallback(CdStreamReadyCallback);
        gCdStream[0x420 / 4] = 1;
        ((volatile s32 *)gCdStream)[0x41C / 4] = 1;
    } else {
        SwEnterCriticalSection();
        enabled = gCdStream[0x420 / 4];
        gCdStream[0x41C / 4] = 0;
        gCdStream[0x410 / 4] = 0;
        gCdStream[0x408 / 4] = 0;
        ((volatile s32 *)gCdStream)[0x40C / 4] = 0;
        if (enabled != 0) {
            CdSyncCallback((void *)D_800A33B8);
            CdReadyCallback((void *)D_800A33BC);
            D_800A33B8 = 0;
            D_800A33BC = 0;
            gCdStream[0x420 / 4] = 0;
        }
    }
    SwExitCriticalSection();
}

// cc: psyq-3.6
void CdStreamShutdown(void) {
    s32 enabled;
    s32 pad[2];

    if (gCdStream[0x420 / 4] != 0) {
        CdDataCallback((void *)gCdStream[0x574 / 4]);
        CdReadCallback((void *)gCdStream[0x578 / 4]);
        SwEnterCriticalSection();
        enabled = gCdStream[0x420 / 4];
        gCdStream[0x41C / 4] = 0;
        gCdStream[0x410 / 4] = 0;
        gCdStream[0x408 / 4] = 0;
        ((volatile s32 *)gCdStream)[0x40C / 4] = 0;
        if (enabled != 0) {
            CdSyncCallback((void *)D_800A33B8);
            CdReadyCallback((void *)D_800A33BC);
            D_800A33B8 = 0;
            D_800A33BC = 0;
            gCdStream[0x420 / 4] = 0;
        }
        SwExitCriticalSection();
    }
}

// cc: psyq-3.6
void CdUpdateStream(void) {
    u8 param[0x20];
    u8 result[0x20];
    u8 mode;
    u8 *clearResult;
    u8 *controlResult;
    CdlLOC *loc;
    s32 completeStatus;
    s32 test;
    s32 requestState;
    u8 *pendingPosition;
    s32 readSectors;
    s32 availableSectors;
    s32 availableLimit;
    s32 contiguousSectors;
    s32 remainingSectors;
    s32 *activeRecord;
    s32 *refillRecord;
    s32 *bufferRecord;
    register u8 *restartPosition asm("s0");
    register u8 *refillPosition asm("s0");
    u8 *readPosition;
    s32 *initialStream;
    s32 *stoppedStream;
    s32 *startedStream;
    s32 *restartStream;
    s32 *restartSeekStream;
    s32 *restartReadStream;
    s32 *serviceStream;
    s32 *ringStream;
    s32 *refillSeekStream;
    register s32 *refillReadStream asm("a0");
    volatile s32 *restartSeekQueue;
    volatile s32 *restartReadQueue;
    volatile s32 *refillSeekQueue;
    volatile s32 *refillReadQueue;
    u32 bufferSector;
    s32 bufferBase;
    s32 *restartReadRecord;
    s32 readBuffer;
    s32 unusedPending;
    s32 restartSector;
    s32 refillSector;
    void (*callback)(void);
    register CdlCB noCallback asm("a0");

    initialStream = gCdStream;
    if ((u32)initialStream[0x424 / 4] >= 2) {
        callback = (void (*)(void))initialStream[0x570 / 4];
        if (callback != 0) {
            callback();
        }
        completeStatus = CdlComplete;
        SwEnterCriticalSection();

        do {
            stoppedStream = gCdStream;
        } while (0);

        noCallback = 0;
        asm("" : : "r"(noCallback));
        stoppedStream[0x410 / 4] = 0;
        stoppedStream[0x408 / 4] = 0;
        stoppedStream[0x40C / 4] = 0;
        ((volatile s32 *)stoppedStream)[0x41C / 4] = 0;
        CdSyncCallback(noCallback);
        CdReadyCallback(0);
        SwExitCriticalSection();
        CdControl(CdlStop, 0, 0);
        do {
            bzero(param, 0x20);
            clearResult = result;
            bzero(clearResult, 0x20);
            clearResult = 0;
            controlResult = result;
            test = CdControl(CdlNop, param, controlResult);
            controlResult = 0;
            if (test != 0) {
                if (result[0] == CdlNoIntr || result[0] == completeStatus) {
                    test = 0;
                } else {
                    test = 1;
                }
            } else {
                CdControl(CdlReset, 0, 0);
                test = 1;
            }
        } while (test != 0);
        mode = CdlModeSpeed | CdlModeSize1;
        CdControlB(CdlSetmode, &mode, 0);
        SwEnterCriticalSection();
        CdSyncCallback(func_80070F40);
        CdReadyCallback(CdStreamReadyCallback);
        startedStream = gCdStream;
        startedStream[0x41C / 4] = 1;
        startedStream[0x414 / 4] = 1;
        ((volatile s32 *)startedStream)[0x424 / 4] = 0;
        SwExitCriticalSection();
        restartStream = gCdStream;
        if (restartStream[0x414 / 4] != 0 && restartStream[0] != 0) {
            restartPosition = (u8 *)restartStream[0x430 / 4];

            restartSector = ((s32 *)restartPosition)[2];
            loc = (CdlLOC *)(restartPosition + 0xC);
            restartPosition += 0x24;
            CdIntToPos(CdPosToInt(loc) + restartSector,
                       (CdlLOC *)restartPosition);
            restartSeekStream = gCdStream;
            loc = (CdlLOC *)restartSeekStream[0x430 / 4];
            restartSeekStream[0x418 / 4] = 2;
            restartPosition = (u8 *)loc + 0x24;

            SwEnterCriticalSection();
            restartSeekQueue = (volatile s32 *)gCdStream;
            ((s32 *)restartSeekQueue)[restartSeekQueue[0x40C / 4]++ + 2] =
                CdlSeekL;
            ((s32 *)restartSeekQueue)[restartSeekQueue[0x40C / 4]++ + 2] =
                (s32)restartPosition;
            ((s32 *)restartSeekQueue)[restartSeekQueue[0x40C / 4]++ + 2] = 0;
            restartSeekQueue[0x40C / 4] = (u32)restartSeekQueue[0x40C / 4] % 48;
            restartSeekQueue[0x410 / 4] += 1;
            unusedPending = restartSeekQueue[0x410 / 4];
            if (restartSeekQueue[0x410 / 4] == 1) {
                SwExitCriticalSection();
                while (CdControl(CdlSeekL, restartPosition, 0) == 0) {
                }
            } else {
                SwExitCriticalSection();
            }
            restartReadStream = gCdStream;
            readBuffer = restartReadStream[1];
            restartReadRecord = (s32 *)restartReadStream[0x430 / 4];
            readSectors = restartReadStream[0];
            restartPosition = (u8 *)restartReadRecord + 0x24;
            restartReadStream[0x450 / 4] = readBuffer;
            restartReadStream[0x454 / 4] = readSectors;
            asm("" : : "r"(restartReadRecord) : "memory");

            SwEnterCriticalSection();
            restartReadQueue = (volatile s32 *)gCdStream;
            ((s32 *)restartReadQueue)[restartReadQueue[0x40C / 4]++ + 2] =
                CdlReadN;
            ((s32 *)restartReadQueue)[restartReadQueue[0x40C / 4]++ + 2] =
                (s32)restartPosition;
            ((s32 *)restartReadQueue)[restartReadQueue[0x40C / 4]++ + 2] = 0;
            restartReadQueue[0x40C / 4] = (u32)restartReadQueue[0x40C / 4] % 48;
            restartReadQueue[0x410 / 4] += 1;
            unusedPending = restartReadQueue[0x410 / 4];
            if (restartReadQueue[0x410 / 4] == 1) {
                SwExitCriticalSection();
                while (CdControl(CdlReadN, restartPosition, 0) == 0) {
                }
            } else {
                SwExitCriticalSection();
            }
        } else {
            gCdStream[0x414 / 4] = 0;
        }
    }
    serviceStream = gCdStream;
    if (serviceStream[0x414 / 4] == 0) {
        activeRecord = (s32 *)serviceStream[0x430 / 4];
        remainingSectors = activeRecord[0] - activeRecord[2];
        if (remainingSectors == 0) {
            func_800710D8();
        }
        ringStream = gCdStream;
        contiguousSectors = D_800A3510;
        availableSectors =
            (((volatile s32 *)ringStream)[0x440 / 4] + contiguousSectors) -
            ((volatile s32 *)ringStream)[0x448 / 4];
        availableLimit =
            (u32)((volatile s32 *)ringStream)[0x448 / 4] % contiguousSectors;
        contiguousSectors -= availableLimit;
        /* Keep both values until the minimum has been selected. */
        availableLimit = availableSectors;
        asm("" : "=r"(availableLimit) : "0"(availableLimit));

        test = availableLimit < contiguousSectors;
        if (test) {
            availableSectors = availableLimit;
        } else {
            availableSectors = contiguousSectors;
        }
        readSectors = remainingSectors;
        if (availableSectors < readSectors) {
            readSectors = availableSectors;
        }
        if (readSectors != 0) {
            refillPosition = (u8 *)gCdStream[0x430 / 4];

            refillSector = ((s32 *)refillPosition)[2];
            loc = (CdlLOC *)(refillPosition + 0xC);
            refillPosition += 0x24;
            CdIntToPos(CdPosToInt(loc) + refillSector,
                       (CdlLOC *)refillPosition);
            refillSeekStream = gCdStream;
            refillRecord = (s32 *)refillSeekStream[0x430 / 4];
            refillSeekStream[0x44C / 4] =
                refillSeekStream[0x448 / 4] + readSectors;

            do {
                requestState = 2;
            } while (0);

            do {
                pendingPosition = (u8 *)refillRecord + 0x24;
            } while (0);

            refillPosition = pendingPosition;
            refillSeekStream[0x418 / 4] = requestState;
            asm("" : : "r"(refillRecord) : "memory");

            SwEnterCriticalSection();
            refillSeekQueue = (volatile s32 *)gCdStream;
            ((s32 *)refillSeekQueue)[refillSeekQueue[0x40C / 4]++ + 2] =
                CdlSeekL;
            ((s32 *)refillSeekQueue)[refillSeekQueue[0x40C / 4]++ + 2] =
                (s32)refillPosition;
            ((s32 *)refillSeekQueue)[refillSeekQueue[0x40C / 4]++ + 2] = 0;
            refillSeekQueue[0x40C / 4] = (u32)refillSeekQueue[0x40C / 4] % 48;
            refillSeekQueue[0x410 / 4] += 1;
            unusedPending = refillSeekQueue[0x410 / 4];
            if (refillSeekQueue[0x410 / 4] == 1) {
                SwExitCriticalSection();
                while (CdControl(CdlSeekL, refillPosition, 0) == 0) {
                }
            } else {
                SwExitCriticalSection();
            }
            refillReadStream = gCdStream;

            bufferRecord = (s32 *)refillReadStream[0x430 / 4];
            do {
                bufferSector = (u32)(refillReadStream[0x448 / 4] +
                                     bufferRecord[0x34 / 4]) %
                               D_800A3510;
                bufferBase = bufferRecord[0x30 / 4];

                refillReadStream[0x414 / 4] = 1;
                readPosition = (u8 *)refillReadStream[0x430 / 4] + 0x24;
                readBuffer = bufferBase + (bufferSector << 11);
                do {
                    /* Publish the buffer address before its sector count. */
                    refillReadStream[0x450 / 4] = readBuffer;
                } while (0);

                refillReadStream[0x454 / 4] = readSectors;
            } while (0);
            asm("" : : "r"(readPosition) : "memory");
            SwEnterCriticalSection();
            refillReadQueue = (volatile s32 *)gCdStream;
            ((s32 *)refillReadQueue)[refillReadQueue[0x40C / 4]++ + 2] =
                CdlReadN;
            ((s32 *)refillReadQueue)[refillReadQueue[0x40C / 4]++ + 2] =
                (s32)readPosition;
            ((s32 *)refillReadQueue)[refillReadQueue[0x40C / 4]++ + 2] = 0;
            refillReadQueue[0x40C / 4] = (u32)refillReadQueue[0x40C / 4] % 48;
            refillReadQueue[0x410 / 4] += 1;
            unusedPending = refillReadQueue[0x410 / 4];
            if (refillReadQueue[0x410 / 4] == 1) {
                SwExitCriticalSection();
                while (CdControl(CdlReadN, readPosition, 0) == 0) {
                }
            } else {
                SwExitCriticalSection();
            }
        }
    }
}

// cc: psyq.
int GetVideoMode_slps01144(void)
{
    return D_8009D0F4;
}

// cc: gcc-2.7.2-psx
void *GsTMDfastF3GL(void *prim, void *vert, void *norm, void *pkt,
                    int n, int shift, void *ot, void *work)
{
    __asm__ __volatile__(
        ".include \"gte_macros.inc\"\n"
        ".set noat\n"
        ".set\tnoreorder\n"
        "addiu $sp, $sp, -8\n"
        "addu $t2, $a0, $zero\n"
        "lw $t7, 24($sp)\n"
        "lw $v0, 28($sp)\n"
        "lw $v1, 32($sp)\n"
        "lw $t0, 36($sp)\n"
        "lw $v1, 4($v1)\n"
        "addu $t3, $zero, $zero\n"
        "sw $v0, 12($t0)\n"
        "blez $t7, .L80057E70\n"
        "sw $v1, 16($t0)\n"
        "addiu $t6, $t0, 24\n"
        "lui $t5, 255\n"
        "ori $t5, $t5, 65535\n"
        "addiu $t1, $a0, 16\n"
        ".L80057CB8:\n"
        "lhu $a0, 2($t1)\n"
        "lhu $v1, 4($t1)\n"
        "lhu $v0, 6($t1)\n"
        "sll $a0, $a0, 3\n"
        "addu $a0, $a1, $a0\n"
        "sll $v1, $v1, 3\n"
        "addu $v1, $a1, $v1\n"
        "sll $v0, $v0, 3\n"
        "addu $v0, $a1, $v0\n"
        "lwc2 $0, 0($a0)\n"
        "lwc2 $1, 4($a0)\n"
        "lwc2 $2, 0($v1)\n"
        "lwc2 $3, 4($v1)\n"
        "lwc2 $4, 0($v0)\n"
        "lwc2 $5, 4($v0)\n"
        "nop\n"
        "nop\n"
        "rtpt\n"
        "lw $v0, -12($t1)\n"
        "nop\n"
        "sw $v0, 0($t0)\n"
        "lbu $v0, -13($t1)\n"
        "nop\n"
        "ori $v0, $v0, 16\n"
        "sb $v0, 3($t0)\n"
        "addiu $v0, $t0, 36\n"
        "cfc2 $t4, $31\n"
        "nop\n"
        "sw $t4, 0($v0)\n"
        "lw $v0, 36($t0)\n"
        "nop\n"
        "bltz $v0, .L80057E5C\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nclip\n"
        "swc2 $24, 0($t6)\n"
        "lw $v0, 24($t0)\n"
        "nop\n"
        "blez $v0, .L80057E5C\n"
        "nop\n"
        "swc2 $12, 8($a3)\n"
        "swc2 $13, 16($a3)\n"
        "swc2 $14, 24($a3)\n"
        "nop\n"
        "nop\n"
        "avsz3\n"
        "swc2 $7, 0($t6)\n"
        "lwc2 $6, 0($t0)\n"
        "lhu $v0, 0($t1)\n"
        "nop\n"
        "sll $v0, $v0, 3\n"
        "addu $v0, $a2, $v0\n"
        "lwc2 $0, 0($v0)\n"
        "lwc2 $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "nccs\n"
        "lw $v1, 24($t0)\n"
        "lw $v0, 12($t0)\n"
        "nop\n"
        "srav $v1, $v1, $v0\n"
        "lw $v0, 16($t0)\n"
        "sll $v1, $v1, 2\n"
        "addu $v0, $v0, $v1\n"
        "sw $v0, 52($t0)\n"
        "addiu $v0, $a3, 4\n"
        "swc2 $22, 0($v0)\n"
        "addiu $v0, $t2, 8\n"
        "lwc2 $6, 0($v0)\n"
        "lhu $v0, 0($t1)\n"
        "nop\n"
        "sll $v0, $v0, 3\n"
        "addu $v0, $a2, $v0\n"
        "lwc2 $0, 0($v0)\n"
        "lwc2 $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "nccs\n"
        "lw $v0, 52($t0)\n"
        "nop\n"
        "lw $v0, 0($v0)\n"
        "lui $v1, 1536\n"
        "and $v0, $v0, $t5\n"
        "or $v0, $v0, $v1\n"
        "sw $v0, 0($a3)\n"
        "addiu $v0, $a3, 12\n"
        "swc2 $22, 0($v0)\n"
        "addiu $v0, $t2, 12\n"
        "lwc2 $6, 0($v0)\n"
        "lhu $v0, 0($t1)\n"
        "nop\n"
        "sll $v0, $v0, 3\n"
        "addu $v0, $a2, $v0\n"
        "lwc2 $0, 0($v0)\n"
        "lwc2 $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "nccs\n"
        "lw $v1, 52($t0)\n"
        "and $v0, $a3, $t5\n"
        "sw $v0, 0($v1)\n"
        "addiu $v0, $a3, 20\n"
        "swc2 $22, 0($v0)\n"
        "addiu $a3, $a3, 28\n"
        ".L80057E5C:\n"
        "addiu $t3, $t3, 1\n"
        "addiu $t1, $t1, 24\n"
        "slt $v0, $t3, $t7\n"
        "bnez $v0, .L80057CB8\n"
        "addiu $t2, $t2, 24\n"
        ".L80057E70:\n"
        "addu $v0, $a3, $zero\n"
        "addiu $sp, $sp, 8\n"
        ".set\treorder\n"
    );
}

// cc: gcc-2.7.2-psx
void *GsTMDfastF3GNL(void *prim, void *vert, void *norm, void *pkt,
                     int n, int shift, void *ot, void *work)
{
    __asm__ __volatile__(
        ".set\tnoreorder\n"
        "addiu $sp, $sp, -8\n"
        "lw    $t6, 24($sp)\n"
        "lw    $v0, 28($sp)\n"
        "lw    $v1, 32($sp)\n"
        "lw    $t0, 36($sp)\n"
        "lw    $v1, 4($v1)\n"
        "addu  $t2, $zero, $zero\n"
        "sw    $v0, 12($t0)\n"
        "blez  $t6, 2f\n"
        " sw   $v1, 16($t0)\n"
        "lui   $t3, 255\n"
        "ori   $t3, $t3, 65535\n"
        "addiu $t5, $t0, 24\n"
        "addiu $a2, $a0, 12\n"
        "addiu $t1, $a3, 20\n"
        "1:\n"
        "lhu   $a0, 6($a2)\n"
        "lhu   $v1, 8($a2)\n"
        "lhu   $v0, 10($a2)\n"
        "sll   $a0, $a0, 3\n"
        "addu  $a0, $a1, $a0\n"
        "sll   $v1, $v1, 3\n"
        "addu  $v1, $a1, $v1\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a1, $v0\n"
        "lwc2  $0, 0($a0)\n"
        "lwc2  $1, 4($a0)\n"
        "lwc2  $2, 0($v1)\n"
        "lwc2  $3, 4($v1)\n"
        "lwc2  $4, 0($v0)\n"
        "lwc2  $5, 4($v0)\n"
        "nop\n"
        "nop\n"
        "cop2  0x0280030\n"      /* rtpt */
        "lw    $v0, -8($a2)\n"
        "nop\n"
        "and   $v0, $v0, $t3\n"
        "sw    $v0, -16($t1)\n"
        "lbu   $v0, -9($a2)\n"
        "nop\n"
        "ori   $v0, $v0, 16\n"
        "sb    $v0, -13($t1)\n"
        "addiu $v0, $t0, 36\n"
        "cfc2  $t4, $31\n"
        "nop\n"
        "sw    $t4, 0($v0)\n"
        "lw    $v0, 36($t0)\n"
        "nop\n"
        "bltz  $v0, 3f\n"
        " nop\n"
        "nop\n"
        "nop\n"
        "cop2  0x1400006\n"      /* nclip */
        "lw    $v0, -4($a2)\n"
        "nop\n"
        "sw    $v0, -8($t1)\n"
        "swc2  $24, 0($t5)\n"
        "lw    $v0, 24($t0)\n"
        "nop\n"
        "blez  $v0, 3f\n"
        " nop\n"
        "swc2  $12, 8($a3)\n"
        "swc2  $13, 16($a3)\n"
        "swc2  $14, 24($a3)\n"
        "nop\n"
        "nop\n"
        "cop2  0x158002D\n"      /* avsz3 */
        "lw    $v0, 0($a2)\n"
        "nop\n"
        "sw    $v0, 0($t1)\n"
        "swc2  $7, 0($t5)\n"
        "lw    $v1, 24($t0)\n"
        "lw    $v0, 12($t0)\n"
        "addiu $t1, $t1, 28\n"
        "srav  $v1, $v1, $v0\n"
        "lw    $v0, 16($t0)\n"
        "sll   $v1, $v1, 2\n"
        "addu  $v0, $v0, $v1\n"
        "sw    $v0, 52($t0)\n"
        "lw    $v1, 0($v0)\n"
        "lui   $v0, 1536\n"
        "and   $v1, $v1, $t3\n"
        "or    $v1, $v1, $v0\n"
        "sw    $v1, 0($a3)\n"
        "and   $v1, $a3, $t3\n"
        "lw    $v0, 52($t0)\n"
        "addiu $a3, $a3, 28\n"
        "sw    $v1, 0($v0)\n"
        "3:\n"
        "addiu $t2, $t2, 1\n"
        "slt   $v0, $t2, $t6\n"
        "bnez  $v0, 1b\n"
        " addiu $a2, $a2, 24\n"
        "2:\n"
        "addu  $v0, $a3, $zero\n"
        "addiu $sp, $sp, 8\n"
        ".set\treorder\n"
    );
}

// cc: gcc-2.7.2-psx
void *GsTMDfastF4GL(void *prim, void *vert, void *norm, void *pkt, int n, int shift, void *ot, void *work)
{
    __asm__ __volatile__(
        ".word 0x27BDFFF8\n"
        ".word 0x00805021\n"
        ".word 0x8FB90018\n"
        ".word 0x8FA2001C\n"
        ".word 0x8FA30020\n"
        ".word 0x8FA80024\n"
        ".word 0x8C630004\n"
        ".word 0x00005821\n"
        ".word 0xAD02000C\n"
        ".word 0x1B200094\n"
        ".word 0xAD030010\n"
        ".word 0x250F0028\n"
        ".word 0x3C188000\n"
        ".word 0x250E0018\n"
        ".word 0x3C0D00FF\n"
        ".word 0x35ADFFFF\n"
        ".word 0x24890014\n"
        ".word 0x95240002\n"
        ".word 0x95230004\n"
        ".word 0x95220006\n"
        ".word 0x000420C0\n"
        ".word 0x00A42021\n"
        ".word 0x000318C0\n"
        ".word 0x00A31821\n"
        ".word 0x000210C0\n"
        ".word 0x00A21021\n"
        ".word 0xC8800000\n"
        ".word 0xC8810004\n"
        ".word 0xC8620000\n"
        ".word 0xC8630004\n"
        ".word 0xC8440000\n"
        ".word 0xC8450004\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4A280030\n"
        ".word 0x8D22FFF0\n"
        ".word 0x00000000\n"
        ".word 0xAD020000\n"
        ".word 0x9122FFEF\n"
        ".word 0x00000000\n"
        ".word 0x34420010\n"
        ".word 0xA1020003\n"
        ".word 0x484CF800\n"
        ".word 0x00000000\n"
        ".word 0xADEC0000\n"
        ".word 0x8D020028\n"
        ".word 0x00000000\n"
        ".word 0x00581024\n"
        ".word 0x14400068\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4B400006\n"
        ".word 0xE9D80000\n"
        ".word 0x8D020018\n"
        ".word 0x00000000\n"
        ".word 0x18400060\n"
        ".word 0x00000000\n"
        ".word 0xE8EC0008\n"
        ".word 0xE8ED0010\n"
        ".word 0xE8EE0018\n"
        ".word 0x95220008\n"
        ".word 0x00000000\n"
        ".word 0x000210C0\n"
        ".word 0x00A21021\n"
        ".word 0xC8400000\n"
        ".word 0xC8410004\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4A180001\n"
        ".word 0x484CF800\n"
        ".word 0x00000000\n"
        ".word 0xADEC0000\n"
        ".word 0x8D020028\n"
        ".word 0x00000000\n"
        ".word 0x00581024\n"
        ".word 0x1440004C\n"
        ".word 0x24E20020\n"
        ".word 0xE84E0000\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4B68002E\n"
        ".word 0xE9C70000\n"
        ".word 0xC9060000\n"
        ".word 0x95220000\n"
        ".word 0x00000000\n"
        ".word 0x000210C0\n"
        ".word 0x00C21021\n"
        ".word 0xC8400000\n"
        ".word 0xC8410004\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4B08041B\n"
        ".word 0x8D030018\n"
        ".word 0x8D02000C\n"
        ".word 0x00000000\n"
        ".word 0x00431807\n"
        ".word 0x8D020010\n"
        ".word 0x00031880\n"
        ".word 0x00431021\n"
        ".word 0xAD020038\n"
        ".word 0x24E20004\n"
        ".word 0xE8560000\n"
        ".word 0x25420008\n"
        ".word 0xC8460000\n"
        ".word 0x95220000\n"
        ".word 0x00000000\n"
        ".word 0x000210C0\n"
        ".word 0x00C21021\n"
        ".word 0xC8400000\n"
        ".word 0xC8410004\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4B08041B\n"
        ".word 0x8D020038\n"
        ".word 0x00000000\n"
        ".word 0x8C420000\n"
        ".word 0x3C030800\n"
        ".word 0x004D1024\n"
        ".word 0x00431025\n"
        ".word 0xACE20000\n"
        ".word 0x24E2000C\n"
        ".word 0xE8560000\n"
        ".word 0x2542000C\n"
        ".word 0xC8460000\n"
        ".word 0x95220000\n"
        ".word 0x00000000\n"
        ".word 0x000210C0\n"
        ".word 0x00C21021\n"
        ".word 0xC8400000\n"
        ".word 0xC8410004\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4B08041B\n"
        ".word 0x8D030038\n"
        ".word 0x00ED1024\n"
        ".word 0xAC620000\n"
        ".word 0x24E20014\n"
        ".word 0xE8560000\n"
        ".word 0x25420010\n"
        ".word 0xC8460000\n"
        ".word 0x95220000\n"
        ".word 0x00000000\n"
        ".word 0x000210C0\n"
        ".word 0x00C21021\n"
        ".word 0xC8400000\n"
        ".word 0xC8410004\n"
        ".word 0x00000000\n"
        ".word 0x00000000\n"
        ".word 0x4B08041B\n"
        ".word 0x24E2001C\n"
        ".word 0xE8560000\n"
        ".word 0x24E70024\n"
        ".word 0x256B0001\n"
        ".word 0x25290020\n"
        ".word 0x0179102A\n"
        ".word 0x1440FF74\n"
        ".word 0x254A0020\n"
        ".word 0x00E01021\n"
        ".word 0x27BD0008\n"
    );
}

// cc: gcc-2.7.2-psx
void *GsTMDfastF4GNL(void *prim, void *vert, void *norm, void *pkt, int n, int shift, void *ot, void *work)
{
    volatile int g[2];

    __asm__ __volatile__(
        ".set\tnoreorder\n"
        "lw    $24, 24($29)\n"
        "lw    $2, 28($29)\n"
        "lw    $3, 32($29)\n"
        "lw    $8, 36($29)\n"
        "lw    $3, 4($3)\n"
        "addu  $10, $0, $0\n"
        "sw    $2, 12($8)\n"
        "blez  $24, 2f\n"
        " sw   $3, 16($8)\n"
        "lui   $11, 0xFF\n"
        "ori   $11, $11, 0xFFFF\n"
        "addiu $14, $8, 40\n"
        "lui   $15, 0x8000\n"
        "addiu $13, $8, 24\n"
        "addiu $6, $4, 16\n"
        "addiu $9, $7, 28\n"
        "1:\n"
        "lhu   $4, 6($6)\n"
        "lhu   $3, 8($6)\n"
        "lhu   $2, 10($6)\n"
        "sll   $4, $4, 3\n"
        "addu  $4, $5, $4\n"
        "sll   $3, $3, 3\n"
        "addu  $3, $5, $3\n"
        "sll   $2, $2, 3\n"
        "addu  $2, $5, $2\n"
        "lwc2  $0, 0($4)\n"
        "lwc2  $1, 4($4)\n"
        "lwc2  $2, 0($3)\n"
        "lwc2  $3, 4($3)\n"
        "lwc2  $4, 0($2)\n"
        "lwc2  $5, 4($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x0280030\n"      /* rtpt */
        "lw    $2, -12($6)\n"
        "nop\n"
        "and   $2, $2, $11\n"
        "sw    $2, -24($9)\n"
        "lbu   $2, -13($6)\n"
        "nop\n"
        "ori   $2, $2, 0x10\n"
        "sb    $2, -21($9)\n"
        "cfc2  $12, $31\n"
        "nop\n"
        "sw    $12, 0($14)\n"
        "lw    $2, 40($8)\n"
        "nop\n"
        "and   $2, $2, $15\n"
        "bnez  $2, 3f\n"
        " nop\n"
        "nop\n"
        "nop\n"
        "cop2  0x1400006\n"      /* nclip */
        "lw    $2, -8($6)\n"
        "nop\n"
        "sw    $2, -16($9)\n"
        "swc2  $24, 0($13)\n"
        "lw    $2, 24($8)\n"
        "nop\n"
        "blez  $2, 3f\n"
        " nop\n"
        "swc2  $12, 8($7)\n"
        "swc2  $13, 16($7)\n"
        "swc2  $14, 24($7)\n"
        "lhu   $2, 12($6)\n"
        "nop\n"
        "sll   $2, $2, 3\n"
        "addu  $2, $5, $2\n"
        "lwc2  $0, 0($2)\n"
        "lwc2  $1, 4($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x0180001\n"      /* rtps */
        "lw    $2, -4($6)\n"
        "nop\n"
        "sw    $2, -8($9)\n"
        "cfc2  $12, $31\n"
        "nop\n"
        "sw    $12, 0($14)\n"
        "lw    $2, 40($8)\n"
        "nop\n"
        "and   $2, $2, $15\n"
        "bnez  $2, 3f\n"
        " addiu $2, $7, 32\n"
        "swc2  $14, 0($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x168002E\n"      /* avsz4 */
        "lw    $2, 0($6)\n"
        "nop\n"
        "sw    $2, 0($9)\n"
        "swc2  $7, 0($13)\n"
        "lw    $3, 24($8)\n"
        "lw    $2, 12($8)\n"
        "addiu $9, $9, 36\n"
        "srav  $3, $3, $2\n"
        "lw    $2, 16($8)\n"
        "sll   $3, $3, 2\n"
        "addu  $2, $2, $3\n"
        "sw    $2, 56($8)\n"
        "lw    $3, 0($2)\n"
        "lui   $2, 0x800\n"
        "and   $3, $3, $11\n"
        "or    $3, $3, $2\n"
        "sw    $3, 0($7)\n"
        "and   $3, $7, $11\n"
        "lw    $2, 56($8)\n"
        "addiu $7, $7, 36\n"
        "sw    $3, 0($2)\n"
        "3:\n"
        "addiu $10, $10, 1\n"
        "slt   $2, $10, $24\n"
        "bnez  $2, 1b\n"
        " addiu $6, $6, 32\n"
        "2:\n"
        "addu  $2, $7, $0\n"
        ".set\treorder\n"
        : : : "memory");
}

// cc: gcc-2.7.2-psx
void *GsTMDfastG3GL(void *prim, void *vert, void *norm, void *pkt, int n, int shift, void *ot, void *work)
{
    __asm__ __volatile__(
        ".set\tnoreorder\n"
        "addiu $sp, $sp, -8\n"
        "addu  $10, $4, $0\n"
        "lw    $15, 24($sp)\n"
        "lw    $2, 28($sp)\n"
        "lw    $3, 32($sp)\n"
        "lw    $8, 36($sp)\n"
        "lw    $3, 4($3)\n"
        "addu  $11, $0, $0\n"
        "sw    $2, 12($8)\n"
        "blez  $15, 2f\n"
        " sw   $3, 16($8)\n"
        "addiu $14, $8, 24\n"
        "lui   $13, 0xFF\n"
        "ori   $13, $13, 0xFFFF\n"
        "addiu $9, $4, 24\n"
        "1:\n"
        "lhu   $4, -6($9)\n"
        "lhu   $3, -2($9)\n"
        "lhu   $2, 2($9)\n"
        "sll   $4, $4, 3\n"
        "addu  $4, $5, $4\n"
        "sll   $3, $3, 3\n"
        "addu  $3, $5, $3\n"
        "sll   $2, $2, 3\n"
        "addu  $2, $5, $2\n"
        "lwc2  $0, 0($4)\n"
        "lwc2  $1, 4($4)\n"
        "lwc2  $2, 0($3)\n"
        "lwc2  $3, 4($3)\n"
        "lwc2  $4, 0($2)\n"
        "lwc2  $5, 4($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x0280030\n"      /* rtpt */
        "addiu $2, $8, 36\n"
        "cfc2  $12, $31\n"
        "nop\n"
        "sw    $12, 0($2)\n"
        "lw    $2, 36($8)\n"
        "nop\n"
        "bltz  $2, 3f\n"
        " nop\n"
        "nop\n"
        "nop\n"
        "cop2  0x1400006\n"      /* nclip */
        "swc2  $24, 0($14)\n"
        "lw    $2, 24($8)\n"
        "nop\n"
        "blez  $2, 3f\n"
        " nop\n"
        "swc2  $12, 8($7)\n"
        "swc2  $13, 16($7)\n"
        "swc2  $14, 24($7)\n"
        "nop\n"
        "nop\n"
        "cop2  0x158002D\n"      /* avsz3 */
        "swc2  $7, 0($14)\n"
        "addiu $2, $10, 4\n"
        "lwc2  $6, 0($2)\n"
        "lhu   $2, -8($9)\n"
        "nop\n"
        "sll   $2, $2, 3\n"
        "addu  $2, $6, $2\n"
        "lwc2  $0, 0($2)\n"
        "lwc2  $1, 4($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x108041B\n"      /* nccs */
        "lw    $3, 24($8)\n"
        "lw    $2, 12($8)\n"
        "nop\n"
        "srav  $3, $3, $2\n"
        "lw    $2, 16($8)\n"
        "sll   $3, $3, 2\n"
        "addu  $2, $2, $3\n"
        "sw    $2, 52($8)\n"
        "addiu $2, $7, 4\n"
        "swc2  $22, 0($2)\n"
        "addiu $2, $10, 8\n"
        "lwc2  $6, 0($2)\n"
        "lhu   $2, -4($9)\n"
        "nop\n"
        "sll   $2, $2, 3\n"
        "addu  $2, $6, $2\n"
        "lwc2  $0, 0($2)\n"
        "lwc2  $1, 4($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x108041B\n"      /* nccs */
        "lw    $2, 52($8)\n"
        "nop\n"
        "lw    $2, 0($2)\n"
        "lui   $3, 0x600\n"
        "and   $2, $2, $13\n"
        "or    $2, $2, $3\n"
        "sw    $2, 0($7)\n"
        "addiu $2, $7, 12\n"
        "swc2  $22, 0($2)\n"
        "addiu $2, $10, 12\n"
        "lwc2  $6, 0($2)\n"
        "lhu   $2, 0($9)\n"
        "nop\n"
        "sll   $2, $2, 3\n"
        "addu  $2, $6, $2\n"
        "lwc2  $0, 0($2)\n"
        "lwc2  $1, 4($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x108041B\n"      /* nccs */
        "lw    $3, 52($8)\n"
        "and   $2, $7, $13\n"
        "sw    $2, 0($3)\n"
        "addiu $2, $7, 20\n"
        "swc2  $22, 0($2)\n"
        "addiu $7, $7, 28\n"
        "3:\n"
        "addiu $11, $11, 1\n"
        "addiu $9, $9, 28\n"
        "slt   $2, $11, $15\n"
        "bne   $2, $0, 1b\n"
        " addiu $10, $10, 28\n"
        "2:\n"
        "addu  $2, $7, $0\n"
        "addiu $sp, $sp, 8\n"
        ".set\treorder\n"
        : : : "memory");
}

// cc: gcc-2.7.2-psx
void *GsTMDfastG3GNL(void *prim, void *vert, void *norm, void *pkt, int n, int shift, void *ot, void *work)
{
    __asm__ __volatile__(
        ".set\tnoreorder\n"
        "addiu $sp, $sp, -8\n"
        "lw    $14, 24($sp)\n"
        "lw    $2, 28($sp)\n"
        "lw    $3, 32($sp)\n"
        "lw    $8, 36($sp)\n"
        "lw    $3, 4($3)\n"
        "addu  $10, $0, $0\n"
        "sw    $2, 12($8)\n"
        "blez  $14, 2f\n"
        " sw   $3, 16($8)\n"
        "addiu $15, $8, 36\n"
        "addiu $13, $8, 24\n"
        "lui   $11, 0xFF\n"
        "ori   $11, $11, 0xFFFF\n"
        "addiu $6, $4, 12\n"
        "addiu $9, $7, 20\n"
        "1:\n"
        "lhu   $4, 6($6)\n"
        "lhu   $3, 10($6)\n"
        "lhu   $2, 14($6)\n"
        "sll   $4, $4, 3\n"
        "addu  $4, $5, $4\n"
        "sll   $3, $3, 3\n"
        "addu  $3, $5, $3\n"
        "sll   $2, $2, 3\n"
        "addu  $2, $5, $2\n"
        "lwc2  $0, 0($4)\n"
        "lwc2  $1, 4($4)\n"
        "lwc2  $2, 0($3)\n"
        "lwc2  $3, 4($3)\n"
        "lwc2  $4, 0($2)\n"
        "lwc2  $5, 4($2)\n"
        "nop\n"
        "nop\n"
        "cop2  0x0280030\n"      /* rtpt */
        "lw    $2, -8($6)\n"
        "nop\n"
        "sw    $2, -16($9)\n"
        "cfc2  $12, $31\n"
        "nop\n"
        "sw    $12, 0($15)\n"
        "lw    $2, 36($8)\n"
        "nop\n"
        "bltz  $2, 3f\n"
        " nop\n"
        "nop\n"
        "nop\n"
        "cop2  0x1400006\n"      /* nclip */
        "lw    $2, -4($6)\n"
        "nop\n"
        "sw    $2, -8($9)\n"
        "swc2  $24, 0($13)\n"
        "lw    $2, 24($8)\n"
        "nop\n"
        "blez  $2, 3f\n"
        " nop\n"
        "swc2  $12, 8($7)\n"
        "swc2  $13, 16($7)\n"
        "swc2  $14, 24($7)\n"
        "nop\n"
        "nop\n"
        "cop2  0x158002D\n"      /* avsz3 */
        "lw    $2, 0($6)\n"
        "nop\n"
        "sw    $2, 0($9)\n"
        "swc2  $7, 0($13)\n"
        "lw    $3, 24($8)\n"
        "lw    $2, 12($8)\n"
        "addiu $9, $9, 28\n"
        "srav  $3, $3, $2\n"
        "lw    $2, 16($8)\n"
        "sll   $3, $3, 2\n"
        "addu  $2, $2, $3\n"
        "sw    $2, 52($8)\n"
        "lw    $3, 0($2)\n"
        "lui   $2, 0x600\n"
        "and   $3, $3, $11\n"
        "or    $3, $3, $2\n"
        "sw    $3, 0($7)\n"
        "and   $3, $7, $11\n"
        "lw    $2, 52($8)\n"
        "addiu $7, $7, 28\n"
        "sw    $3, 0($2)\n"
        "3:\n"
        "addiu $10, $10, 1\n"
        "slt   $2, $10, $14\n"
        "bne   $2, $0, 1b\n"
        " addiu $6, $6, 28\n"
        "2:\n"
        "addu  $2, $7, $0\n"
        "addiu $sp, $sp, 8\n"
        ".set\treorder\n"
        : : : "memory");
}

// cc: gcc-2.7.2-psx
void GsTMDfastG4GL(void *prim, void *vert, void *norm, void *pkt, int n, int shift, void *ot, void *work)
{
    __asm__ __volatile__(
        ".set\tnoreorder\n"
        "addiu $sp, $sp, -8\n"
        "addu  $t2, $a0, $zero\n"
        "lw    $t9, 24($sp)\n"
        "lw    $v0, 28($sp)\n"
        "lw    $v1, 32($sp)\n"
        "lw    $t1, 36($sp)\n"
        "lw    $v1, 4($v1)\n"
        "addu  $t3, $zero, $zero\n"
        "sw    $v0, 12($t1)\n"
        "blez  $t9, 2f\n"
        "sw    $v1, 16($t1)\n"
        "addiu $t7, $t1, 40\n"
        "lui   $t8, 0x8000\n"
        "addiu $t6, $t1, 24\n"
        "lui   $t5, 0xff\n"
        "ori   $t5, $t5, 0xffff\n"
        "addiu $t0, $a0, 32\n"
        "1:\n"
        "lhu   $a0, -10($t0)\n"
        "lhu   $v1, -6($t0)\n"
        "lhu   $v0, -2($t0)\n"
        "sll   $a0, $a0, 3\n"
        "addu  $a0, $a1, $a0\n"
        "sll   $v1, $v1, 3\n"
        "addu  $v1, $a1, $v1\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a1, $v0\n"
        "lwc2  $0, 0($a0)\n"
        "lwc2  $1, 4($a0)\n"
        "lwc2  $2, 0($v1)\n"
        "lwc2  $3, 4($v1)\n"
        "lwc2  $4, 0($v0)\n"
        "lwc2  $5, 4($v0)\n"
        "nop\n"
        "nop\n"
        "rtpt\n"
        "cfc2  $t4, $31\n"
        "nop\n"
        "sw    $t4, 0($t7)\n"
        "lw    $v0, 40($t1)\n"
        "nop\n"
        "and   $v0, $v0, $t8\n"
        "bne   $v0, $zero, 3f\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nclip\n"
        "swc2  $24, 0($t6)\n"
        "lw    $v0, 24($t1)\n"
        "nop\n"
        "blez  $v0, 3f\n"
        "nop\n"
        "swc2  $12, 8($a3)\n"
        "swc2  $13, 16($a3)\n"
        "swc2  $14, 24($a3)\n"
        "lhu   $v0, 2($t0)\n"
        "nop\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a1, $v0\n"
        "lwc2  $0, 0($v0)\n"
        "lwc2  $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "rtps\n"
        "cfc2  $t4, $31\n"
        "nop\n"
        "sw    $t4, 0($t7)\n"
        "lw    $v0, 40($t1)\n"
        "nop\n"
        "and   $v0, $v0, $t8\n"
        "bne   $v0, $zero, 3f\n"
        "addiu $v0, $a3, 32\n"
        "swc2  $14, 0($v0)\n"
        "nop\n"
        "nop\n"
        "avsz4\n"
        "swc2  $7, 0($t6)\n"
        "addiu $v0, $t2, 4\n"
        "lwc2  $6, 0($v0)\n"
        "lhu   $v0, -12($t0)\n"
        "nop\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a2, $v0\n"
        "lwc2  $0, 0($v0)\n"
        "lwc2  $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "nccs\n"
        "lw    $v1, 24($t1)\n"
        "lw    $v0, 12($t1)\n"
        "nop\n"
        "srav  $v1, $v1, $v0\n"
        "lw    $v0, 16($t1)\n"
        "sll   $v1, $v1, 2\n"
        "addu  $v0, $v0, $v1\n"
        "sw    $v0, 56($t1)\n"
        "addiu $v0, $a3, 4\n"
        "swc2  $22, 0($v0)\n"
        "addiu $v0, $t2, 8\n"
        "lwc2  $6, 0($v0)\n"
        "lhu   $v0, -8($t0)\n"
        "nop\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a2, $v0\n"
        "lwc2  $0, 0($v0)\n"
        "lwc2  $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "nccs\n"
        "lw    $v0, 56($t1)\n"
        "lw    $v0, 0($v0)\n"
        "lui   $v1, 0x800\n"
        "and   $v0, $v0, $t5\n"
        "or    $v0, $v0, $v1\n"
        "sw    $v0, 0($a3)\n"
        "addiu $v0, $a3, 12\n"
        "swc2  $22, 0($v0)\n"
        "addiu $v0, $t2, 12\n"
        "lwc2  $6, 0($v0)\n"
        "lhu   $v0, -4($t0)\n"
        "nop\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a2, $v0\n"
        "lwc2  $0, 0($v0)\n"
        "lwc2  $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "nccs\n"
        "lw    $v1, 56($t1)\n"
        "and   $v0, $a3, $t5\n"
        "sw    $v0, 0($v1)\n"
        "addiu $v0, $a3, 20\n"
        "swc2  $22, 0($v0)\n"
        "addiu $v0, $t2, 16\n"
        "lwc2  $6, 0($v0)\n"
        "lhu   $v0, 0($t0)\n"
        "nop\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a2, $v0\n"
        "lwc2  $0, 0($v0)\n"
        "lwc2  $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "nccs\n"
        "addiu $v0, $a3, 28\n"
        "swc2  $22, 0($v0)\n"
        "addiu $a3, $a3, 36\n"
        "3:\n"
        "addiu $t3, $t3, 1\n"
        "addiu $t0, $t0, 36\n"
        "slt   $v0, $t3, $t9\n"
        "bne   $v0, $zero, 1b\n"
        "addiu $t2, $t2, 36\n"
        "2:\n"
        "addu  $v0, $a3, $zero\n"
        "addiu $sp, $sp, 8\n"
        /* Hand the tracker back: maspsx SWALLOWS .set lines (they never reach
         * gas, which is already noreorder from the .ent hook), so this only
         * flips is_reorder back to True -- just in time for maspsx to fill the
         * delay slot of gcc's own epilogue `j $31` with the final nop. */
        ".set\treorder\n"
        : : : "memory");
}

// cc: gcc-2.7.2-psx
void GsTMDfastG4GNL(void *prim, void *vert, void *norm, void *pkt, int n, int shift, void *ot, void *work)
{
    __asm__ __volatile__(
        ".set\tnoreorder\n"
        "addiu $sp, $sp, -8\n"
        "lw    $t8, 24($sp)\n"
        "lw    $v0, 28($sp)\n"
        "lw    $v1, 32($sp)\n"
        "lw    $t0, 36($sp)\n"
        "lw    $v1, 4($v1)\n"
        "addu  $t2, $zero, $zero\n"
        "sw    $v0, 12($t0)\n"
        "blez  $t8, 2f\n"
        "sw    $v1, 16($t0)\n"
        "addiu $t6, $t0, 40\n"
        "lui   $t7, 0x8000\n"
        "addiu $t5, $t0, 24\n"
        "lui   $t3, 0xff\n"
        "ori   $t3, $t3, 0xffff\n"
        "addiu $a2, $a0, 16\n"
        "addiu $t1, $a3, 28\n"
        "1:\n"
        "lhu   $a0, 6($a2)\n"
        "lhu   $v1, 10($a2)\n"
        "lhu   $v0, 14($a2)\n"
        "sll   $a0, $a0, 3\n"
        "addu  $a0, $a1, $a0\n"
        "sll   $v1, $v1, 3\n"
        "addu  $v1, $a1, $v1\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a1, $v0\n"
        "lwc2  $0, 0($a0)\n"
        "lwc2  $1, 4($a0)\n"
        "lwc2  $2, 0($v1)\n"
        "lwc2  $3, 4($v1)\n"
        "lwc2  $4, 0($v0)\n"
        "lwc2  $5, 4($v0)\n"
        "nop\n"
        "nop\n"
        "rtpt\n"
        "lw    $v0, -12($a2)\n"
        "nop\n"
        "sw    $v0, -24($t1)\n"
        "cfc2  $t4, $31\n"
        "nop\n"
        "sw    $t4, 0($t6)\n"
        "lw    $v0, 40($t0)\n"
        "nop\n"
        "and   $v0, $v0, $t7\n"
        "bne   $v0, $zero, 3f\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nclip\n"
        "lw    $v0, -8($a2)\n"
        "nop\n"
        "sw    $v0, -16($t1)\n"
        "swc2  $24, 0($t5)\n"
        "lw    $v0, 24($t0)\n"
        "nop\n"
        "blez  $v0, 3f\n"
        "nop\n"
        "swc2  $12, 8($a3)\n"
        "swc2  $13, 16($a3)\n"
        "swc2  $14, 24($a3)\n"
        "lhu   $v0, 18($a2)\n"
        "nop\n"
        "sll   $v0, $v0, 3\n"
        "addu  $v0, $a1, $v0\n"
        "lwc2  $0, 0($v0)\n"
        "lwc2  $1, 4($v0)\n"
        "nop\n"
        "nop\n"
        "rtps\n"
        "lw    $v0, -4($a2)\n"
        "nop\n"
        "sw    $v0, -8($t1)\n"
        "cfc2  $t4, $31\n"
        "nop\n"
        "sw    $t4, 0($t6)\n"
        "lw    $v0, 40($t0)\n"
        "nop\n"
        "and   $v0, $v0, $t7\n"
        "bne   $v0, $zero, 3f\n"
        "addiu $v0, $a3, 32\n"
        "swc2  $14, 0($v0)\n"
        "nop\n"
        "nop\n"
        "avsz4\n"
        "lw    $v0, 0($a2)\n"
        "nop\n"
        "sw    $v0, 0($t1)\n"
        "swc2  $7, 0($t5)\n"
        "lw    $v1, 24($t0)\n"
        "lw    $v0, 12($t0)\n"
        "addiu $t1, $t1, 36\n"
        "srav  $v1, $v1, $v0\n"
        "lw    $v0, 16($t0)\n"
        "sll   $v1, $v1, 2\n"
        "addu  $v0, $v0, $v1\n"
        "sw    $v0, 56($t0)\n"
        "lw    $v1, 0($v0)\n"
        "lui   $v0, 0x800\n"
        "and   $v1, $v1, $t3\n"
        "or    $v1, $v1, $v0\n"
        "sw    $v1, 0($a3)\n"
        "and   $v1, $a3, $t3\n"
        "lw    $v0, 56($t0)\n"
        "addiu $a3, $a3, 36\n"
        "sw    $v1, 0($v0)\n"
        "3:\n"
        "addiu $t2, $t2, 1\n"
        "slt   $v0, $t2, $t8\n"
        "bne   $v0, $zero, 1b\n"
        "addiu $a2, $a2, 36\n"
        "2:\n"
        "addu  $v0, $a3, $zero\n"
        "addiu $sp, $sp, 8\n"
        ".set\treorder\n"
        : : : "memory");
}

// cc: psyq-3.6
void GteStoreDepthAndScreenCoordinates(SVECTOR *vertex) {
    u32 depth;

    depth = PortGteRead(11);
    *(u32 *)((u8 *)vertex + 20) = PortGteRead(14);
    vertex->pad = depth >> 2;
}

// cc: psyq-3.6
void GteStoreScreenCoordinates(void *vertex) {
    asm volatile("swc2 $14, 0x8(%0)\n\t.set\tnoreorder" : : "r"(vertex));
}

// cc: gcc-2.7.2-psx
void MEMCHR_OBJ_48(void) {
}

// cc: gcc-2.7.2-psx
void MEMSET_OBJ_28(void) {
}

// cc: psyq.
int OpenTIM_slps01144(int a)
{
    D_8009DD60 = a;
    return 0;
}

// cc: gcc-2.7.2-psx
void PRIM_OBJ_52C(void) {
}

// cc: psyq-3.6
u16 PadGetButtonWord(s32 index) {
    return D_8008CA04U16[index];
}

// cc: psyq-3.6
s32 PadGetButtons(s32 index) {
    PortPoll();
    return D_8008CA04U16[index * 4];
}

// cc: psyq-3.6
u32 PadGetType(s32 padIndex) {
    s32 temp;
    s32 result;

    if (padIndex < 0) {
        return 0;
    }
    temp = gPadBuffers[padIndex * 3];
    result = ((u32)(temp & 0xF000)) >> 12;
    if ((temp & 0xFF) == 0xFF) {
        temp = 0;
        result = temp;
    }
    return result;
}

// cc: psyq-3.6
void PadInitBuffers(void) {
    s32 *cursor;
    s32 wordCount;
    s32 emptyValue;
    cursor = gPadBuffers;
    emptyValue = -1;
    wordCount = 0xB;
    do {
        *cursor = emptyValue;
        wordCount -= 1;
        cursor += 1;
    } while (wordCount >= 0);
    InitPAD(gPadBuffers, 0xC, (u8 *)gPadBuffers + 0xC, 0xC);
    do {
    } while (StartPAD() == 0);
    ChangeClearPAD(0);
    VSync(0);
    VSync(0);
}

// cc: psyq-3.6
void PadInitialize(void) {
    PadResetAndInitializeBuffers();
}

// cc: psyq-3.6
s32 PadMapButtons(u8 arg0) {
    u8 padType;
    u8 mode;
    s32 flags;
    s32 buttons;

    padType = ((u8 *)gPadType)[arg0];
    mode = gPadLayout[arg0];
    flags = 0;
    buttons = PadGetButtons(arg0);
    if (padType == 2) {
        switch (mode) {
        case 0:
        case 2:
        case 4:
            if (buttons & 4) {
                flags |= 4;
            }
            if (buttons & 8) {
                flags |= 0x10;
            }
            if (buttons & 0x1000) {
                flags |= 1;
            }
            if (buttons & 0x4000) {
                flags |= 2;
            }
            break;
        case 1:
        case 3:
        case 5:
        case 6:
            if (buttons & 4) {
                flags |= 2;
            }
            if (buttons & 8) {
                flags |= 1;
            }
            if (buttons & 0x20) {
                flags |= 0x10;
            }
            if (buttons & 0x10) {
                flags |= 4;
            }
            break;
        }
    } else if (padType == 4) {
        asm(".rdata");
        asm(".long 0");
        asm(".text");
        if (buttons & 0x8000) {
            flags = 0x8000;
        }
        if (buttons & 0x2000) {
            flags |= 0x200;
        }
        if (buttons & 0x1000) {
            flags |= 0x800;
        }
        if (buttons & 0x4000) {
            flags |= 0x1000;
        }
        switch (mode) {
        case 0:
        case 1:
            if (buttons & 1) {
                flags |= 0x10;
            }
            if (buttons & 4) {
                flags |= 4;
            }
            if (buttons & 2) {
                flags |= 1;
            }
            if (buttons & 8) {
                flags |= 2;
            }
            if (mode == 0) {
                if (buttons & 0x20) {
                    flags |= 0x10;
                }
                if (buttons & 0x40) {
                    flags |= 0x40;
                }
                if (buttons & 0x80) {
                    flags |= 0x80;
                }
            } else {
                if (buttons & 0x20) {
                    flags |= 0x40;
                }
                if (buttons & 0x40) {
                    flags |= 0x80;
                }
                if (buttons & 0x80) {
                    flags |= 0x10;
                }
            }
            break;
        case 2:
        case 3:
            if (buttons & 1) {
                flags |= 0x10;
            }
            if (buttons & 4) {
                flags |= 2;
            }
            if (buttons & 2) {
                flags |= 4;
            }
            if (buttons & 8) {
                flags |= 1;
            }
            if (buttons & 0x10) {
                flags |= 4;
            }
            if (mode == 2) {
                if (buttons & 0x20) {
                    flags |= 0x10;
                }
                if (buttons & 0x40) {
                    flags |= 0x40;
                }
                if (buttons & 0x80) {
                    flags |= 0x80;
                }
            } else {
                if (buttons & 0x20) {
                    flags |= 0x40;
                }
                if (buttons & 0x40) {
                    flags |= 0x80;
                }
                if (buttons & 0x80) {
                    flags |= 0x10;
                }
            }
            break;
        case 4:
            if (buttons & 1) {
                flags |= 4;
            }
            if (buttons & 4) {
                flags |= 0x10;
            }
            if (buttons & 2) {
                flags |= 2;
            }
            if (buttons & 8) {
                flags |= 1;
            }
            if (buttons & 0x10) {
                flags |= 4;
            }
            if (buttons & 0x20) {
                flags |= 0x10;
            }
            if (buttons & 0x40) {
                flags |= 0x40;
            }
            if (buttons & 0x80) {
                flags |= 0x80;
            }
            break;
        }
    } else if (padType == 5) {
        switch (mode) {
        case 0:
        case 1:
            if (mode == 0) {
                if (buttons & 1) {
                    flags = 2;
                }
                if (buttons & 4) {
                    flags |= 4;
                }
                if (buttons & 2) {
                    flags |= 1;
                }
                if (buttons & 8) {
                    flags |= 0x10;
                }
            } else {
                if (buttons & 1) {
                    flags = 0x10;
                }
                if (buttons & 4) {
                    flags |= 4;
                }
                if (buttons & 2) {
                    flags |= 2;
                }
                if (buttons & 8) {
                    flags |= 1;
                }
            }
            if (buttons & 0x10) {
                flags |= 4;
            }
            if (buttons & 0x20) {
                flags |= 0x80;
            }
            if (buttons & 0x40) {
                flags |= 0x40;
            }
            if (buttons & 0x80) {
                flags |= 0x80;
            }
            break;
        case 2:
            if (buttons & 1) {
                flags = 4;
            }
            if (buttons & 4) {
                flags |= 0x10;
            }
            if (buttons & 2) {
                flags |= 2;
            }
            if (buttons & 8) {
                flags |= 1;
            }
            if (buttons & 0x20) {
                flags |= 4;
            }
            if (buttons & 0x40) {
                flags |= 0x10;
            }
            break;
        }
    } else if (padType == 7) {
        if (mode == 0) {
            if (buttons & 1) {
                flags = 2;
            }
            if (buttons & 4) {
                flags |= 4;
            }
            if (buttons & 2) {
                flags |= 1;
            }
            if (buttons & 8) {
                flags |= 0x10;
            }
        } else {
            if (buttons & 1) {
                flags = 0x10;
            }
            if (buttons & 4) {
                flags |= 4;
            }
            if (buttons & 2) {
                flags |= 2;
            }
            if (buttons & 8) {
                flags |= 1;
            }
        }
        if (buttons & 0x10) {
            flags |= 4;
        }
        if (buttons & 0x20) {
            flags |= 0x80;
        }
        if (buttons & 0x40) {
            flags |= 0x40;
        }
        if (buttons & 0x80) {
            flags |= 0x80;
        }
    }
    return flags;
}

// cc: psyq-3.6
u8 PadReadObjectAxis(u8 *arg0, s32 arg1, s32 arg2, u8 arg3) {
    u8 mode;

    mode = arg1;
    switch (mode) {
    case 0:
        if ((u8)arg2 != 2) {
            return (arg0)[0x3C6];
        } else if (arg3 == 0 || arg3 == (u8)arg2) {
            return (arg0)[0x3C7];
        } else {
            return (arg0)[0x3C6];
        }
    case 1:
        if ((u8)arg2 != 2) {
            return (arg0)[0x3C6];
        } else if (arg3 != 0 && arg3 != (u8)arg2) {
            return (arg0)[0x3C7];
        } else {
            return (arg0)[0x3C6];
        }
    case 2:
        if ((u8)arg2 == mode) {
            if ((u8)(arg3 - 2) < 2) {
                return (u8) ~(arg0)[0x3C5];
            } else {
                return (arg0)[0x3C5];
            }
        } else {
            return (arg0)[0x3C5];
        }
    }
}

// cc: psyq-3.6
u16 PadReadObjectState(Car *object) {
    s32 bank;
    u32 data;
    u16 pad;
    u16 mode;
    volatile s32 framePad[2];

    bank = object->slot;
    if (bank < 0) {
        return 0;
    }
    data = *(u32 *)((u8 *)D_8008CA08 + bank * 8);
    if (gPadType[bank] == 2) {
        object->unk3C6 = data >> 8;
        object->unk3C7 = data >> 0x10;
        object->unk3C5 = data;
        object->unk3C8[0] = data >> 0x18;
    } else {
        object->unk3C6 = data >> 8;
        object->unk3C5 = data >> 0x10;
        object->unk3C7 = data;
        object->unk3C8[0] = data >> 0x18;
    }
    pad = *(u16 *)(D_8008CA06 + object->slot * 8);
    mode = ~(((pad & 0xFF) << 8) | (pad >> 8));
    if (mode & 0x1000) {
        mode |= 8;
    }
    if (mode & 0x4000) {
        mode |= 2;
    }
    if (mode & 0x2000) {
        mode |= 0x40;
    }
    if (mode & 0x8000) {
        mode |= 0x80;
    }
    return mode;
}

// cc: psyq-3.6
void PadRefreshTypes(void) {
    u32 padWord;
    u32 padType;
    Car *node;
    s32 i;
    u32 pad0;
    u32 pad1;
    u32 pad2;
    u32 pad3;
    s32 *p;
    s32 *cursor;
    u32 noPad;

    /* The do-while (0) wraps raise padType's ref count so it outranks node. */
    padWord = gPadBuffers[0];
    noPad = 0xFF;
    do {
        padType = padWord & 0xF000;
        if ((padWord & 0xFF) == noPad) {
            padType = 0;
        } else {
            padType = padType >> 12;
        }
    } while (0);
    gPadTypeSmall = padType;
    padWord = D_800B9E00[0];
    do {
        padType = padWord & 0xF000;
        if ((padWord & 0xFF) == noPad) {
            padType = 0;
        } else {
            padType = padType >> 12;
        }
    } while (0);
    node = gCarListnm[0];
    D_800A3A25[0] = padType;
    D_800A3A26[0] = 0;
    D_800A3A27[0] = 0;
    if (node != 0) {
        do {
            if (node->type == 0) {
                node->unk3C4 = ((u8 *)gPadType)[node->slot];
            }
            node = node->next;
        } while (node != 0);
    }
    i = 7;
    /* Keeps the cursor address in a register: the dead if splits the block so
       combine can't fold it into the load, and the wrap raises the ref count
       above 2 so local-alloc doesn't substitute the symbol either. */
    do {
        cursor = gPadBuffers;
    } while (0);
    if (node != 0) {
        pad3 = 0;
    }
    pad0 = cursor[0];
    pad1 = D_800B9DF8[0];
    pad2 = D_800B9E00[0];
    pad3 = D_800B9E04[0];
    p = D_8008CA04;
    D_8008CA3C[0] = 0xFFFF0000;
    D_8008CA14[0] = 0xFFFF0000;
    D_8008CA40[0] = 0;
    D_8008CA18[0] = 0;
    D_8008CA44[0] = 0xFFFF0000;
    D_8008CA1C[0] = 0xFFFF0000;
    D_8008CA48[0] = 0;
    D_8008CA20[0] = 0;
    D_8008CA2C[0] = pad0;
    p[0] = pad0;
    D_8008CA30[0] = pad1;
    D_8008CA08[0] = pad1;
    D_8008CA34[0] = pad2;
    D_8008CA0C[0] = pad2;
    D_8008CA38[0] = pad3;
    D_8008CA10[0] = pad3;
    for (i = 7; i >= 0; i--) {
        /* The wrap raises p's ref count so it takes t0 and i takes t1. */
        do {
            p[i] = 0;
        } while (0);
    }
}

// cc: psyq-3.6
void PadResetAndInitializeBuffers(void) {
    D_8008CA14[0] = 0xFFFF0000;
    D_8008CA18[0] = 0;
    D_8008CA1C[0] = 0xFFFF0000;
    D_8008CA20[0] = 0;
    D_8008CA04[0] = gPadBuffers[0];
    D_8008CA08[0] = D_800B9DF8[0];
    D_8008CA0C[0] = D_800B9E00[0];
    D_8008CA10[0] = D_800B9E04[0];
    func_80041F54(gPadBuffers, D_8008CA04, D_800B9DF8[0], D_800B9E00[0]);
}

// cc: psyq-3.6
s32 PadTypeNeedsCalibration(s32 padType) {
    s32 var_v0;
    u32 temp_a0;

    temp_a0 = padType & 0xFF;
    if (temp_a0 == 2) {
        var_v0 = 1;
    } else {
        if (temp_a0 < 5U) {
            var_v0 = 0;
            return var_v0;
        }
        var_v0 = 1;
    }
    return var_v0;
}

// cc: MASPSX
void RotTransMapTile(MapTileModel *src, SVECTOR *rot, SVECTOR *tr, MapTileModel *dst) {
   s32 i;
   MATRIX mtx;
   VECTOR vec;
   s32 flag;

   PushMatrix();
   RotMatrix(rot, &mtx);
   vec.vx = tr->vx >> 3;
   vec.vz = tr->vz >> 3;
   vec.vy = -(tr->vy >> 3);
   TransMatrix(&mtx, &vec);
   SetTransMatrix(&mtx);
   SetRotMatrix(&mtx);

   for (i = 0; i < ARRAY_COUNT(src->vertices); i++) {
      RotTrans(&src->vertices[i], &vec, &flag);
      dst->vertices[i].vx = vec.vx;
      dst->vertices[i].vz = vec.vz;
      dst->vertices[i].vy = vec.vy;
   }

   PopMatrix();
}

// cc: gcc-2.7.2-psx
void STRCMP_OBJ_5C(void) {
}

// cc: gcc-2.7.2-psx
void STRLEN_OBJ_28(void) {
}

// cc: gcc-2.7.2-psx
void STRNCMP_OBJ_78(void) {
}

// cc: psyq.
void SpuQuitWrap(void)
{
    SpuQuit();
}

// cc: psyq.
void SsSetAutoKeyOffMode_slps01144(unsigned char a)
{
    D_800A1378 = a;
}

// cc: psyq.
void SsSetStereo_slps01144(void)
{
    D_8009F1A4 = 0;
}

// cc: psyq.
short SsUtGetReverbType_slps01144(void)
{
    return D_8009E4A4;
}

// cc: psyq.
void _SsVmDamperOff_slps01144(void)
{
    D_8009F13C = 0;
}

// cc: psyq.
s32 psyq_8005ba74(signed char* name, void* entry)
{
    DevEntry* dev;
    DevEntry* end;
    DevEntry* tmp;
    signed char* s = name;
    char* d = D_8009BDA8;

    while (*s >= 0x3B) {
        *d++ = *s++;
    }
    *d = 0;
    if (hook_find() == 0) {
        return 0;
    }
    dev = DEV_TABLE;
    tmp = dev + DEV_SIZE / sizeof(DevEntry);
    if (dev < tmp) {
        end = tmp;
        do {
            if (dev->name != NULL && strcmp(dev->name, D_8009BDA8) == 0) {
                dev->firstfile = psyq_8005bc10;
                break;
            }
            dev++;
        } while (dev < end);
    }
    return firstfile(name, entry);
}

// cc: psyq.
s32 psyq_8005bc10(s32* fd, void* a1, void* a2)
{
    DevEntry* dev;
    DevEntry* end;
    DevEntry* tmp;
    s32 (*saved)();

    if (*fd == 0) {
        *fd = 1;
    }
    saved = D_8009BDA0;
    dev = DEV_TABLE;
    tmp = dev + DEV_SIZE / sizeof(DevEntry);
    if (dev < tmp) {
        end = tmp;
        do {
            if (dev->name != NULL && strcmp(dev->name, D_8009BDA8) == 0) {
                dev->firstfile = saved;
                break;
            }
            dev++;
        } while (dev < end);
    }
    return D_8009BDA0(fd, a1, a2);
}
