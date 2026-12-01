/* message: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
static __inline__ u32 calculate_x(
    CardMessageDialogBody *context,
    s32 column
    )
{
    u32 x;

    x = (u32)column * 4U;
    x -= (u32)(context->width / 2);
    return x + 0xA2;
}

// cc: ASPSX
void *card_boot_build_message_window_packets(void *buffer, CardMessageDialogBody *layout_arg)
{
    CardMessageDialogBody *layout = layout_arg;
    Bytes4 record_flags;
    s32 group_index;
    u32 row_count;
    u32 height;
    u32 width;
    s32 outer_width;
    u32 outer_height;
    u32 fill_color;
    s32 entry_index;
    u8 record_tag;
    u32 texture_data;
    CardMenuEntry *table_base;
    CardMenuEntry *entry;
    u8 *record;
    u8 *dimensions;
    u8 *flags;

    record = buffer;
    record_flags = *(Bytes4 *)D_800200A0;
    group_index = 0;
    record_tag = 0x48;
    texture_data = 0x104058;
    table_base = card_menu_entry_values;
    entry_index = layout->entry_index;
    entry = table_base + entry_index;
    row_count = entry->line_count;
    width = entry->max_chars * 4;
    height = row_count * 0x11 + row_count - row_count;
    outer_width = width + 10;
    layout->width = width + 8;
    layout->height = height + 8;
    dimensions = record;
    dimensions += height;
    dimensions -= height;
    dimensions += height;
    dimensions -= height;
    do {
        dimensions[10] = (width + 8) >> 1;
        dimensions[11] = (height + 8) >> 1;
        dimensions[1] = record_tag;
        (*(u32 *)(dimensions + (4))) = texture_data;
        dimensions += 12;
        fill_color = 0x90D0E0;
        flags = &record_flags.bytes[group_index];
        group_index++;
        record[0] = *flags;
        record += 12;
        dimensions[10] = outer_width / 2;
        outer_height = height + 10;
        outer_height &= 0xFFFF;
        dimensions[11] = outer_height >> 1;
        dimensions[1] = record_tag;
        (*(u32 *)(dimensions + (4))) = texture_data;
        dimensions += 12;
        record[0] = *flags;
        record += 12;
        *(Bytes24 *)record = *(Bytes24 *)D_80027F48;
        (*(u32 *)(dimensions + (4))) = fill_color;
        (*(u32 *)(dimensions + (12))) = fill_color;
        (*(u32 *)(dimensions + (16))) = fill_color;
        (*(u32 *)(dimensions + (20))) = fill_color;
        dimensions[10] = (width + 8) >> 1;
        dimensions[11] = (height + 8) >> 1;
        record[0] = *flags;
        dimensions += 24;
        record += 24;
        fill_color = 0;
    } while (group_index < 4);
    record[-24] |= 0x80;
    return record;
}

// cc: ASPSX
void *card_boot_build_slot_marker_packet(s32 unused, Struct_8000F300 *packet, s32 slot_index) {
    s32 command = 0xA04010;
    u8 flags = packet->unk0;
    void *next_packet;

    packet->unk1 = 0x28;
    packet->unkA = (s8)(slot_index * 8 + 4);
    packet->unkB = 0x13;
    next_packet = packet + 1;
    packet->unk4 = command;
    flags |= 0x80;
    packet->unk0 = flags;
    return next_packet;
}

// cc: ASPSX
void card_boot_center_message_dialog_display(CardMessageDialogBody *object) {
    CardMessageDialogBody *dialog = object;
    CardMenuDisplayNode *linked_state;

    linked_state = dialog->entries[5];
    linked_state->block->fields.x = 0xA0;
    linked_state->block->fields.y = 0x78;
    linked_state->payload.data = dialog->window_packets;
}

// cc: ASPSX
void card_boot_close_dialog_when_response_clears(CardMessageDialogBody *record) {
    if (*record->result == 0) {
        card_boot_close_message_dialog(0);
    }
}

// cc: ASPSX
s32 card_boot_close_message_dialog(s32 flagLinkedRecord) {
    CardMessageDialogBody *record = &D_80028808;
    if (flagLinkedRecord != 0) {
        record->owner->flags |= 0x2000;
    }
    card_boot_release_five_message_entries(record);
    NODE_HEADER(record)->flags |= NODE_REMOVE;
    object_flag_block.flags |= OBJECT_REMOVE_PENDING;
    return D_80028808.selected_choice;
}

// cc: ASPSX
struct ObjectNodeHeader *card_boot_create_slot_window(struct ObjectNodeHeader *parent_object, s32 object_index)
{
    ObjectNodeHeader *object;
    CardSlotWindow *runtime;

    object = D_80029618 + object_index * 0x3E4;
    runtime = NODE_BODY(object);
    if (find_active_list_node(object) == 0) {
        object = initialize_scene_object_in_buffer(0, object, 0xF9);
        register_node(object, card_boot_render_panel_hierarchy);
    } else {
        func_80024184(object);
        object->flags &= 0x7FFF;
        bzero(runtime, 0x3C4);
    }
    init_card_slot_list_nodes(runtime, 0xA);
    object->sprite = &runtime->frame;
    /* The display frame stores the chain head in an address word. */
    runtime->frame.next = (s32)(unsigned long)card_boot_link_slot_window_entries(
        (struct S_800491F4 **)runtime->pointers);
    card_boot_initialize_slot_window(runtime, parent_object, object_index);
    object->update_callback = card_boot_stop_slot_window_updates;
    return object;
}

