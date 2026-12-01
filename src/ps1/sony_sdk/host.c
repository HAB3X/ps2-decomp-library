/* host: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-3.6
const char *PadActionLabel(int action) {
    return kActions[action].label;
}

// cc: psyq-3.6
void PadBindButton(int action, int button) {
    if (button > SDL_GAMEPAD_BUTTON_INVALID && button < SDL_GAMEPAD_BUTTON_COUNT) {
        Bind(action, -1, button);
    }
}

// cc: psyq-3.6
void PadBindKey(int action, int key) {
    if (key > SDL_SCANCODE_UNKNOWN && key < SDL_SCANCODE_COUNT && *SDL_GetScancodeName((SDL_Scancode)key)) {
        Bind(action, key, -1);
    }
}

// cc: psyq-3.6
const char *PadButtonName(int action) {
    Bindings();
    return SDL_GetGamepadStringForButton(sButtons[action]);
}

// cc: psyq-3.6
const char *PadKeyName(int action) {
    Bindings();
    return SDL_GetScancodeName(sKeys[action]);
}

// cc: psyq-3.6
int PadKeyboardLast(void) {
    if (sScriptLength >= 0) {
        const char *keyboard = getenv("NASCAR98_KEYBOARD");

        return keyboard && *keyboard == '1';
    }
    if (sKeyboard < 0) {
        OpenGamepads();
        return sGamepads[0] == NULL;
    }
    return sKeyboard;
}

// cc: psyq-3.6
uint16_t PadMapKeys(const bool *keys) {
    uint16_t buttons = 0;
    size_t i;

    Bindings();
    for (i = 0; i < PAD_ACTIONS; i++) {
        if (keys[sKeys[i]]) {
            buttons |= kActions[i].bit;
        }
    }
    for (i = 0; i < COUNT(kKeys); i++) {
        if (keys[kKeys[i].key] && KeyAction(kKeys[i].key) < 0) {
            buttons |= kKeys[i].bit;
        }
    }
    return buttons;
}

// cc: psyq-3.6
uint16_t PadParseButtons(const char *text) {
    uint16_t buttons = 0;
    char copy[256], *name, *save = NULL;
    size_t i;

    snprintf(copy, sizeof(copy), "%s", text);
    for (name = strtok_r(copy, "+ \t\r\n", &save); name;
         name = strtok_r(NULL, "+ \t\r\n", &save)) {
        for (i = 0; i < COUNT(kButtons); i++) {
            if (strcmp(name, kButtons[i].name) == 0) {
                buttons |= kButtons[i].bit;
            }
        }
    }
    return buttons;
}

// cc: psyq-3.6
const char *PadPromptKey(uint16_t bit) {
    size_t i;
    int action;

    Bindings();
    for (action = 0; action < PAD_ACTIONS && kActions[action].bit != bit; action++) {
    }
    if (action == PAD_ACTIONS) {
        return "?";
    }
    for (i = 0; i < COUNT(kKeys); i++) {
        if (kKeys[i].bit == bit && sKeys[action] == kActions[action].key && KeyAction(kKeys[i].key) < 0) {
            return PromptName(kKeys[i].key);
        }
    }
    return PromptName(sKeys[action]);
}

// cc: psyq-3.6
uint16_t PadRead(int port, long frame, int *connected) {
    uint16_t buttons = 0, keys = 0;
    size_t i;

    if (sScriptLength >= 0) {
        int k;

        *connected = port == 0;
        for (k = 0; k < sScriptLength && sScript[k].frame <= frame; k++) {
            buttons = sScript[k].buttons;
        }
        return port == 0 ? buttons : 0;
    }
    OpenGamepads();
    *connected = port == 0 || sGamepads[1] != NULL;
    if (port == 0 && SDL_WasInit(SDL_INIT_VIDEO)) {
        keys = PadMapKeys(SDL_GetKeyboardState(NULL));
    }
    if (sGamepads[port]) {
        SDL_Gamepad *g = sGamepads[port];

        Bindings();
        for (i = 0; i < PAD_ACTIONS; i++) {
            if (SDL_GetGamepadButton(g, sButtons[i])) {
                buttons |= kActions[i].bit;
            }
        }
        sGamepadButtons[port] = buttons;
        /* The right trigger accelerates, the left brakes. */
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > STICK) {
            buttons |= PAD_CROSS;
        }
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > STICK) {
            buttons |= PAD_SQUARE;
        }
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX) < -STICK) {
            buttons |= PAD_LEFT;
        }
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX) > STICK) {
            buttons |= PAD_RIGHT;
        }
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY) < -STICK) {
            buttons |= PAD_UP;
        }
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY) > STICK) {
            buttons |= PAD_DOWN;
        }
    }
    if (keys || buttons) {
        sKeyboard = keys != 0;
    }
    return buttons | keys;
}

