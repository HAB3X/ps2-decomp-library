/* lain_gs: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
void GsClearOt(u_short offset, u_short point, GsOT *otp) {
    int n = 1 << otp->length;

    otp->offset = offset;
    otp->point = point;
    otp->tag = &otp->org[n - 1];
    ClearOTagR((u_long *)otp->org, n);
}

// cc: ASPSX
void GsDefDispBuff(u_short x0, u_short y0, u_short x1, u_short y1) {
    GsDefDispBuff2(x0, y0, x1, y1);
}

// cc: ASPSX
void GsDefDispBuff2(u_short x0, u_short y0, u_short x1, u_short y1) {
    gs_buf_x[0] = x0;
    gs_buf_y[0] = y0;
    gs_buf_x[1] = x1;
    gs_buf_y[1] = y1;
}

// cc: ASPSX
void GsDrawOt(GsOT *otp) {
    DrawOTag((u_long *)otp->tag);
}

// cc: ASPSX
int GsGetActiveBuff(void) {
    return PSDIDX;
}

// cc: ASPSX
void GsGetLs(GsCOORDINATE2 *coord, MATRIX *ls) {
    MATRIX lw;

    GsGetLws(coord, &lw, ls);
}

// cc: ASPSX
void GsGetLw(GsCOORDINATE2 *coord, MATRIX *lw) {
    GsCOORDINATE2 *chain[GS_MAX_DEPTH];
    GsCOORDINATE2 *c = coord;
    int dirty = -1;
    int n = 0;
    int start;
    int i;

    for (;;) {
        chain[n] = c;
        if (c->super == NULL) {
            if (c->flg == PSDCNT || c->flg == 0) {
                c->workm = c->coord;
                c->flg = PSDCNT;
                *lw = c->coord;
                start = n;
            } else if (dirty < 0) {
                /* Nothing on the path changed: the cached result stands. */
                *lw = chain[0]->workm;
                start = 0;
            } else {
                start = dirty + 1;
                *lw = chain[start]->workm;
            }
            break;
        }
        if (c->flg == PSDCNT) {
            *lw = c->workm;
            start = n;
            break;
        }
        if (c->flg == 0) {
            dirty = n;
        }
        if (n + 1 >= GS_MAX_DEPTH) {
            fprintf(stderr, "libgs: coordinate hierarchy too deep\n");
            *lw = c->coord;
            start = n;
            break;
        }
        c = c->super;
        n++;
    }

    for (i = start - 1; i >= 0; i--) {
        GsMulCoord3(lw, &chain[i]->coord);
        chain[i]->workm = *lw;
        chain[i]->flg = PSDCNT;
    }
}

// cc: ASPSX
void GsGetLws(GsCOORDINATE2 *coord, MATRIX *lw, MATRIX *ls) {
    GsGetLw(coord, lw);
    *ls = *lw;
    GsMulCoord2(&GsWSMATRIX, ls);
}

// cc: ASPSX
int GsGetProjection(void) {
    return (int)CFC2(26);
}

// cc: ASPSX
void GsGetTimInfo(u_int *im, GsIMAGE *tim) {
    u_int *blk;

    tim->pmode = im[0];
    blk = im + 1;
    if (im[0] & 8) {
        /* CLUT block: length, x/y, w/h, data. */
        u_int len = blk[0];
        tim->cx = (short)(blk[1] & 0xFFFF);
        tim->cy = (short)(blk[1] >> 16);
        tim->cw = (u_short)(blk[2] & 0xFFFF);
        tim->ch = (u_short)(blk[2] >> 16);
        tim->clut = blk + 3;
        blk = (u_int *)((u_char *)blk + (len & ~3u));
    }
    tim->px = (short)(blk[1] & 0xFFFF);
    tim->py = (short)(blk[1] >> 16);
    tim->pw = (u_short)(blk[2] & 0xFFFF);
    tim->ph = (u_short)(blk[2] >> 16);
    tim->pixel = blk + 3;
}

// cc: ASPSX
PACKET *GsGetWorkBase(void) {
    return GsOUT_PACKET_P;
}

// cc: ASPSX
void GsInit3D(void) {
    gs_origin_x = (short)(gs_disp_w / 2);
    gs_origin_y = (short)(gs_disp_h / 2);
    GsSetDrawBuffOffset();
    gs_near_clip = 10;
    gs_far_clip = 0x3FFF;
    gs_light_mode = 0;
}

// cc: ASPSX
void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *base) {
    gs_mat_identity(&base->coord);
    base->flg = 0;
    base->super = super;
    if (super != NULL) {
        super->sub = base;
    }
}

