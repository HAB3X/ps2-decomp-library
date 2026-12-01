/* pogo: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
bool SetTile_PogoFour(s32 arg0, s32 arg1, s32 arg2, bool arg3) {
    u8 *g = GameInfo;
    PogoSquare *base;
    PogoSquare *p;

    if (((GameState *)g)->mode != 13) {
        return 0;
    }
    if ((((GameState *)g)->levelFlags & 0x80) && g[arg0 + 0x5C] == 0) {
        return 1;
    }
    base = PogoGrid[0];
    p = (PogoSquare *)((u8 *)base + arg2 * sizeof(PogoSquare) + arg1 * sizeof(PogoGrid[0]));
    if ((u16)p->mode == 10) {
        if (arg3 != 0) {
            PlaySquareLockedNoise(arg0);
        }
        return 1;
    }
    if (p->player != arg0) {
        return 0;
    }
    if (p->flags & 0x10) {
        return 0;
    }
    PogoFour_PlayerHasStoodOnOwnTile(arg0);
    Tile_Update(arg1, arg2);
    return 1;
}

// cc: MASPSX
bool SetTile_PogoThree(s32 arg0, s32 arg1, s32 arg2, bool arg3) {
    PogoSquare *base;
    PogoSquare *c;

    if (GameMode == 0xC) {
        base = PogoGrid[0];
        c = (PogoSquare *)((u8 *)base + arg2 * sizeof(PogoSquare) + arg1 * sizeof(PogoGrid[0]));
        if ((u16)c->mode == 7) {
            Tile_Claim(arg1, arg2, arg0);
            if (arg1 > 0) {
                ZapInDir(arg1, arg2, -1, 0, arg0);
            }
            if (arg1 < 7) {
                ZapInDir(arg1, arg2, 1, 0, arg0);
            }
            if (arg2 > 0) {
                ZapInDir(arg1, arg2, 0, -1, arg0);
            }
            if (arg2 < 7) {
                ZapInDir(arg1, arg2, 0, 1, arg0);
            }
            Tiles_CheckForIslands(arg0);
            if (arg3 != 0) {
                PlaySfx(0x515, NULL, &Heroes[arg0].hero_eng->XYZ, 0x1000, 0x1E00, 0);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
