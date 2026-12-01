/* libgpu: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
void AddPrim(void* ot, void* primitive) {
    addPrim(ot, primitive);
}

// cc: GCC 2.6.3
void AddPrims(void* ot, void* first, void* last) {
    addPrims(ot, first, last);
}

// cc: GCC 2.6.3
void CatPrim(void* primitive, void* next) {
    catPrim(primitive, next);
}

// cc: GCC 2.6.3
int ClearImage(RECT* rect, u8 r, u8 g, u8 b) {
    checkRECT(g_psyq_gpu_clear_image_name, rect);
    return g_psyq_gpu_dispatch->enqueue_four(g_psyq_gpu_dispatch->clear, rect, sizeof(*rect), (b << 16) | (g << 8) | r);
}

// cc: GCC 2.6.3
u32* ClearOTag(u32* ot, int count) {
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_clear_otag_format, ot, count);
    while (--count) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    *ot = (u32)&g_psyq_gpu_ot_terminator & PSYQ_GPU_DMA_ADDRESS_MASK;
    return ot;
}

// cc: GCC 2.6.3
u32* ClearOTagR(u32* ot, int count) {
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_clear_otag_reverse_format, ot, count);
    g_psyq_gpu_dispatch->clear_ot_reverse(ot, count);
    *ot = (u32)&g_psyq_gpu_ot_terminator & PSYQ_GPU_DMA_ADDRESS_MASK;
    return ot;
}

// cc: GCC 2.6.3
void DrawOTag(u32* ot) {
    if (g_psyq_gpu_environment.debug_level >= 2) {
        g_psyq_gpu_printf(g_psyq_gpu_draw_otag_format, ot);
    }
    g_psyq_gpu_dispatch->enqueue_four(g_psyq_gpu_dispatch->ordering_table, ot, 0, 0);
}

// cc: GCC 2.6.3
void DrawOTagEnv(u32* ot, DRAWENV* env) {
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_draw_otag_env_format, ot, env);
    SetDrawEnv(&env->dr_env, env);
    setaddr(&env->dr_env, ot);
    g_psyq_gpu_dispatch->enqueue_four(g_psyq_gpu_dispatch->ordering_table, &env->dr_env, sizeof(env->dr_env), 0);
    psyq_api_memcpy(&g_psyq_gpu_environment.draw, env, sizeof(*env));
}

// cc: GCC 2.6.3
void DrawPrim(void* primitive) {
    int count = getlen(primitive);
    g_psyq_gpu_dispatch->sync(0);
    g_psyq_gpu_dispatch->commands((u32*)primitive + 1, count);
}

// cc: GCC 2.6.3
psyq_interrupt_callback_t DrawSyncCallback(psyq_interrupt_callback_t callback) {
    psyq_interrupt_callback_t old;
    if (g_psyq_gpu_environment.debug_level >= 2) {
        g_psyq_gpu_printf(g_psyq_gpu_draw_sync_callback_format, callback);
    }
    old = g_psyq_gpu_environment.draw_sync_callback;
    g_psyq_gpu_environment.draw_sync_callback = callback;
    return old;
}

// cc: GCC 2.6.3
void DumpClut(u16 clut) {
    g_psyq_gpu_printf(g_psyq_gpu_clut_format, (clut & 0x3f) << 4, clut >> 6);
}

// cc: GCC 2.6.3
void DumpDispEnv(DISPENV* env) {
    g_psyq_gpu_printf(g_psyq_gpu_display_rectangle_format, env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    g_psyq_gpu_printf(g_psyq_gpu_screen_rectangle_format, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    g_psyq_gpu_printf(g_psyq_gpu_interlace_format, env->isinter);
    g_psyq_gpu_printf(g_psyq_gpu_rgb24_format, env->isrgb24);
}

// cc: GCC 2.6.3
void DumpDrawEnv(DRAWENV* env) {
    g_psyq_gpu_printf(g_psyq_gpu_draw_clip_format, env->clip.x, env->clip.y, env->clip.w, env->clip.h);
    g_psyq_gpu_printf(g_psyq_gpu_draw_offset_format, env->ofs[0], env->ofs[1]);
    g_psyq_gpu_printf(g_psyq_gpu_texture_window_format, env->tw.x, env->tw.y, env->tw.w, env->tw.h);
    g_psyq_gpu_printf(g_psyq_gpu_dithering_format, env->dtd);
    g_psyq_gpu_printf(g_psyq_gpu_draw_display_enable_format, env->dfe);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        g_psyq_gpu_printf(g_psyq_gpu_tpage_format, (env->tpage >> 9) & 3, (env->tpage >> 7) & 3,
            (env->tpage << 6) & 0x7c0, (env->tpage << 3) & 0x300);
    } else {
        g_psyq_gpu_printf(g_psyq_gpu_tpage_format, (env->tpage >> 7) & 3, (env->tpage >> 5) & 3,
            (env->tpage << 6) & 0x7c0, ((env->tpage << 4) & 0x100) + ((env->tpage >> 2) & 0x200));
    }
}

// cc: GCC 2.6.3
void DumpTPage(u16 tpage) {
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        g_psyq_gpu_printf(
            g_psyq_gpu_tpage_format, (tpage >> 9) & 3, (tpage >> 7) & 3, (tpage << 6) & 0x7c0, (tpage << 3) & 0x300);
    } else {
        g_psyq_gpu_printf(g_psyq_gpu_tpage_format, (tpage >> 7) & 3, (tpage >> 5) & 3, (tpage << 6) & 0x7c0,
            ((tpage << 4) & 0x100) + ((tpage >> 2) & 0x200));
    }
}

// cc: GCC 2.6.3
u32* FntFlush(int id) {
    psyq_font_window_t* window;
    char* text;
    SPRT_8* sprite;
    u32* ot;
    int remaining;
    int x;
    int y;
    int right;
    int no_wrap;
    int newline;
    int glyph;
    u8 u;
    u8 v;
    int maximum_x = 0;
    int bottom;
    int r = 128;
    int g = 128;
    int b = 128;
    if (id < 0 || id >= g_psyq_gpu_font_window_count) {
        id = g_psyq_gpu_default_font_window;
        if (!Font[id].text)
            return 0;
    }
    window = &Font[id];
    ot = &window->mode.tag;
    text = window->text;
    remaining = window->character_limit;
    x = window->tile.x0;
    y = window->tile.y0;
    right = x + window->tile.w;
    bottom = y + window->tile.h;
    sprite = window->sprites;
    no_wrap = window->wrap_disabled;
    TermPrim(ot);
    while (*text && remaining) {
        newline = 0;
        switch (*text) {
        case '~':
            text++;
            if (*text == 'c') {
                r = (*++text - '0') << 4;
                g = (*++text - '0') << 4;
                b = (*++text - '0') << 4;
            }
            break;
        case '\t':
            x += 32;
            if (x >= right && !no_wrap)
                newline = 1;
            break;
        default:
            if (*text >= 'a' && *text <= 'z')
                glyph = *text - 64;
            else
                glyph = *text - 32;
            u = (glyph % 16) * 8;
            v = (glyph / 16) * 8;
            setUV0(sprite, u, v);
            setXY0(sprite, x, y);
            setRGB0(sprite, r, g, b);
            AddPrim(ot, sprite++);
            x += 8;
            if (x >= right && !no_wrap)
                newline = 1;
            break;
        case ' ':
            x += 8;
            if (x >= right && !no_wrap)
                newline = 1;
            break;
        case '\n':
            newline = 1;
            break;
        }
        if (newline) {
            if (maximum_x < x)
                maximum_x = x;
            y += 8;
            x = window->tile.x0;
            if (y >= bottom)
                break;
        }
        text++;
        remaining--;
    }
    if (window->tile.code) {
        AddPrim(ot, &window->tile);
        if (no_wrap) {
            setWH(&window->tile, maximum_x - window->tile.x0, y + 8 - window->tile.y0);
        }
    }
    DrawOTag(ot);
    window->text_count = 0;
    *window->text = 0;
    return ot;
}

// cc: GCC 2.6.3
void FntLoad(int x, int y) {
    g_psyq_gpu_font_clut = LoadClut2((u32*)g_psyq_gpu_font_asset.palette, x, y + 128);
    g_psyq_gpu_font_tpage = LoadTPage(g_psyq_gpu_font_asset.pixels[0], 0, 0, x, y, 128, 32);
    g_psyq_gpu_font_window_count = 0;
    memset(Font, 0, sizeof(Font));
}

// cc: GCC 2.6.3
int FntOpen(int x, int y, int width, int height, int background, int characters) {
    RECT window;
    SPRT_8* sprite;
    int i;
    if (g_psyq_gpu_font_window_count >= FNT_MAX_ID)
        return -1;
    if (g_psyq_gpu_font_window_count == 0)
        g_psyq_gpu_font_allocated_characters = 0;
    Font[g_psyq_gpu_font_window_count].wrap_disabled = width == 0;
    if (characters + g_psyq_gpu_font_allocated_characters > FNT_MAX_SPRT)
        characters = FNT_MAX_SPRT - g_psyq_gpu_font_allocated_characters;
    setRECT(&window, 0, 0, 256, 256);
    SetDrawMode(&Font[g_psyq_gpu_font_window_count].mode, 0, 0, g_psyq_gpu_font_tpage, &window);
    /* Retail reaches the TILE through a pointer to the window, the other members through the array symbol. */
    if (background) {
        SetTile(&Font[g_psyq_gpu_font_window_count].tile);
        setRGB0(&Font[g_psyq_gpu_font_window_count].tile, 0, 0, 0);
        SetSemiTrans(&Font[g_psyq_gpu_font_window_count].tile, background == 2);
    }
    setXY0(&Font[g_psyq_gpu_font_window_count].tile, x, y);
    setWH(&Font[g_psyq_gpu_font_window_count].tile, width, height);
    Font[g_psyq_gpu_font_window_count].character_limit = characters;
    Font[g_psyq_gpu_font_window_count].text_count = 0;
    Font[g_psyq_gpu_font_window_count].text = g_psyq_gpu_font_text_pool + g_psyq_gpu_font_allocated_characters;
    Font[g_psyq_gpu_font_window_count].sprites = g_psyq_gpu_font_sprite_pool + g_psyq_gpu_font_allocated_characters;
    *Font[g_psyq_gpu_font_window_count].text = 0;
    sprite = Font[g_psyq_gpu_font_window_count].sprites;
    for (i = 0; i < characters; i++) {
        SetSprt8(sprite);
        sprite->clut = g_psyq_gpu_font_clut;
        sprite++;
    }
    g_psyq_gpu_font_allocated_characters += characters;
    return g_psyq_gpu_font_window_count++;
}