// cc: ASPSX
void card_boot_highlight_dialog_text_range(s32 entry_base, s32 start_index, s32 entry_count) {
    s32 entry_index;
    s32 entry_addr;

    set_style_for_tagged_glyph_entries(entry_base, 1);
    entry_addr = entry_base + (start_index * 0xC);
    entry_index = 0;
    if (entry_count > 0) {
        do {
            set_glyph_style_index(entry_addr, 0);
            entry_index += 1;
            entry_addr += 0xC;
        } while (entry_index < entry_count);
    }
}

// cc: ASPSX
void card_boot_initialize_dialog_draw_nodes(CardMessageDialogBody *entity, s32 node_count)
{
    s32 i;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;

    for (i = 0; i < node_count; i++) {
        w0 = display_block_defaults.words[0];
        entity->entries[i] = &entity->nodes[i].display;
        entity->blocks[i].words[0] = w0;
        w1 = display_block_defaults.words[1];
        entity->blocks[i].words[1] = w1;
        w2 = display_block_defaults.words[2];
        entity->blocks[i].words[2] = w2;
        w3 = display_block_defaults.words[3];
        entity->nodes[i].display.block = &entity->blocks[i];
        entity->nodes[i].vector = &entity->vector;
        entity->blocks[i].words[3] = w3;
    }
    entity->vector.unk0 = display_vector_defaults.unk0;
    entity->vector.unk4 = display_vector_defaults.unk4;
    entity->vector.unk8 = display_vector_defaults.unk8;
}

// cc: ASPSX
void card_boot_initialize_message_render_templates(MenuDisplayNode *entity, MenuDisplayBlock *primary_data, DisplayPositionWords *secondary_data) {
    MenuDisplayBlock *primary_template = &display_block_defaults;
    DisplayPositionWords *secondary_template = &display_vector_defaults;
    s32 *secondary_head;

    primary_data->words[0] = primary_template->words[0];
    secondary_head = &secondary_template->unk0;
    primary_data->words[1] = primary_template->words[1];
    primary_data->words[2] = primary_template->words[2];
    primary_data->words[3] = primary_template->words[3];

    secondary_data->unk0 = *secondary_head;
    secondary_data->unk4 = secondary_template->unk4;
    secondary_data->unk8 = secondary_template->unk8;

    entity->block = primary_data;
    entity->vector = secondary_data;
    entity->draw_commands = 0;

    entity->block->fields.x = -0xA0;
    entity->block->fields.y = -0x48;
    entity->block->fields.depth = 0x200;
    entity->block->fields.mode = 4;
}