// cc: ASPSX
void GsInitGraph(u_short x_res, u_short y_res, u_short intmode, u_short dith, u_short varmmode) {
    /* libgs orders everything, 2D and 3D, through the ordering tables. The
     * PGXP depth buffer would let opaque 2D primitives (GsSortClear, sprites
     * and lines sorted behind models) hide 3D polygons that the OT puts in
     * front of them, so draw in OT order only (PGXP precision stays on).
     * A client that wants the depth buffer can turn it back on after this. */
    g_cfg_pgxpZBuffer = 0;

    ResetGraph(((intmode >> 4) & 3) == 3 ? 3 : 0);

    memset(&GsDRAWENV, 0, sizeof(GsDRAWENV));
    memset(&GsDISPENV, 0, sizeof(GsDISPENV));
    gs_init_common(x_res, y_res, intmode, dith, varmmode);
    PutDrawEnv(&GsDRAWENV);
    PutDispEnv(&GsDISPENV);

    /* GTE defaults. */
    InitGeom();
    SetFarColor(0, 0, 0);
    SetGeomOffset(0, 0);
    gs_gte_ofs_x = gs_gte_ofs_y = 0;

    PSDIDX = 0;
    if (GsOUT_PACKET_P == NULL) {
        GsSetWorkBase(NULL);
    }
    GsSetDrawBuffClip();
    GsSetDrawBuffOffset();
}

// cc: ASPSX
void GsInitGraph2(u_short x_res, u_short y_res, u_short intmode, u_short dith, u_short varmmode) {
    /* Same settings as GsInitGraph, applied at the next buffer swap. */
    gs_init_common(x_res, y_res, intmode, dith, varmmode);
}

// cc: ASPSX
void GsLinkObject4(u_int *tmd_base, GsDOBJ2 *objp, int n) {
    objp->tmd = tmd_base + n * OBJ_WORDS;
}

// cc: ASPSX
void GsMapModelingData(u_int *p) {
    u_int nobj;
    u_int *table;
    u_int i;

    if (p[0] & 1) {
        return; /* already mapped */
    }
    p[0] |= 1;
    nobj = p[1];
    table = p + 2;
    for (i = 0; i < nobj; i++) {
        u_int *obj = table + i * OBJ_WORDS;
        u_int self = i * OBJ_WORDS * 4; /* entry's offset from the table */

        if (in_map(table)) {
            u_int t = map_addr + (u_int)((u_char *)table - map_mem);
            obj[0] += t; /* vert_top */
            obj[2] += t; /* normal_top */
            obj[4] += t; /* primitive_top */
        } else {
            obj[0] -= self; /* vert_top */
            obj[2] -= self; /* normal_top */
            obj[4] -= self; /* primitive_top */
        }
    }
}

// cc: ASPSX
void GsMulCoord2(MATRIX *m1, MATRIX *m2) {
    int t[3];

    gs_mat_apply(m1, m2->t, t);
    gs_mat_mul(m1, m2, m2);
    m2->t[0] = t[0] + m1->t[0];
    m2->t[1] = t[1] + m1->t[1];
    m2->t[2] = t[2] + m1->t[2];
}

// cc: ASPSX
void GsMulCoord3(MATRIX *m1, MATRIX *m2) {
    int t[3];

    gs_mat_apply(m1, m2->t, t);
    gs_mat_mul(m1, m2, m1);
    m1->t[0] += t[0];
    m1->t[1] += t[1];
    m1->t[2] += t[2];
}

// cc: ASPSX
void GsSetAmbient(int r, int g, int b) {
    SetBackColor(r >> 4, g >> 4, b >> 4);
}

// cc: ASPSX
void GsSetDrawBuffClip(void) {
    GsDRAWENV.clip.x = gs_buf_x[PSDIDX] + gs_clip.x;
    GsDRAWENV.clip.y = gs_buf_y[PSDIDX] + gs_clip.y;
    GsDRAWENV.clip.w = gs_clip.w;
    GsDRAWENV.clip.h = gs_clip.h;
    PutDrawEnv(&GsDRAWENV);
    gs_sync_psyx_display();
}

// cc: ASPSX
void GsSetDrawBuffOffset(void) {
    if (gs_ofs_mode == GsOFSGPU) {
        /* The GPU drawing offset places everything; 2D coordinates are
         * relative to the origin. */
        GsDRAWENV.ofs[0] = gs_buf_x[PSDIDX] + gs_origin_x;
        GsDRAWENV.ofs[1] = gs_buf_y[PSDIDX] + gs_origin_y;
        gs_gte_ofs_x = gs_gte_ofs_y = 0;
        PutDrawEnv(&GsDRAWENV);
    } else {
        /* GTE mode: the offset goes into the geometry offset and is added to
         * 2D primitives by hand; the GPU offset stays as it is. */
        gs_gte_ofs_x = gs_buf_x[PSDIDX] + gs_origin_x;
        gs_gte_ofs_y = gs_buf_y[PSDIDX] + gs_origin_y;
        SetGeomOffset(gs_gte_ofs_x, gs_gte_ofs_y);
    }
    gs_sync_psyx_display();
}