// cc: GCC 2.6.3
int FntPrint(char* first, ...) {
    char buffer[512];
    va_list ap;
    psyq_font_window_t* window;
    char* format;
    char* p;
    int width;
    int length;
    int c;
    u8 zero_pad;
    unsigned int number;
    int sign;
    va_start(ap, first);
    if ((int)first < 0 || (int)first >= g_psyq_gpu_font_window_count) {
        format = first;
        first = (char*)g_psyq_gpu_default_font_window;
        if (!Font[(int)first].text)
            return -1;
    } else
        format = PSYQ_GPU_FONT_VA_ARG(ap, char*);
    window = &Font[(int)first];
    if (window->text_count > window->character_limit)
        return -1;
    for (; (c = *format) != 0; format++) {
        if (c != '%') {
            window->text[window->text_count++] = c;
            if (window->text_count > window->character_limit)
                return -1;
            continue;
        }
        if ((c = *++format) == '%') {
            window->text[window->text_count++] = c;
            if (window->text_count > window->character_limit)
                return -1;
            continue;
        }
        width = 0;
        zero_pad = c == '0';
        while (c >= '0' && c <= '9') {
            width = width * 10 + (c - '0');
            c = *++format;
        }
        if (width <= 0)
            width = 1;
        p = buffer + sizeof(buffer);
        /* No default: an unsupported conversion leaves length unset. */
        switch (c) {
        case 'd':
            number = PSYQ_GPU_FONT_VA_ARG(ap, int);
            sign = 0;
            if ((int)number < 0) {
                number = -number;
                sign = '-';
            }
            for (length = 0; length == 0 || number; length++) {
                *--p = number % 10 + '0';
                number /= 10;
            }
            if (sign) {
                *--p = sign;
                length++;
            }
            break;
        case 'x':
        case 'X':
            number = PSYQ_GPU_FONT_VA_ARG(ap, unsigned int);
            for (length = 0; length == 0 || number; length++) {
                *--p = g_psyq_gpu_font_hex_digits[number & 15];
                number >>= 4;
            }
            if (zero_pad) {
                while (length < width) {
                    *--p = '0';
                    length++;
                }
            }
            break;
        case 'c':
            *--p = PSYQ_GPU_FONT_VA_ARG(ap, int);
            length = 1;
            break;
        case 's':
            p = PSYQ_GPU_FONT_VA_ARG(ap, char*);
            length = strlen(p);
            break;
        }
        while (length < width) {
            window->text[window->text_count++] = ' ';
            if (window->text_count > window->character_limit)
                return -1;
            width--;
        }
        while (length--) {
            window->text[window->text_count++] = *p++;
            if (window->text_count > window->character_limit)
                return -1;
        }
    }
    window->text[window->text_count] = 0;
    return window->text_count;
}

// cc: GCC 2.6.3
u16 GetClut(int x, int y) {
    return getClut(x, y);
}

// cc: GCC 2.6.3
DISPENV* GetDispEnv(DISPENV* env) {
    psyq_api_memcpy(env, &g_psyq_gpu_environment.display, sizeof(DISPENV));
    return env;
}

// cc: GCC 2.6.3
DRAWENV* GetDrawEnv(DRAWENV* env) {
    psyq_api_memcpy(env, &g_psyq_gpu_environment.draw, sizeof(DRAWENV));
    return env;
}

// cc: GCC 2.6.3
int GetGraphType(void) {
    return g_psyq_gpu_environment.graph_type;
}

// cc: GCC 2.6.3
int GetODE(void) {
    return g_psyq_gpu_dispatch->status() >> 31;
}

// cc: GCC 2.6.3
u16 GetTPage(int tp, int abr, int x, int y) {
    return getTPage(tp, abr, x, y);
}

// cc: GCC 2.6.3
int IsEndPrim(void* primitive) {
    return isendprim(primitive);
}

// cc: GCC 2.6.3
u16 LoadClut(u32* pixels, s32 x, s32 y) {
    RECT rect;
    setRECT(&rect, x, y, 256, 1);
    LoadImage(&rect, pixels);
    return GetClut(x, y);
}

// cc: GCC 2.6.3
u16 LoadClut2(u32* pixels, int x, int y) {
    RECT rect;
    setRECT(&rect, x, y, 16, 1);
    LoadImage(&rect, pixels);
    return GetClut(x, y);
}

// cc: GCC 2.6.3
s32 LoadImage(RECT* rect, u32* pixels) {
    checkRECT(g_psyq_gpu_load_image_name, rect);
    return g_psyq_gpu_dispatch->enqueue_four(g_psyq_gpu_dispatch->load, rect, sizeof(*rect), (u32)pixels);
}

// cc: GCC 2.6.3
u16 LoadTPage(u32* pixels, int tp, int abr, int x, int y, int w, int h) {
    RECT rect;
    rect.x = x;
    rect.h = h;
    rect.y = y;
    switch (tp) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }
    LoadImage(&rect, pixels);
    return GetTPage(tp, abr, x, y);
}

// cc: GCC 2.6.3
int MargePrim(void* first, void* second) {
    int length = getlen(first) + getlen(second) + 1;
    int result;

    if (length <= 32) {
        setlen(first, length);
        *(u32*)second = 0;
        result = 0;
    } else {
        result = -1;
    }
    return result;
}

// cc: GCC 2.6.3
s32 MoveImage(RECT* rect, s32 x, s32 y) {
    checkRECT(g_psyq_gpu_move_image_name, rect);
    if (rect->w == 0 || rect->h == 0)
        return -1;
    /* Component packing replaces the retail 32-bit GPU loads with 16-bit loads. */
    g_psyq_gpu_move_packet.source = *(u32*)&rect->x;
    g_psyq_gpu_move_packet.destination = (y << 16) | (x & 0xffff);
    g_psyq_gpu_move_packet.dimensions = *(u32*)&rect->w;
    return g_psyq_gpu_dispatch->enqueue_four(
        g_psyq_gpu_dispatch->ordering_table, &g_psyq_gpu_move_packet, sizeof(g_psyq_gpu_move_packet), 0);
}

// cc: GCC 2.6.3
void* NextPrim(void* primitive) {
    return nextPrim(primitive);
}

// cc: GCC 2.6.3
s32 OpenTIM(u32* tim) {
    g_psyq_gpu_tim_cursor = tim;
    return 0;
}

// cc: GCC 2.6.3
int OpenTMD(u32* tmd, int object_index) {
    int count = psyq_gpu_open_tmd_object((psyq_tmd_header_t*)tmd, object_index, &g_psyq_gpu_tmd_cursor,
        &g_psyq_gpu_tmd_vertices, &g_psyq_gpu_tmd_normals);
    g_psyq_gpu_tmd_primitive_count = count;
    return count;
}

