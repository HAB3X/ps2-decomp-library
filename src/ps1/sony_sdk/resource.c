/* resource: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
void card_boot_begin_selected_slot_load(CardSlotMenuState *menu)
{
    s32 enabled;
    ObjectNodeHeader *parent;

    parent = NODE_HEADER(menu);
    if (card_save_slot_metadata[menu->selected_slot].words[0] != 0) {
        enabled = 1;
        menu->countdown = enabled;
        card_boot_show_loading_progress(parent, &menu->progress_dialog_active);
        menu->progress_dialog_active = enabled;
        NODE_HEADER(menu)->update_callback = card_boot_wait_before_loading_slot;
    } else {
        menu->saved_callback = card_boot_handle_slot_selection_input;
        card_boot_show_no_saved_game_notice(parent);
        NODE_HEADER(menu)->update_callback = card_boot_poll_status_and_dismiss_dialog;
    }
}

// cc: ASPSX
void card_boot_finish_slot_load_and_change_scene(CardSlotMenuState *object) {
    /* The resident block base is held in one local across the two calls below. */
    GameState *gs = GAME_STATE;
    s16 object_mode;
    s32 global_mode;
    u16 state_flags;

    card_boot_close_events_and_resume_timer();
    object_mode = 1;
    if (object->selected_command == 0) {
        object_mode = 3;
    }
    state_flags = runtime_dispatch_state.flags16;
    gs->log.head.flags = object_mode;
    runtime_dispatch_state.flags16 = state_flags | 2;
    card_boot_destroy_slot_selection_menu(NODE_HEADER(object));
    swap_saved_state_block();
    global_mode = 6;
    if (gs->dungeon_save_marker != 0) {
        global_mode = 5;
    }
    request_scene_dispatch_state(global_mode);
}

// cc: ASPSX
void card_boot_highlight_selected_load_slot(CardSaveMenuBody *state) {
    CardSaveMenuBody *menu = state;
    s32 entry_index;

    for (entry_index = 0; entry_index < 5; entry_index++) {
        if (entry_index == menu->selection) {
            card_boot_set_slot_selection_marker(menu->slots[entry_index], 1);
        } else {
            card_boot_clear_slot_selection_marker(menu->slots[entry_index]);
        }
    }
    card_boot_set_slot_details_selection(menu->surface, menu->selection, 3);
}

// cc: ASPSX
void card_boot_load_selected_slot(CardSlotMenuState *state) {
    s32 *next_state;
    s32 result;
    ObjectNodeHeader *owner;

    result = card_boot_load_save_and_clear_marker(state->selected_slot, 0x80010000, 1);
    owner = NODE_HEADER(state);
    if (result == 0) {
        next_state = card_boot_handle_slot_selection_input;
        state->saved_callback = next_state;
        card_boot_show_load_failure_notice(owner);
        next_state = (s32 *)0x80020000;
        next_state = card_boot_restore_saved_selection_callback;
    } else {
        no_op_card_hook(0x80010000);
        next_state = card_boot_finish_slot_load_and_change_scene;
    }
    NODE_HEADER(state)->update_callback = next_state;
    card_boot_recheck_selected_channel();
    state->progress_dialog_active = 0;
}

// cc: ASPSX
void card_boot_show_load_failure_notice(struct ObjectNodeHeader *value) {
    s32 zero = 0;
    card_boot_create_or_reset_message_dialog(value, 0xb, zero, NULL);
}