// cc: ASPSX
void GsSetFarClip(int farz) {
    gs_far_clip = farz;
}

// cc: ASPSX
int GsSetFlatLight(int id, GsF_LIGHT *lt) {
    int64_t len2 = (int64_t)lt->vx * lt->vx + (int64_t)lt->vy * lt->vy + (int64_t)lt->vz * lt->vz;
    int len = isqrt64(len2);

    if (len == 0 || id < 0 || id > 2) {
        return -1;
    }
    /* Row id: the direction light travels towards, negated and normalised. */
    GsLIGHTWSMATRIX.m[id][0] = (short)(((int64_t)-lt->vx << 12) / len);
    GsLIGHTWSMATRIX.m[id][1] = (short)(((int64_t)-lt->vy << 12) / len);
    GsLIGHTWSMATRIX.m[id][2] = (short)(((int64_t)-lt->vz << 12) / len);
    /* Column id: the colour, 255 -> 4096. */
    GsLIGHTCOLOR.m[0][id] = (short)((lt->r << 12) / 255);
    GsLIGHTCOLOR.m[1][id] = (short)((lt->g << 12) / 255);
    GsLIGHTCOLOR.m[2][id] = (short)((lt->b << 12) / 255);
    SetColorMatrix(&GsLIGHTCOLOR);
    return 0;
}

// cc: ASPSX
void GsSetFogParam(GsFOGPARAM *fogparm) {
    SetDQA(fogparm->dqa);
    SetDQB(fogparm->dqb);
    SetFarColor(fogparm->rfc, fogparm->gfc, fogparm->bfc);
}

// cc: ASPSX
void GsSetLightMatrix(MATRIX *mp) {
    MATRIX m = GsLIGHTWSMATRIX;

    gs_mat_mul(&GsLIGHTWSMATRIX, mp, &m);
    SetLightMatrix(&m);
}

// cc: ASPSX
void GsSetLightMode(int mode) {
    if (mode < 0 || mode > 3) {
        fprintf(stderr, "libgs: GsSetLightMode: bad mode %d\n", mode);
        return;
    }
    gs_light_mode = mode;
}

// cc: ASPSX
void GsSetLsMatrix(MATRIX *mp) {
    SetRotMatrix(mp);
    SetTransMatrix(mp);
}

// cc: ASPSX
void GsSetMapBase(void *mem, size_t size, u_int addr) {
    map_mem = mem;
    map_size = size;
    map_addr = addr;
}

// cc: ASPSX
void GsSetNearClip(int nearz) {
    gs_near_clip = nearz;
}

// cc: ASPSX
void GsSetOrigin(int x, int y) {
    GsSetOrign(x, y);
}

// cc: ASPSX
void GsSetOrign(int x, int y) {
    gs_origin_x = (short)x;
    gs_origin_y = (short)y;
}

// cc: ASPSX
void GsSetProjection(int h) {
    gs_proj_h = h;
    SetGeomScreen(h);
}

