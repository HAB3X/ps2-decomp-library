/* render: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.7.2
void AddPrimToOT(unsigned int prim) {
  register int *slot asm("$3");
  register unsigned char *tail asm("$1");

  OPAQUE_COPY(slot, &g_pOtActiveDepthSlot);
  slot = *(int **)slot;
  tail = (unsigned char *)slot[0];
  slot[0] = prim;
  if (tail != 0) {
    *(unsigned short *)tail = prim;
    prim >>= 16;
    tail[2] = prim;
    goto *ra;
  }
  slot[1] = prim;
}

// cc: maspsx
s32 CdRom_InitScreenState(void) {
    GeomScrollState *state = &g_GeomScroll.state;
    s32 i;

    g_GeomScroll.state.position.tint.targetB = 0xFF;
    g_GeomScroll.state.position.tint.targetG = 0xFF;
    g_GeomScroll.state.position.tint.targetR = 0xFF;
    g_GeomScroll.state.position.tint.fadeMode = 1;
    g_GeomScroll.state.position.tint.startB = 0;
    g_GeomScroll.state.position.tint.startG = 0;
    g_GeomScroll.state.position.tint.startR = 0;
    g_GeomScroll.state.position.tint.blendMode = 2;
    for (i = 0; i < 2; i++) {
        state->position.tint.tiles[i].tag.length = 3;
        state->position.tint.tiles[i].command = 0x60;
        state->position.tint.tiles[i].r = state->position.tint.targetR;
        state->position.tint.tiles[i].g = state->position.tint.targetG;
        state->position.tint.tiles[i].b = state->position.tint.targetB;
        state->position.tint.tiles[i].x = 0;
        state->position.tint.tiles[i].y = 0;
        state->position.tint.tiles[i].width = 320;
        state->position.tint.tiles[i].height = 224;
        state->position.tint.tiles[i].command |= 2;
        state->position.tint.modes[i].tag.length = 1;
        state->position.tint.modes[i].command = 0xE1000400 | ((state->position.tint.blendMode & 3) << 5);
    }
    state->position.tint.duration = 0;
    state->position.tint.frame = 0;
    return 0;
}

// cc: maspsx
int CdRom_SetScreenPos(int arg0, int arg1, int arg2, int arg3, unsigned short arg4) {
    unsigned short old0;
    unsigned short old1;
    unsigned short old2;
    int mode;

    old0 = (u16)g_ScreenTint.targetR;
    old1 = g_ScreenTint.targetG;
    old2 = (u16)g_ScreenTint.targetB;

    g_ScreenTint.targetR = arg1;
    g_ScreenTint.targetG = arg2;
    g_ScreenTint.targetB = arg3;
    g_ScreenTint.fadeMode = 2;
    g_ScreenTint.duration = arg0;
    g_ScreenTint.frame = 0;
    g_ScreenTint.startR = old0;
    mode = arg4;
    g_ScreenTint.startG = old1;
    g_ScreenTint.startB = old2;

    if (mode >= 4) {
        g_ScreenTint.blendMode = 1;
        return 0;
    }
    if (mode < 0) {
        g_ScreenTint.blendMode = 1;
        return 0;
    }

    g_ScreenTint.blendMode = arg4;
    return 0;
}

// cc: maspsx
int CdRom_SetSeekPos(unsigned int arg0) {
    unsigned short old0;
    unsigned short old1;
    unsigned short old2;

    old0 = (u16)g_ScreenTint.targetR;
    old1 = g_ScreenTint.targetG;
    old2 = (u16)g_ScreenTint.targetB;

    g_ScreenTint.targetR = 0xFF;
    g_ScreenTint.targetG = 0xFF;
    g_ScreenTint.targetB = 0xFF;
    g_ScreenTint.fadeMode = 2;
    g_ScreenTint.blendMode = 2;
    g_ScreenTint.duration = arg0;
    g_ScreenTint.frame = 0;
    g_ScreenTint.startR = old0;
    g_ScreenTint.startG = old1;
    g_ScreenTint.startB = old2;

    return 0;
}
