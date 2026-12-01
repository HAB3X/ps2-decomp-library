/* game: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
s32 CardGrid_GetColumnX(s32 value)
{
    if (value >= DUEL_FIELD_SIDE_ZONE_COUNT) {
        return (value % DUEL_FIELD_SIDE_ZONE_COUNT) * 14 + 174;
    }
    return (value % DUEL_FIELD_SIDE_ZONE_COUNT) * 14 + 14;
}

// cc: unknown
s32 CardGrid_GetRowY(s32 value)
{
    s32 quotient = value / DUEL_FIELD_SIDE_ZONE_COUNT;

    return quotient * 178 +
           (value - quotient * DUEL_FIELD_SIDE_ZONE_COUNT) * 16 + 14;
}

// cc: unknown
void CardList_BuildRowSetTextBoxes(const CardCountEntry *e, s32 idx, s32 flag, s32 ignored)
{
    CardListRowSet *s;
    DuelEffectChannel *box;
    s32 i;
    s32 style;
    s32 base;
    s32 id;
    const u16 *count;
#ifdef VERSION_EUROPE
    u8 *color_slots;
    s32 *stage;
    s32 empty_color;
#endif

    /* The row sets live in the shared gFile_StagingBuffer (file_staging_buffer.h). */
    s = &gFile_StagingBuffer.card_list_rows[idx];
    base = 0x18;
    s->enabled = flag;
    s->object->resource_branch_index = flag;
    if (flag != 0) {
        base = 0x1A;
    }
    i = 0;
#ifdef VERSION_EUROPE
    color_slots = gText_abColorSlots;
    empty_color = 4;
#endif
    for (i = 0; i < CARD_LIST_ROW_ENTRY_COUNT; i++) {
#ifdef VERSION_EUROPE
        color_slots[4] = 0;
#endif
        count = &e->count;
        s->card_entries[i] = e->id;
        /* Retail reads the ID zero-extended (lhu); the record's id is
           signed for the trade screen's own readers. */
        style = (u16)e->id;
        if (style != 0) {
            id = style;
            style = base;
            if (((gDuel_adwCardStats[id - 1] >> CARD_STAT_TYPE_SHIFT) &
                 CARD_STAT_TYPE_MASK) >= CARD_TYPE_MAGIC) {
                style = base + 1;
            }
#ifdef VERSION_EUROPE
            stage = &gText_StagedValues[0].card.card_id;
            *stage++ = id;
            gDuel_wSelectedCardID = id;
            *stage = *count;
#else
            gText_StagedValues[0].card.card_id = id;
            gText_StagedValues[0].card.count = *count;
            gDuel_wSelectedCardID = id;
#endif
        }
        box = TextBox_Create(idx + 1, style, s->x, s->y, 0x120, 0xB0);
        box->pen_y = i * 0x16;
        if (e->count == 0) {
#ifdef VERSION_EUROPE
            box->color_index = empty_color;
#else
            box->color_index = 4;
#endif
            s->card_entries[i] |= 0x8000;
#ifdef VERSION_EUROPE
            color_slots[4] = empty_color;
#endif
        }
        if (i != 0) {
            box->status.f.flags |= CARD_LIST_FOLLOWING_FLAG;
        }
        TextBox_BuildBlocking(box);
        e++;
    }
}

// cc: unknown
void CardList_CreateDeckBoxStatRows(s32 x0, s32 y0, s32 x1, s32 y1)
{
    /* The row sets live in the shared gFile_StagingBuffer (file_staging_buffer.h). */
    CardListRowSet *record = gFile_StagingBuffer.card_list_rows;
    DisplayObject *object;
    s32 i = 0;

    record[0].x = x0 + CARD_LIST_ROW_X_BIAS;
    record[0].y = y0;
    record[1].x = x1 + CARD_LIST_ROW_X_BIAS;
    record[1].y = y1;

#ifdef VERSION_EUROPE
    /* The European build clears the first row set's entries first. */
    for (i = CARD_LIST_ROW_ENTRY_COUNT - 1; i >= 0; i--) {
        record->card_entries[i] = 0;
    }
    i = 0;
#endif

    do {
        record->enabled = 0;
        object = DisplayObject_AcquireSlot(DisplayObject_FindFreeGeneralSlot(), 6);
        object->resource_branch_index = 0;
        object->resource_variant = 0;
        object->xy.h.x = record->x;
        object->xy.h.y = record->y;
        object->kind_index.row_index = i++;
        DisplayObject_SelectOrderingTable1(object);
        object->field_4C.draw = CardList_RenderDeckBoxStats;
        record->object = object;
        record++;
    } while (i < 2);

    gGraphics_sViewportY_abs = 0;
    gGraphics_sViewportX_abs = 0;
}

// cc: unknown
void CardList_CreateSlotTextBox(CardList *list, s32 slot)
{
    DuelEffectChannel *box;
    s32 style;

    gDuel_wSelectedCardID = list->entries[list->first + slot].id;
    style = 0;
    if (list->entries[list->first + slot].flags != 0) {
        style = 6;
#if defined(VERSION_JAPAN) || defined(VERSION_EUROPE)
        /* The later regional builds give a magic or other non-monster card
           its own box style. */
        if (((gDuel_adwCardStats[gDuel_wSelectedCardID - 1] >>
              CARD_STAT_TYPE_SHIFT) & CARD_STAT_TYPE_MASK) >= CARD_TYPE_MAGIC) {
            style = 7;
        }
#endif
    }
    box = TextBox_Create(list->kind + 1, style, 0x22,
                         CARD_LIST_SLOT_BOX_Y, 0x120,
                         CARD_LIST_SLOT_BOX_HEIGHT);
    box->pen_y = slot * 22;
    box->render_object->flags &=
        ~DISPLAY_OBJECT_FLAG_SCREEN_SPACE;
    if ((list->entries[list->first + slot].flags & 0x80) != 0) {
        box->color_index = 4;
    }
    if (list->kind != 0) {
        box->rect_x += 0x160;
    }
    if (slot != 0) {
        box->status.f.flags |= CARD_LIST_SLOT_FOLLOWING_FLAG;
    }
    TextBox_BuildBlocking(box);
}

// cc: unknown
void CardList_CreateSlotTextBoxes(CardList *list, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++)
        CardList_CreateSlotTextBox(list, i);
}

// cc: unknown
void CardList_DrawDecimalDigits(GsSPRITE *sprite, GsOT *ot, const u8 *digits, s32 count)
{
    s32 i;

    sprite->v = DUEL_CARD_STAT_DIGIT_V;
    i = count - 1;
    if (i >= 0) {
        do {
            u8 value = digits[i];

            if (value < 0xA) {
                sprite->u = value * 8 - 0x80;
                GsSortFastSprite(sprite, ot, 0);
            }
            sprite->x += 8;
            i--;
        } while (i >= 0);
    }
}

// cc: unknown
void CardList_DrawHeaderDecimalDigits(GsSPRITE *record, GsOT *ordering_table, u8 *digits, s32 count)
{
    s32 i;
    s32 digit;

    for (i = count - 1; i >= 0; i--) {
        digit = digits[i];
        if ((u32)digit < 10) {
            record->u = digit * 8 - 128;
            GsSortFastSprite(record, ordering_table, 1);
        }
        record->x += 8;
    }
}

// cc: unknown
void CardList_LoadSharedGraphics(void)
{
    File_RequestAsyncTransfer(
        FILE_LBA_INDEX_WA_MRG, 0, CARD_LIST_GRAPHICS_REQUEST_FILE_ID, CARD_LIST_GRAPHICS_REQUEST_SECTOR_COUNT,
        CardList_LoadSharedGraphicsStage, 0, 0);
    File_WaitForTransfers();
}

// cc: unknown
void CardList_LoadSharedGraphicsStage(FileTransferDescriptor *p, s32 mode)
{
    s32 one;
    s32 w;
    s32 v;
    s32 t0;
    s32 t1;
    s32 c;
    s32 n;
    s32 u;
    RECT *g;
    s32 m;

    switch (mode) {
    case 0:
        m = 0xFFDDFFFF;
        *(s16 *)&p->cursor.image.x = 0x300;
        *(s16 *)&p->cursor.image.y = 0x100;
        *(u16 *)&p->rect.w = 0x40;
        t0 = gFile_dwTransferState;
        *(u16 *)&p->rect.h = 0x10;
        gFile_dwTransferState = t0 & m;
        gFile_dwTransferState = gFile_dwTransferState | 0x10000;
        p->transfer_mode = 2;
        v = gFile_TransferBufferBase;
        w = 64 * FILE_SECTOR_SIZE;
        p->phase_size = w;
        p->sector_destination = v;
        v += FILE_SECTOR_SIZE;
        p->alternate_sector_destination = v;
        break;

    case 1:
        p->phase_size = 5 * FILE_SECTOR_SIZE;
        gFile_dwTransferState &= 0xFFDCFFFF;
        p->alternate_sector_destination = gFile_TransferBufferBase;
        p->sector_destination = gFile_TransferBufferBase;
        p->transfer_mode = 1;
        break;

    case 2:
        g = gGraphics_aImageTransferRects;
        g->x = 0x380;
        g->y = 0x160;
        c = 0x40;
        g->w = c;
        one = 0x10;
        g->h = one;
        LoadImage2(g,
                   (u32 *)(gFile_TransferBufferBase +
                           gText_bLanguageIndex * FILE_SECTOR_SIZE));

        m = 0xFFDDFFFF;
        t1 = gFile_dwTransferState;
        *(s16 *)&p->cursor.image.x = 0x340;
        *(s16 *)&p->cursor.image.y = 0;
        *(u16 *)&p->rect.w = c;
        *(u16 *)&p->rect.h = one;
        gFile_dwTransferState = t1 & m;
        u = gFile_dwTransferState;
        n = 0x10000;
        gFile_dwTransferState = u | n;
        p->transfer_mode = 2;
        v = gFile_TransferBufferBase;
        w = 8 * FILE_SECTOR_SIZE;
        p->phase_size = w;
        p->sector_destination = v;
        v += FILE_SECTOR_SIZE;
        p->alternate_sector_destination = v;
        break;

    case 3:
        p->phase_size = 4 * FILE_SECTOR_SIZE;
        gFile_dwTransferState &= 0xFFDCFFFF;
        p->alternate_sector_destination = gFile_TransferBufferBase;
        p->sector_destination = gFile_TransferBufferBase;
        p->transfer_mode = 1;
        break;

    case 4:
        g = gGraphics_aImageTransferRects;
        g->x = 0x280;
        g->y = 0xE0;
        g->w = 0x100;
        g->h = 0x10;
        LoadImage2(g, (u32 *)gFile_TransferBufferBase);
        break;
    }
}

