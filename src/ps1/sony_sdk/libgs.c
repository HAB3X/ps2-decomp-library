/* libgs: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
void GsSetClip2D(RECT* rectp) {
    setRECT(&CLIP2, rectp->x, rectp->y, rectp->w, rectp->h);
}

// cc: GCC 2.6.3
void GsSortBoxFill(GsBOXF* bp, GsOT* otp, u16 pri) {
    TILE* packet;
    DR_TPAGE* draw_mode;
    s32 attr; /* Attribute packing uses signed right shifts. */
    u32 hi;
    u32 lo;

    attr = bp->attribute;
    if (!(attr & GsDOFF)) {
        draw_mode = (DR_TPAGE*)GsOUT_PACKET_P;
        /* Share one DMA tag: the 32-bit mode command occupies this primitive view's tag slot. */
        packet = (TILE*)draw_mode->code;
        hi = (attr >> 17) & 0x180;
        lo = ((attr >> 23) & 0x60) | (PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_DRAW_MODE) | 0x200);
        draw_mode->code[0] = hi | lo;
        setRGB0(packet, bp->r, bp->g, bp->b);
        packet->code = ((attr >> 29) & PSYQ_GPU_CODE_SEMI_TRANSPARENT) | PSYQ_GPU_CODE_TILE;
        setXY0(packet, bp->x + GsORGOFSX, bp->y + GsORGOFSY);
        setWH(packet, bp->w, bp->h);
        GsOUT_PACKET_P = psyq_gs_sort_sprite_bg((u32*)draw_mode, otp, pri, PSYQ_GPU_PACKET_WORDS(TILE) + 1);
    }
}

// cc: GCC 2.6.3
void GsSortFlipSprite(GsSPRITE* sp, GsOT* otp, u16 pri) {
    POLY_FT4* p;
    u32 attr;
    s32 x;
    s32 y;
    u8 u0;
    u8 u1;
    u8 v0;
    u8 v1;
    u32 mode; /* semi-transparency (attribute bit 30) in the code byte */
    u32 code; /* shading (attribute bit 6) plus the POLY_FT4 code 0x2c */

    attr = sp->attribute;
    if (!(attr & GsDOFF) && sp->w != 0 && sp->h != 0) {
        p = (POLY_FT4*)GsOUT_PACKET_P;
        x = sp->x + GsORGOFSX - sp->mx;
        y = sp->y + GsORGOFSY - sp->my;
        if (attr & 0x800000) {
            u0 = sp->u + sp->w - 1;
            u1 = sp->u - 1;
        } else {
            u0 = sp->u;
            u1 = sp->u + sp->w;
        }
        if (attr & 0x400000) {
            v0 = sp->v + sp->h - 1;
            v1 = sp->v - 1;
        } else {
            v0 = sp->v;
            v1 = sp->v + sp->h;
        }
        /* Two temporaries: folded into one expression, GCC re-associates
         * the 0x2c000000 constant onto the first term. */
        mode = (attr >> 5) & PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_SEMI_TRANSPARENT);
        code = ((attr << 18) & PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_RAW_TEXTURE))
            | PSYQ_GPU_COMMAND_WORD(PSYQ_GPU_CODE_POLY_FT4);
        /* 32-bit GPU accesses preserve the retail stores; member stores narrow the writes. */
        *(u32*)&p->r0 = mode | code | (sp->b << 16) | (sp->g << 8) | sp->r;
        *(u32*)&p->x0 = (x & 0xffff) | (y << 16);
        *(u32*)&p->u0 = u0 | (v0 << 8) | (sp->cy << 22) | ((sp->cx << 12) & 0x3f0000);
        *(u32*)&p->x1 = ((x + sp->w) & 0xffff) | (y << 16);
        *(u32*)&p->u1
            = u1 | (v0 << 8) | ((sp->tpage & 0x1f) << 16) | ((attr >> 1) & 0x01800000) | ((attr >> 7) & 0x600000);
        *(u32*)&p->x2 = (x & 0xffff) | ((y + sp->h) << 16);
        *(u32*)&p->u2 = u0 | (v1 << 8);
        *(u32*)&p->x3 = ((x + sp->w) & 0xffff) | ((y + sp->h) << 16);
        *(u32*)&p->u3 = u1 | (v1 << 8);
        GsOUT_PACKET_P = psyq_gs_sort_sprite_bg((u32*)p, otp, pri, PSYQ_GPU_PACKET_WORDS(POLY_FT4));
    }
}