// cc: ASPSX
int GsSetRefView2(GsRVIEW2 *pv) {
    MATRIX ws = GsIDMATRIX2;
    MATRIX rot;
    int v[6];
    int maxv = 0;
    int bits = 0;
    int i;
    int dx, dy, dz;
    int dist, horiz;
    int neg_vp[3];

    /* Twist around the view axis (rz: 4096 per degree). */
    if (pv->rz != 0) {
        int a = -pv->rz / 360;
        axis_matrix(&rot, rsin(a), rcos(a), 'z');
        gs_mat_mul(&ws, &rot, &ws);
    }

    /* Direction of view, scaled down to keep the products in range. */
    v[0] = pv->vpx; v[1] = pv->vpy; v[2] = pv->vpz;
    v[3] = pv->vrx; v[4] = pv->vry; v[5] = pv->vrz;
    for (i = 0; i < 6; i++) {
        int a = v[i] < 0 ? -v[i] : v[i];
        if (a > maxv) {
            maxv = a;
        }
    }
    while (maxv > 0) {
        maxv >>= 1;
        bits++;
    }
    if (bits >= 16) {
        for (i = 0; i < 6; i++) {
            v[i] >>= bits - 15;
        }
    }
    dx = v[3] - v[0];
    dy = v[4] - v[1];
    dz = v[5] - v[2];
    dist = isqrt64((int64_t)dx * dx + (int64_t)dy * dy + (int64_t)dz * dz);
    if (dist == 0) {
        return 1;
    }
    horiz = isqrt64((int64_t)dx * dx + (int64_t)dz * dz);

    /* Pitch, then yaw. */
    axis_matrix(&rot, (int)(((int64_t)dy << 12) / dist), (int)(((int64_t)horiz << 12) / dist), 'x');
    gs_mat_mul(&ws, &rot, &ws);
    if (horiz != 0) {
        axis_matrix(&rot, (int)(-(((int64_t)dx << 12) / horiz)), (int)(((int64_t)dz << 12) / horiz),
                    'y');
        gs_mat_mul(&ws, &rot, &ws);
    }

    neg_vp[0] = -pv->vpx;
    neg_vp[1] = -pv->vpy;
    neg_vp[2] = -pv->vpz;
    gs_mat_apply(&ws, neg_vp, ws.t);

    if (pv->super != NULL) {
        /* The view is given in super's coordinates: ws = ws * inverse(lw). */
        MATRIX lw, inv;
        int t[3];
        int r, c;

        GsGetLw(pv->super, &lw);
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                inv.m[r][c] = lw.m[c][r];
            }
        }
        gs_mat_apply(&inv, lw.t, t);
        inv.t[0] = -t[0];
        inv.t[1] = -t[1];
        inv.t[2] = -t[2];
        GsMulCoord2(&ws, &inv);
        ws = inv;
    }

    GsWSMATRIX = ws;
    return 0;
}

// cc: ASPSX
void GsSetWorkBase(PACKET *base) {
    int i;

    for (i = 0; i < GS_RING_SLOTS; i++) {
        if (gs_ring[i].base == base) {
            break;
        }
    }
    if (i == GS_RING_SLOTS) {
        i = gs_ring_next_victim;
        gs_ring_next_victim = (gs_ring_next_victim + 1) % GS_RING_SLOTS;
        gs_ring[i].base = base;
    }
    gs_ring_cur = i;
    gs_ring[i].pos = 0;
    GsOUT_PACKET_P = gs_ring[i].mem;
}

// cc: ASPSX
void GsSortClear(u_char r, u_char g, u_char b, GsOT *otp) {
    TILE *t;

    gs_set_tag(0, 0);
    t = (TILE *)gs_alloc_packet(sizeof(TILE));
    int w = gs_disp_w;

    if (GsDISPENV.isrgb24) {
        w = w * 3 / 2;
    }
    setTile(t);
    setRGB0(t, r, g, b);
    /* A fill of the whole drawing buffer: relative to the drawing offset. */
    setXY0(t, _HF(GsDRAWENV.clip.x - gs_clip.x - GsDRAWENV.ofs[0]),
              _HF(GsDRAWENV.clip.y - gs_clip.y - GsDRAWENV.ofs[1]));
    setWH(t, _HF(w), _HF(gs_disp_h));
    /* At the head of the list, so it is drawn before everything else. */
    gs_link(otp->tag, t, 3);
}

// cc: ASPSX
void GsSortFastSprite(GsSPRITE *sp, GsOT *otp, u_short pri) {
    gs_set_tag_2d(gs_source_key(sp));
    if (ATTR_HIDDEN(sp->attribute) || sp->w == 0 || sp->h == 0) {
        return;
    }
    sort_sprt(sp, otp, pri, sp->x, sp->y);
}

// cc: ASPSX
void GsSortGLine(GsGLINE *lp, GsOT *otp, u_short pri) {
    GsOT_TAG *entry;
    LINE_G2 *l;

    gs_set_tag_2d(gs_source_key(lp));

    if (ATTR_HIDDEN(lp->attribute)) {
        return;
    }
    entry = gs_ot_entry(otp, pri);
    l = (LINE_G2 *)gs_alloc_packet(sizeof(LINE_G2));
    setLineG2(l);
    setSemiTrans(l, ATTR_ABE(lp->attribute));
    setRGB0(l, lp->r0, lp->g0, lp->b0);
    setRGB1(l, lp->r1, lp->g1, lp->b1);
    l->p1 = 0;
    setXY2(l, _HF(lp->x0 + gs_gte_ofs_x), _HF(lp->y0 + gs_gte_ofs_y),
              _HF(lp->x1 + gs_gte_ofs_x), _HF(lp->y1 + gs_gte_ofs_y));
    gs_link(entry, l, 4);
    sort_tpage(entry, ATTR_ABR(lp->attribute) << 5);
}