// cc: unknown
void CardList_RenderDeckBoxStats(DisplayObject *obj, GsOT *ot) {
    u8 atk[8];
    u8 def[8];
    GsSpriteWords *sp;
    u8 *tbl;
    CardListRowSet *rec;
    u16 *entries;
    s32 pri;
    s32 i;
    s32 j;
    s32 id;
    u8 d;

    tbl = gCardList_SortIconTable;
    sp = (GsSpriteWords *)SCRATCH_ADDR(0x320);
    /* The row sets live in the shared gFile_StagingBuffer (file_staging_buffer.h). */
    rec = &gFile_StagingBuffer.card_list_rows[obj->kind_index.row_index];
    pri = (s16)obj->ot_depth;
    sp->prim.attribute = obj->attribute;
    sp->prim.tpage = 0xB;
    sp->words.rgb = COLOR_RGB24_NEUTRAL_GREY;
    sp->words.wh = 0x100010;
    sp->prim.x = obj->xy.h.x + 0x22;
    sp->prim.y = obj->xy.h.y - 0x18;
    sp->prim.cy = 0xFB;
    i = 0;
    do {
        sp->words.rgb = 0x202020;
        if (i == obj->resource_variant) {
            sp->words.rgb = COLOR_RGB24_NEUTRAL_GREY;
        }
        sp->prim.u = (tbl[0] & 0xF) * 8 - 0x80;
        sp->prim.v = tbl[0] & 0xF0;
        sp->prim.cx = CARD_LIST_ICON_CX(tbl[1] & 0xF0);
        GsSortFastSprite(&sp->prim, ot, pri);
        sp->prim.x += 0x14;
        i++;
        tbl += 2;
    } while (i < 6);

    if (rec->enabled != 0) {
        sp->prim.attribute = obj->attribute;
        sp->prim.x = obj->xy.h.x + 0x24;
        sp->words.wh = 0x80008;
        entries = rec->card_entries;
        sp->prim.y = obj->xy.h.y;
        sp->prim.tpage = CARD_LIST_DIGIT_TPAGE;
        sp->prim.cx = CARD_LIST_DIGIT_CX;
        sp->prim.cy = CARD_LIST_DIGIT_CY;
        sp->prim.u = 0x80;
        sp->prim.v = CARD_LIST_DIGIT_V;
        i = 0;
        do {
            id = *entries & 0xFFF;
            if (id != 0) {
                if (((gDuel_adwCardStats[id - 1] >> CARD_STAT_TYPE_SHIFT) &
                     CARD_STAT_TYPE_MASK) < CARD_TYPE_MAGIC) {
                    sp->prim.x = obj->xy.h.x + 0x24;
                    sp->words.rgb = COLOR_RGB24_NEUTRAL_GREY;
                    if (*entries & 0x8000) {
                        sp->words.rgb = COLOR_RGB24_DIM_GREY;
                    }
                    Text_EncodeDecimalDigits(
                        (gDuel_adwCardStats[id - 1] & CARD_STAT_VALUE_MASK) *
                            CARD_STAT_SCALE,
                        4, atk);
                    Text_EncodeDecimalDigits(
                        ((gDuel_adwCardStats[id - 1] >> CARD_STAT_DEFENSE_SHIFT) &
                         CARD_STAT_VALUE_MASK) * CARD_STAT_SCALE,
                        4, def);
                    for (j = 3; j >= 0; j--) {
                        d = atk[j];
                        if (d < TEXT_DECIMAL_RADIX) {
                            sp->prim.u = d * 8 - 0x80;
                            GsSortFastSprite(&sp->prim, ot, pri);
                        }
                        if (def[j] < TEXT_DECIMAL_RADIX) {
                            sp->prim.y += 8;
                            sp->prim.u = def[j] * 8 - 0x80;
                            GsSortFastSprite(&sp->prim, ot, pri);
                            sp->prim.y -= 8;
                        }
                        sp->prim.x += 8;
                    }
                }
            }
            i++;
            sp->prim.y += 0x16;
            entries++;
        } while (i < CARD_LIST_ROW_ENTRY_COUNT);
    }
}

// cc: unknown
void CardList_UpdateSortMode(CardList *list) {
    int row_offset;
    int column_offset;
    u8 *p;
    u8 sort_mode;
    row_offset = list->kind;
    column_offset = list->sort_choice;
    row_offset = row_offset << 4;
    column_offset = column_offset << 1;
    p = gCardList_SortIconTable + column_offset;
    sort_mode = p[row_offset + 1];
    sort_mode = sort_mode & 0xf;
    list->sort_mode = sort_mode;
}

// cc: unknown
DisplayObject *CardPreview_CreateResourceObjects(s32 index, s32 attack, s32 defense)
{
    DuelEffectResourceRecord *entry;
    DisplayObject *object;
    s32 variant;
    s32 setup;
    s32 card_id;
    u8 byte_value;

    setup = attack;
    entry = &gCardPreview_Resources[index];

    object = DisplayObject_AcquireSlot(DisplayObject_FindFreeGeneralSlot(), 6);
    DisplayObject_ConfigureScreenSprite(object, 0, 0, 0x66, 0x60, 0, 0,
        ((s16)entry->src_x >> 6) + (((s16)entry->src_y >> 8) << 4),
        (s16)entry->clut_x, (s16)entry->clut_y);

    object->xy.word = 0x001F0048;
    object->field_3C.word = 0x00100038;
#ifdef VERSION_EUROPE
    object->attribute |= 0x01000000;
    object->resource_uv.word = ((gText_bLanguageIndex << 4) + 0x9E) << 8;
#else
    object->resource_uv.word = 0x9E00;
    object->attribute |= 0x01000000;
#endif

    card_id = (s16)entry->card_id;
    variant = (gDuel_adwCardStats[card_id - 1] >> CARD_STAT_TYPE_SHIFT) & CARD_STAT_TYPE_MASK;
    object->resource_root_index = index;
    object->resource_branch_index = (u8)variant;

    switch (variant) {
    case 0x16:
        setup = 0x103;
        variant = 1;
        break;

    case 0x17:
#ifdef VERSION_EUROPE
        byte_value = object->resource_uv.b.u;
        byte_value = (u8)(byte_value + DUEL_RESOURCE_VARIANT_17_DELTA);
        object->resource_uv.b.u = byte_value;
#else
        byte_value = object->resource_uv.b.v;
        byte_value = (u8)(byte_value + DUEL_RESOURCE_VARIANT_17_DELTA);
        object->resource_uv.b.v = byte_value;
#endif
        /* fall through */
    case 0x14:
        setup = 0x101;
        variant = 1;
        break;

    case 0x15:
        setup = 0x102;
#ifdef VERSION_EUROPE
        byte_value = object->resource_uv.b.u;
#else
        byte_value = object->resource_uv.b.v;
#endif
        variant = 1;
        byte_value = (u8)(byte_value + DUEL_RESOURCE_VARIANT_15_DELTA);
#ifdef VERSION_EUROPE
        object->resource_uv.b.u = byte_value;
#else
        object->resource_uv.b.v = byte_value;
#endif
        break;

    default:
        object->xy.h.x = DUEL_RESOURCE_DEFAULT_X;
        object->xy.h.y = DUEL_RESOURCE_PATH_Y;
#ifdef VERSION_EUROPE
        object->resource_uv.b.u = DUEL_RESOURCE_PATH_FIELD_5E;
#else
        object->resource_uv.b.v = DUEL_RESOURCE_PATH_FIELD_5E;
#endif
        object->field_3C.size.w = DUEL_RESOURCE_PATH_WIDTH;
        object->field_3C.size.h = DUEL_RESOURCE_PATH_HEIGHT;
#ifdef VERSION_EUROPE
        object->resource_uv.b.v = (gText_bLanguageIndex << 4) - 0x60;
#endif

        {
            s16 attack_value = setup;
            entry->attack = attack_value;
            if (attack_value < 0) {
                entry->attack =
                    (s16)((gDuel_adwCardStats[card_id - 1] & CARD_STAT_VALUE_MASK) * CARD_STAT_SCALE);
            }
        }
        {
            s16 defense_value = defense;
            entry->defense = defense_value;
            if (defense_value < 0) {
                entry->defense =
                    (s16)(((gDuel_adwCardStats[card_id - 1] >> CARD_STAT_DEFENSE_SHIFT) & CARD_STAT_VALUE_MASK) * CARD_STAT_SCALE);
            }
        }
        setup = 0x100;
        variant = 0;
        entry->defense_adjustment = 0;
        entry->attack_adjustment = 0;
        break;
    }

    entry->attribute_icon = (u8)(gDuel_abCardLevelAttr[card_id] >> 4);
    entry->level = (u8)(gDuel_abCardLevelAttr[card_id] & 0xF);
    entry->stat_palette_flags = 0;

    object->field_4C.draw = CardPreview_DrawDetailPanel;
    DisplayObject_SelectOrderingTable1(object);

    entry->secondary_object = object;

    object = DisplayObject_AcquireSlot(DisplayObject_FindFreeGeneralSlot(), 2);
    DisplayObject_ConfigureSpriteAtPosition(
        object, 2, DUEL_RESOURCE_SECONDARY_X, 1, 0, variant, 0x1C,
        setup + 8);

    object->field_18.center.x = 0x46;
    object->field_48.pivot.x = 0x46;
    object->field_18.center.y = DUEL_RESOURCE_SECONDARY_Y;
    object->field_48.pivot.y = DUEL_RESOURCE_SECONDARY_Y;
    object->kind_index.front_variant = (u8)variant;
    object->attribute |= 0x01000000;
    object->flags |= DISPLAY_OBJECT_FLAG_SCREEN_SPACE;

    DisplayObject_SelectOrderingTable1(object);
    DisplayObject_SetDepthOffset(object, -1);

    entry->secondary_object->subdivisions = 3;
    object->subdivisions = 3;
    object->back_face_handler.word = (u32)CardPreview_UpdateVariant;

    {
        DisplayObject *secondary = entry->secondary_object;
        DisplayObject *primary;

        primary = object;

        entry->primary_object = primary;
        secondary->field_54.link = primary;
    }
    return object;
}