// cc: GCC 2.6.3
DISPENV* PutDispEnv(DISPENV* env) {
    extern volatile psyq_gpu_environment_t g_psyq_gpu_environment; /* An unqualified RAM view folds the native 16-bit
                                                                      address and conversion sequences. */
    int h_start;
    int v_start;
    int h_end;
    int v_end;
    u32 mode = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DISPLAY_MODE);
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_put_disp_env_format, env);
    g_psyq_gpu_dispatch->control((g_psyq_gpu_environment.graph_type == 1 || g_psyq_gpu_environment.graph_type == 2)
            ? ((env->disp.y & 0xfff) << 12) | (get_dx(&env->disp) & 0xfff)
                | PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DISPLAY_START)
            : ((env->disp.y & 0x3ff) << 10) | (env->disp.x & 0x3ff)
                | PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DISPLAY_START));
    if (g_psyq_gpu_environment.display.screen.x != env->screen.x
        || g_psyq_gpu_environment.display.screen.y != env->screen.y
        || g_psyq_gpu_environment.display.screen.w != env->screen.w
        || g_psyq_gpu_environment.display.screen.h != env->screen.h) {
        env->pad0 = GetVideoMode(); /* pad0 caches the video mode. */
        h_start = env->screen.x * 10 + 608;
        v_start = env->screen.y + (env->pad0 ? 19 : 16);
        h_end = h_start + (env->screen.w ? env->screen.w * 10 : 2560);
        v_end = v_start + (env->screen.h ? env->screen.h : 240);
        limitRange(h_start, 500, 3290);
        limitRange(h_end, h_start + 80, 3290);
        limitRange(v_start, 16, env->pad0 ? 310 : 256);
        limitRange(v_end, v_start + 2, env->pad0 ? 312 : 258);
        g_psyq_gpu_dispatch->control(
            PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_HORIZONTAL_RANGE) | ((h_end & 0xfff) << 12) | (h_start & 0xfff));
        g_psyq_gpu_dispatch->control(
            PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_VERTICAL_RANGE) | ((v_end & 0x3ff) << 10) | (v_start & 0x3ff));
    }
    /* isinter, isrgb24 and the two pad bytes are compared as one 32-bit value. */
    if (*(u32*)&g_psyq_gpu_environment.display.isinter != *(u32*)&env->isinter
        || g_psyq_gpu_environment.display.disp.x != env->disp.x || g_psyq_gpu_environment.display.disp.y != env->disp.y
        || g_psyq_gpu_environment.display.disp.w != env->disp.w
        || g_psyq_gpu_environment.display.disp.h != env->disp.h) {
        env->pad0 = GetVideoMode(); /* pad0 carries the video mode in this SDK version. */
        if (env->pad0 == MODE_PAL)
            mode |= PSYQ_GPU_DISPLAY_PAL;
        if (env->isrgb24)
            mode |= PSYQ_GPU_DISPLAY_RGB24;
        if (env->isinter)
            mode |= PSYQ_GPU_DISPLAY_INTERLACE;
        if (g_psyq_gpu_environment.reversed)
            mode |= PSYQ_GPU_DISPLAY_REVERSE;
        if (env->disp.w <= 280)
            ;
        else if (env->disp.w <= 352)
            mode |= PSYQ_GPU_DISPLAY_WIDTH_320;
        else if (env->disp.w <= 400)
            mode |= PSYQ_GPU_DISPLAY_WIDTH_368;
        else if (env->disp.w <= 560)
            mode |= PSYQ_GPU_DISPLAY_WIDTH_512;
        else
            mode |= PSYQ_GPU_DISPLAY_WIDTH_640;
        if (env->disp.h <= (env->pad0 ? 288 : 256))
            ;
        else
            mode |= PSYQ_GPU_DISPLAY_HEIGHT_480 | PSYQ_GPU_DISPLAY_INTERLACE;
        g_psyq_gpu_dispatch->control(mode);
    }
    psyq_api_memcpy(&g_psyq_gpu_environment.display, env, sizeof(DISPENV));
    return env;
}

// cc: GCC 2.6.3
DRAWENV* PutDrawEnv(DRAWENV* env) {
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_put_draw_env_format, env);
    SetDrawEnv(&env->dr_env, env);
    termPrim(&env->dr_env);
    g_psyq_gpu_dispatch->enqueue_four(g_psyq_gpu_dispatch->ordering_table, &env->dr_env, sizeof(env->dr_env), 0);
    psyq_api_memcpy(&g_psyq_gpu_environment.draw, env, sizeof(*env));
    return env;
}

// cc: GCC 2.6.3
TIM_IMAGE* ReadTIM(TIM_IMAGE* image) {
    int size = psyq_gpu_decode_tim(g_psyq_gpu_tim_cursor, image);
    if (size == -1)
        return 0;
    g_psyq_gpu_tim_cursor += size;
    return image;
}

// cc: GCC 2.6.3
TMD_PRIM* ReadTMD(TMD_PRIM* primitive) {
    int size = psyq_gpu_decode_tmd_primitive(g_psyq_gpu_tmd_cursor, primitive);
    SVECTOR* vertices;
    SVECTOR* normals;
    if (size < 0)
        return 0;
    vertices = g_psyq_gpu_tmd_vertices;
    normals = g_psyq_gpu_tmd_normals;
    primitive->v_ofs = vertices;
    primitive->n_ofs = normals;
    copyVector(&primitive->n0, &normals[primitive->norm0]);
    copyVector(&primitive->n1, &normals[primitive->norm1]);
    copyVector(&primitive->n2, &normals[primitive->norm2]);
    g_psyq_gpu_tmd_cursor = (psyq_tmd_packet_t*)((u8*)g_psyq_gpu_tmd_cursor + size);
    copyVector(&primitive->n3, &normals[primitive->norm3]);
    copyVector(&primitive->x0, &vertices[primitive->vert0]);
    copyVector(&primitive->x1, &vertices[primitive->vert1]);
    copyVector(&primitive->x2, &vertices[primitive->vert2]);
    copyVector(&primitive->x3, &vertices[primitive->vert3]);
    return primitive;
}

// cc: GCC 2.6.3
int ResetGraph(int mode) {
    switch (mode & 7) {
    case 3:
    case 0:
        printf(g_psyq_gpu_reset_addresses_format, &g_psyq_gpu_dispatch_table, &g_psyq_gpu_environment);
        psyq_gpu_memset(&g_psyq_gpu_environment, 0, sizeof(g_psyq_gpu_environment));
        ResetCallback();
        GPU_cw((u32)g_psyq_gpu_dispatch & PSYQ_GPU_DMA_ADDRESS_MASK);
        g_psyq_gpu_environment.graph_type = _reset((mode & 7) != 0);
        g_psyq_gpu_environment.queue_enabled = 1;
        g_psyq_gpu_environment.vram_width = g_psyq_gpu_vram_width_lookup[g_psyq_gpu_environment.graph_type];
        g_psyq_gpu_environment.vram_height = g_psyq_gpu_vram_height_lookup[g_psyq_gpu_environment.graph_type];
        psyq_gpu_memset(&g_psyq_gpu_environment.draw, -1, sizeof(DRAWENV));
        psyq_gpu_memset(&g_psyq_gpu_environment.display, -1, sizeof(DISPENV));
        return g_psyq_gpu_environment.graph_type;
    }
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_reset_graph_format, mode);
    return g_psyq_gpu_dispatch->reset(1);
}

// cc: GCC 2.6.3
void SetBlockFill(TILE* primitive) {
    setBlockFill(primitive);
}

// cc: GCC 2.6.3
DISPENV* SetDefDispEnv(DISPENV* env, int x, int y, int w, int h) {
    setRECT(&env->disp, x, y, w, h);
    setRECT(&env->screen, 0, 0, 0, 0);
    env->isrgb24 = 0;
    env->isinter = 0;
    env->pad1 = 0;
    env->pad0 = 0;
    return env;
}

// cc: GCC 2.6.3
DRAWENV* SetDefDrawEnv(DRAWENV* env, int x, int y, int w, int h) {
    int video_mode = GetVideoMode();
    setRECT(&env->clip, x, y, w, h);
    setRECT(&env->tw, 0, 0, 0, 0);
    setRGB0(env, 0, 0, 0);
    env->dtd = 1;
    env->dfe = video_mode ? h < 289 : h < 257;
    env->ofs[0] = x;
    env->ofs[1] = y;
    env->tpage = getTPage(0, 0, 640, 0);
    env->isbg = 0;
    return env;
}

// cc: GCC 2.6.3
void SetDispMask(int mask) {
    u32 command;
    psyq_gpu_dispatch_t* dispatch;
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_display_mask_format, mask);
    if (!mask)
        psyq_gpu_memset(&g_psyq_gpu_environment.display, -1, sizeof(DISPENV));
    dispatch = g_psyq_gpu_dispatch;
    command = mask ? PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DISPLAY_ENABLE)
                   : (PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DISPLAY_ENABLE) | PSYQ_GPU_DISPLAY_DISABLED);
    dispatch->control(command);
}

// cc: GCC 2.6.3
void SetDrawArea(DR_AREA* packet, RECT* rect) {
    setlen(packet, PSYQ_GPU_PACKET_WORDS(DR_AREA));
    packet->code[0] = get_cs(rect->x, rect->y);
    packet->code[1] = get_ce((rect->x + rect->w - 1), (rect->y + rect->h - 1));
}

// cc: GCC 2.6.3
void SetDrawEnv(DR_ENV* dr_env, DRAWENV* env) {
    extern volatile psyq_gpu_environment_t g_psyq_gpu_environment; /* An unqualified RAM view removes native 16-bit
                                                                      normalization in the bounds clamps. */
    /* Component packing replaces the retail 32-bit GPU loads with 16-bit loads. */
    RECT rectangle;
    int index;
    /* Code-member indexing reverses the ADDU operands of the variable-length tail. */
    u32* packet = (u32*)dr_env;
    dr_env->code[0] = get_cs(env->clip.x, env->clip.y);
    dr_env->code[1] = get_ce(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    dr_env->code[2] = get_ofs(env->ofs[0], env->ofs[1]);
    dr_env->code[3] = get_mode(env->dfe, env->dtd, env->tpage);
    dr_env->code[4] = get_tw(&env->tw);
    dr_env->code[5] = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MASK);
    index = 7;
    if (env->isbg) {
        rectangle.x = env->clip.x;
        rectangle.y = env->clip.y;
        rectangle.w = env->clip.w;
        rectangle.h = env->clip.h;
        limitRange(rectangle.w, 0, g_psyq_gpu_environment.vram_width - 1);
        limitRange(rectangle.h, 0, g_psyq_gpu_environment.vram_height - 1);
        if ((rectangle.x & 63) || (rectangle.w & 63)) {
            rectangle.x -= env->ofs[0];
            rectangle.y -= env->ofs[1];
            packet[index++] = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_TILE) | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            packet[index++] = *(u32*)&rectangle.x;
            packet[index++] = *(u32*)&rectangle.w;
            rectangle.x += env->ofs[0];
            rectangle.y += env->ofs[1];
        } else {
            packet[index++]
                = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_BLOCK_FILL) | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            packet[index++] = *(u32*)&rectangle.x;
            packet[index++] = *(u32*)&rectangle.w;
        }
    }
    setlen(packet, index - 1);
}

