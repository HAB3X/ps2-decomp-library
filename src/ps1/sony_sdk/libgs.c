/* libgs: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void GsClearVcount() { return ResetRCnt(RCntCNT1); }

// cc: gcc-2.8.1-psx
void GsDefDispBuff(int x0, int y0, int x1, int y1) {
    PSDOFSX[0] = x0;
    PSDOFSX[1] = x1;
    PSDOFSY[0] = y0;
    PSDOFSY[1] = y1;
    if (PSDGPU) {
        PSDBASEX[0] = 0;
        PSDBASEX[1] = 0;
        PSDBASEY[0] = 0;
        PSDBASEY[1] = 0;
    } else {
        PSDBASEX[0] = x0;
        PSDBASEX[1] = x1;
        PSDBASEY[0] = y0;
        PSDBASEY[1] = y1;
    }
    GsSetDrawBuffClip();
    GsSetDrawBuffOffset();
}

// cc: gcc-2.8.1-psx
void GsDefDispBuff2(int x0, int y0, int x1, int y1) {
    s16 *p;
    int flags = PSDGPU;
    s16 *displayY;

    p = PSDOFSX;
    *p++ = x0;
    *p = x1;
    displayY = PSDOFSY;
    p = displayY + 1;
    *displayY = y0;
    *p = y1;
    if (flags) {
        p = PSDBASEX;
        *p++ = 0;
        *p = 0;
        p = PSDBASEY;
        *p++ = 0;
        *p = 0;
    } else {
        p = PSDBASEX;
        *p++ = x0;
        *p = x1;
        p = PSDBASEY;
        *p++ = y0;
        *p = y1;
    }
}

// cc: cc1-psx-26
long GsGetVcount() { return GetRCnt(RCntCNT1); }

// cc: gcc-2.8.1-psx
void GsInitCoord2param(GsCOORD2PARAM *p) {
    p->rotate.vx = p->rotate.vy = p->rotate.vz = 0;
    p->scale.vx = p->scale.vy = p->scale.vz = 0x1000;
    p->trans.vx = p->trans.vy = p->trans.vz = 0;
}

// cc: gcc-2.8.1-psx
void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *coord) {
    coord->coord = GsIDMATRIX;
    coord->super = super;
    coord->flg = 0;
    if ((u32)super >= 2) {
        coord->super->sub = coord;
    }
}

// cc: cc1-psx-26
void GsInitVcount(void) {
    SetRCnt(RCntCNT1, 0xFFFFU, RCntMdNOINTR);
    StartRCnt(RCntCNT1);
}

// cc: gcc-2.8.1-psx
void GsMulCoord0(MATRIX *a, MATRIX *b, MATRIX *out) {
    ApplyMatrixLV(a, (VECTOR *)b->t, (VECTOR *)out->t);
    MulMatrix0(a, b, out);
    out->t[0] += a->t[0];
    out->t[1] += a->t[1];
    out->t[2] += a->t[2];
}

// cc: gcc-2.8.1-psx
void GsMulCoord2(MATRIX *a, MATRIX *b) {
    VECTOR translation;

    ApplyMatrixLV(a, (VECTOR *)b->t, &translation);
    MulMatrix2(a, b);
    b->t[0] = translation.vx + a->t[0];
    b->t[1] = translation.vy + a->t[1];
    b->t[2] = translation.vz + a->t[2];
}

// cc: gcc-2.8.1-psx
void GsMulCoord3(MATRIX *a, MATRIX *b) {
    VECTOR translation;

    ApplyMatrixLV(a, (VECTOR *)b->t, &translation);
    MulMatrix(a, b);
    a->t[0] = translation.vx + a->t[0];
    a->t[1] = translation.vy + a->t[1];
    a->t[2] = translation.vz + a->t[2];
}

// cc: gcc-2.8.1-psx
void GsSetAmbient(s32 red, s32 green, s32 blue) {
    SetBackColor(red >> 4, green >> 4, blue >> 4);
}

// cc: GCC 2.6.3
void GsSetClip2D(RECT* rectp) {
    setRECT(&CLIP2, rectp->x, rectp->y, rectp->w, rectp->h);
}

// cc: gcc-2.8.1-psx
void GsSetLightMatrix(MATRIX *m) {
    MATRIX light = GsLIGHTWSMATRIX;

    PushMatrix();
    MulMatrix(&light, m);
    PopMatrix();
    SetLightMatrix(&light);
}

// cc: gcc-2.8.1-psx
void GsSetLightMatrix2(MATRIX *m) {
    SetLightMatrix(MulMatrix2(&GsLIGHTWSMATRIX, m));
}

// cc: gcc-2.8.1-psx
void GsSetLsMatrix(MATRIX *m) {
    SetRotMatrix(m);
    SetTransMatrix(m);
}

// cc: gcc-2.8.1-psx
void GsSetWorkBase(PACKET *value) {
    GsOUT_PACKET_P = value;
}

// cc: gcc-2.8.1-psx
void gte_init(void) {
    InitGeom();
    SetFarColor(0, 0, 0);
    SetGeomOffset(0, 0);
    GsORGOFSY = 0;
    GsORGOFSX = 0;
}

// cc: gcc-2.8.1-psx
void gte_rotate_z_matrix(MATRIX *m, int angle) {
    MATRIX r;
    int scaled = angle / 360;
    int c = rcos(scaled);
    int s = rsin(scaled);
    if (angle) {
        r.m[0][0] = c; r.m[0][1] = -s; r.m[0][2] = 0;
        r.m[1][0] = s; r.m[1][1] = c; r.m[1][2] = 0;
        r.m[2][0] = 0; r.m[2][1] = 0; r.m[2][2] = 0x1000;
        r.t[0] = 0; r.t[1] = 0; r.t[2] = 0;
        MulMatrix(m, &r);
    }
}

// cc: gcc-2.8.1-psx
void print_matrix(MATRIX *m) {
    printf(gsMatrixRotationFormat, m->m[0][0], m->m[0][1], m->m[0][2],
           m->m[1][0], m->m[1][1], m->m[1][2],
           m->m[2][0], m->m[2][1], m->m[2][2]);
}

// cc: gcc-2.8.1-psx
void print_vector(MATRIX *m) {
    printf(gsMatrixTranslationFormat, m->t[0], m->t[1], m->t[2]);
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