// cc: unknown
void CardPreview_DrawDetailPanel(DisplayObject *obj, GsOT *ordering_table) {
    u8 buf1[5];
    u8 buf2[5];
    DisplayObjectPacketOrigin *origin;
    SpritePrim *PRM;
    POLY_FT4 *packet;
    DisplayObject *win;
    DuelEffectResourceRecord *rec;
    s32 arg;
    s32 i;
    u16 flags;
    u32 f4;
    u32 tile;
    u32 lo;
    s32 wrap;
    u16 k;
    s32 white;
    s32 sa;
    s32 sb;
    u32 m;

    wrap = 0xFFFF;
    win = obj->field_54.link;
    if ((obj->attribute & (1<<31) ) != 0) {
        return;
    }
    flags = win->flags;
    if ((obj->texture_page & m) ^ (obj->resource_root_index & k)) {
        win->flags = flags;
    }
    if ((flags & DISPLAY_OBJECT_FLAG_RENDERABLE) == 0) {
        return;
    }
    origin = (DisplayObjectPacketOrigin *)SCRATCH_ADDR(0x398);
    PRM = (SpritePrim *)SCRATCH_ADDR(0x320);
    packet = (POLY_FT4 *)SCRATCH_ADDR(0x344);
    arg = (((s16)win->ot_depth - 1) & 0xFFFF) | 0x10000;
    if (flags & DISPLAY_OBJECT_FLAG_CLIP_TEST) {
        obj->field_20.word = win->field_20.word;
        f4 = obj->attribute & ~(1<<27) ;
        obj->field_44.word = win->field_44.word;
        obj->attribute = f4;
        f4 = f4 | (win->attribute & 0x08000000);
        obj->attribute = f4;
        if (DisplayObject_ProjectRotationFacing(
                obj, win->xy.s.x + (s16)win->field_18.center.x,
                win->xy.s.y + (s16)win->field_18.center.y, origin
            ) <= 0) {
            return;
        }
        arg = (((s16)win->ot_depth - 1) & 0xFFFF) | 0xF0000;
        /* r0, g0, b0 and code in one store; the SDK's POLY_FT4 has no word member. */
        *(u32 *)&packet->r0 = win->rgb.word;
        setlen(packet, 9);
        packet->code = 0x2C;
    }

    PRM->attribute = obj->attribute;
    PRM->xy.h.x = win->xy.h.x + 0x13;
    PRM->xy.h.y = win->xy.h.y + 0x32;
    PRM->extent.wh.w.word = 0x66;
    PRM->extent.wh.h = 0x60;
    PRM->rgb.word = win->rgb.word;
    PRM->cxcy.word = obj->field_40.word;
    PRM->uv.word = obj->texture_uv.word;
    PRM->tpage = obj->texture_page;
    DisplayObject_SubmitPacket(
        PRM, packet, ordering_table, arg, origin);

    packet->code |= 2;
    PRM->xy.h.x = win->xy.h.x + 0xC;
    PRM->xy.h.y = win->xy.h.y + 0xE;
    PRM->uv.b.hi = PRM->uv.b.hi + 0x60;
    m = 0xFEFFFFFF;
    PRM->attribute = (PRM->attribute & m) | CARD_PREVIEW_PANEL_FRAME_ATTRIBUTE;
    PRM->extent.wh.w.word = 0x60;
    k = 0xE;
    PRM->extent.wh.h = k;
    PRM->cxcy.h.cx = CARD_PREVIEW_PANEL_CLUT_X + 0x20;
    white = CARD_PREVIEW_PANEL_CLUT_Y;
    PRM->cxcy.h.cy = white;
#ifdef VERSION_EUROPE
    /* The European frame is drawn at three quarters of the object's colour,
       which is then restored. */
    PRM->rgb.c.r = packet->r0 = obj->rgb.c.r * 3u >> 2;
    PRM->rgb.c.g = packet->g0 = obj->rgb.c.g * 3u >> 2;
    PRM->rgb.c.b = packet->b0 = obj->rgb.c.b * 3u >> 2;
    DisplayObject_SubmitPacket(
        PRM, packet, ordering_table, arg, origin);
    packet->r0 = obj->rgb.c.r;
    packet->g0 = obj->rgb.c.g;
    packet->b0 = obj->rgb.c.b;
    PRM->rgb.word = win->rgb.word;
    PRM->attribute = (PRM->attribute & 0x8FFFFFFF) | 0x60000000;
#else
    DisplayObject_SubmitPacket(
        PRM, packet, ordering_table, arg, origin);
#endif

    origin->divisions = 0;
    rec = &gCardPreview_Resources[obj->resource_root_index];
    PRM->tpage = 0x1F;
    PRM->cxcy.h.cx = PRM->cxcy.h.cx + 0x10;
    PRM->xy.h.x = win->xy.h.x + obj->xy.h.x;
    PRM->xy.h.y = win->xy.h.y + obj->xy.h.y;
    PRM->extent.word = obj->field_3C.word;
    PRM->uv.word = obj->resource_uv.word;
    if (obj->resource_branch_index < CARD_TYPE_MAGIC) {
        if (rec->stat_palette_flags & 0x80) {
            PRM->cxcy.h.cy = PRM->cxcy.h.cy + 1;
        }
        DisplayObject_SubmitPacket(
            PRM, packet, ordering_table, arg, origin);
        PRM->cxcy.h.cy = white;
#ifdef VERSION_EUROPE
        PRM->uv.b.lo = PRM->uv.b.lo + 32;
        PRM->xy.h.x = PRM->xy.h.x + 51;
#else
        PRM->uv.b.hi = PRM->uv.b.hi + PRM->extent.wh.h;
        PRM->xy.h.y = PRM->xy.h.y + (PRM->extent.wh.h + wrap);
#endif
        if (rec->stat_palette_flags & 0x40) {
            PRM->cxcy.h.cy = CARD_PREVIEW_PANEL_CLUT_Y + 1;
        }
        DisplayObject_SubmitPacket(
            PRM, packet, ordering_table, arg, origin);
        PRM->cxcy.h.cy = white;

        i = rec->attack + rec->attack_adjustment;
        if (i > 9999) {
            PRM->cxcy.h.cy = white;
        }
        if (i > 9999 ) {
            i = 9999 ;
        }
        Text_EncodeDecimalDigits(i, 4, buf1);
        i = rec->defense + rec->defense_adjustment;
        if (i > 9999 ) {
            i = 9999 ;
        }
        Text_EncodeDecimalDigits(i, 4, buf2);

        PRM->uv.b.hi = (PRM->uv.b.hi & 0x80) + 0x10;
        PRM->xy.h.x = win->xy.h.x + CARD_PREVIEW_PANEL_ATK_X;
        PRM->xy.h.y = win->xy.h.y + CARD_PREVIEW_PANEL_ATK_Y;
        PRM->extent.word = 0x000D0006;
        if (rec->stat_palette_flags & 0x80) {
            PRM->cxcy.h.cy = CARD_PREVIEW_PANEL_CLUT_Y + 1;
        }
        i = 3;
        do {
            PRM->uv.b.lo = buf1[i] * 6 + 0x10;
            DisplayObject_SubmitPacket(
                PRM, packet, ordering_table, arg, origin);
            PRM->xy.h.x = PRM->xy.h.x + 6;
            i--;
        } while (i >= 0);

        PRM->xy.h.x = win->xy.h.x + CARD_PREVIEW_PANEL_DEF_X;
        PRM->xy.h.y = win->xy.h.y + CARD_PREVIEW_PANEL_DEF_Y;
        PRM->cxcy.h.cy = CARD_PREVIEW_PANEL_CLUT_Y;
        if (rec->stat_palette_flags & 0x40) {
            PRM->cxcy.h.cy = CARD_PREVIEW_PANEL_CLUT_Y + 1;
        }
        i = 3;
        do {
            PRM->uv.b.lo = buf2[i] * 6 + 0x10;
            DisplayObject_SubmitPacket(
                PRM, packet, ordering_table, arg, origin);
            PRM->xy.h.x = PRM->xy.h.x + 6;
            i--;
        } while (i >= 0);

        sa = win->xy.h.x;
        do { sb = 0x00090009; } while (0);
        PRM->xy.h.x = sa + 0x77;
        PRM->xy.h.y = win->xy.h.y + 0x20;
        PRM->extent.word = sb;
        PRM->uv.b.lo = 0;
        PRM->cxcy.h.cx = CARD_PREVIEW_PANEL_CLUT_X;
        PRM->cxcy.h.cy = CARD_PREVIEW_PANEL_CLUT_Y;
        if (rec->level != 0) {
            i = 0;
            do {
                DisplayObject_SubmitPacket(
                    PRM, packet, ordering_table, arg, origin);
                PRM->xy.h.x = PRM->xy.h.x - 9;
                i++;
            } while (i < (s32)rec->level);
        }
    } else {
        DisplayObject_SubmitPacket(
            PRM, packet, ordering_table, arg, origin);
    }

    PRM->xy.h.x = win->xy.h.x + 0x6E;
    /* Stored through the address: the extent.word member store is
       scheduled differently against the following xy.h.y store. */
    *(u32 *)&PRM->extent = 0x00100010;
    PRM->xy.h.y = win->xy.h.y + 0xD;
    lo = rec->attribute_icon << 4;
    PRM->uv.b.lo = lo;
    PRM->uv.b.hi = PRM->uv.b.hi & 0x80;
    tile = PRM->uv.b.lo;
    PRM->cxcy.h.cx = win->field_40.clut.x + tile;
    PRM->cxcy.h.cy = CARD_PREVIEW_PANEL_CLUT_Y + 7;
    DisplayObject_SubmitPacket(
        PRM, packet, ordering_table, arg, origin);
}

// cc: unknown
void CardPreview_HandleResourceTransfer(FileTransferDescriptor *object, s32 mode)
{
    DuelEffectResourceRecord *e;
    RECT *rect;
    /* Each image is a word view of the transfer buffer taken at its
       assignment; gFile_TransferBufferBase is reloaded after every LoadImage. */
    u32 *image_source;
    s32 x;
#ifdef VERSION_EUROPE
    s32 offset;
#endif

    if (mode == 0) {
        object->phase_size = CARD_PREVIEW_TRANSFER_PHASE_SIZE;
        gFile_dwTransferState &= 0xFFDCFFFF;
        object->alternate_sector_destination = gFile_TransferBufferBase;
        object->sector_destination = gFile_TransferBufferBase;
        object->transfer_mode = 1;
        return;
    }

    e = &gCardPreview_Resources[(s32)object->callback_data];

    rect = &e->rects[0];
    image_source = (u32 *)gFile_TransferBufferBase;
    e->rects[0].w = 0x33;
    e->rects[0].h = 0x60;
    e->rects[0].x = e->src_x;
    e->rects[0].y = e->src_y;
    LoadImage(rect, image_source);

    rect = &e->rects[1];
    x = e->clut_x;
    image_source = (u32 *)(gFile_TransferBufferBase + 0x2640);
    e->rects[1].w = 0x100;
    e->rects[1].h = 1;
    e->rects[1].x = x;
    e->rects[1].y = e->clut_y;
    LoadImage(rect, image_source);

    rect = &e->rects[2];
#ifdef VERSION_EUROPE
    /* The third image of the current text language. */
    offset = gText_bLanguageIndex * 0x2A0 + 0x2840;
    image_source = (u32 *)(gFile_TransferBufferBase + offset);
    e->rects[2].w = 0x18;
    e->rects[2].h = 0xE;
    e->rects[2].x = e->src_x;
#else
    x = e->src_x;
    image_source = (u32 *)(gFile_TransferBufferBase + 0x2840);
    e->rects[2].w = 0x18;
    e->rects[2].h = 0xE;
    e->rects[2].x = x;
#endif
    e->rects[2].y = e->src_y + 0x60;
    LoadImage(rect, image_source);

    rect = &e->rects[3];
#ifdef VERSION_EUROPE
    image_source = (u32 *)(gFile_TransferBufferBase + 0x3560);
#else
    image_source = (u32 *)(gFile_TransferBufferBase + 0x2AE0);
#endif
    e->rects[3].w = 8;
    e->rects[3].h = 0x58;
    e->rects[3].x = e->src_x + 0x38;
    e->rects[3].y = e->src_y;
    LoadImage(rect, image_source);
}

// cc: unknown
FileTransferDescriptor *CardPreview_RequestResourceTransfer(s32 slot, s32 card_id)
{
    FileTransferDescriptor *object;

    gCardPreview_Resources[slot].card_id = card_id;
    object = File_TryRequestAsyncTransfer(
        FILE_LBA_INDEX_WA_MRG, 0, DUEL_RESOURCE_TRANSFER_POSITION(card_id),
        DUEL_RESOURCE_TRANSFER_SECTORS, CardPreview_HandleResourceTransfer, 0, 0);
    object->callback_data = (void *)slot;
    gFile_dwTransferState =
        object->status_flags | FILE_TRANSFER_STATE_PRIMARY_ACTIVE;
    return object;
}

// cc: unknown
void CardPreview_UpdateVariant(DisplayObject *source, s32 facing_area)
{
    int requested_variant = 2;

    if (facing_area >= 0) {
        requested_variant = source->kind_index.front_variant;
    }
    if (requested_variant != source->resource_variant) {
        DisplayObject_SetResourceVariant(source, requested_variant);
        DisplayObject_UpdateCommandStream(source);
        gDisplayObject_fRenderRetry = 1;
    }
}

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