// cc: GCC 2.6.3
void SetDrawLoad(DR_LOAD* packet, RECT* rect) {
    int size = (rect->w * rect->h + 1) / 2;
    int length = size + 4;
    if (size < 1 || size > 11) {
        length = 0;
    }
    packet->code[0] = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_CLEAR_CACHE);
    setlen(packet, length);
    packet->code[1] = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_CPU_TO_VRAM);
    /* Component packing replaces the retail 32-bit GPU loads with 16-bit loads. */
    packet->code[2] = *(u32*)&rect->x;
    packet->code[3] = *(u32*)&rect->w;
}

// cc: GCC 2.6.3
void SetDrawMode(DR_MODE* packet, int dfe, int dtd, int tpage, RECT* window) {
    setlen(packet, PSYQ_GPU_PACKET_WORDS(DR_MODE));
    packet->code[0] = get_mode(dfe, dtd, tpage);
    packet->code[1] = get_tw(window);
}

// cc: GCC 2.6.3
void SetDrawMove(DR_MOVE* primitive) {
    setDrawMove(primitive);
}

// cc: GCC 2.6.3
void SetDrawOffset(DR_OFFSET* packet, u16* position) {
    setlen(packet, PSYQ_GPU_PACKET_WORDS(DR_OFFSET));
    /* get_ofs converts the u16 inputs to signed 16-bit offsets. */
    packet->code[0] = get_ofs(position[0], position[1]);
    packet->code[1] = 0;
}

// cc: GCC 2.6.3
void SetDrawTPage(DR_TPAGE* p, int dfe, int dtd, int tpage) {
    setlen(p, PSYQ_GPU_PACKET_WORDS(DR_TPAGE));
    p->code[0] = _get_mode(dfe, dtd, tpage);
}

// cc: GCC 2.6.3
void SetDumpFnt(int window) {
    if (window < 0 || g_psyq_gpu_font_window_count < window)
        return;
    g_psyq_gpu_default_font_window = window;
    g_psyq_gpu_printf = (int (*)(const char*, ...))FntPrint;
}

// cc: GCC 2.6.3
int SetGraphDebug(int level) {
    u8 old = g_psyq_gpu_environment.debug_level;
    u8 debug_level = level;
    g_psyq_gpu_environment.debug_level = debug_level;
    if (debug_level) {
        g_psyq_gpu_printf(g_psyq_gpu_graph_debug_format, g_psyq_gpu_environment.debug_level,
            g_psyq_gpu_environment.graph_type, g_psyq_gpu_environment.reversed);
    }
    return old;
}

// cc: GCC 2.6.3
int SetGraphQueue(int enabled) {
    u8 old = g_psyq_gpu_environment.queue_enabled;
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_graph_queue_format, enabled);
    if (enabled != g_psyq_gpu_environment.queue_enabled) {
        g_psyq_gpu_dispatch->reset(1);
        g_psyq_gpu_environment.queue_enabled = enabled;
        DMACallback(PSYQ_DMA_GPU_CHANNEL, 0);
    }
    return old;
}

// cc: GCC 2.6.3
int SetGraphReverse(int mode) {
    u8 old = g_psyq_gpu_environment.reversed;
    if (g_psyq_gpu_environment.debug_level >= 2)
        g_psyq_gpu_printf(g_psyq_gpu_graph_reverse_format, mode);
    g_psyq_gpu_environment.reversed = mode;
    g_psyq_gpu_dispatch->control(g_psyq_gpu_dispatch->cached_control(PSYQ_GPU_GP1_DISPLAY_MODE)
        | (g_psyq_gpu_environment.reversed ? PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DISPLAY_MODE) | PSYQ_GPU_DISPLAY_REVERSE
                                           : PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DISPLAY_MODE)));
    if (g_psyq_gpu_environment.graph_type == 2)
        g_psyq_gpu_dispatch->control(g_psyq_gpu_environment.reversed
                ? PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_VRAM_SIZE_V1) | 0x501
                : PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_VRAM_SIZE_V1) | 0x504);
    return old;
}

// cc: GCC 2.6.3
void SetLineF2(LINE_F2* primitive) {
    setLineF2(primitive);
}

// cc: GCC 2.6.3
void SetLineF3(LINE_F3* primitive) {
    setLineF3(primitive);
}

// cc: GCC 2.6.3
void SetLineF4(LINE_F4* primitive) {
    setLineF4(primitive);
}

// cc: GCC 2.6.3
void SetLineG2(LINE_G2* primitive) {
    setLineG2(primitive);
}

// cc: GCC 2.6.3
void SetLineG3(LINE_G3* primitive) {
    setlen(primitive, PSYQ_GPU_PACKET_WORDS(LINE_G3));
    setcode(primitive, PSYQ_GPU_CODE_LINE_G3);
    primitive->pad = PSYQ_GPU_POLYLINE_END;
}

// cc: GCC 2.6.3
void SetLineG4(LINE_G4* primitive) {
    setlen(primitive, PSYQ_GPU_PACKET_WORDS(LINE_G4));
    setcode(primitive, PSYQ_GPU_CODE_LINE_G4);
    primitive->pad = PSYQ_GPU_POLYLINE_END;
}

// cc: GCC 2.6.3
void SetPolyF3(POLY_F3* primitive) {
    setPolyF3(primitive);
}

// cc: GCC 2.6.3
void SetPolyF4(POLY_F4* primitive) {
    setPolyF4(primitive);
}

// cc: GCC 2.6.3
void SetPolyFT3(POLY_FT3* primitive) {
    setPolyFT3(primitive);
}

// cc: GCC 2.6.3
void SetPolyFT4(POLY_FT4* primitive) {
    setPolyFT4(primitive);
}

// cc: GCC 2.6.3
void SetPolyG3(POLY_G3* primitive) {
    setPolyG3(primitive);
}

// cc: GCC 2.6.3
void SetPolyG4(POLY_G4* primitive) {
    setPolyG4(primitive);
}

// cc: GCC 2.6.3
void SetPolyGT3(POLY_GT3* primitive) {
    setPolyGT3(primitive);
}

// cc: GCC 2.6.3
void SetPolyGT4(POLY_GT4* primitive) {
    setPolyGT4(primitive);
}

// cc: GCC 2.6.3
void SetPriority(DR_PRIO* packet, int test_mask, int set_mask) {
    setlen(packet, PSYQ_GPU_PACKET_WORDS(DR_PRIO));
    packet->code[0] = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MASK) | (test_mask ? PSYQ_GPU_MASK_TEST : 0)
        | (set_mask ? PSYQ_GPU_MASK_SET : 0);
    packet->code[1] = 0;
}

// cc: GCC 2.6.3
void SetSemiTrans(void* primitive, int enabled) {
    setSemiTrans(primitive, enabled);
}

// cc: GCC 2.6.3
void SetShadeTex(void* primitive, int enabled) {
    setShadeTex(primitive, enabled);
}

// cc: GCC 2.6.3
void SetSprt(SPRT* primitive) {
    setSprt(primitive);
}

// cc: GCC 2.6.3
void SetSprt16(SPRT_16* primitive) {
    setSprt16(primitive);
}

// cc: GCC 2.6.3
void SetSprt8(SPRT_8* primitive) {
    setSprt8(primitive);
}

// cc: GCC 2.6.3
void SetTexWindow(DR_TWIN* packet, RECT* window) {
    setlen(packet, PSYQ_GPU_PACKET_WORDS(DR_TWIN));
    packet->code[0] = get_tw(window);
    packet->code[1] = 0;
}

// cc: GCC 2.6.3
void SetTile(TILE* primitive) {
    setTile(primitive);
}

// cc: GCC 2.6.3
void SetTile1(TILE_1* primitive) {
    setTile1(primitive);
}

// cc: GCC 2.6.3
void SetTile16(TILE_16* primitive) {
    setTile16(primitive);
}

// cc: GCC 2.6.3
void SetTile8(TILE_8* primitive) {
    setTile8(primitive);
}

// cc: GCC 2.6.3
void TermPrim(void* primitive) {
    termPrim(primitive);
}

// cc: GCC 2.6.3
int _addque(psyq_gpu_operation_t operation, void* source, u32 argument) {
    return _addque2(operation, source, 0, argument);
}

// cc: GCC 2.6.3
int _addque2(psyq_gpu_operation_t operation, void* source, int copy_size, u32 argument) {
    int i;
    int interrupt_mask;
    /* Ordinary field accesses fold the store address and move queue reads ahead of it. */
    volatile s32* completion_pending;
    set_alarm();
    while (((_qin + 1) & PSYQ_GPU_QUEUE_INDEX_MASK) == _qout) {
        if (get_alarm())
            return -1;
        _exeque();
    }
    interrupt_mask = SetIntrMask(0);
    completion_pending = &g_psyq_gpu_environment.completion_pending;
    *completion_pending = 1;
    g_psyq_gpu_enqueue_interrupt_mask = interrupt_mask;
    if (!(*(volatile u8*)&g_psyq_gpu_environment.queue_enabled)
        || (_qin == _qout && !(*g_psyq_gpu_dma_chcr & PSYQ_DMA_BUSY)
            && !(*(volatile psyq_interrupt_callback_t*)&g_psyq_gpu_environment.draw_sync_callback))) {
        while (!(*g_psyq_gpu_gp1_port & PSYQ_GPU_STATUS_READY_COMMAND))
            ;
        operation(source, argument);
        _qlog.operation = operation;
        _qlog.source = source;
        _qlog.argument = argument;
        SetIntrMask(g_psyq_gpu_enqueue_interrupt_mask);
        return 0;
    }
    DMACallback(PSYQ_DMA_GPU_CHANNEL, _exeque);
    if (copy_size) {
        for (i = 0; i < copy_size / 4; i++)
            _que[_qin].packet_words[i] = ((u32*)source)[i];
        _que[_qin].request.source = _que[_qin].packet_words;
    } else
        _que[_qin].request.source = source;
    _que[_qin].request.argument = argument;
    _que[_qin].request.operation = operation;
    _qin = (_qin + 1) & PSYQ_GPU_QUEUE_INDEX_MASK;
    SetIntrMask(g_psyq_gpu_enqueue_interrupt_mask);
    _exeque();
    return (_qin - _qout) & PSYQ_GPU_QUEUE_INDEX_MASK;
}

