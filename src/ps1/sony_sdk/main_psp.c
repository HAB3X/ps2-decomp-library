/* main_psp: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
static void DrawOTag_PSP(OT_TYPE* p) {
    s32 x, y;
    s32 w, h;
    SubBufType prevType;
    u8* src;
    s32 i;

    if (p != (OT_TYPE*)-1) {
        prevOTag = p;
        func_psp_0891E840();
        if (D_psp_08C62AA8) {
            D_psp_08C62AA8 = false;
            src = func_psp_0891AC24();
            if (D_psp_08C62AAC.x == 0 && D_psp_08C62AAC.y == 0x100) {
                PutBlitTexture(GU_PSM_5551, 0, 0, 0x100, 0x100, SB_PS_WIDTH,
                               src, 0, 0, SB_TEMP_WIDTH, (u8*)SB_TEMP_ADDR);
                for (i = 0; i < 0x20; i++) {
                    func_psp_0891A99C(i);
                }
            } else {
                s32 sx;
                for (sx = 0; sx < 0x100; sx += 0x40) {
                    PutBlitTexture(
                        GU_PSM_5551, sx, 0, 0x40, 0xF0, SB_PS_WIDTH, src, 0, 0,
                        0x40,
                        &D_psp_08B42080[(D_psp_08C62AAC.x + sx) / 0x40 +
                                        (D_psp_08C62AAC.y / 0x100) * 0x10]
                                       [((D_psp_08C62AAC.x + sx) % 0x40) * 2 +
                                        (D_psp_08C62AAC.y % 0x100) * 0x80]);
                }
                for (i = 0; i < 0x20; i++) {
                    func_psp_0891A99C(i);
                }
            }
        }
        if (D_psp_08C62AA4) {
            s32 sx;
            D_psp_08C62AA4 = false;
            for (sx = 0; sx < 0x40; sx += 0x40) {
                PutBlitTexture(
                    GU_PSM_5551, sx, 0, 0x40, 0x100, SB_TEMP_WIDTH,
                    (u8*)SB_TEMP_ADDR, 0, 0, 0x40,
                    &D_psp_08B42080[(sx / 0x40) + 0x10][(sx % 0x40) * 2]);
            }
            for (i = 0; i < 0x20; i++) {
                func_psp_0891A99C(i);
            }
        }
        func_psp_0891AAF8();
        func_psp_0891ABE4();
        if (g_drawBlackBackground > 0) {
            PutScissorRect(0, 0, GU_SCR_WIDTH, GU_SCR_HEIGHT);
            DrawSolidRect(0, 0, GU_SCR_WIDTH, GU_SCR_HEIGHT, black);
            if (g_drawBlackBackground > 0) {
                g_drawBlackBackground--;
            }
        }
        if (D_psp_08C629D8.disp.w > 0x100 || g_drawWallpaperBackground > 0) {
            DrawFullScreenWallpaper();
            if (g_drawWallpaperBackground > 0) {
                g_drawWallpaperBackground--;
            }
        } else {
            prevType = D_psp_08C62A40;
            switch (D_psp_08C62A30) {
            case SCREEN_MODE_FULL:
                w = 418;
                h = 272;
                break;
            case SCREEN_MODE_PERFECT:
                w = 369;
                h = 240;
                break;
            }
            x = (GU_SCR_WIDTH - w) / 2;
            y = (GU_SCR_HEIGHT - h) / 2;
            SetSubBufType(SUB_BUF_OFF);
            PutScissorRect(0, 0, GU_SCR_WIDTH, GU_SCR_HEIGHT);
            DrawSolidRect(x, y, w - 1, h - 1, black);
            SetSubBufType(prevType);
        }
        SetDREnv(&D_psp_08C629EC.dr_env);
        packetsDrawn = 0;
        D_psp_08C62A50 = 0;
        polysDrawn = 0;
        DrawPackets(p);
        if (D_psp_08C62A40 == SUB_BUF_PS) {
            func_psp_0891E420();
        }
        if (dbgDispSubBuf != SUB_BUF_OFF) {
            DebugDisplaySubBuffer();
        }
        if (drawDebugMenuBG) {
            SetSubBufType(SUB_BUF_OFF);
            PutScissorRect(0, 0, GU_SCR_WIDTH, GU_SCR_HEIGHT);
            DrawSolidRect(0x130, 0, 0xB0, 0x70, black);
        }
        if (cpuGpuTime && frameTime != 0) {
            u32 var_s7 =
                (vCount != prevVCount) ? (vCount - prevVCount) * 240 : 240;
            SetSubBufType(SUB_BUF_OFF);
            PutScissorRect(0, 0, GU_SCR_WIDTH, GU_SCR_HEIGHT);
            DrawSolidLine(0, 0, (frameTime * var_s7) / frameTime, 0, white);
            DrawSolidLine(0, 1, (cpuTime * var_s7) / frameTime, 1, red);
            DrawSolidLine(0, 2, (gpuTime * var_s7) / frameTime, 2, green);
        }
        SetSubBufType(SUB_BUF_OFF);
        PutScissorRect(0, 0, GU_SCR_WIDTH, GU_SCR_HEIGHT);
        func_psp_08932228();
        func_psp_0891E944();
        if (gpuEmuInfo) {
            s32 fps = (vCount != prevVCount) ? 60 / (vCount - prevVCount) : 0;
            sprintf(D_psp_08C62EC4, "Frame=%d/ResetGraph=%2d/W:%d,H:%d/%2dfps",
                    frameCount, resetGraphLevel, screenW, screenH, fps);
            sceGuDebugPrint(0, 264, 0xFFFFFFFF, D_psp_08C62EC4);
        }
        frameCount++;
        ResetGraph(0);
    }
}

// cc: cc1-psx-26
static s32 LoadClut8bpp(s32 x, s32 y, s32 w, void* p) {
    s32 clutIndex;
    Point32* ptr;

    if ((clutIndex = FindClut8bppIndex(x, y)) < 0) {
        if (clut8bppCount < 0x100) {
            clutIndex = clut8bppCount;
            clut8bppCount = clutIndex + 1;
        } else {
            return 0;
            ptr = ptr; // FAKE!
        }
    }
    ptr = &clut8bppIndexMap[clutIndex];
    ptr->x = x;
    ptr->y = y;
    memcpy(D_psp_08C429C0[clutIndex], p, w * 2);
    return 1;
}

// cc: cc1-psx-26
u32 PadReadPSP(void) {
    u32 buttons;
    UpdatePad();
    buttons = thisPad.Buttons & 0xFFFF;
    return buttons;
}

// cc: cc1-psx-26
u32 PadRead_PSP(void) { return PadReadPSP(); }