// cc: unknown
void MemCardDialog_CreateObject(void)
{
    s32 i = 0;
    DuelEffectChannel *p = gText_aChannels;
    DisplayObject *o;

    gMemCardDialog_ChannelIndex = 0;

    for (; i < DUEL_EFFECT_CHANNEL_COUNT; i++) {
        if (!(p->status.f.flags & DUEL_EFFECT_CHANNEL_FLAG_ACTIVE)) {
            gMemCardDialog_ChannelIndex = i;
            break;
        }
        p++;
    }

    o = DisplayObject_AcquireSlot(DisplayObject_FindFreeGeneralSlot(), 2);
    DisplayObject_ConfigureSpriteAtPosition(o, DIALOG_BOX_X, -0x40, 3, 2, 1, 0xB, 0x20C);
    o->flags |= DISPLAY_OBJECT_FLAG_TEXTURE_CELL_OFFSET |
                DISPLAY_OBJECT_FLAG_SCREEN_SPACE;
    DisplayObject_SelectOrderingTable1(o);
    DisplayObject_SetDepthOffset(o, 0xF);
    gMemCard_pDialogObject = o;
}

// cc: unknown
int MemCardDialog_Poll(void)
{
    MemCardDialog_Update();
    if (gMemCard_wDialogFlags != 0) {
        return 0;
    }
    return gMemCardDialog_Outcome;
}

// cc: unknown
void MemCardDialog_Request(u8 *buf, s32 size, char *name, s32 step)
{
    strcpy(gMemCardDialog_FileNameBuffer, name);
    gMemCardDialog_Port = 0;
    gMemCardDialog_TransferSize = size;
    gMemCardDialog_TransferOffset = 0x200;
    gMemCardDialog_BlockCount =
        (size + MEM_CARD_BLOCK_SIZE - 1) / MEM_CARD_BLOCK_SIZE;
    gMemCard_pPrimaryTransferCursor = buf;
    MemCardDialog_Start(step);
}

// cc: unknown
void MemCardDialog_SetMessage(s32 value, s32 bits)
{
    volatile u16 *dialog_flags = &gMemCard_wDialogFlags;
    u16 flags = *dialog_flags;

    bits |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
    gMemCardDialog_MessageCode = value;
    flags &= 0xFF87;
    *dialog_flags = flags;
    *dialog_flags = flags | bits;
}

// cc: unknown
void MemCardDialog_Start(s32 step)
{
    gMemCard_wDialogFlags = MEM_CARD_DIALOG_FLAG_ACTIVE;
    gMemCardDialog_StepIndex = step;
    gDialog_bCallbackState = 0;
}

// cc: unknown
void MemCardDialog_StepAlternateSave(void)
{
    if ((gDialog_bCallbackState & DUEL_EFFECT_STATE_FLAG_INITIALIZED) == 0) {
        gDialog_bCallbackState |= DUEL_EFFECT_STATE_FLAG_INITIALIZED;
        gMemCardDialog_TransferOffset = 0;
        gMemCardDialog_OperationState = 0;
        gMemCard_wDialogFlags |= 0x100;
    }
    MemCardDialog_UpdateSave();
}

// cc: unknown
void MemCardDialog_StepLoad(void)
{
    if ((gDialog_bCallbackState & DUEL_EFFECT_STATE_FLAG_INITIALIZED) == 0) {
        gDialog_bCallbackState |= DUEL_EFFECT_STATE_FLAG_INITIALIZED;
        gMemCardDialog_OperationState = 0;
    }
    MemCardDialog_UpdateLoad();
}

// cc: unknown
void MemCardDialog_StepLoadUnprompted(void)
{
    if (!(gDialog_bCallbackState & DUEL_EFFECT_STATE_FLAG_INITIALIZED)) {
        gDialog_bCallbackState |= DUEL_EFFECT_STATE_FLAG_INITIALIZED;
        gMemCardDialog_OperationState = 1;
        gMemCard_wDialogFlags |= 0x200;
    }
    MemCardDialog_UpdateLoad();
}

// cc: unknown
void MemCardDialog_StepNone(void)
{
}

// cc: unknown
void MemCardDialog_StepSave(void)
{
    if ((gDialog_bCallbackState & DUEL_EFFECT_STATE_FLAG_INITIALIZED) == 0) {
        gDialog_bCallbackState |= DUEL_EFFECT_STATE_FLAG_INITIALIZED;
        gMemCardDialog_OperationState = 0;
    }
    MemCardDialog_UpdateSave();
}

// cc: unknown
s32 MemCardDialog_StepSlide(DisplayObject *object, s32 target_x, s32 target_y,
                            s32 index)
{
    s32 saved_index = index;
    s32 value;

    if (DisplayObject_MarkInitialized(object) == 0) {
        DisplayObject_SavePosition(object);
    }

    value = object->field_60.phase;
    if (value < 0) {
        value += 0x40;
        if (value >= 0) {
            object->update_state = 0;
            value = 0;
        }
    } else {
        value -= 0x40;
        if (value <= 0) {
            object->update_state = 0;
            value = 0;
        }
    }
    object->field_60.phase = value;

    Widget_SlideSine(object, target_x, target_y, value);

    if (saved_index >= 0) {
        TextBox_SetPos(
            &gText_aChannels[saved_index],
            object->xy.s.x,
            object->xy.s.y);
    }

    return object->update_state;
}

// cc: unknown
void MemCardDialog_Update(void)
{
    DuelEffectChannel *p;
    s32 f;
    s32 t;
    s32 u;
    s32 c;

    f = gMemCard_wDialogFlags;
    if ((f & MEM_CARD_DIALOG_FLAG_CLOSING) != 0) {
        if (gMemCard_pDialogObject == 0) {
            gMemCard_wDialogFlags = 0;
            return;
        }
        if (MemCardDialog_StepSlide(
                gMemCard_pDialogObject, DIALOG_BOX_X, 0x100, gMemCardDialog_ChannelIndex
            ) == 0) {
            TextBox_Destroy(&gText_aChannels[gMemCardDialog_ChannelIndex]);
            DisplayObject_ReleaseIfPresent(gMemCard_pDialogObject);
            gMemCard_pDialogObject = 0;
        }
        return;
    }
    if ((f & (MEM_CARD_DIALOG_FLAG_OPENED |
              MEM_CARD_DIALOG_FLAG_RESULT_READY)) ==
        (MEM_CARD_DIALOG_FLAG_OPENED | MEM_CARD_DIALOG_FLAG_RESULT_READY)) {
        if ((f & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) == 0) {
            gMemCard_wDialogFlags =
                f | MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
            p = TextBox_Create(
                gMemCardDialog_ChannelIndex, gMemCardDialog_MessageCode, DIALOG_BOX_X, 0x50, DIALOG_BOX_WIDTH, 0x30
            );
            DuelEffect_MarkObjectIfActive(p);
            p->depth_offset = 0x10;
            if ((gMemCard_wDialogFlags & 0x20) != 0) {
                do {
                    TextBox_UpdateChannels();
                } while (p->prompt_object == 0);
                return;
            }
            if ((gMemCard_wDialogFlags & 0x10) != 0) {
#ifdef VERSION_EUROPE
                p->status.f.flags = p->status.f.flags | 0x1010;
#else
                p->status.f.flags = p->status.f.flags | 0x1008;
#endif
                return;
            }
            TextBox_BuildBlocking(p);
        } else {
            TextBox_UpdateChannels();
            p = &gText_aChannels[gMemCardDialog_ChannelIndex];
#ifdef VERSION_EUROPE
            if ((p->status.word & 0x2010) !=
#else
            if ((p->status.word & TEXT_BOX_COMPLETION_MASK) !=
#endif
                TEXT_BOX_FLAG_DONE) {
                return;
            }
        }
        t = gMemCard_wDialogFlags;
        u = t & 8;
        gMemCard_wDialogFlags =
            t & ~MEM_CARD_DIALOG_FLAG_RESULT_READY;
        if (u == 0) {
            return;
        }
        gMemCard_wDialogFlags = 0;
    } else {
        if ((f & MEM_CARD_DIALOG_FLAG_OPENED) == 0) {
            if ((f & MEM_CARD_DIALOG_FLAG_STARTED) == 0) {
                gMemCard_wDialogFlags = f | MEM_CARD_DIALOG_FLAG_STARTED;
                MemCardStart();
#if defined(VERSION_JAPAN) || defined(VERSION_EUROPE)
                McxStartCom();
#endif
                gMemCardDialog_Outcome = 2;
                MemCardDialog_CreateObject();
                gMemCard_pDialogObject->field_60.phase = -0x400;
                return;
            }
            if (MemCardDialog_StepSlide(
                    gMemCard_pDialogObject, DIALOG_BOX_X, 0x50, -1
                ) == 0) {
                gMemCard_wDialogFlags =
                    gMemCard_wDialogFlags | MEM_CARD_DIALOG_FLAG_OPENED;
            }
            return;
        }
        if ((f & MEM_CARD_DIALOG_FLAG_IO_PENDING) != 0) {
            c = MemCardSync(
                1, &gMemCardDialog_SyncCommand, &gMemCardDialog_SyncResult
            );
            gMemCardDialog_SyncStatus = c;
            if (c != 1) {
                return;
            }
            gMemCard_wDialogFlags =
                gMemCard_wDialogFlags & ~MEM_CARD_DIALOG_FLAG_IO_PENDING;
        }
        gMemCardDialog_apfnSteps[gMemCardDialog_StepIndex]();
        if (gMemCard_wDialogFlags != 0) {
            return;
        }
    }
    gMemCard_wDialogFlags =
        gMemCard_wDialogFlags | MEM_CARD_DIALOG_FLAG_CLOSING;
    gMemCard_pDialogObject->field_60.phase = 0x400;
#if defined(VERSION_JAPAN) || defined(VERSION_EUROPE)
    McxStopCom();
#endif
    MemCardStop();
}

// cc: unknown
void MemCardDialog_UpdateLoad(void)
{
    long files;
    s32 message;

    switch (gMemCardDialog_OperationState & MEM_CARD_DIALOG_STEP_MASK) {
    case 0:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            MemCardDialog_SetMessage(0xC8, 0x20);
            break;
        }
        gMemCardDialog_OperationState = 1;
        if (gDialog_bChoice != 0) {
            gMemCardDialog_OperationState = 9;
            break;
        }
        /* fallthrough */
    case 1:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            gMemCardDialog_CardNumberArg[0] = (gMemCardDialog_Port >> 4) + 1;
            message = 0xD4;
            if ((gMemCard_wDialogFlags & 0x200) != 0) {
                message = 0xC0;
            }
            MemCardDialog_SetMessage(message, 0);
            do {
            } while (MemCardAccept(gMemCardDialog_Port) == 0);
            gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
            break;
        }
        switch (gMemCardDialog_SyncResult) {
        case McErrNone:
        case McErrNewCard:
            gMemCardDialog_OperationState = 2;
            break;
        case McErrCardNotExist:
            gMemCardDialog_OperationState = 5;
            break;
        case McErrCardInvalid:
        case McErrNotFormat:
            gMemCardDialog_OperationState = 6;
            break;
        }
        break;
    case 2:
        if (MemCardGetDirentry(gMemCardDialog_Port, gMemCardDialog_FileNameBuffer,
                               gMemCardDialog_DirectoryBuffer, &files, 0,
                               MEM_CARD_BLOCK_COUNT) != 0) {
            gMemCardDialog_OperationState = 6;
            break;
        }
        if (files == 0) {
            gMemCardDialog_OperationState = 6;
            break;
        }
        gMemCardDialog_OperationState = 3;
        /* fallthrough */
    case 3:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            MemCardDialog_SetMessage(0xD5, 0);
            MemCardReadFile(gMemCardDialog_Port, gMemCardDialog_FileNameBuffer,
                            (unsigned long *)gMemCard_pPrimaryTransferCursor,
                            gMemCardDialog_TransferOffset,
                            gMemCardDialog_TransferSize);
            gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
            break;
        }
        switch (gMemCardDialog_SyncResult) {
        case McErrNone:
            gMemCardDialog_OperationState = 7;
            /* The cursor walks the raw card read buffer; the block just
               read into it is a sealed state. */
            if (SaveData_ValidateIntegrity(
                    (SaveDataSeals *)gMemCard_pPrimaryTransferCursor) != 0) {
                break;
            }
            gMemCardDialog_OperationState = 4;
            if ((gMemCard_wDialogFlags & 0x400) != 0) {
                MemCardDialog_SetMessage(0xBD, 0x18);
                break;
            }
            gMemCard_wDialogFlags |= 0x400;
            break;
        case McErrCardNotExist:
            gMemCardDialog_OperationState = 5;
            break;
        case McErrCardInvalid:
        case McErrNewCard:
            gMemCardDialog_OperationState = 8;
            break;
        case McErrNotFormat:
            break;
        case McErrFileNotExist:
            gMemCardDialog_OperationState = 6;
            break;
        }
        break;
    case 4:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            MemCardDialog_SetMessage(0xBD, 0x10);
            break;
        }
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
            MemCardDialog_SetMessage(0xBC, 0x20);
            break;
        }
        gMemCardDialog_OperationState = 9;
        if (gDialog_bChoice != 0) {
            break;
        }
        gMemCardDialog_OperationState = 3;
        gMemCardDialog_TransferOffset += SAVE_DATA_STATE_SIZE;
        break;
    case 5:
        MemCardDialog_SetMessage(0xC1, 0x18);
        break;
    case 6:
        MemCardDialog_SetMessage(0xD3, 0x18);
        break;
    case 7:
        gMemCardDialog_Outcome = 1;
        if ((gMemCard_wDialogFlags & 0x200) != 0) {
            MemCardDialog_SetMessage(0xD0, 8);
            break;
        }
        gSaveData_AllowIdentityBypass = 0;
        MemCardDialog_SetMessage(0xD0, 0x18);
        break;
    case 8:
        MemCardDialog_SetMessage(0xD3, 0x18);
        break;
    case 9:
        gMemCardDialog_Outcome = 3;
        MemCardDialog_SetMessage(0xC7, 0x18);
        break;
    }
}