// cc: ASPSX
void GsSortLine(GsLINE *lp, GsOT *otp, u_short pri) {
    GsOT_TAG *entry;
    LINE_F2 *l;

    gs_set_tag_2d(gs_source_key(lp));

    if (ATTR_HIDDEN(lp->attribute)) {
        return;
    }
    entry = gs_ot_entry(otp, pri);
    l = (LINE_F2 *)gs_alloc_packet(sizeof(LINE_F2));
    setLineF2(l);
    setSemiTrans(l, ATTR_ABE(lp->attribute));
    setRGB0(l, lp->r, lp->g, lp->b);
    setXY2(l, _HF(lp->x0 + gs_gte_ofs_x), _HF(lp->y0 + gs_gte_ofs_y),
              _HF(lp->x1 + gs_gte_ofs_x), _HF(lp->y1 + gs_gte_ofs_y));
    gs_link(entry, l, 3);
    sort_tpage(entry, ATTR_ABR(lp->attribute) << 5);
}

// cc: ASPSX
void GsSortObject4(GsDOBJ2 *objp, GsOT *otp, int shift, u_int *scratch) {
    u_int a = objp->attribute;
    const u_int *obj;
    const SVECTOR *verts, *norms;
    const u_int *pkt;
    u_int nprim, pi;
    int shade;
    int abe;
    int ot_n;

    (void)scratch;
    if (a & GsDOFF) {
        return;
    }
    obj = objp->tmd;
    verts = (const SVECTOR *)obj_ptr(obj, 0);
    norms = (const SVECTOR *)obj_ptr(obj, 2);
    pkt = (const u_int *)obj_ptr(obj, 4);
    nprim = obj[5];

    if (a & GsLOFF) {
        shade = SHADE_NONE;
    } else {
        int fog = (a & (1u << 5)) ? ((a >> 3) & 1) : (gs_light_mode & 1);
        shade = fog ? SHADE_FOG : SHADE_LIT;
    }
    abe = (a >> 30) & 1;
    ot_n = 1 << otp->length;
    {
        const uint64_t key = gs_source_key(objp);
        const u_int r0 = CFC2(0), r1 = CFC2(1), r2 = CFC2(2), r3 = CFC2(3), r4 = CFC2(4);
        const int rot[9] = { (short)r0, (short)(r0 >> 16), (short)r1, (short)(r1 >> 16), (short)r2,
                             (short)(r2 >> 16), (short)r3, (short)(r3 >> 16), (short)r4 };
        const int tr[3] = { (int)CFC2(5), (int)CFC2(6), (int)CFC2(7) };
        const int ofx = (int)CFC2(24), ofy = (int)CFC2(25), h = (u_short)CFC2(26);

    for (pi = 0; pi < nprim; pi++) {
        u_int hdr = pkt[0];
        int ilen = (hdr >> 8) & 0xFF;
        int flag = (hdr >> 16) & 0xFF;
        int mode = hdr >> 24;
        const u_int *next = pkt + 1 + ilen;
        int iip, quad, tme, lit, fce, grd, nv, ncol, nidx, words;
        const u_char *d;
        const u_short *ix;
        u_char uv[4][2];
        u_short clut = 0, tpage = 0;
        u_int col[4];
        int vi[4], ni[4];
        u_int sxy[4];
        u_int out[4];
        int gour;
        int i, nclip, otz, idx;
        u_char code;
        GsOT_TAG *entry;
        void *prim;

        if ((mode & 0xE0) != 0x20) {
            pkt = next; /* lines / sprites in TMDs: not used by Lain */
            continue;
        }
        gs_set_tag(key, pi);
        iip = mode & 0x10;
        quad = mode & 0x08;
        tme = mode & 0x04;
        lit = !(flag & 1);
        fce = flag & 2;
        grd = flag & 4;
        nv = quad ? 4 : 3;

        if (lit) {
            ncol = tme ? 0 : (grd ? nv : 1);
            nidx = iip ? 2 * nv : nv + 1;
        } else {
            ncol = (iip || grd) ? nv : 1;
            nidx = nv;
        }
        words = (tme ? nv : 0) + ncol + (nidx + 1) / 2;
        if (words != ilen) {
            if (!warned_ilen) {
                warned_ilen = 1;
                fprintf(stderr, "libgs: TMD packet mode %02x flag %02x: %d words, expected %d\n",
                        mode, flag, ilen, words);
            }
            pkt = next;
            continue;
        }

        /* Decode. */
        d = (const u_char *)(pkt + 1);
        if (tme) {
            for (i = 0; i < nv; i++, d += 4) {
                uv[i][0] = d[0];
                uv[i][1] = d[1];
                if (i == 0) {
                    clut = (u_short)(d[2] | (d[3] << 8));
                } else if (i == 1) {
                    tpage = (u_short)(d[2] | (d[3] << 8));
                }
            }
        }
        for (i = 0; i < ncol; i++, d += 4) {
            col[i] = d[0] | (d[1] << 8) | (d[2] << 16);
        }
        for (; i < nv; i++) {
            col[i] = col[0];
        }
        if (tme && lit) {
            for (i = 0; i < nv; i++) {
                col[i] = 0x808080;
            }
        }
        ix = (const u_short *)d;
        for (i = 0; i < nv; i++) {
            if (!lit) {
                vi[i] = ix[i];
                ni[i] = 0;
            } else if (iip) {
                ni[i] = ix[2 * i];
                vi[i] = ix[2 * i + 1];
            } else {
                ni[i] = ix[0];
                vi[i] = ix[1 + i];
            }
        }
        pkt = next;

        /* Transform, reject on GTE errors (behind / too near / far off
         * screen) and back faces, like the PS1 handlers. */
        gte_ldv3(&verts[vi[0]], &verts[vi[1]], &verts[vi[2]]);
        gte_rtpt();
        if (CFC2(31) & 0x80000000u) {
            continue;
        }
        gte_nclip();
        nclip = MFC2_S(24);
        if (!fce && nclip <= 0) {
            continue;
        }
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        if (quad) {
            gte_ldv0(&verts[vi[3]]);
            gte_rtps();
            if (CFC2(31) & 0x80000000u) {
                continue;
            }
            gte_stsxy(&sxy[3]);
            gte_avsz4();
        } else {
            gte_avsz3();
        }
        otz = (int)MFC2(7);
        idx = (otz - (int)otp->offset) >> shift;
        if (idx < 0) {
            idx = 0;
        } else if (idx >= ot_n) {
            idx = ot_n - 1;
        }
        entry = &otp->org[idx];

        /* Colours. */
        gour = iip || ncol > 1;
        code = (u_char)(0x20 | (gour ? 0x10 : 0) | (quad ? 0x08 : 0) | (tme ? 0x04 : 0) |
                        (mode & 0x03) | (abe << 1));
        for (i = 0; i < (gour ? nv : 1); i++) {
            u_int rgb = col[i] | ((u_int)code << 24);

            if (lit && shade != SHADE_NONE) {
                out[i] = light_color(&norms[iip ? ni[i] : ni[0]], rgb, shade) & 0xFFFFFF;
            } else {
                out[i] = col[i];
            }
        }

#define SET_RGB(p, n, c) ((p)->r##n = (c) & 0xFF, (p)->g##n = ((c) >> 8) & 0xFF, (p)->b##n = ((c) >> 16) & 0xFF)
#define SET_XY(p, n) (*(u_int *)&(p)->x##n = sxy[n])
#define SET_UV(p, n) ((p)->u##n = uv[n][0], (p)->v##n = uv[n][1])

        switch (code & 0x1C) {
        case 0x00: { POLY_F3 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyF3(q);
            SET_RGB(q, 0, out[0]); SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2); break; }
        case 0x08: { POLY_F4 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyF4(q);
            SET_RGB(q, 0, out[0]); SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2); SET_XY(q, 3); break; }
        case 0x10: { POLY_G3 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyG3(q);
            SET_RGB(q, 0, out[0]); SET_RGB(q, 1, out[1]); SET_RGB(q, 2, out[2]);
            q->pad1 = q->pad2 = 0;
            SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2); break; }
        case 0x18: { POLY_G4 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyG4(q);
            SET_RGB(q, 0, out[0]); SET_RGB(q, 1, out[1]); SET_RGB(q, 2, out[2]); SET_RGB(q, 3, out[3]);
            q->pad1 = q->pad2 = q->pad3 = 0;
            SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2); SET_XY(q, 3); break; }
        case 0x04: { POLY_FT3 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyFT3(q);
            SET_RGB(q, 0, out[0]); SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2);
            SET_UV(q, 0); SET_UV(q, 1); SET_UV(q, 2); q->clut = clut; q->tpage = tpage; q->pad1 = 0; break; }
        case 0x0C: { POLY_FT4 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyFT4(q);
            SET_RGB(q, 0, out[0]); SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2); SET_XY(q, 3);
            SET_UV(q, 0); SET_UV(q, 1); SET_UV(q, 2); SET_UV(q, 3); q->clut = clut; q->tpage = tpage;
            q->pad1 = q->pad2 = 0; break; }
        case 0x14: { POLY_GT3 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyGT3(q);
            SET_RGB(q, 0, out[0]); SET_RGB(q, 1, out[1]); SET_RGB(q, 2, out[2]); q->p1 = q->p2 = 0;
            SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2);
            SET_UV(q, 0); SET_UV(q, 1); SET_UV(q, 2); q->clut = clut; q->tpage = tpage; q->pad2 = 0; break; }
        default: { POLY_GT4 *q = gs_alloc_packet(sizeof(*q)); prim = q; setPolyGT4(q);
            SET_RGB(q, 0, out[0]); SET_RGB(q, 1, out[1]); SET_RGB(q, 2, out[2]); SET_RGB(q, 3, out[3]);
            q->p1 = q->p2 = q->p3 = 0;
            SET_XY(q, 0); SET_XY(q, 1); SET_XY(q, 2); SET_XY(q, 3);
            SET_UV(q, 0); SET_UV(q, 1); SET_UV(q, 2); SET_UV(q, 3); q->clut = clut; q->tpage = tpage;
            q->pad2 = q->pad3 = 0; break; }
        }