// cc: GCC 2.6.3
int _clr(RECT* rect, u32 color) {
    extern volatile psyq_gpu_environment_t g_psyq_gpu_environment; /* An unqualified RAM view removes native 16-bit
                                                                      normalization in the bounds clamps. */
    limitRange(rect->w, 0, g_psyq_gpu_environment.vram_width - 1);
    limitRange(rect->h, 0, g_psyq_gpu_environment.vram_height - 1);
    if ((rect->x & 63) || (rect->w & 63)) {
        /* A tile under a full draw area and zero offset, then a second packet that restores the three settings. */
        g_psyq_gpu_clear_packet.tile.tag = ((u32)&g_psyq_gpu_clear_restore & PSYQ_GPU_DMA_ADDRESS_MASK)
            | (PSYQ_GPU_PACKET_WORDS(psyq_gpu_clear_tile_packet_t) << 24);
        g_psyq_gpu_clear_packet.tile.draw_area_top_left = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_TOP_LEFT);
        g_psyq_gpu_clear_packet.tile.draw_area_bottom_right
            = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_BOTTOM_RIGHT) | PSYQ_GPU_PARAMETER_MASK;
        g_psyq_gpu_clear_packet.tile.draw_offset = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_OFFSET);
        g_psyq_gpu_clear_packet.tile.draw_mask = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MASK);
        g_psyq_gpu_clear_packet.tile.tile_color
            = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_TILE) | (color & PSYQ_GPU_RGB_MASK);
        /* Whole RECT assignment emits unaligned pairs instead of the native 32-bit GPU transfers. */
        g_psyq_gpu_clear_packet.tile.xy = *(u32*)&rect->x;
        g_psyq_gpu_clear_packet.tile.wh = *(u32*)&rect->w;
        g_psyq_gpu_clear_restore.area.tag
            = (PSYQ_GPU_PACKET_WORDS(psyq_gpu_clear_restore_packet_t) << 24) | PSYQ_GPU_DMA_END;
        g_psyq_gpu_clear_restore.area.code[0]
            = _param(PSYQ_GPU_INFO_DRAW_AREA_TOP_LEFT) | PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_TOP_LEFT);
        g_psyq_gpu_clear_restore.area.code[1] = _param(PSYQ_GPU_INFO_DRAW_AREA_BOTTOM_RIGHT)
            | PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_BOTTOM_RIGHT);
        g_psyq_gpu_clear_restore.draw_offset
            = _param(PSYQ_GPU_INFO_DRAW_OFFSET) | PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_OFFSET);
    } else {
        g_psyq_gpu_clear_packet.fill.tag
            = (PSYQ_GPU_PACKET_WORDS(psyq_gpu_clear_fill_packet_t) << 24) | PSYQ_GPU_DMA_END;
        g_psyq_gpu_clear_packet.fill.draw_mask = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MASK);
        g_psyq_gpu_clear_packet.fill.fill_color
            = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_BLOCK_FILL) | (color & PSYQ_GPU_RGB_MASK);
        /* Whole RECT assignment emits unaligned pairs instead of the native 32-bit GPU transfers. */
        g_psyq_gpu_clear_packet.fill.xy = *(u32*)&rect->x;
        g_psyq_gpu_clear_packet.fill.wh = *(u32*)&rect->w;
    }
    _cwc((u32*)&g_psyq_gpu_clear_packet);
    return 0;
}

// cc: GCC 2.6.3
void _ctl(u32 command) {
    *g_psyq_gpu_gp1_port = command;
    g_psyq_gpu_gp1_cache[command >> 24] = command;
}

// cc: GCC 2.6.3
int _cwb(u32* commands, int count) {
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DMA_DIRECTION);
    while (count--) {
        *g_psyq_gpu_gp0_port = *commands++;
    }
    return 0;
}

// cc: GCC 2.6.3
void _cwc(u32* ot) {
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DMA_DIRECTION) | PSYQ_GPU_DMA_REQUEST_WRITE;
    *g_psyq_gpu_dma_madr = (u32)ot;
    *g_psyq_gpu_dma_bcr = 0;
    *g_psyq_gpu_dma_chcr = PSYQ_DMA_BUSY | PSYQ_DMA_MODE_LINKED_LIST | PSYQ_DMA_TO_DEVICE;
}

// cc: GCC 2.6.3
int _drs(RECT* rect, u32* data) {
    extern volatile psyq_gpu_environment_t g_psyq_gpu_environment; /* An unqualified RAM view removes native 16-bit
                                                                      normalization in the bounds clamps. */
    int size;
    int blocks;
    int rest;
    set_alarm();
    limitRange(rect->w, 0, g_psyq_gpu_environment.vram_width);
    limitRange(rect->h, 0, g_psyq_gpu_environment.vram_height);
    size = (rect->w * rect->h + 1) / 2;
    /* This overwritten value keeps the native register copy before the remainder calculation. */
    rest = size >> 4;
    if (size <= 0)
        return -1;
    rest = size - ((size >> 4) << 4);
    blocks = size >> 4;
    while (!(*g_psyq_gpu_gp1_port & PSYQ_GPU_STATUS_READY_COMMAND)) {
        if (get_alarm())
            return -1;
    }
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DMA_DIRECTION);
    *g_psyq_gpu_gp0_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_CLEAR_CACHE);
    *g_psyq_gpu_gp0_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_VRAM_TO_CPU);
    /* Component packing replaces the retail 32-bit GPU loads with 16-bit loads. */
    *g_psyq_gpu_gp0_port = *(u32*)&rect->x;
    *g_psyq_gpu_gp0_port = *(u32*)&rect->w;
    while (!(*g_psyq_gpu_gp1_port & PSYQ_GPU_STATUS_READ_DATA_READY)) {
        if (get_alarm())
            return -1;
    }
    while (rest--) {
        *data++ = *g_psyq_gpu_gp0_port;
    }
    if (blocks) {
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DMA_DIRECTION) | PSYQ_GPU_DMA_REQUEST_READ;
        *g_psyq_gpu_dma_madr = (u32)data;
        *g_psyq_gpu_dma_bcr = (blocks << 16) | PSYQ_GPU_DMA_IMAGE_BLOCK_WORDS;
        *g_psyq_gpu_dma_chcr = PSYQ_DMA_BUSY | PSYQ_DMA_MODE_REQUEST;
    }
    return 0;
}

// cc: GCC 2.6.3
int _dws(RECT* rect, u32* data) {
    extern volatile psyq_gpu_environment_t g_psyq_gpu_environment; /* An unqualified RAM view removes native 16-bit
                                                                      normalization in the bounds clamps. */
    int size;
    int blocks;
    int special; /* The zero selector retains a native branch and an extra saved register. */
    int rest;
    set_alarm();
    special = 0;
    limitRange(rect->w, 0, g_psyq_gpu_environment.vram_width);
    limitRange(rect->h, 0, g_psyq_gpu_environment.vram_height);
    size = (rect->w * rect->h + 1) / 2;
    /* This overwritten value keeps the native register copy before the remainder calculation. */
    rest = size >> 4;
    if (size <= 0)
        return -1;
    rest = size - ((size >> 4) << 4);
    blocks = size >> 4;
    while (!(*g_psyq_gpu_gp1_port & PSYQ_GPU_STATUS_READY_COMMAND)) {
        if (get_alarm())
            return -1;
    }
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DMA_DIRECTION);
    *g_psyq_gpu_gp0_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_CLEAR_CACHE);
    *g_psyq_gpu_gp0_port = special ? 0xb0000000 : PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_CPU_TO_VRAM);
    /* Component packing replaces the retail 32-bit GPU loads with 16-bit loads. */
    *g_psyq_gpu_gp0_port = *(u32*)&rect->x;
    *g_psyq_gpu_gp0_port = *(u32*)&rect->w;
    while (rest--) {
        *g_psyq_gpu_gp0_port = *data++;
    }
    if (blocks) {
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_DMA_DIRECTION) | PSYQ_GPU_DMA_REQUEST_WRITE;
        *g_psyq_gpu_dma_madr = (u32)data;
        *g_psyq_gpu_dma_bcr = (blocks << 16) | PSYQ_GPU_DMA_IMAGE_BLOCK_WORDS;
        *g_psyq_gpu_dma_chcr = PSYQ_DMA_BUSY | PSYQ_DMA_MODE_REQUEST | PSYQ_DMA_TO_DEVICE;
    }
    return 0;
}