// cc: unknown
void MemCardDialog_UpdateSave(void)
{
    long files;
    s32 needed;
    s32 result;
    s32 mode;
    s32 message;

    switch (gMemCardDialog_OperationState & MEM_CARD_DIALOG_STEP_MASK) {
    case 0:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            gMemCardDialog_CardNumberArg[0] = (gMemCardDialog_Port >> 4) + 1;
            MemCardDialog_SetMessage(0xC9, 0x20);
            break;
        }
        gMemCardDialog_OperationState = 1;
        if (gDialog_bChoice != 0) {
            gMemCardDialog_OperationState = 0xC;
            break;
        }
        /* fallthrough */
    case 1:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            MemCardDialog_SetMessage(0xD4, 0);
            do {
            } while (MemCardAccept(0) == 0);
            gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
            break;
        }
        switch (gMemCardDialog_SyncResult) {
        case McErrNone:
        case McErrNewCard:
            gMemCardDialog_OperationState = 3;
            break;
        case McErrNotFormat:
            gMemCardDialog_OperationState = 4;
            if (gMemCard_wDialogFlags & 0x100) {
                break;
            }
            if (gSaveData_AllowIdentityBypass != 0) {
                break;
            }
            gMemCardDialog_OperationState = 0xE;
            break;
        case McErrCardNotExist:
            gMemCardDialog_OperationState = 9;
            break;
        case McErrCardInvalid:
            gMemCardDialog_OperationState = 0xD;
            break;
        }
        break;
    case 2:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            gMemCardDialog_RetryCounter = 3;
            break;
        }
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) == 0) {
            break;
        }
        MemCardDialog_SetMessage(0xB8, 0x18);
        break;
    case 3:
        if (MemCardGetDirentry(0, "*",
                               gMemCardDialog_DirectoryBuffer, &files, 0,
                               MEM_CARD_BLOCK_COUNT) != 0) {
            gMemCardDialog_OperationState = 0xD;
            break;
        }
        if (MemCard_FindEntry(gMemCardDialog_FileNameBuffer, gMemCardDialog_DirectoryBuffer, files) >= 0) {
            gMemCardDialog_OperationState = 7;
            break;
        }
        if ((gMemCard_wDialogFlags & 0x100) == 0 && gSaveData_AllowIdentityBypass == 0) {
            gMemCardDialog_OperationState = 0xE;
            break;
        }
        message = MemCard_CalcFreeBlocks(gMemCardDialog_DirectoryBuffer, files);
        needed = gMemCardDialog_BlockCount;
        if (message >= needed) {
            gMemCardDialog_OperationState = 6;
        } else {
            gText_StagedValues[0].blocks.used = MEM_CARD_BLOCK_COUNT - message;
            gText_StagedValues[0].blocks.needed = needed;
            MemCardDialog_SetMessage(0xDB, 0x18);
            break;
        }
        if (0) {
        case 4:
            if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
                gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
                MemCardDialog_SetMessage(0xDE, 0x10);
                break;
            }
            if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) == 0) {
                gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
                MemCardDialog_SetMessage(0xDF, 0x20);
                break;
            }
            if (gDialog_bChoice == 0) {
                gMemCardDialog_OperationState = 0xC;
                break;
            }
            gMemCardDialog_OperationState = 5;
            MemCardDialog_SetMessage(0xBE, 0);
            break;
        case 5:
            if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
                gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
                do {
                } while (MemCardAccept(0) == 0);
                gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
                break;
            }
            if (gMemCardDialog_SyncCommand != 2) {
                break;
            }
            switch (gMemCardDialog_SyncResult) {
            case McErrNone:
                MemCardDialog_SetMessage(0xC3, 0x18);
                break;
            case McErrNewCard:
                MemCardDialog_SetMessage(0xC3, 0x18);
                break;
            case McErrCardInvalid:
                gMemCardDialog_OperationState = 0xD;
                break;
            case McErrNotFormat:
                if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) == 0) {
                    gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
                    if (MemCardFormat(0) != 0) {
                        MemCardDialog_SetMessage(0xDD, 0x18);
                        break;
                    }
                    MemCardDialog_SetMessage(0xBF, 0x10);
                    break;
                }
                gMemCardDialog_OperationState = 1;
                break;
            case McErrCardNotExist:
                gMemCardDialog_OperationState = 9;
                break;
            }
            break;
        }
    case 6:
        if (MemCardCreateFile(0, gMemCardDialog_FileNameBuffer, gMemCardDialog_BlockCount) != 0) {
            gMemCardDialog_OperationState = 0xB;
            break;
        }
        if ((gMemCard_wDialogFlags & 0x100) == 0) {
            gMemCardDialog_TransferOffset = 0;
            gMemCard_pPrimaryTransferCursor -= SAVE_DATA_HEADER_SIZE;
            gMemCardDialog_TransferSize += SAVE_DATA_HEADER_SIZE;
        }
        gMemCardDialog_OperationState = 8;
        if (0) {
        case 7:
            if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
                gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
                gMemCardDialog_RetryCounter = 0;
                MemCardReadFile(0, gMemCardDialog_FileNameBuffer,
                                gLibrary_aCardArtRecord.words,
                                gMemCardDialog_TransferOffset, 0x480);
                gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
                break;
            }
            if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) == 0) {
                mode = gMemCardDialog_SyncResult;
                gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
                if (mode != McErrNone) {
                    gMemCardDialog_OperationState = 0xD;
                    if (mode == McErrCardNotExist) {
                        gMemCardDialog_OperationState = 9;
                    }
                } else if (gSaveData_AllowIdentityBypass == 0
                           && SaveData_MatchesDuelistAndCurrentSequence(
                                  (SaveDataState *)gMemCard_pPrimaryTransferCursor,
                                  &gLibrary_aCardArtRecord.save_state) == 0) {
                    if (gMemCardDialog_RetryCounter == 0) {
                        gMemCardDialog_RetryCounter++;
                        gMemCardDialog_OperationState &= ~MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
                        MemCardReadFile(0, gMemCardDialog_FileNameBuffer,
                                        gLibrary_aCardArtRecord.words,
                                        gMemCardDialog_TransferOffset + SAVE_DATA_STATE_SIZE, 0x480);
                        gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
                        break;
                    }
                    gMemCardDialog_OperationState = 0xE;
                } else {
                    MemCardDialog_SetMessage(0xCF, 0x20);
                }
                break;
            }
            if (gDialog_bChoice == 0) {
                gMemCardDialog_OperationState = 8;
            } else {
                gMemCardDialog_OperationState = 0xC;
                break;
            }
        }
    case 8:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            MemCardDialog_SetMessage(0xD6, 0);
            MemCardWriteFile(0, gMemCardDialog_FileNameBuffer,
                             (unsigned long *)gMemCard_pPrimaryTransferCursor,
                             gMemCardDialog_TransferOffset,
                             gMemCardDialog_TransferSize);
            gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
            break;
        }
        result = gMemCardDialog_SyncResult;
        if (result != McErrNone) {
            gMemCardDialog_OperationState = 0xB;
            if (result == McErrCardNotExist) {
                gMemCardDialog_OperationState = 9;
            }
            break;
        }
        gMemCardDialog_OperationState = 0xA;
        break;
    case 9:
        MemCardDialog_SetMessage(0xD2, 0x18);
        break;
    case 10:
        gMemCardDialog_Outcome = 1;
        message = 0xCC;
        if ((gMemCard_wDialogFlags & 0x100) == 0) {
            message = 0xD1;
            gSaveData_AllowIdentityBypass = 0;
            gSaveDataSequence = (s32)((u32)gSaveDataSequence + 1);
        }
        MemCardDialog_SetMessage(message, 0x18);
        break;
    case 11:
        MemCardDialog_SetMessage(0xD9, 0x18);
        break;
    case 12:
        MemCardDialog_SetMessage(0xCD, 0x18);
        gMemCardDialog_Outcome = 3;
        break;
    case 13:
        MemCardDialog_SetMessage(0xDA, 0x18);
        break;
    case 14:
        MemCardDialog_SetMessage(0xCE, 0x18);
        break;
    }
}