// cc: ASPSX
void card_boot_initialize_slot_window(CardSlotWindow *window, struct ObjectNodeHeader *owner, s32 slot_index) {
    card_boot_set_slot_index_and_owner(window, owner, slot_index);
    card_boot_initialize_slot_window_frame(&window->frame, &window->frame_block, &window->frame_vector, slot_index);
    card_boot_populate_slot_window_display(window);
}

// cc: ASPSX
void card_boot_layout_empty_slot_window(CardSlotWindow *object) {
    CardMenuDisplayNode *display_entry;
    s32 resource_index;

    display_entry = (CardMenuDisplayNode *)object->pointers[1];
    resource_index = (card_boot_get_remaining_block_summary() >= 3);
    display_entry->payload.data = decode_fullwidth_text(object->title_glyphs, D_800282A4[resource_index], 1);
    display_entry->block->fields.x = 0xF0;
    display_entry->block->fields.y = 0x91;

    display_entry = (CardMenuDisplayNode *)object->pointers[5];
    display_entry->block->fields.x = 0x70;
    display_entry->block->fields.y = 0x10;
    display_entry->payload.data = &D_800791A4;

    display_entry = (CardMenuDisplayNode *)object->pointers[7];
    display_entry->payload.data = object->wide_panel;
    display_entry->block->fields.x = 0xAE;
    display_entry->block->fields.y = 0x18;
}

// cc: ASPSX
S_800491F4 *card_boot_link_message_display_entries(S_800491F4 **input) {
    return build_reverse_indexed_chain(input, card_message_chain_indices, 7);
}

// cc: ASPSX
S_800491F4 *card_boot_link_slot_window_entries(S_800491F4 **value) {
    return build_reverse_indexed_chain(value, card_slot_chain_indices, 0xa);
}

// cc: ASPSX
void card_boot_measure_dialog_choice_word(
    u8 *text, s32 word_index, s32 *offset_out, s32 *length_out, s32 *prior_chars_out
    )
{
    s32 byte_offset;
    s32 word_length;
    s32 word_count;
    s32 space;
    u8 lead_byte;

    byte_offset = 0;
    word_length = byte_offset;
    word_count = word_length;
    *prior_chars_out = 0;
    if (word_index >= 0) {
        space = 0x20;
        do {
            *prior_chars_out += word_length;
            if (*text == space) {
                s32 skip_space = 0x20;
                do {
                    text++;
                    byte_offset++;
                } while (*text == skip_space);
            }
            *offset_out = byte_offset;
            lead_byte = *text;
            word_length = 0;
            if (lead_byte != space) {
                do {
                    s32 scan_space = 0x20;
                    if (lead_byte == 0) {
                        break;
                    }
                    text += 2;
                    lead_byte = *text;
                    word_length++;
                    if (lead_byte == scan_space) {
                        break;
                    }
                } while (1);
            }
            byte_offset += word_length * 2;
            word_count++;
            *length_out = word_length;
        } while (word_count <= word_index);
    }
}

// cc: ASPSX
void card_boot_position_dialog_selection_marker(CardMessageDialogBody *context, s32 column, s32 mode, s32 row, s32 row_value)
{
    CardMessageDialogBody *state = context;
    CardMenuDisplayNode *record;
    void *position;
    u32 x;
    s32 saved_row_value;

    x = calculate_x(state, column);
    position = state->marker_packet;
    record = state->entries[6];
    record->block->fields.x = (s16)x;
    record->block->fields.y =
        (s16)((row * 0x11) - (state->height / 2) + 0x7A);
    saved_row_value = *&row_value;
    card_boot_build_slot_marker_packet((s32)state, position, mode);
    record->payload.word = (s32)(unsigned long)position;
    card_boot_highlight_dialog_text_range(
        state->entries[row]->payload.word,
        saved_row_value,
        mode);
}