// cc: GCC 2.6.3
void psyq_gs_init_gpu(u16 x, u16 y, u16 intmode, u16 dither, u16 vram) {
    ResetGraph(((intmode >> 4) & 3) == 3 ? 3 : 0);
    GsDRAWENV.ofs[0] = GsDRAWENV.ofs[1] = 0;
    GsDRAWENV.tw.w = GsDRAWENV.tw.h = 0;
    GsDRAWENV.tw.x = GsDRAWENV.tw.y = 0;
    GsDRAWENV.tpage = 0;
    GsDRAWENV.dtd = dither;
    GsDRAWENV.dfe = 0;
    GsDRAWENV.isbg = 0;
    PutDrawEnv(&GsDRAWENV);
    setRECT(&GsDISPENV.disp, 0, 0, x, y);
    setRECT(&GsDISPENV.screen, 0, 0, 0, 0);
    if (GetVideoMode() == MODE_PAL) {
        GsDISPENV.screen.y = 0x18;
        GsDISPENV.pad0 = MODE_PAL;
    }
    GsDISPENV.isinter = intmode & GsINTER;
    PSDGPU = intmode & GsOFSGPU;
    GsDISPENV.isrgb24 = vram;
    PutDispEnv(&GsDISPENV);
}

// cc: GCC 2.6.3
void psyq_gs_init_gte(void) {
    InitGeom();
    SetFarColor(0, 0, 0);
    SetGeomOffset(0, 0);
    GsORGOFSY = 0;
    GsORGOFSX = 0;
}

// cc: GCC 2.6.3
void psyq_gs_reset_screen_state(u16 width, u16 height) {
    VWD0 = height;
    HWD0 = width;
    GsIDMATRIX.m[0][2] = 0;
    GsIDMATRIX.m[0][1] = 0;
    GsIDMATRIX.m[1][2] = 0;
    GsIDMATRIX.m[1][0] = 0;
    GsIDMATRIX.m[2][1] = 0;
    GsIDMATRIX.m[2][0] = 0;
    GsIDMATRIX.t[2] = 0;
    GsIDMATRIX.t[1] = 0;
    GsIDMATRIX.t[0] = 0;
    GsIDMATRIX.m[0][0] = ONE;
    GsIDMATRIX.m[1][1] = ONE;
    GsIDMATRIX.m[2][2] = ONE;
    GsIDMATRIX2 = GsIDMATRIX;
    GsLIGHTWSMATRIX = GsIDMATRIX;
    GsLIGHTWSMATRIX.m[2][2] = 0;
    GsLIGHTWSMATRIX.m[1][1] = 0;
    GsLIGHTWSMATRIX.m[0][0] = 0;
    _LC = GsLIGHTWSMATRIX;
    PSDBASEX[0] = 0;
    PSDBASEX[1] = 0;
    PSDBASEY[0] = 0;
    PSDBASEY[1] = 0;
    POSITION.offy = 0;
    POSITION.offx = 0;
    CLIP2.y = 0;
    GsIDMATRIX2.m[1][1] = (VWD0 << 14) / HWD0 / 3;
    CLIP2.x = 0;
    CLIP2.w = HWD0;
    CLIP2.h = VWD0;
    SetBlockFill(&g_psyq_gs_clear_tile[0]);
    SetBlockFill(&g_psyq_gs_clear_tile[1]);
    PSDCNT = 1;
}

// cc: GCC 2.6.3
PACKET* psyq_gs_sort_sprite_bg(u32* tag, GsOT* ot, u16 z, s32 len) {
    u8 packet_length = len;
    GsOT_TAG* slot;
    s32 idx;

    idx = z - ot->offset;
    if (idx < 0) {
        printf(g_psyq_gs_sort_sprite_overflow_message);
    }
    slot = ot->org + idx;
    /* Whole GPU tag transfers match; bitfield updates add masking and read-modify-write instructions. */
    *tag = *(u32*)slot;
    setlen(tag, packet_length);
    *(u32*)slot = (u32)tag;
    slot->num = 0;
    return (PACKET*)(tag + (packet_length + 1));
}
