/* ovl: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void CdCheck_DrawIcon(void) {
    u32 prim[6];
    Sg_80137014 sg;
    s32 i, j, k;

    prim[0] = 0x05000000;
    prim[1] = 0x280000FF;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            sg = D_801371DC_t;
            for (k = 0; k < 4; k++) {
                s32 a = (k + 2) >> 2;
                s32 b = i + (k & 1);
                prim[2 + k] = ((sg.v[j][1] * D_80137240[16 - b][a] + 0x78) << 16) | (sg.v[j][0] * D_80137240[b][a] + 0xA0);
            }
            DrawPrim(prim);
        }
    }
    prim[2] = 0x500070;
    prim[3] = 0x480078;
    prim[4] = 0xA800C8;
    prim[5] = 0xA000D0;
    DrawPrim(prim);
}

// cc: MASPSX
void CdCheck_DrawKanjiText(u8 *s, Rect_80136E60 *r) {
    u32 buf[0x80];
    s32 n;
    s32 x0;
    s32 glyph;
    s32 a, b, z;
    s32 c;
    register u8 *p asm("s1");

    n = func_800A3710(s);
    x0 = r->x;
    for (p = s; p < s + n; p++) {
        if (*p == '\n') {
            r->x = x0;
            r->y += r->h + 3;
            continue;
        }
        if (*p & 0x80) {
            __asm__("" : "=r"(p) : "0"(p));
            c = *p;
            p++;
            a = 7;
            b = 0x1E;
            z = 0;
            glyph = func_8002F1E0(*p | (c << 8));
        }
        __asm__ volatile("" :: "r"(z));
        DrawSync(0);
        CdCheck_ExpandGlyph(buf, glyph, a, b);
        LoadImage(r, buf);
        r->x++;
        LoadImage(r, buf);
        { s16 w = r->w; s16 x = r->x; r->x = x + w; }
    }
}

// cc: MASPSX
void CdCheck_ExpandGlyph(u16 *dst, u8 *src, u32 range, s32 n) {
    s32 i;
    s32 b;
    s32 hi = range & 0xFFFF;
    s32 lo = range >> 16;
    register u16 *c asm("$11");

    i = 0;
    if (n > 0) {
        c = &D_80137270;
        do {
            for (b = hi; b >= lo; b--) {
                *dst++ = ((*src >> b) & 1) ? *c : 0;
            }
            src++;
        } while (++i < n);
    }
}

// cc: MASPSX
s32 CdCheck_Run(s32 a, s32 b, s32 c) {
    register s32 ret asm("s0") = 0;
    u8 *p;
    u8 *q;
    u8 pad[8];

    D_80137230_b = 0x20;
    if (CdCheck_SendCommand(5) < 0) goto fail;
    if (CdCheck_SendCommand(0) < 0) goto fail;
    if (CdCheck_Result & 0xF0) goto fail;
    if (!(CdCheck_Result & 2)) {
        if (CdCheck_SendCommand(1) < 0) goto fail;
    }
    __asm__("" : "=r"(p) : "0"(CdCheck_Params));
    p[0] = a;
    p[1] = b;
    p[2] = c;
    if (CdCheck_SendCommand(2) < 0) goto fail;
    p[0] = 1;
    if (CdCheck_SendCommand(4) < 0) goto fail;
    VSync(3);
    if (CdCheck_SendCommand(3) < 0) goto fail;
    if (CdCheck_SendCommand(6) < 0) goto fail;
    if (CdCheck_SendCommand(7) < 0) goto fail;
    p[0] = 4;
    if (CdCheck_SendCommand(8) < 0) goto fail;
    VSync(200);
    p[0] = 5;
    if (CdCheck_SendCommand(8) < 0) goto fail;
    __asm__("" : "=r"(q) : "0"(&D_80137239));
    if (*q) {
        if (CdCheck_SendCommand(0) < 0) goto fail;
        if (q[-1] & 0x10) {
fail:
            ret = -1;
        } else {
            CdCheck_ShowExitScreen();
        }
    }
end:
    if (CdCheck_SendCommand(9) < 0) ret = -1;
    return ret;
}

// cc: MASPSX
s32 CdCheck_SendCommand(s32 n) {
    s32 i;
    s32 total;
    u8 nw;
    register s32 st asm("$5");
    s32 a;
    s32 err;
    volatile u8 *q;
    register s32 ret asm("$2");

    Ack_80136AEC();
    *D_80137220 = 1;
    *D_80137228 = 0x18;
    *D_80137220 = 0;
    {
        s32 n4 = n * 4;
        i = 0;
        if (((u8 *)CdCheck_Commands + 1)[n4] != 0) do { *D_80137228 = CdCheck_Params[i]; i++; } while (i < ((u8 *)CdCheck_Commands + 1)[n4]);
    }
    *D_80137220 = 0;
    *D_80137224 = CdCheck_Commands[n][0];
    __asm__("" : : "r"(n), "r"(n));
    st = 0;
    total = 0;
    nw = CdCheck_Commands[n][3];
    if (nw != 0) do {
        *D_80137220 = 1;
        q = D_8013722C;
        do { a = *q & 7; st = a; } while (a != (*q & 7));
        if ((u8)st) {
            total += (u8)st;
            Ack_80136AEC();
        }
    } while (total < nw);
    err = 0;
    if (st == 5) {
        err = -1;
        __asm__ volatile("");
    }
    if (err < 0) {
        ret = -1;
    } else {
        i = 0;
        if (CdCheck_Commands[n][2] != 0) do { D_80137238_t[i] = *D_80137224; i++; } while (i < CdCheck_Commands[n][2]);
        ret = 0;
    }
    *D_80137220 = 1;
    *D_80137228 = 0x1F;
    return ret;
}

// cc: MASPSX
void CdCheck_ShowExitScreen(void) {
    DRAWENV_80136D18 draw;
    DISPENV_80136D18 disp;
    u32 prim[4];
    RECT_80136D18 r;
    s32 i;

    ResetGraph(3);
    StopCallback();
    ResetGraph(0);
    SetDefDrawEnv(&draw, 0, 0, 0x140, 0xF0);
    SetDefDispEnv(&disp, 0, 0, 0x140, 0xF0);
    {
        s32 m = GetVideoMode();
        s32 one = 1;
        if (m == one) {
            disp.screen.y = 0x11;
        }
        draw.isbg = one;
    }
    draw.r0 = 0;
    draw.g0 = 0;
    draw.b0 = 0;
    PutDrawEnv(&draw);
    PutDispEnv(&disp);
    prim[0] = 0x02000000;
    prim[1] = 0xE6000002;
    prim[2] = 0;
    DrawPrim(prim);
    D_80137270_w = 0xFFFF;
    for (i = 0; i < 2; i++) {
        r.x = i + 0x50;
        r.h = 0xF;
        r.w = 0x10;
        r.y = i + 0x5C;
        CdCheck_DrawKanjiText(CdCheck_Message, &r);
        D_80137270_w = 0x8000;
    }
    CdCheck_DrawIcon();
    SetDispMask(1);
    bios_exit();
}

// cc: MASPSX
void MemCard_LoadThread_8013D764(void) {
    while (1) {
        switch (SaveMenu_Screen) {
        case 19:
            func_8013D92C();
            if (D_800E3880_8013D238.f_4 == 0xD) {
                break;
            }
            MemCard_Request(0xB, 0);
            break;
        case 32:
            func_8013DDF0();
            break;
        case 33:
            func_8013DEB4();
            break;
        case 18:
            func_8013DB48();
            MemCard_Request(0xB, 0);
            break;
        case 29:
        case 30:
        case 31:
        case 34:
        case 36:
        case 40:
        case 49:
            func_8013DA00();
            MemCard_Request(0xB, 0);
            break;
        }
    }
}

// cc: MASPSX
void MemCard_SaveThread_8013D688(void) {
    while (1) {
        switch (SaveMenu_Screen) {
        case 19:
            func_8013D834();
            if (D_800E3880_8013D238.f_4 == 0xD) {
                break;
            }
            MemCard_Request(0xB, 0);
            break;
        case 14:
        case 20:
        case 23:
        case 24:
        case 36:
            func_8013DA00();
            MemCard_Request(0xB, 0);
            break;
        case 26:
        case 37:
        case 39:
        case 48:
            func_8013DC78();
            MemCard_Request(0xB, 0);
            break;
        case 18:
            func_8013DA7C();
            if (D_800E3880_8013D238.f_4 == 0xD) {
                break;
            }
            MemCard_Request(0xB, 0);
            break;
        case 21:
            func_8013DBF0();
            break;
        case 25:
            func_8013DF40();
            break;
        }
    }
}