// cc: ASPSX
void card_boot_prepare_copy_destination_message(CardSlotMenuState *context)
{
    CardSlotMenuState *record;
    void *header_context;
    s32 table_index;
    s32 status;

    record = context;
    table_index = record->selected_slot;
    header_context = NODE_HEADER(record);

    if (card_save_slot_metadata[table_index].words[0] == 0) {
        status = card_boot_get_remaining_block_summary();
        header_context = 0;
        header_context = NODE_HEADER(record);
        if (status < 3) {
            record->saved_callback = card_boot_resume_menu_after_slot_refresh;
            card_boot_show_no_space_card_notice(header_context);
        } else {
            card_boot_enter_copying_progress(record);
            return;
        }
    } else {
        record->saved_callback = card_boot_resume_menu_after_slot_refresh;
        card_boot_show_overwrite_protected_notice(header_context);
    }

    NODE_HEADER(record)->update_callback = card_boot_poll_status_and_dismiss_dialog;
}

// cc: ASPSX
void card_boot_release_command_panel_text(void *record) {
    s32 *value_ptr;
    s32 entry_index;
    void *entry_cursor;

    entry_index = 0;
    entry_cursor = record;
    do {
        value_ptr = ((S_800239B0_0 *)entry_cursor)->unk_1D8;
        entry_cursor += 4;
        entry_index += 1;
        noop_release_notification(*value_ptr);
    } while (entry_index < 3);
}

// cc: ASPSX
void card_boot_release_five_message_entries(CardMessageDialogBody *record) {
    s32 entry_index;

    entry_index = 0;
    do {
        noop_release_notification(record->entries[entry_index]->payload.word);
        entry_index += 1;
    } while (entry_index < 5);
}

// cc: ASPSX
void card_boot_stop_slot_window_updates(struct CardSlotWindow *window) {
    NODE_HEADER(window)->update_callback = 0;
}

// cc: ASPSX
void card_boot_store_save_icon_clut_and_frames(CardSaveImage *save, s32 record_index)
{
    RECT descriptor;
    u32 *entry;
    s32 entry_index;

    descriptor = D_800200B8;
    save->icon_clut = D_80027E78[record_index];
    entry_index = 0;
    entry = (u32 *)(unsigned long)0x80010080;
    descriptor.y += record_index * 0x10;
    do {
        StoreImage(&descriptor, entry);
        descriptor.x += 4;
        entry += 0x20;
    } while (++entry_index < 3);
    DrawSync(0);
}

// cc: ASPSX
void card_boot_update_message_choice_highlight(CardMessageDialogBody *object) {
    CardMessageDialogBody *dialog = object;
    s32 result_first;
    s32 result_second;
    s32 result_third;
    CardMenuEntry *entry;
    s32 last_index;
    s32 table_index;
    CardMenuEntry *table_base;

    table_base = card_menu_entry_values;
    table_index = dialog->entry_index;
    entry = table_base + table_index;
    last_index = entry->line_count - 1;
    if (entry->choice_count != 0) {
        card_boot_measure_dialog_choice_word(entry->words[last_index], dialog->selected_choice, &result_first, &result_second, &result_third);
        card_boot_position_dialog_selection_marker(object, result_first, result_second, last_index, result_third);
    }
}

