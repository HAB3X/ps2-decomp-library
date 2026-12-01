/* state: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
void card_boot_enter_damaged_card_notice(CardChooserBody *chooser)
{
    chooser->resume_input = card_boot_update_card_chooser_input;
    card_boot_show_damaged_memory_card_notice(NODE_HEADER(chooser));
    NODE_HEADER(chooser)->update_callback = card_boot_poll_status_and_dismiss_dialog;
}

// cc: ASPSX
void card_boot_enter_format_confirmation(CardChooserBody *state) {
    state->resume_input = card_boot_handle_format_answer;
    card_boot_show_format_confirmation(NODE_HEADER(state), &state->format_answer);
    NODE_HEADER(state)->update_callback = card_boot_poll_status_and_dismiss_dialog;
}

// cc: ASPSX
void card_boot_enter_no_card_notice(CardChooserBody *chooser)
{
    chooser->resume_input = card_boot_update_card_chooser_input;
    card_boot_show_no_memory_card_notice(NODE_HEADER(chooser));
    NODE_HEADER(chooser)->update_callback = card_boot_restore_chooser_mode;
}

// cc: ASPSX
void card_boot_poll_card_chooser_status(CardChooserBody *state) {
    s32 callback_index;
    void (*callback)(CardChooserBody *);

    if ((g_game_work.buttons != 0) && ((g_game_work.pressed_buttons) & 0x20)) {
        card_boot_toggle_channel();
        state->wait_notice_state = 0;
        (NODE_HEADER(state))->update_callback = card_boot_update_card_chooser_input;
        return;
    }

    callback_index = card_boot_debounce_card_status_events();
    no_op_card_stub();
    if (callback_index != 0) {
        state->wait_notice_state = 0;
        state->slot_status = callback_index;
        callback = D_8002809C[callback_index];
        state->unk_34 = callback_index;
        (NODE_HEADER(state))->update_callback = callback;
        return;
    }

    if ((card_boot_get_operation_state() == 3) && (state->wait_notice_state == 0)) {
        card_boot_show_please_wait_notice(NODE_HEADER(state), &state->wait_notice_state);
        state->wait_notice_state = 1;
    }
}

// cc: ASPSX
void card_boot_poll_status_and_dismiss_dialog(Object_800128C8 *record_data) {
    card_boot_restore_saved_selection_callback(record_data);
    if (card_boot_debounce_card_status_events() >= 4) {
        card_boot_close_message_dialog(0);
        NODE_HEADER(record_data)->update_callback = card_boot_handle_slot_selection_input;
    }
}

// cc: ASPSX
void card_boot_restore_chooser_mode(CardChooserBody *menu) {
    u16 flags;
    ObjectNodeHeader *base_record;

    base_record = NODE_HEADER(menu);
    flags = base_record->flags;
    if (flags & 0x2000) {
        base_record->flags = (u16) (flags & 0xDFFF);
        NODE_HEADER(menu)->update_callback = menu->resume_input;
    }
}