// cc: psyq-3.6
uint32_t PadReadAnalog(int port, long frame) {
    int lx = 0, rt = 0, lt = 0, steer;
    uint16_t held = 0;

    if (!sAnalog || (port == 0 && PadKeyboardLast())) {
        return 0;
    }
    if (sScriptLength >= 0) {
        int k;

        if (port != 0) {
            return 0;
        }
        for (k = 0; k < sScriptLength && sScript[k].frame <= frame; k++) {
            lx = sScript[k].lx;
            rt = sScript[k].rt;
            lt = sScript[k].lt;
            held = sScript[k].buttons;
        }
    } else if (sGamepads[port]) {
        SDL_Gamepad *g = sGamepads[port];

        lx = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX) / 256;
        rt = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) / 128;
        lt = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) / 128;
        held = sGamepadButtons[port];
    } else {
        return 0;
    }
    steer = Stick(lx);
    rt = Trigger(rt);
    lt = Trigger(lt);
    /* With the stick and triggers at rest, the pad stays digital, so the
     * D-pad keeps the game's steering ramp. */
    if (steer == 0 && rt == 0 && lt == 0) {
        return 0;
    }
    /* The D-pad and the accelerate and brake buttons give full travel. */
    steer = held & PAD_LEFT ? -127 : held & PAD_RIGHT ? 127 : steer;
    rt = held & PAD_CROSS ? 255 : rt;
    lt = held & PAD_SQUARE ? 255 : lt;
    return 0x1000000u | (uint32_t)lt << 16 | (uint32_t)rt << 8 | (uint8_t)steer;
}

// cc: psyq-3.6
void PadResetBindings(void) {
    int i;

    for (i = 0; i < PAD_ACTIONS; i++) {
        sKeys[i] = kActions[i].key;
        sButtons[i] = kActions[i].button;
    }
    sBound = 1;
}

// cc: psyq-3.6
void PadRumble(int port, uint16_t strength, uint32_t ms) {
    OpenGamepads();
    if (port >= 0 && port < 2 && sGamepads[port]) {
        SDL_RumbleGamepad(sGamepads[port], strength, strength, ms);
    }
}

// cc: psyq-3.6
void PadSaveSettings(FILE *f) {
    int i;

    Bindings();
    for (i = 0; i < PAD_ACTIONS; i++) {
        fprintf(f, "key_%s=%s\n", kActions[i].name, SDL_GetScancodeName(sKeys[i]));
    }
    for (i = 0; i < PAD_ACTIONS; i++) {
        fprintf(f, "button_%s=%s\n", kActions[i].name, SDL_GetGamepadStringForButton(sButtons[i]));
    }
}

// cc: psyq-3.6
void PadSetAnalog(int on) { sAnalog = on; }

// cc: psyq-3.6
int PadSetting(const char *name, const char *value) {
    int i;

    for (i = 0; i < PAD_ACTIONS; i++) {
        if (strncmp(name, "key_", 4) == 0 && strcmp(name + 4, kActions[i].name) == 0) {
            PadBindKey(i, SDL_GetScancodeFromName(value));
            return 1;
        }
        if (strncmp(name, "button_", 7) == 0 && strcmp(name + 7, kActions[i].name) == 0) {
            PadBindButton(i, SDL_GetGamepadButtonFromString(value));
            return 1;
        }
    }
    return 0;
}