// cc: GCC 2.6.3
int _exeque(void) {
    if (*g_psyq_gpu_dma_chcr & PSYQ_DMA_BUSY)
        return 1;
    g_psyq_gpu_queue_interrupt_mask = SetIntrMask(0);
    while (_qin != _qout && !(*g_psyq_gpu_dma_chcr & PSYQ_DMA_BUSY)) {
        if (((_qout + 1) & PSYQ_GPU_QUEUE_INDEX_MASK) == _qin
            && !(*(volatile psyq_interrupt_callback_t*)&g_psyq_gpu_environment.draw_sync_callback))
            DMACallback(PSYQ_DMA_GPU_CHANNEL, 0);
        while (!(*g_psyq_gpu_gp1_port & PSYQ_GPU_STATUS_READY_COMMAND))
            ;
        _que[_qout].request.operation(_que[_qout].request.source, _que[_qout].request.argument);
        _qlog.operation = _que[_qout].request.operation;
        _qlog.source = _que[_qout].request.source;
        _qlog.argument = _que[_qout].request.argument;
        _qout = (_qout + 1) & PSYQ_GPU_QUEUE_INDEX_MASK;
    }
    SetIntrMask(g_psyq_gpu_queue_interrupt_mask);
    /* Ordinary field accesses move the completion store and omit the callback reload. */
    if (_qin == _qout && !(*g_psyq_gpu_dma_chcr & PSYQ_DMA_BUSY)
        && (*(volatile s32*)&g_psyq_gpu_environment.completion_pending)
        && (*(volatile psyq_interrupt_callback_t*)&g_psyq_gpu_environment.draw_sync_callback)) {
        (*(volatile s32*)&g_psyq_gpu_environment.completion_pending) = 0;
        (*(volatile psyq_interrupt_callback_t*)&g_psyq_gpu_environment.draw_sync_callback)();
    }
    return (_qin - _qout) & PSYQ_GPU_QUEUE_INDEX_MASK;
}

// cc: GCC 2.6.3
u32 _getctl(int command) {
    return g_psyq_gpu_gp1_cache[command];
}

// cc: GCC 2.6.3
int _otc(u32* ot, int count) {
    u32* position = ot;
    int final_offset;
    *g_psyq_gpu_dma_dpcr |= PSYQ_DMA_OTC_ENABLE;
    *g_psyq_gpu_otc_dma_chcr = 0;
    /* Typed entry arithmetic moves the final subtraction after the base addition. */
    final_offset = count * 4 - 4;
    position = (u32*)((u8*)position + final_offset);
    *g_psyq_gpu_otc_dma_madr = (u32)position;
    *g_psyq_gpu_otc_dma_bcr = count;
    *g_psyq_gpu_otc_dma_chcr = PSYQ_DMA_BUSY | PSYQ_DMA_TRIGGER | PSYQ_DMA_ADDRESS_DECREMENT;
    set_alarm();
    while (*g_psyq_gpu_otc_dma_chcr & PSYQ_DMA_BUSY) {
        if (get_alarm())
            return -1;
    }
    return count;
}

// cc: GCC 2.6.3
u32 _param(int command) {
    *g_psyq_gpu_gp1_port = command | PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_GET_INFO);
    return *g_psyq_gpu_gp0_port & PSYQ_GPU_PARAMETER_MASK;
}

// cc: GCC 2.6.3
int _reset(int mode) {
    int mask = SetIntrMask(0);
    int tail;
    _qout = 0; /* Queue indices are observed by DMA interrupt callbacks. */
    tail = _qout;
    g_psyq_gpu_reset_interrupt_mask = mask;
    _qin = tail;
    switch (mode & 7) {
    case 0:
        *g_psyq_gpu_dma_chcr = PSYQ_DMA_MODE_LINKED_LIST | PSYQ_DMA_TO_DEVICE;
        *g_psyq_gpu_dma_dpcr |= PSYQ_DMA_GPU_ENABLE;
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_RESET);
        psyq_gpu_memset(g_psyq_gpu_gp1_cache, 0, sizeof(g_psyq_gpu_gp1_cache));
        psyq_gpu_memset(_que, 0, sizeof(_que));
        break;
    case 1:
        *g_psyq_gpu_dma_chcr = PSYQ_DMA_MODE_LINKED_LIST | PSYQ_DMA_TO_DEVICE;
        *g_psyq_gpu_dma_dpcr |= PSYQ_DMA_GPU_ENABLE;
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_ACK_IRQ);
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_RESET_BUFFER);
        break;
    }
    SetIntrMask(g_psyq_gpu_reset_interrupt_mask);
    if ((mode & 7) == 0)
        return psyq_gpu_detect_type(mode);
    return 0;
}

// cc: GCC 2.6.3
u32 _status(void) {
    return *g_psyq_gpu_gp1_port;
}

// cc: GCC 2.6.3
int _sync(int mode) {
    int count;
    if (!mode) {
        set_alarm();
        while (_qin != _qout) {
            _exeque();
            if (get_alarm())
                return -1;
        }
        while ((*g_psyq_gpu_dma_chcr & PSYQ_DMA_BUSY) || !(*g_psyq_gpu_gp1_port & PSYQ_GPU_STATUS_READY_COMMAND)) {
            if (get_alarm())
                return -1;
        }
        return 0;
    }
    count = (_qin - _qout) & PSYQ_GPU_QUEUE_INDEX_MASK;
    if (count)
        _exeque();
    if ((*g_psyq_gpu_dma_chcr & PSYQ_DMA_BUSY) || !(*g_psyq_gpu_gp1_port & PSYQ_GPU_STATUS_READY_COMMAND)) {
        return count ? count : 1;
    }
    return count;
}

// cc: GCC 2.6.3
void checkRECT(const char* name, RECT* rect) {
    switch (g_psyq_gpu_environment.debug_level) {
    case 1:
        if (rect->w > g_psyq_gpu_environment.vram_width || rect->w + rect->x > g_psyq_gpu_environment.vram_width
            || rect->y > g_psyq_gpu_environment.vram_height || rect->y + rect->h > g_psyq_gpu_environment.vram_height
            || rect->w <= 0 || rect->x < 0 || rect->y < 0 || rect->h <= 0) {
            g_psyq_gpu_printf(g_psyq_gpu_bad_rectangle_format, name);
            g_psyq_gpu_printf(g_psyq_gpu_rectangle_format, rect->x, rect->y, rect->w, rect->h);
        }
        break;
    case 2:
        g_psyq_gpu_printf(g_psyq_gpu_rectangle_operation_format, name);
        g_psyq_gpu_printf(g_psyq_gpu_rectangle_format, rect->x, rect->y, rect->w, rect->h);
        break;
    }
}

// cc: GCC 2.6.3
int get_alarm(void) {
    if (VSync(-1) > g_psyq_gpu_sync_deadline || g_psyq_gpu_sync_poll_count++ > 0x000f0000) {
        *g_psyq_gpu_gp1_port; /* Retail reads the status once and discards it. */
        printf(g_psyq_gpu_timeout_state_format, (_qin - _qout) & PSYQ_GPU_QUEUE_INDEX_MASK, *g_psyq_gpu_gp1_port,
            *g_psyq_gpu_dma_chcr, *g_psyq_gpu_dma_madr);
        printf(g_psyq_gpu_timeout_operation_format, _qlog.operation, _qlog.source, _qlog.argument);
        g_psyq_gpu_reset_interrupt_mask = SetIntrMask(0);
        _qin = _qout = 0;
        *g_psyq_gpu_dma_chcr = PSYQ_DMA_MODE_LINKED_LIST | PSYQ_DMA_TO_DEVICE;
        *g_psyq_gpu_dma_dpcr |= PSYQ_DMA_GPU_ENABLE;
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_ACK_IRQ);
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_RESET_BUFFER);
        SetIntrMask(g_psyq_gpu_reset_interrupt_mask);
        return -1;
    }
    return 0;
}

// cc: GCC 2.6.3
u32 get_ce(s16 x, s16 y) {
    extern volatile psyq_gpu_environment_t
        g_psyq_gpu_environment; /* An unqualified RAM view removes the native clamp sign-extension steps. */
    limitRange(x, 0, g_psyq_gpu_environment.vram_width - 1);
    limitRange(y, 0, g_psyq_gpu_environment.vram_height - 1);
    if (g_psyq_gpu_environment.graph_type == 1 || g_psyq_gpu_environment.graph_type == 2)
        return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_BOTTOM_RIGHT) | ((y & 0xfff) << 12) | (x & 0xfff);
    return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_BOTTOM_RIGHT) | ((y & 0x3ff) << 10) | (x & 0x3ff);
}

// cc: GCC 2.6.3
u32 get_cs(s16 x, s16 y) {
    extern volatile psyq_gpu_environment_t
        g_psyq_gpu_environment; /* An unqualified RAM view removes the native clamp sign-extension steps. */
    limitRange(x, 0, g_psyq_gpu_environment.vram_width - 1);
    limitRange(y, 0, g_psyq_gpu_environment.vram_height - 1);
    if (g_psyq_gpu_environment.graph_type == 1 || g_psyq_gpu_environment.graph_type == 2)
        return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_TOP_LEFT) | ((y & 0xfff) << 12) | (x & 0xfff);
    return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_AREA_TOP_LEFT) | ((y & 0x3ff) << 10) | (x & 0x3ff);
}

// cc: GCC 2.6.3
int get_dx(RECT* rect) {
    /* The volatile view preserves separate graph-type address construction. */
    volatile psyq_gpu_environment_t* environment = &g_psyq_gpu_environment;
    switch (environment->graph_type) {
    case 1:
        return environment->reversed ? 1024 - rect->x - rect->w : rect->x;
    case 2:
        return environment->reversed ? 1024 - rect->x - rect->w / 2 : rect->x / 2;
    }
    return rect->x;
}