// cc: unknown
void MemCardDialog_UpdateTradeSave(void)
{
    long files;
    u8 *record;
    s32 state;

    if ((gDialog_bCallbackState & DUEL_EFFECT_STATE_FLAG_INITIALIZED) == 0) {
        gDialog_bCallbackState |= DUEL_EFFECT_STATE_FLAG_INITIALIZED;
        MemCardDialog_SetMessage(MEM_CARD_DIALOG_TRADE_SAVE_INITIAL_MESSAGE, 0);
        gMemCardDialog_OperationState = 0;
    }
    switch (gMemCardDialog_OperationState & MEM_CARD_DIALOG_STEP_MASK) {
    case 0:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            gMemCardDialog_CardNumberArg[0] = (gMemCardDialog_Port >> 4) + 1;
            do {
            } while (MemCardAccept(gMemCardDialog_Port) == 0);
            gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
            break;
        }
        switch (gMemCardDialog_SyncResult) {
        case McErrCardNotExist:
            MemCardDialog_SetMessage(0xC1, 0x18);
            break;
        case McErrNone:
        case McErrNewCard:
            gMemCardDialog_OperationState = 1;
            gMemCardDialog_Port ^= 0x10;
            if (gMemCardDialog_Port != 0) {
                gMemCardDialog_OperationState = 0;
            }
            break;
        case McErrCardInvalid:
            MemCardDialog_SetMessage(0xDA, 0x18);
            break;
        case McErrNotFormat:
            MemCardDialog_SetMessage(0xC3, 0x18);
            break;
        }
        break;
    case 1:
        gMemCardDialog_CardNumberArg[0] = (gMemCardDialog_Port >> 4) + 1;
        if (MemCardGetDirentry(gMemCardDialog_Port, gMemCardDialog_FileNameBuffer,
                               gMemCardDialog_DirectoryBuffer, &files, 0,
                               MEM_CARD_BLOCK_COUNT) != 0) {
            MemCardDialog_SetMessage(0xDA, 0x18);
            break;
        }
        if (files == 0) {
            MemCardDialog_SetMessage(0xC3, 0x18);
            break;
        }
        gMemCardDialog_Port ^= 0x10;
        if (gMemCardDialog_Port != 0) {
            gMemCardDialog_OperationState = 1;
            break;
        }
        gMemCardDialog_OperationState = 2;
        /* fallthrough */
    case 2:
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_READY;
            gMemCardDialog_RetryCounter = 0;
            gMemCardDialog_CardNumberArg[0] = (gMemCardDialog_Port >> 4) + 1;
            MemCardReadFile(gMemCardDialog_Port, gMemCardDialog_FileNameBuffer,
                            gLibrary_aCardArtRecord.words,
                            gMemCardDialog_TransferOffset, 0x480);
            gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
            break;
        }
        if ((gMemCardDialog_OperationState & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) == 0) {
            gMemCardDialog_OperationState |= MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
            if (gMemCardDialog_SyncResult != McErrNone) {
                MemCardDialog_SetMessage(0xDA, 0x18);
                break;
            }
        }
        record = gMemCard_pPrimaryTransferCursor;
        if (gMemCardDialog_Port != 0) {
            record = gMemCard_pSecondaryTransferCursor;
        }
        if (SaveData_HasSameDuelistCode(
                (SaveDataState *)record,
                &gLibrary_aCardArtRecord.save_state) == 0) {
            if (gMemCardDialog_RetryCounter != 0) {
                MemCardDialog_SetMessage(0xC3, 0x18);
                break;
            }
            gMemCardDialog_RetryCounter++;
            gMemCardDialog_OperationState &= ~MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
            MemCardReadFile(gMemCardDialog_Port, gMemCardDialog_FileNameBuffer,
                            gLibrary_aCardArtRecord.words,
                            gMemCardDialog_TransferOffset + SAVE_DATA_STATE_SIZE, 0x480);
            gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
            break;
        }
        gMemCardDialog_Port ^= 0x10;
        if (gMemCardDialog_Port != 0) {
            gMemCardDialog_OperationState = 2;
            break;
        }
        gMemCardDialog_OperationState = 3;
        /* fallthrough */
    case 3:
        state = gMemCardDialog_OperationState;
        if ((state & MEM_CARD_DIALOG_FLAG_RESULT_READY) == 0) {
            gMemCardDialog_OperationState = state | MEM_CARD_DIALOG_FLAG_RESULT_READY
                          | MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
            MemCardDialog_SetMessage(0xC4, 0);
        }
        state = gMemCardDialog_OperationState;
        /* A pending write (CREATED set) is issued at once; otherwise the
           previous write is checked and the next chunk issued in the same
           frame. Entering the loop at either half keeps retail's block order,
           the write first and the check after it, jumping back. */
        switch (state & MEM_CARD_DIALOG_FLAG_RESULT_CREATED) {
            for (;;) {
            default:
                gMemCardDialog_OperationState &= ~MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
                if (gMemCardDialog_Port != 0) {
                    MemCardWriteFile(gMemCardDialog_Port, gMemCardDialog_FileNameBuffer,
                                     (unsigned long *)gMemCard_pSecondaryTransferCursor,
                                     gMemCardDialog_TransferOffset, 0x80);
                } else {
                    MemCardWriteFile(gMemCardDialog_Port, gMemCardDialog_FileNameBuffer,
                                     (unsigned long *)gMemCard_pPrimaryTransferCursor,
                                     gMemCardDialog_TransferOffset, 0x80);
                }
                gMemCard_wDialogFlags |= MEM_CARD_DIALOG_FLAG_IO_PENDING;
                break;
            case 0:
                if (gMemCardDialog_SyncResult != McErrNone) {
                    /* Keeps loop.c from moving this exit block out of the
                       loop, so it stays a branch into the shared tail. */
                    do {
                    } while (0);
                    MemCardDialog_SetMessage(0xC5, 0x18);
                    break;
                }
                state |= MEM_CARD_DIALOG_FLAG_RESULT_CREATED;
                gMemCardDialog_OperationState = state;
                gMemCardDialog_Port ^= 0x10;
                if (gMemCardDialog_Port == 0) {
                    gMemCard_pPrimaryTransferCursor += 0x80;
                    gMemCard_pSecondaryTransferCursor += 0x80;
                    gMemCardDialog_TransferOffset += 0x80;
                    gMemCardDialog_TransferSize -= 0x80;
                    if (gMemCardDialog_TransferSize == 0) {
                        gMemCardDialog_Outcome = 1;
                        MemCardDialog_SetMessage(0xC6, 0x18);
                        break;
                    }
                }
            }
        }
        break;
    }
}

// cc: unknown
void MemCardWork_InitializeOperation(u8 value)
{
    gMemCardWork_Area.root.blocks = 1;
    gMemCardWork_OperationState = 0;
    gDialog_bCallbackState = 0;
    gMemCardWork_wFlags = 0x8000;
    gMemCardWork_bSlotIndex = 0;
    gMemCardWork_OperationMode = value;
}

// cc: unknown
void MemCardWork_UpdateOperation(void)
{
    MemCardWorkRoot *root = &gMemCardWork_Area.root;
    MemCardWorkSlot *slot = &gMemCardWork_Area.slots[gMemCardWork_bSlotIndex];
    s32 zero = 0;
    s32 status;
    s32 index;
    s32 offset;
    s32 remaining;
    u8 *cursor;
    s32 message;
    s32 checksum;
    char *name;

    if (gMemCardWork_wFlags & 0x2000) {
        index = zero;
        if (index < gMemCard_nDirEntries) {
            do {
#ifndef VERSION_EUROPE
                FntPrint("%s\n", &gMemCard_pDirEntries[index]);
#endif
                index++;
            } while (index < gMemCard_nDirEntries);
        }
#ifndef VERSION_EUROPE
        FntPrint(MEM_CARD_FREE_BLOCK_FORMAT, slot->free_blocks);
#endif
    }
    status = -1;
    if (gMemCardWork_wFlags & 0x4000)
        status = MemCard_ProcessRequest(1, &gMemCardWork_nCompletedRequest, &gMemCardWork_nRequestResult);
    if ((gMemCardWork_wFlags & 0x1000) && status != 0 && status == 1) {
        switch (gMemCardWork_nCompletedRequest) {
        case 2:
            gMemCardWork_wFlags |= 0x2000;
            switch (gMemCardWork_nRequestResult) {
            case 3:
                gMemCardWork_wFlags |= 0x800;
            case 0:
                slot->free_blocks = (u8)gMemCard_nFreeBlocks;
                gMemCardWork_bOperationResult = 0;
                break;
            case 4:
                gMemCardWork_wFlags |= 2;
                gMemCardWork_bOperationResult = 1;
                break;
            case 1:
            default:
                gMemCardWork_bOperationResult = 2;
                break;
            }
            break;
        case 3:
            if (gMemCardWork_nRequestResult == 0) {
                index = root->chunk;
                remaining = (u16)root->remaining - index;
                root->remaining = remaining;
                if ((s32)((u32)remaining << 16) > 0) {
                    slot->cursor += index;
                    root->offset += index;
                    if (root->remaining < root->chunk)
                        root->chunk = (u16)root->remaining;
                } else {
                    gMemCardWork_bOperationResult = 0;
                }
            } else {
                gMemCardWork_bOperationResult = 1;
            }
            break;
        case 4:
            if (gMemCardWork_nRequestResult == 0) {
                index = root->chunk;
                remaining = (u16)root->remaining - index;
                root->remaining = remaining;
                if ((s32)((u32)remaining << 16) > 0) {
                    slot->cursor += index;
                    root->offset += index;
                    if (root->remaining < root->chunk)
                        root->chunk = (u16)root->remaining;
                } else {
                    gMemCardWork_bOperationResult = 0;
                }
            } else {
                gMemCardWork_bOperationResult = 1;
            }
            break;
        case 8:
        case 11:
        case 12:
            gMemCardWork_bOperationResult = 1;
            if (gMemCardWork_nRequestResult)
                break;
            gMemCardWork_bOperationResult = 0;
            break;
        }
    }
    if (gDialog_bCallbackState & DIALOG_TRANSITION_STEP_MASK) {
        status = 1;
        gDialog_apfnTransitionSteps[gDialog_bCallbackState & DIALOG_TRANSITION_STEP_MASK](root, slot);
    }
    if (status >= 0)
        return;
    if (gMemCardWork_wFlags & 0x400) {
        DuelEffectChannel *text = &gText_aChannels[root->text_index];
        TextBox_UpdateChannels();
        if ((text->status.word & MEM_CARD_MESSAGE_COMPLETION_MASK) == 0x2000)
            gMemCardWork_wFlags &= ~0x400;
        return;
    }
    switch (gMemCardWork_OperationState & MEM_CARD_WORK_STEP_MASK) {
    case 0:
        if (!(gMemCardWork_OperationState & MEM_CARD_WORK_STEP_STARTED)) {
            gMemCardWork_OperationState |= MEM_CARD_WORK_STEP_STARTED;
            gDialog_bCallbackState = 1;
            break;
        }
        if (gDialog_bChoice) {
            gDialog_bCallbackState = 2;
            break;
        }
        MemCard_Init(1);
        MemCard_InitIOEvents();
        gMemCardWork_OperationState = 1;
        gMemCardWork_wFlags |= 0x4000;
    case 1:
        if (!(gMemCardWork_OperationState & MEM_CARD_WORK_STEP_STARTED)) {
            gMemCardWork_OperationState |= MEM_CARD_WORK_STEP_STARTED;
            gMemCardWork_wFlags |= 0x1000;
            MemCard_ReqLoadDirectory(zero);
            break;
        }
        gMemCardWork_OperationState = 4;
    case 4:
        if (!(gMemCardWork_wFlags & 0x2000))
            break;
        gMemCardWork_wFlags &= ~0x1000;
        if (gMemCardWork_bOperationResult == 2) {
            message = 0xD2;
            DuelEffect_CreateChannel(message, 1);
            gMemCardWork_wFlags |= 0x400;
            break;
        }
        if (!(gMemCardWork_OperationMode & 1))
            gMemCardWork_OperationState = 5;
        else
            gMemCardWork_OperationState = 7;
        break;
    case 5:
        if (!(gMemCardWork_OperationState & MEM_CARD_WORK_STEP_STARTED)) {
            gMemCardWork_OperationState |= MEM_CARD_WORK_STEP_STARTED;
            index = MemCard_FindLoadedEntry(MEM_CARD_SAVE_FILE_NAME);
            if (index < 0 || (gMemCardWork_wFlags & 2)) {
                message = 0xD3;
                DuelEffect_CreateChannel(message, 1);
                gMemCardWork_wFlags |= 0x400;
                break;
            }
            MemCard_ReqReadSector(zero, MEM_CARD_WORK_FRAME_ADDRESS,
                gMemCard_pDirEntries[index].head / 64);
            break;
        }
        if (gMemCardWork_bOperationResult) {
            message = 0xD8;
            DuelEffect_CreateChannel(message, 1);
            gMemCardWork_wFlags |= 0x400;
            break;
        }
        gMemCardWork_OperationState = 6;
    case 6:
        if (!(gMemCardWork_OperationState & MEM_CARD_WORK_STEP_STARTED)) {
            gMemCardWork_OperationState |= MEM_CARD_WORK_STEP_STARTED;
            name = MEM_CARD_SAVE_FILE_NAME;
            index = MemCard_FindLoadedEntry(name);
            message = 0xD3;
            if (index < 0 || (gMemCardWork_wFlags & 2)) {
                DuelEffect_CreateChannel(message, 1);
                gMemCardWork_wFlags |= 0x400;
                break;
            }
            DuelEffect_CreateChannel(0x80D5, 0);
            slot->entry_index = index;
            gMemCardWork_wFlags |= 0x1000;
            MemCard_ReqReadFile(
                zero,
                name,
                MEM_CARD_WORK_READ_ADDRESS,
                SAVE_DATA_HEADER_SIZE,
                MEM_CARD_BLOCK_SIZE - SAVE_DATA_HEADER_SIZE
            );
            break;
        }
        message = 0xD7;
        if (gMemCardWork_bOperationResult == 1)
            message = 0xD8;
        DuelEffect_CreateChannel(message, 1);
        gMemCardWork_wFlags |= 0x400;
        break;
    case 7: {
        s32 wait;
        s32 result;
        char *file;
        if (!(gMemCardWork_OperationState & MEM_CARD_WORK_STEP_STARTED)) {
            gMemCardWork_OperationState |= MEM_CARD_WORK_STEP_STARTED;
            if (gMemCardWork_wFlags & 2) {
                gMemCardWork_OperationState = 9;
                break;
            }
            file = MEM_CARD_SAVE_FILE_NAME;
            if (MemCard_FindLoadedEntry(file) < 0) {
                gMemCardWork_OperationState = 10;
                break;
            }
            DuelEffect_CreateChannel(0x80D6, 0);
            Util_CopyWords(
                MEM_CARD_WORK_WRITE_ADDRESS,
                gSaveData_aHeaderTemplate,
                SAVE_DATA_HEADER_SIZE
            );
            Util_FillMemory(
                MEM_CARD_WORK_WRITE_BODY_ADDRESS,
                0x86,
                FILE_SECTOR_SIZE
            );
            MemCard_ReqWriteFile(
                zero,
                file,
                MEM_CARD_WORK_WRITE_ADDRESS,
                0,
                SAVE_DATA_HEADER_SIZE + FILE_SECTOR_SIZE
            );
            gMemCardWork_wFlags |= 0x1000;
            break;
        }
        result = gMemCardWork_bOperationResult;
        if (result == 1) {
            message = 0xD9;
            wait = result;
        } else {
            message = 0xD7;
            wait = 1;
            gMemCardWork_OperationState = 8;
        }
        DuelEffect_CreateChannel(message, wait);
        remaining = gMemCardWork_wFlags | 0x400;
        gMemCardWork_wFlags = remaining;
        remaining = 8;
        gMemCardWork_OperationState = remaining;
    }
    case 8:
        if (!(gMemCardWork_OperationState & MEM_CARD_WORK_STEP_STARTED)) {
            s32 i;
            s32 sector;
            gMemCardWork_OperationState |= MEM_CARD_WORK_STEP_STARTED;
            index = MemCard_FindLoadedEntry(MEM_CARD_SAVE_FILE_NAME);
            checksum = 0;
            i = 0;
            D_8021007E = 1;
            D_8021007D = 255;
            D_8021007C = 255;
            D_8021007B = 255;
            D_8021007A = 255;
            do {
                checksum ^= MEM_CARD_WORK_FRAME_ADDRESS[i];
                i++;
            } while (i < 0x7F);
            sector = gMemCard_pDirEntries[index].head;
            gMemCardWork_bFrameChecksum = checksum;
            if (sector < 0)
                sector += 63;
            MemCard_ReqWriteSector(zero, MEM_CARD_WORK_FRAME_ADDRESS, sector >> 6);
            break;
        }
        if (!gMemCardWork_bOperationResult)
            break;
        message = 0xD9;
        DuelEffect_CreateChannel(message, 1);
        gMemCardWork_wFlags |= 0x400;
        break;
    case 9:
    case 10:
        if (!(gMemCardWork_OperationState & MEM_CARD_WORK_STEP_STARTED)) {
            gMemCardWork_OperationState |= MEM_CARD_WORK_STEP_STARTED;
            if (slot->free_blocks >= root->blocks)
                MemCard_ReqCreateFile(zero, MEM_CARD_SAVE_FILE_NAME, root->blocks);
            break;
        }
#ifndef VERSION_EUROPE
        if (!gMemCardWork_bOperationResult)
            printf(MEM_CARD_MAKE_FILE_TRACE);
        printf(MEM_CARD_FAIL_FILE_TRACE);
#endif
        break;
    }
}

