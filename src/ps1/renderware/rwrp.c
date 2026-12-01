/* rwrp: PS1 RenderWare functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void EntityRWarpRoom(Entity* self) {
    Primitive* prim;
    s32 primIndex;
    Entity* entity;
    Point16* warpCoords;
    s32 i;
    s32 angle;
    s32 temp;
    s32 moveX;
    s32 moveY;
    s32 collision;
    Entity* player;

    FntPrint("step %x\n", self->step);
    collision = GetPlayerCollisionWith(self, 16, 8, 4);

    switch (self->step) {
    case 0:
        // Initialize all the objects in the warp room
        InitializeEntity(g_EInitSmallRocks);
        self->animCurFrame = 0x66;
        self->posX.i.hi = 0x80 - g_Tilemap.scrollX.i.hi;
        self->posY.i.hi = 0xC0 - g_Tilemap.scrollY.i.hi;
        primIndex = g_api.AllocPrimitives(PRIM_GT4, 24);
        if (primIndex == -1) {
            self->step = 0;
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        prim = &g_PrimBuf[primIndex];
        self->ext.warpRoom.primBg = prim;
        moveY = 0x70;
        moveX = 0x80;
        for (i = 0; i < 16; i++) {
            angle = i << 8;
            prim->x0 = moveX + (((rcos(angle) >> 4) * 0x40) >> 8);
            prim->y0 = moveY - (((rsin(angle) >> 4) * 0x40) >> 8);
            prim->u0 = 0x20 + (((rcos(angle) >> 4) * 0x1E) >> 8);
            prim->v0 = 0xE0 - (((rsin(angle) >> 4) * 0x1E) >> 8);
            angle = (i + 1) << 8;
            prim->x1 = moveX + (((rcos(angle) >> 4) * 0x40) >> 8);
            prim->y1 = moveY - (((rsin(angle) >> 4) * 0x40) >> 8);
            prim->u1 = 0x20 + (((rcos(angle) >> 4) * 0x1E) >> 8);
            prim->v1 = 0xE0 - (((rsin(angle) >> 4) * 0x1E) >> 8);
            prim->y2 = prim->y3 = moveY;
            prim->x2 = prim->x3 = moveX;
            prim->u2 = prim->u3 = 0x20;
            prim->v2 = prim->v3 = 0xE0;
            prim->tpage = 0x1A;
            prim->clut = PAL_FILL_WHITE;
            prim->priority = 0x40;
            prim->drawMode = DRAW_UNK02 | DRAW_COLORS | DRAW_DITHERING;
            prim = prim->next;
        }

        self->ext.warpRoom.primFade = prim;
        prim->type = PRIM_TILE;
        prim->u0 = 64;
        prim->v0 = 80;
        prim->x0 = 96;
        prim->y0 = 56;
        prim->r0 = prim->g0 = prim->b0 = 0;
        prim->priority = 0x60;
        prim->drawMode = DRAW_HIDE | DRAW_UNK02;
        prim = prim->next;
        prim->type = PRIM_G4;
        prim->x0 = prim->x2 = 0;
        prim->x1 = prim->x3 = 256;
        prim->y0 = prim->y1 = 16;
        prim->y2 = prim->y3 = 240;
        prim->r0 = prim->g0 = prim->b0 = 0;
        LOW(prim->r1) = LOW(prim->r0);
        LOW(prim->r2) = LOW(prim->r0);
        LOW(prim->r3) = LOW(prim->r0);
        prim->priority = 0x1F0;
        prim->drawMode = DRAW_HIDE;

        WarpBackgroundAmplitiude = 0x100;
        g_CastleFlags[RWRP_UNLOCKS] |= 1 << self->params;
        D_80180648 = 0;
        player = &PLAYER;
        moveX = player->posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (moveX > 0x60 && moveX < 0xA0) {
            self->posY.i.hi = 0x90 - g_Tilemap.scrollY.i.hi;
            g_Player.padSim = 0;
            g_Player.demo_timer = 16;
            g_PauseAllowed = false;
            self->step = 6;
            D_80180648 = 1;
            break;
        }
        // fallthrough
    case 1:
        // Wait for player to press the UP button
        if (collision & 0x4 && g_pads[0].pressed & PAD_UP &&
            ImplicitGetDistanceToPlayerX() < 8 &&
            !(g_Player.status & PLAYER_STATUS_READY_MASK)) {
            g_Player.padSim = 0;
            g_Player.demo_timer = 128;
            g_PauseAllowed = false;
#if VERSION == VER_US
            PLAYER.velocityX = 0;
            PLAYER.velocityY = 0;
#endif
            self->step++;
        }
        break;
    case 2:
        // raise alucard on the platform?
        g_Player.padSim = 0;
        g_Player.demo_timer = 16;
        g_PauseAllowed = false;
        g_api.func_8010DFF0(0, 1);
        self->posY.i.hi--;
        player = &PLAYER;
        moveY = self->posY.i.hi + g_Tilemap.scrollY.i.hi;
        if (moveY < 0x91) {
            self->posY.i.hi = 0x90 - g_Tilemap.scrollY.i.hi;
            self->step++;
        }
        break;
    case 3:
        // Move Alucard in the background and fade him to white
        g_Player.padSim = 0;
        g_Player.demo_timer = 128;
        g_PauseAllowed = false;
        player = &PLAYER;
        g_unkGraphicsStruct.g_zEntityCenter = player->zPriority = 0x5C;
        prim = self->ext.warpRoom.primFade;
        prim->drawMode = DRAW_TRANSP | DRAW_TPAGE | DRAW_TPAGE2;
        prim->g0 = prim->b0 = prim->r0 += 2;
        if (prim->r0 > 96) {
            D_80180648 = 1;
            g_api.PlaySfx(SFX_TELEPORT_BANG_B);
            self->step++;
        }
        break;
    case 4:
        // Fade the entire room into white
        g_Player.padSim = 0;
        g_Player.demo_timer = 128;
        g_PauseAllowed = false;
        player = &PLAYER;
        g_unkGraphicsStruct.g_zEntityCenter = player->zPriority = 0x5C;
        prim = self->ext.warpRoom.primFade;
        prim->drawMode = DRAW_TRANSP | DRAW_TPAGE | DRAW_TPAGE2;
        if (prim->r0 < 0xF0) {
            prim->g0 = prim->b0 = prim->r0 += 2;
        }
        prim = prim->next;
        prim->drawMode = DRAW_TRANSP | DRAW_TPAGE | DRAW_TPAGE2;
        if (prim->r0 < 0xF8) {
            prim->g0 = prim->b0 = prim->r0 += 2;
        } else {
            self->step++;
        }
        LOW(prim->r1) = LOW(prim->r0);
        LOW(prim->r2) = LOW(prim->r0);
        LOW(prim->r3) = LOW(prim->r0);
        break;
    case 5:
        // Perform the actual warp
        temp = self->params + 1;
        for (i = 0; i < LEN(WarpRoomCoords); i++, temp++) {
            if (temp > LEN(WarpRoomCoords) - 1) {
                temp = 0;
            }
            if (g_CastleFlags[RWRP_UNLOCKS] & (1 << temp)) {
                break;
            }
        }
        DestinationWarpRoom = temp;
        warpCoords = &WarpRoomCoords[temp];
        moveX = warpCoords->x - g_Tilemap.left;
        moveY = warpCoords->y - g_Tilemap.top;
        FntPrint("move_room%x\n", DestinationWarpRoom);
        FntPrint("for_x:%x y%x\n", warpCoords->x, warpCoords->y);
        FntPrint("move_x:%x y%x\n", moveX, moveY);
        PLAYER.posX.i.hi += moveX << 8;
        PLAYER.posY.i.hi += moveY << 8;
        self->step = 0x80;
        D_80097C98 = 2;
        break;
    case 6:
        // start in new room
        g_Player.padSim = 0;
        g_Player.demo_timer = 16;
        g_PauseAllowed = false;
        player = &PLAYER;
        g_unkGraphicsStruct.g_zEntityCenter = player->zPriority = 0x94;
        prim = self->ext.warpRoom.primFade;
        prim->drawMode = DRAW_HIDE;
        prim->g0 = prim->b0 = prim->r0 = 0;
        prim = prim->next;
        prim->r0 = prim->g0 = prim->b0 = 0xF8;
        LOW(prim->r1) = LOW(prim->r0);
        LOW(prim->r2) = LOW(prim->r0);
        LOW(prim->r3) = LOW(prim->r0);
        prim->drawMode = DRAW_TRANSP | DRAW_TPAGE | DRAW_TPAGE2;
        g_api.func_800EA5AC(0, 0, 0, 0);
        self->step++;
        // fallthrough
    case 7:
        // Finalize warp by fading in from white
        g_Player.padSim = 0;
        g_Player.demo_timer = 16;
        g_PauseAllowed = false;
        prim = self->ext.warpRoom.primFade;
        prim = prim->next;
        temp = prim->r0;
        temp -= 4;
        if (temp < 0) {
            temp = 0;
            prim->drawMode = DRAW_HIDE;
            g_PauseAllowed = true;
            self->step++;
        }
        if (temp < 0x28) {
            D_80180648 = 0;
        }
        prim->g0 = prim->b0 = prim->r0 = temp;
        LOW(prim->r1) = LOW(prim->r0);
        LOW(prim->r2) = LOW(prim->r0);
        LOW(prim->r3) = LOW(prim->r0);
        break;
    case 8:
        // lower alucard up to the room?
        self->posY.i.hi++;
        if (collision & 0x4) {
            g_api.func_8010DFF0(0, 1);
            player = &PLAYER;
            player->posY.i.hi += 1;
            g_unkGraphicsStruct.shoveY.i.hi += 1;

            if (g_pads[0].pressed & PAD_UP &&
                ImplicitGetDistanceToPlayerX() < 8 &&
                !(g_Player.status & PLAYER_STATUS_READY_MASK)) {
                g_Player.padSim = 0;
                g_Player.demo_timer = 128;
                g_PauseAllowed = false;
                self->step = 2;
            }
        }

        moveY = self->posY.i.hi + g_Tilemap.scrollY.i.hi;
        if (moveY >= 0xC0) {
            self->posY.i.hi = 0xc0 - g_Tilemap.scrollY.i.hi;
            self->step = 1;
        }
        break;
    default:
        warpCoords = &WarpRoomCoords[DestinationWarpRoom];
        moveX = warpCoords->x - g_Tilemap.left;
        moveY = warpCoords->y - g_Tilemap.top;
        FntPrint("move_room%x\n", DestinationWarpRoom);
        FntPrint("for_x:%x y%x\n", warpCoords->x, warpCoords->y);
        FntPrint("move_x:%x y%x\n", moveX, moveY);
        break;
    }

    WarpBackgroundPhase += 0x10;
    WarpBackgroundBrightness = (rsin(WarpBackgroundPhase) >> 8) + 0xD0;
    if (WarpBackgroundBrightness < 0) {
        WarpBackgroundBrightness = 0;
    }
    if (WarpBackgroundBrightness > 0xFF) {
        WarpBackgroundBrightness = 0xFF;
    }
    WarpBackgroundAmplitiude = (rcos(WarpBackgroundPhase) >> 8) + 0xD0;

    prim = self->ext.warpRoom.primBg;
    for (i = 0; i < 16; i++) {
        angle = bg_color_angle[(i + 0) % 16];
        prim->r0 =
            ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 256;
        angle = bg_color_angle[(i + 5) % 16];
        prim->g0 =
            ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 256;
        angle = bg_color_angle[(i + 10) % 16];
        prim->b0 =
            ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 256;
        angle = bg_color_angle[(i + 1) % 16];
        prim->r1 =
            ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 256;
        angle = bg_color_angle[(i + 6) % 16];
        prim->g1 =
            ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 256;
        angle = bg_color_angle[(i + 11) % 16];
        prim->b1 =
            ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 256;
        prim->r2 = prim->g2 = prim->b2 = prim->r3 = prim->g3 = prim->b3 =
            WarpBackgroundBrightness;
        bg_color_angle[i] += 0x20;
        prim = prim->next;
    }
}

// cc: cc1-psx-26
void EntityWarpSmallRocks(Entity* entity) {
    s32 x;
    s32 y;
    s32 rotation;
    s16 angle;

    switch (entity->step) {
    case 0:
        InitializeEntity(g_EInitReverseSmallRocks);
        entity->drawFlags = ENTITY_ROTATE;
        entity->rotate = Random() * 0x10;
        entity->animCurFrame = (Random() % 5) + 1;
        if (D_80180648) {
            entity->posY.i.hi = (Random() & 0x1F) + 0x90;
            entity->step = 4;
            break;
        }
    case 1:
        if (D_80180648) {
            entity->ext.warpRoom.unk88 = Random() & 0x3F;
            entity->velocityY = FIX(-4);
            entity->step++;
        }
        break;
    case 2:
        if (entity->ext.warpRoom.unk88) {
            entity->ext.warpRoom.unk88--;
        } else {
            MoveEntity();
            entity->velocityY += FIX(0.25);
            if (entity->velocityY > FIX(-1.0f)) {
                entity->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
                entity->scaleX = entity->scaleY = 0x100;
                entity->step++;
            }
        }
        break;
    case 3:
        x = 0x80 - entity->posX.i.hi;
        y = 0x80 - entity->posY.i.hi;
        angle = ratan2(y, x);
        entity->velocityX = rcos(angle) << 5;
        entity->velocityY = rsin(angle) << 5;
        MoveEntity();
        rotation = x * x + y * y;
        rotation = SquareRoot0(rotation);
        rotation *= 2;
        if (rotation > 0x100) {
            rotation = 0x100;
        }
        entity->scaleX = entity->scaleY = rotation;
        if (rotation < 8) {
            DestroyEntity(entity);
        }
        break;
    case 4:
        angle = entity->rotate += ROT(2.8125);
        entity->velocityY = rsin(angle) * 4;
        if (D_80180648 == 0) {
            entity->ext.warpRoom.unk88 = 0x10;
            entity->step++;
        }
        break;
    case 5:
        if (--entity->ext.warpRoom.unk88 == 0) {
            PlaySfxPositional(SFX_WALL_DEBRIS_B);
        }
        MoveEntity();
        entity->velocityY += FIX(0.1875);
        y = entity->posY.i.hi + g_Tilemap.scrollY.i.hi + 5;
        if (y > 208) {
            entity->posY.i.hi = 203 - g_Tilemap.scrollY.i.hi;
            entity->step = 1;
        }
        break;
    }
}

// cc: cc1-psx-26
void InitEntityIds(void) {
    E_ID(E_BACKGROUND_BLOCK) = E_BACKGROUND_BLOCK;
    E_ID(E_LOCK_CAMERA) = E_LOCK_CAMERA;
    E_ID(E_UNK_ID13) = E_UNK_ID13;
    E_ID(EXPLOSION_VARIANTS) = E_EXPLOSION_VARIANTS;
    E_ID(GREY_PUFF) = E_GREY_PUFF;
    E_ID(WARP) = E_WARP;
    E_ID(SMALL_ROCKS) = E_SMALL_ROCKS;
}

// cc: cc1-psx-26
void OvlLoad(void) {
    InitEntityIds();
    PfnEntityUpdates = EntityUpdates;
    g_pStObjLayoutHorizontal = &D_8D2DE7C;
    g_pStObjLayoutVertical = &D_8D2DF50;
    func_psp_0892A018();
    memcpy(&g_api.o, &g_Overlay, sizeof(Overlay));
}