#undef SET_RGB
#undef SET_XY
#undef SET_UV

        ((P_TAG *)prim)->code = code;
        gs_link(entry, prim, getlen(prim));
        {
            short mv[4 * 3];
            for (i = 0; i < nv; i++) {
                mv[i * 3] = verts[vi[i]].vx;
                mv[i * 3 + 1] = verts[vi[i]].vy;
                mv[i * 3 + 2] = verts[vi[i]].vz;
            }
            LainInterp_NotePacket(prim, nv, mv, sxy, rot, tr, h, ofx, ofy);
        }
#if USE_PGXP && USE_EXTENDED_PRIM_POINTERS
        ((P_TAG *)prim)->pgxp_index = PGXP_GetIndex(1);
#endif
    }
    }
    gs_set_tag(0, 0);
}

// cc: ASPSX
GsOT *GsSortOt(GsOT *ot_src, GsOT *ot_dest) {
    P_TAG *last;
    GsOT_TAG *entry;

    /* The source list runs from its head (tag) down to org[0] and on through
     * whatever was sorted at org[0]; find its last node. */
    last = (P_TAG *)ot_src->org;
    while (!isendprim(last)) {
        last = (P_TAG *)nextPrim(last);
    }

    entry = gs_ot_entry(ot_dest, (int)ot_src->point);
    setaddr(last, getaddr(entry));
    setaddr(entry, ot_src->tag);
    return ot_dest;
}