// cc: unknown
s32 MemCard_BeginRequest(s32 chan, s32 request)
{
    if (gMemCard_bRequest >= 0)
        return 0;
    gMemCard_bRetries = 10;
    gMemCard_bChannel = chan;
    gMemCard_bRequest = request;
    gMemCard_bRequestStep = 0;
    gMemCard_bLoadStep = 0;
    gMemCard_nIOResult = -1;
    return 1;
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

// cc: unknown
s32 MemCard_CalcFreeBlocks(struct DIRENTRY *entry, s32 count)
{
    s32 i;
    s32 total = 0;

    for (i = 0; i < count; i++, entry++) {
        s32 value = entry->size;

        total += value / MEM_CARD_BLOCK_SIZE;
        if (value % MEM_CARD_BLOCK_SIZE) {
            total++;
        }
    }
    return MEM_CARD_BLOCK_COUNT - total;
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

// cc: unknown
void MemCard_ClearCard(int chan)
{
    int count = 10;

    do {
        MemCard_ClearIOEvents(gMemCard_aHwIOEventHandles);
        _card_clear(chan);
        while (gMemCard_nIOResult < 0) {
        }
        if (gMemCard_nIOResult != 1)
            break;
        count--;
    } while (count > 0);
}

// cc: unknown
void MemCard_ClearIOEvents(long *handles)
{
    TestEvent(handles[0]);
    TestEvent(handles[1]);
    TestEvent(handles[2]);
    TestEvent(handles[3]);
    gMemCard_nIOResult = -1;
}

// cc: unknown
void MemCard_CloseIOEvents(void)
{
    long *item = gMemCard_aIOEventHandles;
    int count;

    EnterCriticalSection();
    count = 8;
    do {
        CloseEvent(*item++);
        count--;
    } while (count != 0);
    ExitCriticalSection();
}

// cc: unknown
s32 MemCard_DoLoadDirectory(void) {
    s32 v0;
    s32 one;
    s32 v1;

    v1 = gMemCard_bLoadStep;
    switch (v1) {
    case 0:
        switch (gMemCard_nIOResult) {
        case 1:
            v0 = gMemCard_bRetries - 1;
            gMemCard_bRetries = (u8)v0;
            if ((s8)v0 == 0) {
                return gMemCard_nIOResult;
            }
            MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
            _card_info(gMemCard_bChannel);
            return -1;

        case 0:
            if (gMemCard_bDirFlags & 0x80) {
                if (gMemCard_bRequest != 8) {
                    return gMemCard_nIOResult;
                }
            }
            gMemCard_nIOResult = 3;
            /* fall through */
        case 3:
            if (gMemCard_bRequest == 1) {
                return gMemCard_nIOResult;
            }
            gMemCard_bRetries = 0xA;
            gMemCard_bLoadStep = (u8)(gMemCard_bLoadStep + 1);
            break;
        case 2:
        default:
            return gMemCard_nIOResult;
        }
        for (;;) {
            MemCard_ClearIOEvents(gMemCard_aHwIOEventHandles);
            _card_clear(gMemCard_bChannel);
            return -1;

    case 1:
            v0 = gMemCard_nIOResult;
            if (v0 == 0) {
                break;
            }
            v1 = gMemCard_nIOResult;
            if (v1 != 2) {
                return gMemCard_nIOResult;
            }
            v0 = gMemCard_bRetries - 1;
            gMemCard_bRetries = (u8)v0;
            if ((s8)v0 <= 0) {
                return gMemCard_nIOResult;
            }
        }
        gMemCard_bRetries = 0xA;
        gMemCard_bLoadStep = 2;
        for (;;) {
            MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
            _card_load(gMemCard_bChannel);
            return -1;

    case 2:
            v0 = gMemCard_nIOResult;
            if (v0 != 2) {
                break;
            }
            v0 = gMemCard_bRetries - 1;
            gMemCard_bRetries = (u8)v0;
            if ((s8)v0 <= 0) {
                break;
            }
        }

        gMemCard_bDirFlags |= 0x80;
        v1 = gMemCard_nIOResult;
        if (v1 == 0) {
            gMemCard_pDirEntries = gMemCard_aDirEntries;
            MemCard_FindFiles(gMemCard_bChannel, "*",
                              gMemCard_aDirEntries,
                              &gMemCard_nDirEntries);
            gMemCard_nFreeBlocks =
                MemCard_CalcFreeBlocks(gMemCard_pDirEntries, gMemCard_nDirEntries);
        }
        if (gMemCard_nIOResult == 3) {
            gMemCard_nIOResult = 4;
        }
        return gMemCard_nIOResult;
    }
    return gMemCard_nIOResult;
}

// cc: unknown
s32 MemCard_FindEntry(char *name, struct DIRENTRY *entry, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++, entry++) {
        if (strcmp(entry->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// cc: unknown
s32 MemCard_FindFiles(s32 chan, const char *pattern, struct DIRENTRY *cursor,
                      s32 *out_count)
{
    char work[32];
    s32 retry;
    s32 count;

    sprintf(work, "bu%02X:%s", chan, pattern);
    retry = MEM_CARD_DIRECTORY_RETRIES;
    while (firstfile(work, cursor) != cursor) {
        retry--;
        if (retry < 0)
            return 0;
    }
    retry = MEM_CARD_DIRECTORY_RETRIES;
    count = 1;
    cursor++;
    do {
        if (nextfile(cursor) != cursor) {
            retry--;
            if (retry < 0)
                break;
        } else {
            retry = MEM_CARD_DIRECTORY_RETRIES;
            cursor++;
            count++;
        }
    } while (count < MEM_CARD_BLOCK_COUNT);
    if (out_count != 0)
        *out_count = count;
    return count;
}

// cc: unknown
s32 MemCard_FindLoadedEntry(char *name)
{
    return MemCard_FindEntry(name, gMemCard_pDirEntries, gMemCard_nDirEntries);
}

// cc: unknown
void MemCard_Init(long val)
{
    InitCARD(val);
    StartCARD();
    ChangeClearPAD(0);
    _bu_init();
}

// cc: unknown
void MemCard_InitIOEvents(void)
{
    register long *items;
    register long (*cb0)(void);
    register long (*cb1)(void);
    register long (*cb2)(void);
    int count;
    {
        register long *base = gMemCard_aIOEventHandles;
        gMemCard_bRequest = -1;
        gMemCard_bDirFlags = 0;
        gMemCard_pDirEntries = 0;
        items = gMemCard_aIOEventHandles;
        EnterCriticalSection();
        cb0 = MemCard_SetIOResultCompleteCB;
        base[0] = OpenEvent(SwCARD, EvSpIOE, EvMdINTR, cb0);
        cb1 = MemCard_SetIOResultTimeoutCB;
        items[1] = OpenEvent(SwCARD, EvSpTIMOUT, EvMdINTR, cb1);
    }
    cb2 = MemCard_SetIOResultErrorCB;
    items[2] = OpenEvent(SwCARD, EvSpERROR, EvMdINTR, cb2);
    {
        register long (*cb3)(void) = MemCard_SetIOResultNewCardCB;
        items[3] = OpenEvent(SwCARD, EvSpNEW, EvMdINTR, cb3);
        items[4] = OpenEvent(HwCARD, EvSpIOE, EvMdINTR, cb0);
        items[5] = OpenEvent(HwCARD, EvSpTIMOUT, EvMdINTR, cb1);
        items[6] = OpenEvent(HwCARD, EvSpERROR, EvMdINTR, cb2);
        items[7] = OpenEvent(HwCARD, EvSpNEW, EvMdINTR, cb3);
    }
    count = 8;
    do {
        EnableEvent(*items++);
        count--;
    } while (count != 0);
    ExitCriticalSection();
}

// cc: unknown
s32 MemCard_ProcessRequest(s32 poll, s32 *out_state, s32 *out_result)
{
    s32 r;
    s32 fd;
    s32 tries;
    s32 mode;
    s32 resume_step;

    if (gMemCard_bRequest < 0)
        return -1;
    if (poll != 0) {
        if ((_card_status(gMemCard_bChannel != 0) & 0xE) != 0)
            return 0;
    } else {
        _card_wait(gMemCard_bChannel != 0);
    }
    switch ((s8)((u8)gMemCard_bRequest - 1)) {
    case 0:
    case 1:
        if (MemCard_DoLoadDirectory() >= 0)
            break;
        return 0;
    case 10:
    case 11:
        resume_step = 1;
        switch (gMemCard_bRequestStep) {
        case 0:
            {
                s32 directory_result = MemCard_DoLoadDirectory();
                if (directory_result < 0)
                    return 0;
                if (directory_result != 0) {
                    gMemCard_nIOResult = 2;
                    break;
                }
            }
            gMemCard_bRetries = 0xA;
            gMemCard_bRequestStep = gMemCard_bRequestStep + 1;
        case 1:
            MemCard_ClearIOEvents(gMemCard_aHwIOEventHandles);
            _new_card();
            if (gMemCard_bRequest == 0xB) {
                _card_read(gMemCard_bChannel, gMemCard_wRequestOffset,
                           gMemCard_pRequestBuf);
            } else {
                _card_write(gMemCard_bChannel, gMemCard_wRequestOffset,
                            gMemCard_pRequestBuf);
            }
            gMemCard_bRequestStep = gMemCard_bRequestStep + 1;
            return 0;
        case 2:
            if (gMemCard_nIOResult == 0)
                break;
            gMemCard_bTransferRetriesRemaining = gMemCard_bTransferRetriesRemaining - 1;
            if ((s8)gMemCard_bTransferRetriesRemaining < 0)
                break;
            gMemCard_bRequestStep = resume_step;
            return 0;
        }
        break;
    case 2:
    case 3:
        resume_step = 1;
        switch (gMemCard_bRequestStep) {
        case 0:
            {
                s32 directory_result = MemCard_DoLoadDirectory();
                if (directory_result < 0)
                    return 0;
                if (directory_result != 0) {
                    gMemCard_nIOResult = 2;
                    *out_result = gMemCard_nIOResult;
                    *out_state = gMemCard_bRequest;
                    gMemCard_bRequest = -1;
                    return 1;
                }
            }
            gMemCard_bTransferRetriesRemaining = 0x14;
            gMemCard_bRequestStep = gMemCard_bRequestStep + 1;
        case 1:
            gMemCard_bRetries = gMemCard_bRetries - 1;
            if ((s8)gMemCard_bRetries < 0) {
                gMemCard_nIOResult = 2;
                *out_result = gMemCard_nIOResult;
                *out_state = gMemCard_bRequest;
                gMemCard_bRequest = -1;
                return 1;
            }
            mode = 0x8001;
            if (gMemCard_bRequest == 4)
                mode = 0x8002;
            for (tries = 0xA;;) {
                fd = open(gMemCard_szRequestPath, mode);
                tries--;
                if (fd != -1)
                    break;
                if (tries < 0)
                    return 0;
            }
            for (tries = 0xA;;) {
                r = lseek(fd, gMemCard_wRequestOffset, 0);
                if (r != -1)
                    break;
                if (--tries < 0) {
                    close(fd);
                    return 0;
                }
            }
            MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
            for (tries = 0xA;;) {
                s32 transfer_result;

                if (gMemCard_bRequest == 4) {
                    transfer_result = write(fd, gMemCard_pRequestBuf,
                                            gMemCard_wRequestSize);
                } else {
                    transfer_result = read(fd, gMemCard_pRequestBuf,
                                           gMemCard_wRequestSize);
                }
                if (transfer_result == 0)
                    break;
                if (--tries < 0) {
                    close(fd);
                    return 0;
                }
            }
            gMemCard_bRetries = 0x14;
            gMemCard_bRequestStep = gMemCard_bRequestStep + 1;
            close(fd);
            return 0;
        case 2:
            if (gMemCard_nIOResult == 0)
                break;
            gMemCard_bTransferRetriesRemaining = gMemCard_bTransferRetriesRemaining - 1;
            if ((s8)gMemCard_bTransferRetriesRemaining < 0)
                break;
            gMemCard_bRequestStep = resume_step;
            return 0;
        }
        break;
    case 7:
        switch (gMemCard_bRequestStep) {
        default:
            *out_result = gMemCard_nIOResult;
            *out_state = gMemCard_bRequest;
            gMemCard_bRequest = -1;
            return 1;
        case 0:
            {
                s32 directory_result = MemCard_DoLoadDirectory();
                if (directory_result < 0)
                    return 0;
                if (directory_result != 0) {
                    gMemCard_nIOResult = 2;
                    break;
                }
            }
            if (gMemCard_nFreeBlocks + gMemCard_wRequestSize >= 0x10) {
                gMemCard_nIOResult = 7;
                *out_result = gMemCard_nIOResult;
                *out_state = gMemCard_bRequest;
                gMemCard_bRequest = -1;
                return 1;
            }
            if (MemCard_FindFiles(gMemCard_bChannel, gMemCard_szRequestPath,
                                  gMemCard_pDirEntries, 0) != 0) {
                gMemCard_nIOResult = 6;
                break;
            }
            gMemCard_bRetries = 0xA;
            gMemCard_bRequestStep = gMemCard_bRequestStep + 1;
        case 1:
            /* Ten retries after the first BIOS open attempt. */
            for (tries = 0xA;;) {
                fd = open(gMemCard_szRequestPath,
                          (gMemCard_wRequestSize << 16) | 0x200);
                if (fd != -1) {
                    close(fd);
                    gMemCard_nIOResult = 0;
                    break;
                }
                if (--tries < 0) {
                    gMemCard_bRetries = gMemCard_bRetries - 1;
                    if ((s8)gMemCard_bRetries > 0)
                        return 0;
                    gMemCard_nIOResult = 2;
                    break;
                }
            }
        }
    }
    *out_result = gMemCard_nIOResult;
    *out_state = gMemCard_bRequest;
    gMemCard_bRequest = -1;
    return 1;
}

// cc: unknown
int MemCard_ReqCardInfo(int chan)
{
    int result;
    if (MemCard_BeginRequest(chan, 1)) {
        MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
        _card_info(chan);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// cc: unknown
int MemCard_ReqCreateFile(int chan, char *name, int blocks)
{
    int result;

    if (MemCard_BeginRequest(chan, 8)) {
        sprintf(gMemCard_szRequestPath, "bu%02X:%s", chan, name);
        gMemCard_wRequestSize = blocks;
        MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
        _card_info(chan);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// cc: unknown
int MemCard_ReqLoadDirectory(int chan)
{
    if (!MemCard_BeginRequest(chan, 2)) {
        return 0;
    }
    MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
    _card_info(chan);
    while (gMemCard_nIOResult < 0) {
    }
    MemCard_ClearIOEvents(gMemCard_aHwIOEventHandles);
    _card_clear(gMemCard_bChannel);
    while (gMemCard_nIOResult < 0) {
    }
    MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
    _card_load(chan);
    while (gMemCard_nIOResult < 0) {
    }
    return 1;
}

// cc: unknown
int MemCard_ReqReadFile(int chan, char *name, u8 *buf, int offset, int size)
{
    int result;

    if (MemCard_BeginRequest(chan, 3)) {
        sprintf(gMemCard_szRequestPath, "bu%02X:%s", chan, name);
        gMemCard_wRequestOffset = offset;
        gMemCard_pRequestBuf = buf;
        gMemCard_wRequestSize = size;
        MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
        _card_info(chan);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// cc: unknown
int MemCard_ReqReadSector(int chan, u8 *buf, int sector)
{
    int result;

    if (MemCard_BeginRequest(chan, 11)) {
        gMemCard_wRequestOffset = sector;
        gMemCard_pRequestBuf = buf;
        MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
        _card_info(chan);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// cc: unknown
int MemCard_ReqWriteFile(int chan, char *name, u8 *buf, int offset, int size)
{
    int result;

    if (MemCard_BeginRequest(chan, 4)) {
        sprintf(gMemCard_szRequestPath, "bu%02X:%s", chan, name);
        gMemCard_wRequestOffset = offset;
        gMemCard_pRequestBuf = buf;
        gMemCard_wRequestSize = size;
        MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
        _card_info(chan);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// cc: unknown
int MemCard_ReqWriteSector(int chan, u8 *buf, int sector)
{
    int result;

    if (MemCard_BeginRequest(chan, 12)) {
        gMemCard_wRequestOffset = sector;
        gMemCard_pRequestBuf = buf;
        MemCard_ClearIOEvents(gMemCard_aIOEventHandles);
        _card_info(chan);
        result = 1;
    } else {
        result = 0;
    }
    return result;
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

// cc: unknown
long MemCard_SetIOResultCompleteCB(void)
{
    gMemCard_nIOResult = 0;
    return 0;
}

// cc: unknown
long MemCard_SetIOResultErrorCB(void)
{
    gMemCard_nIOResult = 2;
    return 0;
}

// cc: unknown
long MemCard_SetIOResultNewCardCB(void)
{
    gMemCard_nIOResult = 3;
    return 0;
}

// cc: unknown
long MemCard_SetIOResultTimeoutCB(void)
{
    gMemCard_nIOResult = 1;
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

// cc: unknown
s32 MemCard_WaitIOEvent(long *handles, s32 once)
{
    do {
        if (TestEvent(handles[0]) == 1)
            return 0;
        if (TestEvent(handles[1]) == 1)
            return 1;
        if (TestEvent(handles[2]) == 1)
            return 2;
        if (TestEvent(handles[3]) == 1)
            return 3;
    } while (once == 0);
    return -1;
}