// cc: GCC 2.6.3
u32 get_mode(int dfe, int dtd, u16 tpage) {
    /* The volatile view preserves separate graph-type address construction. */
    volatile psyq_gpu_environment_t* environment = &g_psyq_gpu_environment;
    u8 graph_type;
    graph_type = environment->graph_type;
    if (graph_type == 1 || graph_type == 2)
        return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MODE) | (dtd ? 0x800 : 0) | (dfe ? 0x1000 : 0)
            | (tpage & 0x27ff);
    return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MODE) | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}

// cc: GCC 2.6.3
u32 get_ofs(s16 x, s16 y) {
    /* The volatile view preserves separate graph-type address construction. */
    volatile psyq_gpu_environment_t* environment = &g_psyq_gpu_environment;
    u8 graph_type = environment->graph_type;
    if (graph_type == 1 || graph_type == 2)
        return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_OFFSET) | ((y & 0xfff) << 12) | (x & 0xfff);
    return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_OFFSET) | ((y & 0x7ff) << 11) | (x & 0x7ff);
}

// cc: GCC 2.6.3
u32 get_tw(RECT* rect) {
    /* Scalar locals remove the native stack stores and reloads of these command components. */
    struct {
        u32 x_offset;
        u32 y_offset;
        u32 x_mask;
        u32 y_mask;
    } window;
    if (rect) {
        window.x_offset = (rect->x & 0xff) >> 3;
        window.x_mask = (-rect->w & 0xff) >> 3;
        window.y_offset = (rect->y & 0xff) >> 3;
        window.y_mask = (-rect->h & 0xff) >> 3;
        return PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_TEXTURE_WINDOW) | (window.y_offset << 15) | (window.x_offset << 10)
            | (window.y_mask << 5) | window.x_mask;
    }
    return 0;
}

// cc: GCC 2.6.3
int psyq_gpu_decode_tim(u32* tim, TIM_IMAGE* image) {
    /* One 32-bit cursor preserves the retail allocation; a separate block pointer adds a copy. */
    int palette_words;
    if (*tim++ != PSYQ_TIM_ID) {
        return -1;
    }
    image->mode = *tim++;
    if (GetGraphDebug() == 2) {
        printf(g_psyq_gpu_tim_id_format, PSYQ_TIM_ID);
    }
    if (GetGraphDebug() == 2) {
        printf(g_psyq_gpu_tim_mode_format, image->mode);
    }
    if (GetGraphDebug() == 2) {
        printf(g_psyq_gpu_tim_address_format, tim);
    }
    if (image->mode & PSYQ_TIM_HAS_CLUT) {
        palette_words = ((psyq_tim_block_t*)tim)->size_bytes >> 2;
        image->crect = &((psyq_tim_block_t*)tim)->rect;
        image->caddr = ((psyq_tim_block_t*)tim)->data;
        tim += palette_words;
    } else {
        palette_words = 0;
        image->crect = 0;
        image->caddr = 0;
    }
    {
        u32 size = ((psyq_tim_block_t*)tim)->size_bytes;
        image->prect = &((psyq_tim_block_t*)tim)->rect;
        image->paddr = ((psyq_tim_block_t*)tim)->data;
        size >>= 2;
        size += 2;
        return palette_words + size;
    }
}