// cc: ASPSX
void card_boot_update_save_slot_menu_input(CardSaveMenuBody *menu)
{
    s32 held_buttons;
    s32 pressed_buttons;
    s32 repeat_buttons;
    s32 status;
    s32 repeat_ticks;

    held_buttons = g_game_work.buttons;
    status = 0;
    if (held_buttons != 0) {
        pressed_buttons = (g_game_work.pressed_buttons);
        if (pressed_buttons & 0x20) {
            SD_Call(AUDIO_CANCEL);
            release_card_record_handles(NODE_HEADER(menu));
            init_card_boot_request_object(menu->request, menu->mode);
            return;
        }
        if (pressed_buttons & 0x40) {
            SD_Call(AUDIO_MENU_CONFIRM);
            route_save_slot_validation(menu);
        } else {
            if (held_buttons & 0x5000) {
                if (pressed_buttons & 0x5000) {
                    menu->repeat_ticks = 0;
                    pressed_buttons = (g_game_work.pressed_buttons);
                    if (pressed_buttons & 0x1000) {
                        status = -1;
                    } else if (pressed_buttons & 0x4000) {
                        status = 1;
                    }
                } else {
                    repeat_ticks = menu->repeat_ticks;
                    if (repeat_ticks >= 13) {
                        menu->repeat_ticks = repeat_ticks - 4;
                        repeat_buttons = g_game_work.buttons;
                        if (repeat_buttons & 0x1000) {
                            status = -1;
                        } else if (repeat_buttons & 0x4000) {
                            status = 1;
                        }
                    } else {
                        menu->repeat_ticks = repeat_ticks + 1;
                    }
                }
            }
        }
        if (status != 0) {
            SD_Call(AUDIO_CURSOR_MOVE);
            menu->selection =
                advance_index_with_single_wrap(menu->selection, status, 5);
            card_boot_highlight_selected_load_slot(menu);
        }
    }

    status = card_boot_debounce_card_status_events();
    no_op_card_stub();
    if (status == 0) {
        return;
    }
    if (status == 1) {
        return;
    }

    release_card_record_handles(NODE_HEADER(menu));
    init_card_boot_request_object(menu->request, menu->mode);
}

// cc: ASPSX
void format_save_heading_text(CardSaveHeadingDisplayPrefix *heading) {
    decode_fullwidth_text(heading->heading_text, &D_800282CC[0], 1);
}

// cc: ASPSX
void init_card_choice_nodes(CardChoiceOwner *owner, s32 count)
{
    s32 i;
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;

    for (i = 0; i < count; i++) {
        word0 = display_block_defaults.words[0];
        owner->pointers[i] = &owner->nodes[i];
        owner->blocks[i].words[0] = word0;
        word1 = display_block_defaults.words[1];
        owner->blocks[i].words[1] = word1;
        word2 = display_block_defaults.words[2];
        owner->blocks[i].words[2] = word2;
        word3 = display_block_defaults.words[3];
        owner->nodes[i].block = &owner->blocks[i];
        owner->nodes[i].vector = &owner->vector;
        owner->blocks[i].words[3] = word3;
    }
    owner->vector.unk0 = display_vector_defaults.unk0;
    owner->vector.unk4 = display_vector_defaults.unk4;
    owner->vector.unk8 = display_vector_defaults.unk8;
}

// cc: ASPSX
void init_card_choice_templates(CardDisplayNode *entry, CardDisplayBlock *block, DisplayPositionWords *vector)
{
    CardDisplayBlock *block_template = &display_block_defaults;
    DisplayPositionWords *vector_template = &display_vector_defaults;
    s32 *vector_head;

    block->words[0] = block_template->words[0];
    vector_head = &vector_template->unk0;
    block->words[1] = block_template->words[1];
    block->words[2] = block_template->words[2];
    block->words[3] = block_template->words[3];
    vector->unk0 = *vector_head;
    vector->unk4 = vector_template->unk4;
    vector->unk8 = vector_template->unk8;
    entry->block = block;
    entry->vector = vector;
    entry->draw_commands = 0;
    entry->block->fields.x = -160;
    entry->block->fields.y = -120;
    entry->block->fields.depth = 512;
    entry->block->fields.mode = 4;
}