// cc: ASPSX
void GsSortPoly(void *prim, GsOT *otp, u_short pri) {
    u_char code = ((P_TAG *)prim)->code;
    size_t size;
    void *p;

    gs_set_tag_2d(gs_source_key(prim));

    if ((code & 0xE0) != 0x20) {
        return; /* not a polygon */
    }
    switch (code & 0x1C) {
    case 0x00: size = sizeof(POLY_F3); break;
    case 0x04: size = sizeof(POLY_FT3); break;
    case 0x08: size = sizeof(POLY_F4); break;
    case 0x0C: size = sizeof(POLY_FT4); break;
    case 0x10: size = sizeof(POLY_G3); break;
    case 0x14: size = sizeof(POLY_GT3); break;
    case 0x18: size = sizeof(POLY_G4); break;
    default:   size = sizeof(POLY_GT4); break;
    }
    p = gs_alloc_packet(size);
    memcpy(p, prim, size);

    if (gs_gte_ofs_x != 0 || gs_gte_ofs_y != 0) {
        switch (code & 0x1C) {
        case 0x00: { POLY_F3 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); break; }
        case 0x04: { POLY_FT3 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); break; }
        case 0x08: { POLY_F4 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); shift_xy(&q->x3, &q->y3); break; }
        case 0x0C: { POLY_FT4 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); shift_xy(&q->x3, &q->y3); break; }
        case 0x10: { POLY_G3 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); break; }
        case 0x14: { POLY_GT3 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); break; }
        case 0x18: { POLY_G4 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); shift_xy(&q->x3, &q->y3); break; }
        default:   { POLY_GT4 *q = p; shift_xy(&q->x0, &q->y0); shift_xy(&q->x1, &q->y1); shift_xy(&q->x2, &q->y2); shift_xy(&q->x3, &q->y3); break; }
        }
    }
    gs_link(gs_ot_entry(otp, pri), p, (int)(size / 4) - P_LEN);
}