// cc: GCC 2.6.3
int psyq_gpu_decode_tmd_primitive(const psyq_tmd_packet_t* packet, TMD_PRIM* primitive) {
    memset(primitive, 0, sizeof(*primitive));
    primitive->id = packet->id;
    switch (primitive->id & ~PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_SEMI_TRANSPARENT)) {
    case PSYQ_TMD_PACKET_F3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f3_lit_name);
        setRGB0(primitive, packet->f3_lit.r0, packet->f3_lit.g0, packet->f3_lit.b0);
        setRGB1(primitive, packet->f3_lit.r0, packet->f3_lit.g0, packet->f3_lit.b0);
        setRGB2(primitive, packet->f3_lit.r0, packet->f3_lit.g0, packet->f3_lit.b0);
        primitive->vert0 = packet->f3_lit.v0;
        primitive->vert1 = packet->f3_lit.v1;
        primitive->vert2 = packet->f3_lit.v2;
        primitive->norm0 = packet->f3_lit.n0;
        primitive->norm1 = packet->f3_lit.n0;
        primitive->norm2 = packet->f3_lit.n0;
        return sizeof(packet->f3_lit);
    case PSYQ_TMD_PACKET_G3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g3_lit_name);
        setRGB0(primitive, packet->g3_lit.r0, packet->g3_lit.g0, packet->g3_lit.b0);
        setRGB1(primitive, packet->g3_lit.r0, packet->g3_lit.g0, packet->g3_lit.b0);
        setRGB2(primitive, packet->g3_lit.r0, packet->g3_lit.g0, packet->g3_lit.b0);
        primitive->vert0 = packet->g3_lit.v0;
        primitive->vert1 = packet->g3_lit.v1;
        primitive->vert2 = packet->g3_lit.v2;
        primitive->norm0 = packet->g3_lit.n0;
        primitive->norm1 = packet->g3_lit.n1;
        primitive->norm2 = packet->g3_lit.n2;
        return sizeof(packet->g3_lit);
    case PSYQ_TMD_PACKET_FT3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft3_lit_name);
        primitive->tpage = packet->ft3_lit.tpage;
        primitive->clut = packet->ft3_lit.clut;
        setUV3(primitive, packet->ft3_lit.tu0, packet->ft3_lit.tv0, packet->ft3_lit.tu1, packet->ft3_lit.tv1,
            packet->ft3_lit.tu2, packet->ft3_lit.tv2);
        primitive->vert0 = packet->ft3_lit.v0;
        primitive->vert1 = packet->ft3_lit.v1;
        primitive->vert2 = packet->ft3_lit.v2;
        primitive->norm0 = packet->ft3_lit.n0;
        primitive->norm1 = packet->ft3_lit.n0;
        primitive->norm2 = packet->ft3_lit.n0;
        return sizeof(packet->ft3_lit);
    case PSYQ_TMD_PACKET_GT3_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt3_lit_name);
        primitive->tpage = packet->gt3_lit.tpage;
        primitive->clut = packet->gt3_lit.clut;
        setUV3(primitive, packet->gt3_lit.tu0, packet->gt3_lit.tv0, packet->gt3_lit.tu1, packet->gt3_lit.tv1,
            packet->gt3_lit.tu2, packet->gt3_lit.tv2);
        primitive->vert0 = packet->gt3_lit.v0;
        primitive->vert1 = packet->gt3_lit.v1;
        primitive->vert2 = packet->gt3_lit.v2;
        primitive->norm0 = packet->gt3_lit.n0;
        primitive->norm1 = packet->gt3_lit.n1;
        primitive->norm2 = packet->gt3_lit.n2;
        return sizeof(packet->gt3_lit);
    case PSYQ_TMD_PACKET_F3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f3_name);
        setRGB0(primitive, packet->f3.r0, packet->f3.g0, packet->f3.b0);
        setRGB1(primitive, packet->f3.r0, packet->f3.g0, packet->f3.b0);
        setRGB2(primitive, packet->f3.r0, packet->f3.g0, packet->f3.b0);
        primitive->vert0 = packet->f3.v0;
        primitive->vert1 = packet->f3.v1;
        primitive->vert2 = packet->f3.v2;
        return sizeof(packet->f3);
    case PSYQ_TMD_PACKET_G3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g3_name);
        setRGB0(primitive, packet->g3.r0, packet->g3.g0, packet->g3.b0);
        setRGB1(primitive, packet->g3.r1, packet->g3.g1, packet->g3.b1);
        setRGB2(primitive, packet->g3.r2, packet->g3.g2, packet->g3.b2);
        primitive->vert0 = packet->g3.v0;
        primitive->vert1 = packet->g3.v1;
        primitive->vert2 = packet->g3.v2;
        return sizeof(packet->g3);
    case PSYQ_TMD_PACKET_FT3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft3_name);
        primitive->tpage = packet->ft3.tpage;
        primitive->clut = packet->ft3.clut;
        setUV3(primitive, packet->ft3.tu0, packet->ft3.tv0, packet->ft3.tu1, packet->ft3.tv1, packet->ft3.tu2,
            packet->ft3.tv2);
        setRGB0(primitive, packet->ft3.r0, packet->ft3.g0, packet->ft3.b0);
        setRGB1(primitive, packet->ft3.r0, packet->ft3.g0, packet->ft3.b0);
        setRGB2(primitive, packet->ft3.r0, packet->ft3.g0, packet->ft3.b0);
        primitive->vert0 = packet->ft3.v0;
        primitive->vert1 = packet->ft3.v1;
        primitive->vert2 = packet->ft3.v2;
        return sizeof(packet->ft3);
    case PSYQ_TMD_PACKET_GT3:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt3_name);
        primitive->tpage = packet->gt3.tpage;
        primitive->clut = packet->gt3.clut;
        setUV3(primitive, packet->gt3.tu0, packet->gt3.tv0, packet->gt3.tu1, packet->gt3.tv1, packet->gt3.tu2,
            packet->gt3.tv2);
        primitive->vert0 = packet->gt3.v0;
        primitive->vert1 = packet->gt3.v1;
        primitive->vert2 = packet->gt3.v2;
        setRGB0(primitive, packet->gt3.r0, packet->gt3.g0, packet->gt3.b0);
        setRGB1(primitive, packet->gt3.r1, packet->gt3.g1, packet->gt3.b1);
        setRGB2(primitive, packet->gt3.r2, packet->gt3.g2, packet->gt3.b2);
        return sizeof(packet->gt3);
    case PSYQ_TMD_PACKET_F4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f4_lit_name);
        setRGB0(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        setRGB1(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        setRGB2(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        setRGB3(primitive, packet->f4_lit.r0, packet->f4_lit.g0, packet->f4_lit.b0);
        primitive->vert0 = packet->f4_lit.v0;
        primitive->vert1 = packet->f4_lit.v1;
        primitive->vert2 = packet->f4_lit.v2;
        primitive->vert3 = packet->f4_lit.v3;
        primitive->norm0 = packet->f4_lit.n0;
        primitive->norm1 = packet->f4_lit.n0;
        primitive->norm2 = packet->f4_lit.n0;
        primitive->norm3 = packet->f4_lit.n0;
        return sizeof(packet->f4_lit);
    case PSYQ_TMD_PACKET_G4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g4_lit_name);
        setRGB0(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        setRGB1(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        setRGB2(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        setRGB3(primitive, packet->g4_lit.r0, packet->g4_lit.g0, packet->g4_lit.b0);
        primitive->vert0 = packet->g4_lit.v0;
        primitive->vert1 = packet->g4_lit.v1;
        primitive->vert2 = packet->g4_lit.v2;
        primitive->vert3 = packet->g4_lit.v3;
        primitive->norm0 = packet->g4_lit.n0;
        primitive->norm1 = packet->g4_lit.n1;
        primitive->norm2 = packet->g4_lit.n2;
        primitive->norm3 = packet->g4_lit.n3;
        return sizeof(packet->g4_lit);
    case PSYQ_TMD_PACKET_FT4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft4_lit_name);
        primitive->tpage = packet->ft4_lit.tpage;
        primitive->clut = packet->ft4_lit.clut;
        setUV4(primitive, packet->ft4_lit.tu0, packet->ft4_lit.tv0, packet->ft4_lit.tu1, packet->ft4_lit.tv1,
            packet->ft4_lit.tu2, packet->ft4_lit.tv2, packet->ft4_lit.tu3, packet->ft4_lit.tv3);
        primitive->vert0 = packet->ft4_lit.v0;
        primitive->vert1 = packet->ft4_lit.v1;
        primitive->vert2 = packet->ft4_lit.v2;
        primitive->vert3 = packet->ft4_lit.v3;
        primitive->norm0 = packet->ft4_lit.n0;
        primitive->norm1 = packet->ft4_lit.n0;
        primitive->norm2 = packet->ft4_lit.n0;
        primitive->norm3 = packet->ft4_lit.n0;
        return sizeof(packet->ft4_lit);
    case PSYQ_TMD_PACKET_GT4_LIT:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt4_lit_name);
        primitive->tpage = packet->gt4_lit.tpage;
        primitive->clut = packet->gt4_lit.clut;
        setUV4(primitive, packet->gt4_lit.tu0, packet->gt4_lit.tv0, packet->gt4_lit.tu1, packet->gt4_lit.tv1,
            packet->gt4_lit.tu2, packet->gt4_lit.tv2, packet->gt4_lit.tu3, packet->gt4_lit.tv3);
        primitive->vert0 = packet->gt4_lit.v0;
        primitive->vert1 = packet->gt4_lit.v1;
        primitive->vert2 = packet->gt4_lit.v2;
        primitive->vert3 = packet->gt4_lit.v3;
        primitive->norm0 = packet->gt4_lit.n0;
        primitive->norm1 = packet->gt4_lit.n1;
        primitive->norm2 = packet->gt4_lit.n2;
        primitive->norm3 = packet->gt4_lit.n3;
        return sizeof(packet->gt4_lit);
    case PSYQ_TMD_PACKET_F4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_f4_name);
        setRGB0(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        setRGB1(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        setRGB2(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        setRGB3(primitive, packet->f4.r0, packet->f4.g0, packet->f4.b0);
        primitive->vert0 = packet->f4.v0;
        primitive->vert1 = packet->f4.v1;
        primitive->vert2 = packet->f4.v2;
        primitive->vert3 = packet->f4.v3;
        return sizeof(packet->f4);
    case PSYQ_TMD_PACKET_G4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_g4_name);
        setRGB0(primitive, packet->g4.r0, packet->g4.g0, packet->g4.b0);
        setRGB1(primitive, packet->g4.r1, packet->g4.g1, packet->g4.b1);
        setRGB2(primitive, packet->g4.r2, packet->g4.g2, packet->g4.b2);
        setRGB3(primitive, packet->g4.r3, packet->g4.g3, packet->g4.b3);
        primitive->vert0 = packet->g4.v0;
        primitive->vert1 = packet->g4.v1;
        primitive->vert2 = packet->g4.v2;
        primitive->vert3 = packet->g4.v3;
        return sizeof(packet->g4);
    case PSYQ_TMD_PACKET_FT4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_ft4_name);
        primitive->tpage = packet->ft4.tpage;
        primitive->clut = packet->ft4.clut;
        setUV4(primitive, packet->ft4.tu0, packet->ft4.tv0, packet->ft4.tu1, packet->ft4.tv1, packet->ft4.tu2,
            packet->ft4.tv2, packet->ft4.tu3, packet->ft4.tv3);
        setRGB0(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        setRGB1(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        setRGB2(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        setRGB3(primitive, packet->ft4.r0, packet->ft4.g0, packet->ft4.b0);
        primitive->vert0 = packet->ft4.v0;
        primitive->vert1 = packet->ft4.v1;
        primitive->vert2 = packet->ft4.v2;
        primitive->vert3 = packet->ft4.v3;
        return sizeof(packet->ft4);
    case PSYQ_TMD_PACKET_GT4:
        if (GetGraphDebug() == 2)
            printf(g_psyq_gpu_tmd_gt4_name);
        primitive->tpage = packet->gt4.tpage;
        primitive->clut = packet->gt4.clut;
        setUV4(primitive, packet->gt4.tu0, packet->gt4.tv0, packet->gt4.tu1, packet->gt4.tv1, packet->gt4.tu2,
            packet->gt4.tv2, packet->gt4.tu3, packet->gt4.tv3);
        primitive->vert0 = packet->gt4.v0;
        primitive->vert1 = packet->gt4.v1;
        primitive->vert2 = packet->gt4.v2;
        primitive->vert3 = packet->gt4.v3;
        setRGB0(primitive, packet->gt4.r0, packet->gt4.g0, packet->gt4.b0);
        setRGB1(primitive, packet->gt4.r1, packet->gt4.g1, packet->gt4.b1);
        setRGB2(primitive, packet->gt4.r2, packet->gt4.g2, packet->gt4.b2);
        setRGB3(primitive, packet->gt4.r3, packet->gt4.g3, packet->gt4.b3);
        return sizeof(packet->gt4);
    default:
        printf(
            g_psyq_gpu_unsupported_tmd_format, primitive->id & ~PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_SEMI_TRANSPARENT));
        return -1;
    }
}

// cc: GCC 2.6.3
int psyq_gpu_detect_type(int mode) {
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_GET_INFO) | PSYQ_GPU_INFO_VERSION;
    if ((*g_psyq_gpu_gp0_port & PSYQ_GPU_PARAMETER_MASK) != 2) {
        *g_psyq_gpu_gp0_port
            = (PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MODE) | 0x1000U) | (*g_psyq_gpu_gp1_port & 0x3fff);
        *g_psyq_gpu_gp0_port;
        if (!(*g_psyq_gpu_gp1_port & 0x1000))
            return 0;
        if (!(mode & 8))
            return 1;
        *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_VRAM_SIZE_V1) | 0x504U;
        return 2;
    }
    if (!(mode & 8))
        return 3;
    *g_psyq_gpu_gp1_port = PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_GP1_VRAM_SIZE) | PSYQ_GPU_VRAM_2MB;
    return 4;
}

// cc: GCC 2.6.3
void psyq_gpu_memset(void* destination, int value, int size) {
    u8* p = destination;
    while (size--) {
        *p++ = value;
    }
}

// cc: GCC 2.6.3
int psyq_gpu_open_tmd_object(
    psyq_tmd_header_t* header, int object_index, psyq_tmd_packet_t** primitive, SVECTOR** vertices, SVECTOR** normals) {
    psyq_tmd_object_t* objects = header->objects;
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_decode_message);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_object_format, header->id, header->flags, header->object_count, object_index);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_vertices_format, objects[object_index].vertex_offset, objects[object_index].vertex_count);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_normals_format, objects[object_index].normal_offset, objects[object_index].normal_count);
    if (GetGraphDebug() == 2)
        printf(g_psyq_gpu_tmd_primitives_format, objects[object_index].primitive_offset,
            objects[object_index].primitive_count);
    *vertices = (SVECTOR*)((u8*)objects + objects[object_index].vertex_offset);
    *normals = (SVECTOR*)((u8*)objects + objects[object_index].normal_offset);
    *primitive = (psyq_tmd_packet_t*)((u8*)objects + objects[object_index].primitive_offset);
    return objects[object_index].primitive_count;
}

// cc: GCC 2.6.3
void set_alarm(void) {
    g_psyq_gpu_sync_deadline = VSync(-1) + 240;
    g_psyq_gpu_sync_poll_count = 0;
}