// cc: ASPSX
void init_card_continue_nodes(CardContinueNodes *owner, s32 count)
{
    s32 i;
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;

    for (i = 0; i < count; i++) {
        word0 = display_block_defaults.words[0];
        owner->pointers[i] = &owner->nodes[i];
        owner->blocks[i].words[0] = word0;
        word1 = display_block_defaults.words[1];
        owner->blocks[i].words[1] = word1;
        word2 = display_block_defaults.words[2];
        owner->blocks[i].words[2] = word2;
        word3 = display_block_defaults.words[3];
        owner->nodes[i].block = &owner->blocks[i];
        owner->nodes[i].vector = &owner->vector;
        owner->blocks[i].words[3] = word3;
    }
    owner->vector.unk0 = display_vector_defaults.unk0;
    owner->vector.unk4 = display_vector_defaults.unk4;
    owner->vector.unk8 = display_vector_defaults.unk8;
}

// cc: ASPSX
void init_card_continue_templates(CardDisplayNode *entry, CardDisplayBlock *block, DisplayPositionWords *vector)
{
    CardDisplayBlock *block_template = &display_block_defaults;
    DisplayPositionWords *vector_template = &display_vector_defaults;
    s32 *vector_head;

    block->words[0] = block_template->words[0];
    vector_head = &vector_template->unk0;
    block->words[1] = block_template->words[1];
    block->words[2] = block_template->words[2];
    block->words[3] = block_template->words[3];
    vector->unk0 = *vector_head;
    vector->unk4 = vector_template->unk4;
    vector->unk8 = vector_template->unk8;
    entry->block = block;
    entry->vector = vector;
    entry->draw_commands = 0;
    entry->block->fields.x = -152;
    entry->block->fields.y = -98;
    entry->block->fields.depth = 512;
    entry->block->fields.mode = 4;
}

// cc: ASPSX
void init_card_file_list_nodes(CardFileListPanel *owner, s32 count)
{
    s32 i;
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;

    for (i = 0; i < count; i++) {
        word0 = display_block_defaults.words[0];
        owner->pointers[i] = &owner->nodes[i];
        owner->blocks[i].words[0] = word0;
        word1 = display_block_defaults.words[1];
        owner->blocks[i].words[1] = word1;
        word2 = display_block_defaults.words[2];
        owner->blocks[i].words[2] = word2;
        word3 = display_block_defaults.words[3];
        owner->nodes[i].block = &owner->blocks[i];
        owner->nodes[i].vector = &owner->vector;
        owner->blocks[i].words[3] = word3;
    }
    owner->vector.unk0 = display_vector_defaults.unk0;
    owner->vector.unk4 = display_vector_defaults.unk4;
    owner->vector.unk8 = display_vector_defaults.unk8;
}

// cc: ASPSX
void init_card_slot_list_nodes(CardSlotWindow *owner, s32 count)
{
    s32 i;
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;

    for (i = 0; i < count; i++) {
        word0 = display_block_defaults.words[0];
        owner->pointers[i] = &owner->nodes[i];
        owner->blocks[i].words[0] = word0;
        word1 = display_block_defaults.words[1];
        owner->blocks[i].words[1] = word1;
        word2 = display_block_defaults.words[2];
        owner->blocks[i].words[2] = word2;
        word3 = display_block_defaults.words[3];
        owner->nodes[i].block = &owner->blocks[i];
        owner->nodes[i].vector = &owner->vector;
        owner->blocks[i].words[3] = word3;
    }
    owner->vector.unk0 = display_vector_defaults.unk0;
    owner->vector.unk4 = display_vector_defaults.unk4;
    owner->vector.unk8 = display_vector_defaults.unk8;
}

// cc: ASPSX
void release_save_heading_text(CardSaveHeadingDisplayPrefix *object) {
    noop_release_notification(object->heading->payload.word);
}