// cc: ASPSX
void GsSortSprite(GsSPRITE *sp, GsOT *otp, u_short pri) {
    u_int a = sp->attribute;
    int unit_scale;
    MATRIX m;
    SVECTOR c[4];
    POLY_FT4 *p;
    int u0, u1, v0, v1;
    int wm1, hm1;

    gs_set_tag_2d(gs_source_key(sp));

    if (ATTR_HIDDEN(a) || sp->w == 0 || sp->h == 0) {
        return;
    }

    unit_scale = sp->scalex == ONE && sp->scaley == ONE;
    if (ATTR_ROTOFF(a) ||
        (unit_scale && sp->rotate == 0 && (a & ((1u << 22) | (1u << 23))) == 0)) {
        sort_sprt(sp, otp, pri, sp->x - sp->mx, sp->y - sp->my);
        return;
    }

    /* Rotate (rotate: 4096 per degree), scale, and place at depth h so that
     * the perspective transform maps one unit to one pixel. Like the original
     * this goes through the GTE and replaces its rotation/translation, and the
     * GTE screen offset applies. */
    if (sp->rotate == 0) {
        gs_mat_identity(&m);
    } else {
        SVECTOR r = {0, 0, 0, 0};
        r.vz = (short)(sp->rotate / 360);
        RotMatrix(&r, &m);
    }
    if (!unit_scale) {
        scale_columns(&m, sp->scalex, sp->scaley, 0);
    }
    m.t[0] = sp->x;
    m.t[1] = sp->y;
    m.t[2] = (int)CFC2(26); /* projection distance h */
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    c[0].vx = -sp->mx;         c[0].vy = -sp->my;
    c[1].vx = sp->w - sp->mx;  c[1].vy = -sp->my;
    c[2].vx = -sp->mx;         c[2].vy = sp->h - sp->my;
    c[3].vx = sp->w - sp->mx;  c[3].vy = sp->h - sp->my;
    c[0].vz = c[1].vz = c[2].vz = c[3].vz = 0;
    c[0].pad = c[1].pad = c[2].pad = c[3].pad = 0;

    p = (POLY_FT4 *)gs_alloc_packet(sizeof(POLY_FT4));
    gte_ldv3(&c[0], &c[1], &c[2]);
    gte_rtpt();
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    gte_ldv0(&c[3]);
    gte_rtps();
    gte_stsxy(&p->x3);

    wm1 = sp->w - 1;
    hm1 = sp->h - 1;
    if (ATTR_HFLIP(a)) {
        u0 = (sp->u + wm1) & 0xFF;
        u1 = sp->u;
    } else {
        u0 = sp->u;
        u1 = (sp->u + wm1) & 0xFF;
    }
    if (ATTR_VFLIP(a)) {
        v0 = (sp->v + hm1) & 0xFF;
        v1 = sp->v;
    } else {
        v0 = sp->v;
        v1 = (sp->v + hm1) & 0xFF;
    }

    setPolyFT4(p);
    setSemiTrans(p, ATTR_ABE(a));
    setShadeTex(p, ATTR_BRIGHT_OFF(a));
    setRGB0(p, sp->r, sp->g, sp->b);
    setUV4(p, u0, v0, u1, v0, u0, v1, u1, v1);
    p->clut = getClut(sp->cx, sp->cy);
    p->tpage = sprite_tpage(sp);
    p->pad1 = 0;
    p->pad2 = 0;
    gs_link(gs_ot_entry(otp, pri), p, 9);
#if USE_PGXP && USE_EXTENDED_PRIM_POINTERS
    ((P_TAG *)p)->pgxp_index = PGXP_GetIndex(1);
#endif
}

// cc: ASPSX
void GsSwapDispBuff(void) {
    static unsigned int presented_at_last_swap;

    /* Present the frame drawn into the current buffer (a no-op when the game
     * already did so, e.g. through ResetGraph(1)). A frame with no drawing at
     * all (a movie frame uploaded with LoadImage) still has to be shown: open
     * an empty scene, which starts from the display area of VRAM. */
    if (g_lain_scenesPresented == presented_at_last_swap) {
        PsyX_BeginScene();
    }
    PsyX_EndScene();
    presented_at_last_swap = g_lain_scenesPresented;
    gs_frame++; /* new frame: source occurrence counts restart */

    GsDISPENV.disp.x = gs_buf_x[PSDIDX];
    GsDISPENV.disp.y = gs_buf_y[PSDIDX];
    GsDISPENV.disp.w = gs_disp_w;
    GsDISPENV.disp.h = gs_disp_h;
    PutDispEnv(&GsDISPENV);
    SetDispMask(1);

    PSDCNT++;
    if (PSDCNT == 0) {
        PSDCNT = 1;
    }
    PSDIDX ^= 1;
    GsSetDrawBuffClip();
    GsSetDrawBuffOffset();
}
