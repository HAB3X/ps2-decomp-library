/* psyq: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void DecDCTvlcBuild(u_short *table) {
    long back;
    u_char *src;
    u_char *dst;
    u_char c;
    long n;
    long i;

    back = 0;
    src = D_80076A28;
    dst = (u_char *)table;
    do {
        c = *src++;
        n = c;
        if (c < 0xF0) {
            if (back != 0) {
                for (; n >= 0; n--) {
                    *dst = *(dst - back);
                    dst++;
                }
            } else {
                for (; n >= 0; n--) {
                    *dst++ = *src++;
                }
            }
        } else {
            back = 0;
            if (c != 0xF0) {
                back = ((c << 8) | *src++) - 0xF0FF;
            }
        }
    } while (back != 0xF00);
    for (i = 4; i < 0x8800; i++) {
        table[i] ^= table[i - 4];
    }
}

// cc: MASPSX
u_long *GsTMDdivTF3NL(TMD_P_TF3 *op, SVECTOR *vp, SVECTOR *np, POLY_FT3 *pk, u_long n, u_long shift, GsOT *ot,
                      DIVPOLYGON3 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    u_long col;
    CRVECTOR3 *cr;
    long p;
    u_short otz;
    long flag;
    u_long i;

    col = 0x24808080;
    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        if (!(op->dummy & 2)) {
            if (RotAverageNclip3(&r0->v, &r1->v, &r2->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy, &p,
                                 (long *)&otz, &flag) > 0) {
                func_8005D104(&r0->sz, &r1->sz, &r2->sz);
                divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
                *(u_long *)&divp->rgbc = col;
                divp->rgbc.cd = op->cd | (D_801DBFA4 << 1);
                divp->clut = op->clut;
                divp->tpage = op->tpage;
                *(u_long *)r0->uv = *(u_long *)&op->tu0;
                *(u_long *)r1->uv = *(u_long *)&op->tu1;
                *(u_long *)r2->uv = *(u_long *)&op->tu2;
                pk = RCpolyFT3A(pk, divp, 0, cr);
            }
        } else {
            otz = RotAverage3(&r0->v, &r1->v, &r2->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy, &p,
                              &flag);
            func_8005D104(&r0->sz, &r1->sz, &r2->sz);
            divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
            *(u_long *)&divp->rgbc = col;
            divp->rgbc.cd = op->cd | (D_801DBFA4 << 1);
            divp->clut = op->clut;
            divp->tpage = op->tpage;
            *(u_long *)r0->uv = *(u_long *)&op->tu0;
            *(u_long *)r1->uv = *(u_long *)&op->tu1;
            *(u_long *)r2->uv = *(u_long *)&op->tu2;
            pk = RCpolyFT3A(pk, divp, 0, cr);
        }
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTF4L(TMD_P_TF4 *op, SVECTOR *vp, SVECTOR *np, POLY_FT4 *pk, u_long n, u_long shift, GsOT *ot,
                      DIVPOLYGON4 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    RVECTOR *r3;
    u_long col;
    CRVECTOR4 *cr;
    long p;
    u_short otz;
    long flag;
    u_long i;

    col = 0x2C808080;
    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    r3 = &divp->r3;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    divp->cr[0].r3 = r3;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        r3->v = vp[op->v3];
        if (RotAverageNclip4(&r0->v, &r1->v, &r2->v, &r3->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy,
                             (long *)&r3->sxy, &p, (long *)&otz, &flag) <= 0) {
            continue;
        }
        func_8005DB44(&r0->sz, &r1->sz, &r2->sz, &r3->sz);
        NormalColorCol(&np[op->n0], (CVECTOR *)&col, &divp->rgbc);
        divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
        divp->rgbc.cd = op->cd | (D_801DBFA4 << 1);
        divp->clut = op->clut;
        divp->tpage = op->tpage;
        *(u_long *)r0->uv = *(u_long *)&op->tu0;
        *(u_long *)r1->uv = *(u_long *)&op->tu1;
        *(u_long *)r2->uv = *(u_long *)&op->tu2;
        *(u_long *)r3->uv = *(u_long *)&op->tu3;
        pk = RCpolyFT4A(pk, divp, 0, cr);
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTF4NL(TMD_P_TF4 *op, SVECTOR *vp, SVECTOR *np, POLY_FT4 *pk, u_long n, u_long shift, GsOT *ot,
                      DIVPOLYGON4 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    RVECTOR *r3;
    u_long col;
    CRVECTOR4 *cr;
    long p;
    u_short otz;
    long flag;
    u_long i;

    col = 0x2C808080;
    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    r3 = &divp->r3;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    divp->cr[0].r3 = r3;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        r3->v = vp[op->v3];
        if (RotAverageNclip4(&r0->v, &r1->v, &r2->v, &r3->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy,
                             (long *)&r3->sxy, &p, (long *)&otz, &flag) <= 0) {
            continue;
        }
        func_8005DB44(&r0->sz, &r1->sz, &r2->sz, &r3->sz);
        divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
        *(u_long *)&divp->rgbc = col;
        divp->rgbc.cd = op->cd | (D_801DBFA4 << 1);
        divp->clut = op->clut;
        divp->tpage = op->tpage;
        *(u_long *)r0->uv = *(u_long *)&op->tu0;
        *(u_long *)r1->uv = *(u_long *)&op->tu1;
        *(u_long *)r2->uv = *(u_long *)&op->tu2;
        *(u_long *)r3->uv = *(u_long *)&op->tu3;
        pk = RCpolyFT4A(pk, divp, 0, cr);
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTG3NL(TMD_P_TG3 *op, SVECTOR *vp, SVECTOR *np, POLY_GT3 *pk, u_long n, u_long shift, GsOT *ot,
                      DIVPOLYGON3 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    CRVECTOR3 *cr;
    long p;
    u_short otz;
    long flag;
    u_long col;
    u_long i;

    col = 0x34808080;
    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    cr = &divp->cr[0];
    cr->r0 = r0;
    cr->r1 = r1;
    cr->r2 = r2;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        if (RotAverageNclip3(&r0->v, &r1->v, &r2->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy, &p,
                             (long *)&otz, &flag) <= 0) {
            continue;
        }
        func_8005D104(&r0->sz, &r1->sz, &r2->sz);
        divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
        divp->rgbc.cd = op->cd | (D_801DBFA4 << 1);
        divp->clut = op->clut;
        divp->tpage = op->tpage;
        *(u_long *)&r0->c = col;
        *(u_long *)&r1->c = col;
        *(u_long *)&r2->c = col;
        *(u_long *)r0->uv = *(u_long *)&op->tu0;
        *(u_long *)r1->uv = *(u_long *)&op->tu1;
        *(u_long *)r2->uv = *(u_long *)&op->tu2;
        pk = RCpolyGT3A(pk, divp, 0, cr);
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTG4NL(TMD_P_TG4 *op, SVECTOR *vp, SVECTOR *np, POLY_GT4 *pk, u_long n, u_long shift, GsOT *ot,
                      DIVPOLYGON4 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    RVECTOR *r3;
    CRVECTOR4 *cr;
    long p;
    u_short otz;
    long flag;
    u_long col;
    u_long i;

    col = 0x3C808080;
    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    r3 = &divp->r3;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    divp->cr[0].r3 = r3;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        r3->v = vp[op->v3];
        if (RotAverageNclip4(&r0->v, &r1->v, &r2->v, &r3->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy,
                             (long *)&r3->sxy, &p, (long *)&otz, &flag) <= 0) {
            continue;
        }
        func_8005DB44(&r0->sz, &r1->sz, &r2->sz, &r3->sz);
        divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
        divp->rgbc.cd = op->cd | (D_801DBFA4 << 1);
        divp->clut = op->clut;
        divp->tpage = op->tpage;
        *(u_long *)&r0->c = col;
        *(u_long *)&r1->c = col;
        *(u_long *)&r2->c = col;
        *(u_long *)&r3->c = col;
        *(u_long *)r0->uv = *(u_long *)&op->tu0;
        *(u_long *)r1->uv = *(u_long *)&op->tu1;
        *(u_long *)r2->uv = *(u_long *)&op->tu2;
        *(u_long *)r3->uv = *(u_long *)&op->tu3;
        pk = RCpolyGT4A(pk, divp, 0, cr);
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTNF3(TMD_P_TNF3 *op, SVECTOR *vp, POLY_FT3 *pk, u_long n, u_long shift, GsOT *ot, DIVPOLYGON3 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    CRVECTOR3 *cr;
    long p;
    u_short otz;
    long flag;
    u_long i;

    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        if (!(op->dummy & 2)) {
            if (RotAverageNclip3(&r0->v, &r1->v, &r2->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy, &p,
                                 (long *)&otz, &flag) > 0) {
                func_8005D104(&r0->sz, &r1->sz, &r2->sz);
                divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
                *(u_long *)&divp->rgbc = *(u_long *)&op->r0;
                divp->rgbc.cd = (D_801DBFA4 << 1) | (op->cd & 0xFE);
                divp->clut = op->clut;
                divp->tpage = op->tpage;
                *(u_long *)r0->uv = *(u_long *)&op->tu0;
                *(u_long *)r1->uv = *(u_long *)&op->tu1;
                *(u_long *)r2->uv = *(u_long *)&op->tu2;
                pk = RCpolyFT3A(pk, divp, 0, cr);
            }
        } else {
            otz = RotAverage3(&r0->v, &r1->v, &r2->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy, &p,
                              &flag);
            func_8005D104(&r0->sz, &r1->sz, &r2->sz);
            divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
            *(u_long *)&divp->rgbc = *(u_long *)&op->r0;
            divp->rgbc.cd = (D_801DBFA4 << 1) | (op->cd & 0xFE);
            divp->clut = op->clut;
            divp->tpage = op->tpage;
            *(u_long *)r0->uv = *(u_long *)&op->tu0;
            *(u_long *)r1->uv = *(u_long *)&op->tu1;
            *(u_long *)r2->uv = *(u_long *)&op->tu2;
            pk = RCpolyFT3A(pk, divp, 0, cr);
        }
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTNF4(TMD_P_TNF4 *op, SVECTOR *vp, POLY_FT4 *pk, u_long n, u_long shift, GsOT *ot, DIVPOLYGON4 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    RVECTOR *r3;
    CRVECTOR4 *cr;
    long p;
    u_short otz;
    long flag;
    u_long i;

    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    r3 = &divp->r3;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    divp->cr[0].r3 = r3;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        r3->v = vp[op->v3];
        if (RotAverageNclip4(&r0->v, &r1->v, &r2->v, &r3->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy,
                             (long *)&r3->sxy, &p, (long *)&otz, &flag) <= 0) {
            continue;
        }
        func_8005DB44(&r0->sz, &r1->sz, &r2->sz, &r3->sz);
        divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
        *(u_long *)&divp->rgbc = *(u_long *)&op->r0;
        divp->rgbc.cd = (D_801DBFA4 << 1) | (op->cd & 0xFE);
        divp->clut = op->clut;
        divp->tpage = op->tpage;
        *(u_long *)r0->uv = *(u_long *)&op->tu0;
        *(u_long *)r1->uv = *(u_long *)&op->tu1;
        *(u_long *)r2->uv = *(u_long *)&op->tu2;
        *(u_long *)r3->uv = *(u_long *)&op->tu3;
        pk = RCpolyFT4A(pk, divp, 0, cr);
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTNG3(TMD_P_TNG3 *op, SVECTOR *vp, POLY_GT3 *pk, u_long n, u_long shift, GsOT *ot, DIVPOLYGON3 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    CRVECTOR3 *cr;
    long p;
    u_short otz;
    long flag;
    u_long i;

    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        if (RotAverageNclip3(&r0->v, &r1->v, &r2->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy, &p,
                             (long *)&otz, &flag) <= 0) {
            continue;
        }
        func_8005D104(&r0->sz, &r1->sz, &r2->sz);
        divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
        divp->rgbc.cd = (D_801DBFA4 << 1) | (op->cd & 0xFE);
        divp->clut = op->clut;
        divp->tpage = op->tpage;
        *(u_long *)&r0->c = *(u_long *)&op->r0;
        *(u_long *)&r1->c = *(u_long *)&op->r1;
        *(u_long *)&r2->c = *(u_long *)&op->r2;
        *(u_long *)r0->uv = *(u_long *)&op->tu0;
        *(u_long *)r1->uv = *(u_long *)&op->tu1;
        *(u_long *)r2->uv = *(u_long *)&op->tu2;
        pk = RCpolyGT3A(pk, divp, 0, cr);
    }
    return (u_long *)pk;
}

// cc: MASPSX
u_long *GsTMDdivTNG4(TMD_P_TNG4 *op, SVECTOR *vp, POLY_GT4 *pk, u_long n, u_long shift, GsOT *ot, DIVPOLYGON4 *divp) {
    RVECTOR *r0;
    RVECTOR *r1;
    RVECTOR *r2;
    RVECTOR *r3;
    CRVECTOR4 *cr;
    long p;
    u_short otz;
    long flag;
    u_long i;

    r0 = &divp->r0;
    r1 = &divp->r1;
    r2 = &divp->r2;
    r3 = &divp->r3;
    cr = &divp->cr[0];
    divp->cr[0].r0 = r0;
    divp->cr[0].r1 = r1;
    divp->cr[0].r2 = r2;
    divp->cr[0].r3 = r3;
    for (i = 0; i < n; op++, i++) {
        r0->v = vp[op->v0];
        r1->v = vp[op->v1];
        r2->v = vp[op->v2];
        r3->v = vp[op->v3];
        if (RotAverageNclip4(&r0->v, &r1->v, &r2->v, &r3->v, (long *)&r0->sxy, (long *)&r1->sxy, (long *)&r2->sxy,
                             (long *)&r3->sxy, &p, (long *)&otz, &flag) <= 0) {
            continue;
        }
        func_8005DB44(&r0->sz, &r1->sz, &r2->sz, &r3->sz);
        divp->ot = (u_long *)(ot->org + ((otz - ot->offset) >> shift));
        divp->rgbc.cd = (D_801DBFA4 << 1) | (op->cd & 0xFE);
        divp->clut = op->clut;
        divp->tpage = op->tpage;
        *(u_long *)&r0->c = *(u_long *)&op->r0;
        *(u_long *)&r1->c = *(u_long *)&op->r1;
        *(u_long *)&r2->c = *(u_long *)&op->r2;
        *(u_long *)&r3->c = *(u_long *)&op->r3;
        *(u_long *)r0->uv = *(u_long *)&op->tu0;
        *(u_long *)r1->uv = *(u_long *)&op->tu1;
        *(u_long *)r2->uv = *(u_long *)&op->tu2;
        *(u_long *)r3->uv = *(u_long *)&op->tu3;
        pk = RCpolyGT4A(pk, divp, 0, cr);
    }
    return (u_long *)pk;
}

// cc: MASPSX
void __sn_cpp_structors(long start, long end) {
    void (*fn)(void);

    while (start < end) {
        fn = *(void (**)(void))start;
        if (fn != NULL) {
            fn();
        }
        start += 4;
    }
}

// cc: MASPSX
void _padInitDirPort(void) {
    bzero(D_801DDCB0, sizeof(D_801DDCB0));
    D_80077994 = D_801DDCB0;
    D_801DDCB0[0].unk3C = D_801DDE90;
    D_801DDCB0[0].unk40 = D_801DDED8;
    D_801DDCB0[1].unk3C = D_801DDE90 + 0x23;
    D_801DDCB0[1].unk40 = D_801DDED8 + 0x23;
    D_80077960 = func_8006B5EC;
    D_80077964 = func_8006B584;
    D_80077968 = func_8006B6F0;
    D_8007796C = func_8006B7AC;
    D_80077974 = func_8006BA28;
    D_80077984 = func_8006B6E0;
    D_80077978 = func_8006BA48;
    D_8007797C = func_8006BEA4;
    D_80077980 = func_8006BB58;
}

// cc: MASPSX
static __inline__ int card_read_sync(long chan, long block, u_char *buf) {
    if (func_80069024(chan, block, buf) != 1) {
        return 0;
    }
    while (!(func_80069034(chan >> 4) & 1)) {
    }
    return 1;
}

// cc: MASPSX
int catan(int a) {
    long x[14], y[14], z[14];
    int i;

    x[0] = 0x1000;
    y[0] = a;
    z[0] = 0;
    for (i = 0; i < 12; i++) {
        if (y[i] < 0) {
            x[i + 1] = x[i] - (y[i] >> i);
            y[i + 1] = y[i] + (x[i] >> i);
            z[i + 1] = z[i] - D_80071868[i];
        } else {
            x[i + 1] = x[i] + (y[i] >> i);
            y[i + 1] = y[i] - (x[i] >> i);
            z[i + 1] = z[i] + D_80071868[i];
        }
    }
    return z[12];
}

// cc: MASPSX
static __inline__ void cd_read_end(void) {
    func_8005A3A4(D_80070FD8[0].oldReady);
    if (D_80070B4C & 1) {
        func_8005A7A4((void (*)())D_80070FD8[0].oldData);
    }
    func_8005B1C4((long)func_8005A7D4);
    CdControlF(CdlPause, NULL);
    D_80070FD8->busy = 1;
}

// cc: MASPSX
static __inline__ int find_device(void) {
    DevEntry *dev;
    DevEntry *table = DEV_TABLE;
    u_long count = DEV_TABLE_SIZE / sizeof(DevEntry);

    for (dev = table; dev < table + count; dev++) {
        if (dev->name != NULL && strcmp(dev->name, D_801DDC48) == 0) {
            D_801DDC40 = dev->func;
            return 1;
        }
    }
    return 0;
}

// cc: MASPSX
void func_8004AC20(u_char *addr, u_long size) {
    u_short *p = (u_short *)addr;
    u_short stat;
    u_short cnt;
    int n;
    int i;
    u_int wait;

    stat = D_8006EF24[0xD7] & 0x7FF;
    D_8006EF24[0xD3] = D_8006EF3C;
    _spu_Fw1ts();
    while (size != 0) {
        n = size > 0x40 ? 0x40 : size;
        for (i = 0; i < n; i += 2) {
            D_8006EF24[0xD4] = *p++;
        }
        cnt = D_8006EF24[0xD5];
        cnt &= ~0x30;
        cnt |= 0x10;
        D_8006EF24[0xD5] = cnt;
        _spu_Fw1ts();
        wait = 0;
        while (D_8006EF24[0xD7] & 0x400) {
            if (++wait > 0xF00) {
                printf("SPU:T/O [%s]\n", "wait (wrdy H -> L)");
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        size -= n;
    }
    cnt = D_8006EF24[0xD5];
    cnt &= ~0x30;
    D_8006EF24[0xD5] = cnt;
    wait = 0;
    while ((D_8006EF24[0xD7] & 0x7FF) != stat) {
        if (++wait > 0xF00) {
            printf("SPU:T/O [%s]\n", "wait (dmaf clear/W)");
            break;
        }
    }
}

// cc: MASPSX
void func_8004B428(void) {
    *D_8006EF38 = (*D_8006EF38 & 0xF0FFFFFF) | 0x20000000;
}

// cc: MASPSX
void func_8004B450(void) {
    *D_8006EF38 = (*D_8006EF38 & 0xF0FFFFFF) | 0x22000000;
}

// cc: MASPSX
void func_8004C300(short seq) {
    int i;

    _SsVmSetSeqVol(seq, 0, 0, 1);
    _SsVmSeqKeyOff(seq);
    D_801D8610 &= ~(1 << seq);
    i = 0;
    if (D_801D8E9A > 0) do {
        D_801D8618[seq][i].flags = 0;
        D_801D8618[seq][i].unk22 = -1;
        D_801D8618[seq][i].unk23 = 0;
        D_801D8618[seq][i].unk48 = 0;
        D_801D8618[seq][i].unk4A = 0;
        D_801D8618[seq][i].unk9C = 0;
        D_801D8618[seq][i].unkA0 = 0;
        D_801D8618[seq][i].unk4C = 0;
        D_801D8618[seq][i].unkAC = 0;
        D_801D8618[seq][i].unkA8 = 0;
        D_801D8618[seq][i].unkA4 = 0;
        D_801D8618[seq][i].unk4E = 0;
        D_801D8618[seq][i].voll = 0x7F;
        D_801D8618[seq][i].volr = 0x7F;
    } while (++i < D_801D8E9A);
}

// cc: MASPSX
void func_8004C5B0(void) {
    _SpuInit(0);
}

// cc: MASPSX
void func_8004DF40(short vabId, short prog, short tone, VagAtr vag, short fn, unsigned char data) {
    SsUtSetReverbType(data);
}

// cc: MASPSX
void func_8004DFA0(short vabId, short prog, short tone, VagAtr vag, short fn, unsigned char data) {
    SsUtSetReverbFeedback(data);
}

// cc: MASPSX
void func_8004DFD0(short vabId, short prog, short tone, VagAtr vag, short fn, unsigned char data) {
    SsUtSetReverbDelay(data);
}

// cc: MASPSX
void func_8004E000(short vabId, short prog, short tone, VagAtr vag, short fn, unsigned char data) {
    SsUtSetReverbDelay(data);
}

// cc: MASPSX
void func_8004ECA0(int start) {
    u_short target;
    u_long spec;
    long wait = 1000;

    while (--wait >= 0) {
    }
    D_8006F594.vsync = 0;
    D_8006F594.irq = 6;
    D_8006F594.half = 0;
    D_8006F594.prev = NULL;
    spec = 0xF2000002;
    target = 0x44E8;
    switch (D_8006F594.mode) {
    case 0:
        D_8006F594.irq = 0x7F;
        return;
    case 5:
        D_8006F594.irq = 0;
        if (start == 0) {
            D_8006F594.vsync = 1;
        } else {
            spec = 0xF2000003;
            target = 1;
        }
        break;
    case 3:
        target = 0x89D0;
        break;
    case 2:
        break;
    default:
        if (D_8006F594.manual != 0) {
            return;
        }
        if (D_8006F594.mode < 70) {
            target = 0x204CC0 / D_8006F594.mode;
            D_8006F594.half++;
        } else {
            target = 0x409980 / D_8006F594.mode;
        }
        break;
    }
    if (D_8006F594.vsync != 0) {
        EnterCriticalSection();
        VSyncCallback(D_8006F594.tick);
    } else {
        EnterCriticalSection();
        ResetRCnt(spec);
        SetRCnt(spec, target, 0x1000);
        if (D_8006F594.irq == 0) {
            D_8006F594.prev = InterruptCallback(D_8006F594.irq, NULL);
            InterruptCallback(D_8006F594.irq, func_8004EF10);
        } else if (D_8006F594.half == 0) {
            InterruptCallback(D_8006F594.irq, D_8006F594.tick);
        } else {
            InterruptCallback(D_8006F594.irq, func_8004EF5C);
        }
    }
    ExitCriticalSection();
}

// cc: MASPSX
void func_8004EF10(void) {
    if (D_8006F59C[1] != NULL) {
        D_8006F59C[1]();
    }
    D_8006F59C[0]();
}

// cc: MASPSX
void func_8004EF5C(void) {
    if (D_8006F5A8 == 0) {
        D_8006F5A8 = 1;
    } else {
        D_8006F5A8 = 0;
        D_8006F59C[0]();
    }
}

// cc: MASPSX
void func_80052050(void) {
    D_801D9678 = 0;
}

// cc: MASPSX
void func_80052060(void) {
    D_801D9678 = 2;
}

// cc: MASPSX
void func_80052AB0(long reg, u_short *out) {
    *out = D_8006EF24[reg * 8 + 6];
}

// cc: MASPSX
long func_80055BE8(long size, long sbaddr) {
    return sbaddr;
}

// cc: MASPSX
void func_8005655C(long count, long timeout) {
    volatile long t = timeout << 15;

    while (D_80070AE8 < count) {
        if (--t == -1) {
            puts("VSync: timeout\n");
            ChangeClearPad(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

// cc: MASPSX
void *func_80056788(void) {
    if (D_8006FA20.inited != 0) {
        return NULL;
    }
    *D_80070AAC = *D_80070AB0 = 0;
    *D_80070AB4 = 0x33333333;
    func_80056C90((long *)&D_8006FA20, sizeof(IntrEnv) / 4);
    if (setjmp(D_8006FA20.buf)) {
        func_80056860();
    }
    D_8006FA20.buf[1] = (u_long)&D_8006FA20.stack[1004];
    HookEntryInt(D_8006FA20.buf);
    D_8006FA20.inited = 1;
    D_80070AA8->vsyncCallbacks = startIntrVSync();
    D_80070AA8->dmaCallback = startIntrDMA();
    func_8006A76C(D_80070AA8);
    ExitCriticalSection();
    return &D_8006FA20;
}

// cc: MASPSX
void func_80056860(void) {
    int i;
    u_short mask;
    short pending;

    if (D_8006FA20.inited == 0) {
        printf("unexpected interrupt(%04x)\n", *D_80070AAC);
        ReturnFromException();
    }
    D_8006FA20.unk2 = 1;
    while ((mask = D_8006FA20.enabled & *D_80070AAC & *D_80070AB0) != 0) {
        for (i = 0; mask != 0 && i < 11; i++, mask >>= 1) {
            if (mask & 1) {
                *D_80070AAC = ~(1 << i);
                if (D_8006FA20.handlers[i] != NULL) {
                    D_8006FA20.handlers[i]();
                }
            }
        }
    }
    pending = *D_80070AAC & *D_80070AB0;
    if (pending) {
        if (D_80070AB8++ > 0x800) {
            printf("intr timeout(%04x:%04x)\n", *D_80070AAC, *D_80070AB0);
            D_80070AB8 = 0;
            *D_80070AAC = 0;
        }
    } else {
        D_80070AB8 = 0;
    }
    D_8006FA20.unk2 = 0;
    ReturnFromException();
}

// cc: MASPSX
void *func_80056A30(int irq, void (*func)()) {
    void (*old)() = D_8006FA20.handlers[irq];
    int mask;

    if (func != old && D_8006FA20.inited) {
        mask = *D_80070AB0;
        *D_80070AB0 = 0;
        if (func != NULL) {
            D_8006FA20.handlers[irq] = func;
            mask |= 1 << irq;
            D_8006FA20.enabled |= 1 << irq;
        } else {
            D_8006FA20.handlers[irq] = NULL;
            mask &= ~(1 << irq);
            D_8006FA20.enabled &= ~(1 << irq);
        }
        if (irq == 0) {
            ChangeClearPad(func == NULL);
            ChangeClearRCnt(3, func == NULL);
        }
        if (irq == 4) {
            ChangeClearRCnt(0, func == NULL);
        }
        if (irq == 5) {
            ChangeClearRCnt(1, func == NULL);
        }
        if (irq == 6) {
            ChangeClearRCnt(2, func == NULL);
        }
        *D_80070AB0 = mask;
    }
    return old;
}

// cc: MASPSX
void *func_80056B78(void) {
    if (D_8006FA20.inited == 0) {
        return NULL;
    }
    EnterCriticalSection();
    D_8006FA20.mask = *D_80070AB0;
    D_8006FA20.dpcr = *D_80070AB4;
    *D_80070AAC = *D_80070AB0 = 0;
    *D_80070AB4 &= 0x77777777;
    ResetEntryInt();
    D_8006FA20.inited = 0;
    return &D_8006FA20;
}

// cc: MASPSX
void *func_80056C18(void) {
    if (D_8006FA20.inited != 0) {
        return NULL;
    }
    HookEntryInt(D_8006FA20.buf);
    D_8006FA20.inited = 1;
    *D_80070AB0 = D_8006FA20.mask;
    *D_80070AB4 = D_8006FA20.dpcr;
    ExitCriticalSection();
    return &D_8006FA20;
}

// cc: MASPSX
void func_80056C90(long *p, int n) {
    int i = n - 1;

    if (n != 0) {
        do {
            *p++ = 0;
        } while (i-- != 0);
    }
}

// cc: MASPSX
void func_80056D0C(void) {
    int i;

    D_80070AE8++;
    for (i = 0; i < 8; i++) {
        if (D_80070AC8[i] != NULL) {
            D_80070AC8[i]();
        }
    }
}

// cc: MASPSX
void *func_80056D78(int index, void (*func)()) {
    void (*old)() = D_80070AC8[index];

    if (func != old) {
        D_80070AC8[index] = func;
    }
    return old;
}

// cc: MASPSX
void func_80056DA4(long *p, int n) {
    int i = n - 1;

    if (n != 0) {
        do {
            *p++ = 0;
        } while (i-- != 0);
    }
}

// cc: MASPSX
void func_80056E20(void) {
    u_long mask;
    int i;

    while ((mask = (*D_80070AF8 >> 24) & 0x7F) != 0) {
        for (i = 0; mask != 0 && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_80070AF8 &= (1 << (i + 24)) | 0xFFFFFF;
                if (D_80070AFC[i] != NULL) {
                    D_80070AFC[i]();
                }
            }
        }
    }
    if ((*D_80070AF8 & 0xFF000000) == 0x80000000 || (*D_80070AF8 & 0x8000)) {
        printf("DMA bus error: code=%08x\n", *D_80070AF8);
        for (i = 0; i < 7; i++) {
            printf("MADR[%d]=%08x\n", i, D_80070B1C[i].madr);
        }
    }
}

// cc: MASPSX
void func_8005704C(long *p, int n) {
    int i = n - 1;

    if (n != 0) {
        do {
            *p++ = 0;
        } while (i-- != 0);
    }
}

// cc: MASPSX
int func_80057164(void) {
    if (CD_init() != 0) {
        return 0;
    }
    return CD_initvol() == 0;
}

// cc: MASPSX
void func_800571A0(void) {
    DeliverEvent(0xF0000003, 0x20);
}

// cc: MASPSX
void func_800571C8(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: MASPSX
void func_800571F0(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: MASPSX
int func_8005757C(char *a, char *b) {
    return strncmp(a, b, 12) == 0;
}

// cc: MASPSX
int func_8005759C(void) {
    CdLBA lba;
    u_char *p;
    int i;

    if (func_80057BA0(1, 16, D_801DB4F8) != 1) {
        if (D_80070C48 > 0) {
            printf("CD_newmedia: Read error in cd_read(PVD)\n");
        }
        return 0;
    }
    if (strncmp(&D_801DB4F8[1], "CD001", 5) != 0) {
        if (D_80070C48 > 0) {
            printf("CD_newmedia: Disc format error in cd_read(PVD)\n");
        }
        return 0;
    }
    (&lba)->b = ((CdLBA *)&D_801DB4F8[0x8C])->b;
    if (func_80057BA0(1, lba.addr, D_801DB4F8) != 1) {
        if (D_80070C48 > 0) {
            printf("CD_newmedia: Read error (PT:%08x)\n", lba.addr);
        }
        return 0;
    }
    if (D_80070C48 > 1) {
        printf("CD_newmedia: sarching dir..\n");
    }
    i = 0;
    p = D_801DB4F8;
    while (p < D_801DB4F8 + 0x800) {
        if (p[0] == 0) {
            break;
        }
        D_801D9EF8[i].lba.b = ((CdLBA *)&p[2])->b;
        D_801D9EF8[i].parent = p[6];
        D_801D9EF8[i].id = i + 1;
        memcpy(D_801D9EF8[i].name, &p[8], p[0]);
        D_801D9EF8[i].name[p[0]] = 0;
        p += 8 + p[0] + p[0] % 2;
        if (D_80070C48 > 1) {
            printf("\t%08x,%04x,%04x,%s\n", D_801D9EF8[i].lba.addr, D_801D9EF8[i].id, D_801D9EF8[i].parent,
                   D_801D9EF8[i].name);
        }
        if (++i >= CdlMAXDIR) {
            break;
        }
    }
    if (i < CdlMAXDIR) {
        D_801D9EF8[i].parent = 0;
    }
    D_80070B58 = 0;
    if (D_80070C48 > 1) {
        printf("CD_newmedia: %d dir entries found\n", i);
    }
    return 1;
}

// cc: MASPSX
int func_80057860(long parent, char *name) {
    int i;

    for (i = 0; i < CdlMAXDIR; i++) {
        if (D_801D9EF8[i].parent == 0) {
            break;
        }
        if (D_801D9EF8[i].parent == parent && strcmp(name, D_801D9EF8[i].name) == 0) {
            return i + 1;
        }
    }
    return -1;
}

// cc: MASPSX
int func_80057904(int dir) {
    CdLBA lba;
    u_short *name; /* halfword view: "." and ".." are copied with lhu/sh */
    u_char *p;
    int i;

    if (dir == D_80070B58) {
        return 1;
    }
    if (func_80057BA0(1, (D_801D9EF8 - 1)[dir].lba.addr, D_801DB4F8) != 1) {
        if (D_80070C48 > 0) {
            printf("CD_cachefile: dir not found\n");
        }
        return -1;
    }
    if (D_80070C48 > 1) {
        printf("CD_cachefile: searching...\n");
    }
    i = 0;
    p = D_801DB4F8;
    while (p < D_801DB4F8 + 0x800) {
        if (p[0] == 0) {
            break;
        }
        (&lba)->b = ((CdLBA *)&p[2])->b;
        CdIntToPos(lba.addr, &D_801D98F8[i].pos);
        ((CdLBA *)&D_801D98F8[i].size)->b = ((CdLBA *)&p[10])->b;
        switch (i) {
        case 0:
            name = (u_short *)D_801D98F8[i].name;
            __builtin_strcpy((char *)name, ".");
            break;
        case 1:
            name = (u_short *)D_801D98F8[i].name;
            __builtin_strcpy((char *)name, "..");
            break;
        default:
            memcpy(D_801D98F8[i].name, &p[0x21], p[0x20]);
            D_801D98F8[i].name[p[0x20]] = 0;
            break;
        }
        if (D_80070C48 > 1) {
            printf("\t(%02x:%02x:%02x) %8d %s\n", D_801D98F8[i].pos.minute, D_801D98F8[i].pos.second,
                   D_801D98F8[i].pos.sector, D_801D98F8[i].size, D_801D98F8[i].name);
        }
        p += p[0];
        if (++i >= CdlMAXFILE) {
            break;
        }
    }
    D_80070B58 = dir;
    if (i < CdlMAXFILE) {
        D_801D98F8[i].name[0] = 0;
    }
    if (D_80070C48 > 1) {
        printf("CD_cachefile: %d files found\n", i);
    }
    return 1;
}

// cc: MASPSX
int func_80057BA0(int sectors, int sector, u_char *buf) {
    CdlLOC loc;

    CdIntToPos(sector, &loc);
    CdControl(CdlSetloc, (u_char *)&loc, 0);
    CdRead(sectors, (u_long *)buf, CdlModeSpeed);
    return CdReadSync(0, 0) == 0;
}

// cc: MASPSX
void func_80057C98(void) {
    StCdInterrupt();
}

// cc: MASPSX
void func_800580D4(long a, long b, long c) {
    D_801D98E8 = a;
    D_801D98C4 = b;
    D_801D98E4 = c;
}

// cc: MASPSX
void func_80058A10(long *dst, long *src, u_long n) {
    u_long i = 0;

    if (n != 0) {
        do {
            *dst++ = *src++;
            i++;
        } while (i < n);
    }
}

// cc: MASPSX
int func_80058BE4(void) {
    volatile u_char nReg;
    volatile u_char buf[8];
    int i, j;
    int err;

    *D_80070F04 = 1;
    nReg = *D_80070F08 & 7;
    if (nReg == 0) {
        return 0;
    }
    err = 0;
    while (nReg != (*D_80070F08 & 7)) {
        nReg = *D_80070F08 & 7;
    }
    for (i = 0; i < 8; i++) {
        if (!(*D_80070F04 & 0x20)) {
            break;
        }
        buf[i] = *D_80070F10;
    }
    for (j = i; j < 8; j++) {
        buf[j] = 0;
    }
    *D_80070F04 = 1;
    *D_80070F08 = 7;
    *D_80070F14 = 7;
    if (nReg != 3 || D_80070E04[D_80070C5D]) {
        if (!(D_80070C4C & CdlStatShellOpen) && (buf[0] & CdlStatShellOpen)) {
            D_80070C54++;
        }
        D_80070C4C = buf[0];
        D_80070C50 = buf[1];
        err = D_80070C4C & 0x1D;
    }
    if (nReg == 5) {
        if (D_80070C48 > 2) {
            printf("DiskError: ");
        }
        if (D_80070C48 > 2) {
            printf("com=%s,code=(%02x:%02x)\n", D_80070C64[D_80070C5D], D_80070C4C, D_80070C50);
        }
    }
    switch (nReg) {
    case 3:
        if (err) {
            D_80070F1C->sync = CdlDiskError;
            _memcpy(D_801DBD20, (u_char *)buf, 8);
            return 2;
        }
        if (D_80070D04[D_80070C5D]) {
            D_80070F1C->sync = CdlAcknowledge;
            _memcpy(D_801DBD20, (u_char *)buf, 8);
            return 1;
        }
        D_80070F1C->sync = CdlComplete;
        _memcpy(D_801DBD20, (u_char *)buf, 8);
        return 2;
    case 2:
        D_80070F1C->sync = err ? CdlDiskError : CdlComplete;
        _memcpy(D_801DBD20, (u_char *)buf, 8);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        D_80070F1C->ready = err ? CdlDiskError : CdlDataReady;
        _memcpy(D_801DBD28, (u_char *)buf, 8);
        *D_80070F04 = 0;
        *D_80070F08 = 0;
        return 4;
    case 4:
        D_80070F1C->ready = D_80070F1C->c = CdlDataEnd;
        _memcpy(D_801DBD30, (u_char *)buf, 8);
        _memcpy(D_801DBD28, (u_char *)buf, 8);
        return 4;
    case 5:
        D_80070F1C->sync = D_80070F1C->ready = CdlDiskError;
        _memcpy(D_801DBD20, (u_char *)buf, 8);
        _memcpy(D_801DBD28, (u_char *)buf, 8);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", nReg);
        return 0;
    }
}

// cc: MASPSX
static inline void func_8005A088(void) {
    u_char mask;
    int intr;

    mask = *D_80070F04 & 3;
    while ((intr = func_80058BE4()) != 0) {
        if ((intr & 4) && D_80070C44) {
            ((void (*)(u_char, u_char *))D_80070C44)(D_80070F1C[0].ready, D_801DBD28);
        }
        if ((intr & 2) && D_80070C40) {
            ((void (*)(u_char, u_char *))D_80070C40)(D_80070F1C[0].sync, D_801DBD20);
        }
    }
    *D_80070F04 = mask;
}

// cc: MASPSX
void func_8005A384(void) {
    CD_ready();
}

// cc: MASPSX
long func_8005A3A4(long v) {
    long old = D_80070C44;

    D_80070C44 = v;
    return old;
}

// cc: MASPSX
int func_8005A7A4(void (*func)()) {
    return DMACallback(3, func);
}

// cc: MASPSX
void func_8005A7D4(void) {
    func_8005B1C4(D_80070FD8[0].oldSync);
    D_80070FD8->busy = 0;
}

// cc: MASPSX
void func_8005A808(u_char intr, u_char *result) {
    u_long head[3];

    D_80070FD8->result = result;
    if (intr == CdlDataReady) {
        if (D_80070FD8->rest > 0) {
            if (D_80070FD8->size == 0x200) {
                if (D_80070B4C & 1) {
                    func_8005A7A4(NULL);
                    func_8005B304(head, 3);
                    func_8005B414(0);
                    func_8005A7A4(func_8005AA7C);
                } else {
                    func_8005B1E4(head, 3);
                }
                if (CdPosToInt((CdlLOC *)head) != D_80070FD8[0].pos) {
                    puts("CdRead: sector error\n");
                    D_80070FD8->rest = -1;
                }
            }
            if (D_80070B4C & 1) {
                func_8005B304(D_80070FD8[0].cur, D_80070FD8[0].size);
            } else {
                func_8005B1E4(D_80070FD8[0].cur, D_80070FD8[0].size);
                D_80070FD8->cur = D_80070FD8[0].cur + D_80070FD8[0].size;
                D_80070FD8->rest--;
                D_80070FD8->pos++;
            }
        }
    } else {
        D_80070FD8->rest = -1;
    }
    D_80070FD8->ctime = VSync(-1);
    if (D_80070FD8->rest < 0) {
        func_8005AB4C(1);
    }
    if (VSync(-1) > D_80070FD8->stime + 1200) {
        D_80070FD8->rest = -1;
    }
    if (D_80070FD8->rest == 0 || VSync(-1) > D_80070FD8->stime + 1200) {
        cd_read_end();
        if (D_80070B48 != NULL) {
            D_80070B48(D_80070FD8->rest == 0 ? CdlComplete : CdlDiskError, result);
        }
    }
}

// cc: MASPSX
void func_8005AA7C(void) {
    D_80070FD8->cur += D_80070FD8->size;
    D_80070FD8->rest--;
    D_80070FD8->pos++;
    if (D_80070FD8->rest == 0) {
        cd_read_end();
        if (D_80070B48 != NULL) {
            D_80070B48(CdlComplete, D_80070FD8->result);
        }
    }
}

// cc: MASPSX
int func_8005AB4C(int retry) {
    u_char mode;

    func_8005B1C4(0);
    func_8005A3A4(0);
    if (D_80070B4C & 1) {
        func_8005A7A4(NULL);
    }
    if (func_8005B174() & CdlStatShellOpen) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts("CdRead: Shell open...\n");
        }
        CdControlF(CdlNop, NULL);
        D_80070FD8->stime = VSync(-1);
        D_80070FD8->rest = -1;
        return D_80070FD8->rest;
    }
    if (retry) {
        puts("CdRead: retry...\n");
        CdControl(CdlPause, NULL, NULL);
        if (CdControl(CdlSetloc, (u_char *)func_8005B194(), NULL) == 0) {
            D_80070FD8->rest = -1;
            return D_80070FD8->rest;
        }
    }
    func_8005B1A4();
    mode = D_80070FD8[0].mode;
    if (mode != func_8005B184() || retry) {
        if (CdControl(CdlSetmode, &mode, NULL) == 0) {
            D_80070FD8->rest = -1;
            return D_80070FD8->rest;
        }
    }
    D_80070FD8->pos = CdPosToInt(func_8005B194());
    func_8005A3A4((long)func_8005A808);
    if (D_80070B4C & 1) {
        func_8005A7A4(func_8005AA7C);
    }
    D_80070FD8->cur = D_80070FD8->addr;
    CdControlF(CdlReadN, NULL);
    D_80070FD8->rest = D_80070FD8->nsector;
    D_80070FD8->ctime = VSync(-1);
    return D_80070FD8->rest;
}

// cc: MASPSX
int func_8005B174(void) {
    return *(u_char *)&D_80070C4C;
}

// cc: MASPSX
int func_8005B184(void) {
    return D_80070C5C;
}

// cc: MASPSX
u_char *func_8005B194(void) {
    return D_80070C58;
}

// cc: MASPSX
void func_8005B1A4(void) {
    CD_flush();
}

// cc: MASPSX
long func_8005B1C4(long v) {
    long old = D_80070C40;

    D_80070C40 = v;
    return old;
}

// cc: MASPSX
int func_8005B1E4(void *madr, int size) {
    return CD_getsector(madr, size) == 0;
}

// cc: MASPSX
int func_8005B304(void) {
    return CD_getsector2() == 0;
}

// cc: MASPSX
void func_8005B414(void) {
    CD_datasync();
}

// cc: MASPSX
void func_80061958(u_short x, u_short y, u_short intmode, u_short dith, u_short vrammode) {
    int mode = 0;

    if ((intmode >> 4 & 3) == 3) {
        mode = 3;
    }
    ResetGraph(mode);
    D_801DBDA0.ofs[0] = D_801DBDA0.ofs[1] = 0;
    D_801DBDA0.tw.x = D_801DBDA0.tw.y = D_801DBDA0.tw.w = D_801DBDA0.tw.h = 0;
    D_801DBDA0.tpage = 0;
    D_801DBDA0.dtd = dith;
    D_801DBDA0.dfe = 0;
    D_801DBDA0.isbg = 0;
    PutDrawEnv(&D_801DBDA0);
    setRECT(&D_801DBE00.disp, 0, 0, x, y);
    setRECT(&D_801DBE00.screen, 0, 0, 0, 0);
    if (GetVideoMode() == MODE_PAL) {
        D_801DBE00.screen.y = 24;
        D_801DBE00.pad0 = 1;
    }
    D_801DBE00.isinter = intmode & 1;
    D_801DBE26 = intmode & 4;
    D_801DBE00.isrgb24 = vrammode;
    PutDispEnv(&D_801DBE00);
}

// cc: MASPSX
void func_80061ADC(u_short w, u_short h) {
    long aspect;

    D_801DBE28 = w;
    D_801DBE2C = h;
    aspect = (D_801DBE2C << 14) / D_801DBE28;
    GsIDMATRIX.m[2][2] = GsIDMATRIX.m[1][1] = GsIDMATRIX.m[0][0] = 0x1000;
    GsIDMATRIX.m[0][1] = GsIDMATRIX.m[0][2] = 0;
    GsIDMATRIX.m[1][0] = GsIDMATRIX.m[1][2] = 0;
    GsIDMATRIX.m[2][0] = GsIDMATRIX.m[2][1] = 0;
    GsIDMATRIX.t[0] = GsIDMATRIX.t[1] = GsIDMATRIX.t[2] = 0;
    D_801DBEE0 = GsIDMATRIX;
    GsLIGHTWSMATRIX = GsIDMATRIX;
    GsLIGHTWSMATRIX.m[0][0] = GsLIGHTWSMATRIX.m[1][1] = GsLIGHTWSMATRIX.m[2][2] = 0;
    D_801DBE60 = GsLIGHTWSMATRIX;
    D_801DBD90[0] = 0;
    D_801DBD90[1] = 0;
    D_801DBD94[0] = 0;
    D_801DBD94[1] = 0;
    D_801DBD98.offx = D_801DBD98.offy = 0;
    D_801DBEE0.m[1][1] = aspect / 3;
    D_801DBE18.x = D_801DBE18.y = 0;
    setlen(&D_801DBD68[0], 3);
    setcode(&D_801DBD68[0], 2);
    setlen(&D_801DBD68[1], 3);
    setcode(&D_801DBD68[1], 2);
    D_801DBE20 = 1;
    D_801DBE18.w = *(u_short *)&D_801DBE28;
    D_801DBE18.h = *(u_short *)&D_801DBE2C;
}

// cc: MASPSX
void func_8006295C(MATRIX *m) {
    D_801DBE60 = *m;
    SetColorMatrix(m);
}

// cc: MASPSX
void func_800629C0(MATRIX *m) {
    *m = D_801DBE60;
}

// cc: MASPSX
void func_80063024(long *src, long *dst) {
    int n = func_800631D8(func_80063110(src));

    if (n >= 16) {
        n -= 15;
        dst[0] = src[0] >> n;
        dst[1] = src[1] >> n;
        dst[2] = src[2] >> n;
        dst[3] = src[3] >> n;
        dst[4] = src[4] >> n;
        dst[5] = src[5] >> n;
    } else {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
    }
}

// cc: MASPSX
long func_80063110(long *v) {
    long max;
    long t;

    max = (v[0] >= 0) ? v[0] : -v[0];
    t = (v[1] >= 0) ? v[1] : -v[1];
    if (max < t) max = t;
    t = (v[2] >= 0) ? v[2] : -v[2];
    if (max < t) max = t;
    t = (v[3] >= 0) ? v[3] : -v[3];
    if (max < t) max = t;
    t = (v[4] >= 0) ? v[4] : -v[4];
    if (max < t) max = t;
    t = (v[5] >= 0) ? v[5] : -v[5];
    if (max < t) max = t;
    return max;
}

// cc: MASPSX
long func_800631D8(long value) {
    long bits = 0;

    while (value > 0) {
        value >>= 1;
        bits++;
    }
    return bits;
}

// cc: MASPSX
void func_800649E8(char *name, RECT *rect) {
    switch (D_80076758.level) {
    case 1:
        if (rect->w > D_80076758.w || rect->w + rect->x > D_80076758.w || rect->y > D_80076758.h ||
            rect->y + rect->h > D_80076758.h || rect->w <= 0 || rect->x < 0 || rect->y < 0 || rect->h <= 0) {
            D_80076754("%s:bad RECT", name);
            D_80076754("(%d,%d)-(%d,%d)\n", rect->x, rect->y, rect->w, rect->h);
        }
        break;
    case 2:
        D_80076754("%s:", name);
        D_80076754("(%d,%d)-(%d,%d)\n", rect->x, rect->y, rect->w, rect->h);
        break;
    }
}

// cc: MASPSX
void func_800659C4(DR_ENV *dr_env, DRAWENV *env) {
    u_long *p = (u_long *)dr_env;
    RECT r;
    int len;

    p[1] = func_80065C54(env->clip.x, env->clip.y);
    p[2] = func_80065CEC(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    p[3] = func_80065D84(env->ofs[0], env->ofs[1]);
    p[4] = func_80065C34(env->dfe, env->dtd, env->tpage);
    p[5] = func_80065DA0(&env->tw);
    p[6] = 0xE6000000;
    len = 7;
    if (env->isbg) {
        r.x = env->clip.x;
        r.y = env->clip.y;
        r.w = env->clip.w;
        r.h = env->clip.h;
        r.w = LIMIT(r.w, 0, D_80076758.w - 1);
        r.h = LIMIT(r.h, 0, D_80076758.h - 1);
        if ((r.x & 0x3F) || (r.w & 0x3F)) {
            r.x -= env->ofs[0];
            r.y -= env->ofs[1];
            p[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[len++] = *(u_long *)&r.x;
            p[len++] = *(u_long *)&r.w;
        } else {
            p[len++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[len++] = *(u_long *)&r.x;
            p[len++] = *(u_long *)&r.w;
        }
    }
    setlen(p, len - 1);
}

// cc: MASPSX
u_long func_80065C34(int dfe, int dtd, int tpage) {
    return (dtd ? 0xE1000200 : 0xE1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}

// cc: MASPSX
u_long func_80065C54(short x, short y) {
    x = CLAMP(x, 0, D_80076758.w - 1);
    y = CLAMP(y, 0, D_80076758.h - 1);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

// cc: MASPSX
u_long func_80065CEC(short x, short y) {
    x = CLAMP(x, 0, D_80076758.w - 1);
    y = CLAMP(y, 0, D_80076758.h - 1);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

// cc: MASPSX
u_long func_80065D84(short x, short y) {
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

// cc: MASPSX
u_long func_80065DA0(RECT *tw) {
    u_long code[4];
    u_long ret;

    if (tw == NULL) {
        ret = 0;
    } else {
        code[0] = (u_char)tw->x >> 3;
        code[2] = (-tw->w & 0xFF) >> 3;
        code[1] = (u_char)tw->y >> 3;
        code[3] = (-tw->h & 0xFF) >> 3;
        ret = 0xE2000000 | (code[1] << 15) | (code[0] << 10) | (code[3] << 5) | code[2];
    }
    return ret;
}

// cc: MASPSX
u_long func_80065E20(void) {
    return *D_80076860;
}

// cc: MASPSX
int func_80065E38(u_long *addr, int size) {
    *D_8007687C |= 0x8000000;
    *D_80076878 = 0;
    *D_80076870 = (u_long)&addr[size - 1];
    *D_80076874 = size;
    *D_80076878 = 0x11000002;
    func_80066E84();
    while (*D_80076878 & 0x1000000) {
        if (func_80066EB8()) {
            return -1;
        }
    }
    return size;
}

// cc: MASPSX
int func_80065F18(RECT *rect, u_long color) {
    rect->w = LIMIT(rect->w, 0, D_80076758.w - 1);
    rect->h = LIMIT(rect->h, 0, D_80076758.h - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_801DC0E0[0] = ((u_long)D_801DC108 & 0xFFFFFF) | 0x08000000;
        D_801DC0E0[1] = 0xE3000000;
        D_801DC0E0[2] = 0xE4FFFFFF;
        D_801DC0E0[3] = 0xE5000000;
        D_801DC0E0[4] = 0xE6000000;
        D_801DC0E0[5] = (*D_80076860 & 0x7FF) | 0xE1000000 | ((color >> 31) << 10);
        D_801DC0E0[6] = (color & 0xFFFFFF) | 0x60000000;
        D_801DC0E0[7] = *(u_long *)&rect->x;
        D_801DC0E0[8] = *(u_long *)&rect->w;
        D_801DC108[0] = 0x03FFFFFF;
        D_801DC108[1] = func_800666A8(3) | 0xE3000000;
        D_801DC108[2] = func_800666A8(4) | 0xE4000000;
        D_801DC108[3] = func_800666A8(5) | 0xE5000000;
    } else {
        D_801DC0E0[0] = 0x05FFFFFF;
        D_801DC0E0[1] = 0xE6000000;
        D_801DC0E0[2] = (*D_80076860 & 0x7FF) | 0xE1000000 | ((color >> 31) << 10);
        D_801DC0E0[3] = (color & 0xFFFFFF) | 0x02000000;
        D_801DC0E0[4] = *(u_long *)&rect->x;
        D_801DC0E0[5] = *(u_long *)&rect->w;
    }
    func_80066660((u_long)D_801DC0E0);
    return 0;
}

// cc: MASPSX
int func_80066148(RECT *rect, u_long *p) {
    int size;
    int blocks;
    int n;
    int stp = 0;

    func_80066E84();
    rect->w = LIMIT(rect->w, 0, D_80076758.w);
    rect->h = LIMIT(rect->h, 0, D_80076758.h);
    size = (rect->w * rect->h + 1) / 2;
    if (size <= 0) {
        return -1;
    }
    n = size % 16;
    blocks = size / 16;
    while (!(*D_80076860 & 0x4000000)) {
        if (func_80066EB8()) {
            return -1;
        }
    }
    *D_80076860 = 0x4000000;
    *D_8007685C = 0x1000000;
    *D_8007685C = stp ? 0xB0000000 : 0xA0000000;
    *D_8007685C = *(u_long *)&rect->x;
    *D_8007685C = *(u_long *)&rect->w;
    while (n--) {
        *D_8007685C = *p++;
    }
    if (blocks) {
        *D_80076860 = 0x4000002;
        *D_80076864 = (u_long)p;
        *D_80076868 = (blocks << 16) | 0x10;
        *D_8007686C = 0x1000201;
    }
    return 0;
}

// cc: MASPSX
int func_80066384(RECT *rect, u_long *p) {
    int size;
    int blocks;
    int n;

    func_80066E84();
    rect->w = LIMIT(rect->w, 0, D_80076758.w);
    rect->h = LIMIT(rect->h, 0, D_80076758.h);
    size = (rect->w * rect->h + 1) / 2;
    if (size <= 0) {
        return -1;
    }
    n = size % 16;
    blocks = size / 16;
    while (!(*D_80076860 & 0x4000000)) {
        if (func_80066EB8()) {
            return -1;
        }
    }
    *D_80076860 = 0x4000000;
    *D_8007685C = 0x1000000;
    *D_8007685C = 0xC0000000;
    *D_8007685C = *(u_long *)&rect->x;
    *D_8007685C = *(u_long *)&rect->w;
    while (!(*D_80076860 & 0x8000000)) {
        if (func_80066EB8()) {
            return -1;
        }
    }
    while (n--) {
        *p++ = *D_8007685C;
    }
    if (blocks) {
        *D_80076860 = 0x4000003;
        *D_80076864 = (u_long)p;
        *D_80076868 = (blocks << 16) | 0x10;
        *D_8007686C = 0x1000200;
    }
    return 0;
}

// cc: MASPSX
void func_80066604(u_long value) {
    *D_80076860 = value;
}

// cc: MASPSX
void func_80066618(void) {
}

// cc: MASPSX
int func_80066620(u_long *p, int n) {
    int i = n - 1;

    *D_80076860 = 0x04000000;
    if (n != 0) {
        do {
            *D_8007685C = *p++;
        } while (i-- != 0);
    }
    return 0;
}

// cc: MASPSX
void func_80066660(u_long addr) {
    *D_80076860 = 0x04000002;
    *D_80076864 = addr;
    *D_80076868 = 0;
    *D_8007686C = 0x01000401;
}

// cc: MASPSX
u_long func_800666A8(u_long cmd) {
    *D_80076860 = cmd | 0x10000000;
    return *D_8007685C & 0xFFFFFF;
}

// cc: MASPSX
int func_800666D8(int (*func)(), u_long *param, u_long value) {
    return func_800666FC(func, param, 0, value);
}

// cc: MASPSX
int func_800666FC(int (*func)(), u_long *param, int size, u_long value) {
    int i;
    u_long v;
    GpuDebug *dbg;

    func_80066E84();
    while (((D_80076880 + 1) & 0x3F) == D_80076884) {
        if (func_80066EB8() != 0) {
            return -1;
        }
        func_800669AC();
    }
    D_80076888 = SetIntrMask(0);
    dbg = &D_80076758;
    dbg->unk8 = 1;
    if (dbg->queue == 0 || (D_80076880 == D_80076884 && !(*D_8007686C & 0x01000000) &&
                            dbg->drawSyncCallback == NULL)) {
        do {
        } while (!(*D_80076860 & 0x04000000));
        func(param, value);
        SetIntrMask(D_80076888);
        return 0;
    }
    DMACallback(2, func_800669AC);
    if (size != 0) {
        for (i = 0; i < size / 4; i++) {
            v = param[i];
            D_801DC130[D_80076880].data[i] = v;
        }
        D_801DC130[D_80076880].param = (u_long *)D_801DC130[D_80076880].data;
    } else {
        D_801DC130[D_80076880].param = param;
    }
    D_801DC130[D_80076880].value = value;
    D_801DC130[D_80076880].func = func;
    D_80076880 = (D_80076880 + 1) & 0x3F;
    SetIntrMask(D_80076888);
    func_800669AC();
    return (D_80076880 - D_80076884) & 0x3F;
}

// cc: MASPSX
int func_800669AC(void) {
    if (*D_8007686C & 0x1000000) {
        return 1;
    }
    D_8007688C = SetIntrMask(0);
    while (D_80076880 != D_80076884 && !(*D_8007686C & 0x1000000)) {
        if (((D_80076884 + 1) & 0x3F) == D_80076880 && D_80076758.drawSyncCallback == NULL) {
            DMACallback(2, NULL);
        }
        while (!(*D_80076860 & 0x4000000)) {
        }
        D_801DC130[D_80076884].func(D_801DC130[D_80076884].param, D_801DC130[D_80076884].value);
        D_80076884 = (D_80076884 + 1) & 0x3F;
    }
    SetIntrMask(D_8007688C);
    if (D_80076880 == D_80076884 && !(*D_8007686C & 0x1000000) && D_80076758.unk8 &&
        D_80076758.drawSyncCallback != NULL) {
        D_80076758.unk8 = 0;
        D_80076758.drawSyncCallback();
    }
    return (D_80076880 - D_80076884) & 0x3F;
}

// cc: MASPSX
int func_80066C0C(int mode) {
    D_80076890 = SetIntrMask(0);
    D_80076880 = D_80076884 = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_8007686C = 0x401;
        *D_8007687C |= 0x800;
        *D_80076860 = 0;
        func_800674DC((u_char *)D_801DC130, 0, sizeof(D_801DC130));
        break;
    case 1:
    case 3:
        *D_8007686C = 0x401;
        *D_8007687C |= 0x800;
        *D_80076860 = 0x2000000;
        *D_80076860 = 0x1000000;
        break;
    }
    SetIntrMask(D_80076890);
    if (mode & 7) {
        return 0;
    }
    return func_80066FFC(mode);
}

// cc: MASPSX
int func_80066D48(int mode) {
    int n;

    if (mode == 0) {
        func_80066E84();
        while (D_80076880 != D_80076884) {
            func_800669AC();
            if (func_80066EB8()) {
                return -1;
            }
        }
        while ((*D_8007686C & 0x1000000) || !(*D_80076860 & 0x4000000)) {
            if (func_80066EB8()) {
                return -1;
            }
        }
        return 0;
    }
    n = (D_80076880 - D_80076884) & 0x3F;
    if (n) {
        func_800669AC();
    }
    if ((*D_8007686C & 0x1000000) || !(*D_80076860 & 0x4000000)) {
        if (n != 0) {
            return n;
        }
        return 1;
    }
    return n;
}

// cc: MASPSX
void func_80066E84(void) {
    D_80076894 = VSync(-1) + 240;
    D_80076898 = 0;
}

// cc: MASPSX
int func_80066EB8(void) {
    if (VSync(-1) > D_80076894 || D_80076898++ > 0xF0000) {
        (void)*D_80076860;
        printf("GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x\n", (D_80076880 - D_80076884) & 0x3F,
               *D_80076860, *D_8007686C, *D_80076864);
        D_80076890 = SetIntrMask(0);
        D_80076880 = D_80076884 = 0;
        *D_8007686C = 0x401;
        *D_8007687C |= 0x800;
        *D_80076860 = 0x2000000;
        *D_80076860 = 0x1000000;
        SetIntrMask(D_80076890);
        return -1;
    }
    return 0;
}

// cc: MASPSX
int func_80066FFC(int mode) {
    *D_80076860 = 0x10000007;
    if ((*D_8007685C & 0xFFFFFF) != 2) {
        *D_8007685C = (*D_80076860 & 0x3FFF) | 0xE1001000;
        *D_8007685C;
        return 0;
    }
    if (!(mode & 8)) {
        return 1;
    }
    *D_80076860 = 0x09000001;
    return 2;
}

// cc: MASPSX
void func_800674DC(u_char *p, int c, int n) {
    int i = n - 1;

    if (n != 0) {
        do {
            *p++ = c;
        } while (i-- != 0);
    }
}

// cc: MASPSX
int func_80067BE8(u_long *tim, TIM_IMAGE *timimg) {
    int size;
    int n;

    if (*tim++ != 0x10) {
        return -1;
    }
    timimg->mode = *tim++;
    if (GetGraphDebug() == 2) {
        printf("id  =%08x\n", 0x10);
    }
    if (GetGraphDebug() == 2) {
        printf("mode=%08x\n", timimg->mode);
    }
    if (GetGraphDebug() == 2) {
        printf("timaddr=%08x\n", tim);
    }
    if (timimg->mode & 8) {
        size = *tim >> 2;
        timimg->crect = (RECT *)(tim + 1);
        timimg->caddr = tim + 3;
        tim += size;
    } else {
        size = 0;
        timimg->crect = NULL;
        timimg->caddr = NULL;
    }
    n = (*tim >> 2) + 2;
    timimg->prect = (RECT *)(tim + 1);
    timimg->paddr = tim + 3;
    return size + n;
}

// cc: MASPSX
void func_80067FC4(int mode) {
    switch (mode) {
    case 0:
        *D_800769EC = 0x80000000;
        *D_800769C0 = 0;
        *D_800769CC = 0;
        *D_800769EC = 0x60000000;
        func_800680B4((u_long *)&D_800768A8, 32);
        func_800680B4((u_long *)&D_8007692C, 32);
        break;
    case 1:
        *D_800769EC = 0x80000000;
        *D_800769C0 = 0;
        *D_800769CC = 0;
        *D_800769CC;
        *D_800769EC = 0x60000000;
        break;
    default:
        printf("MDEC_rest:bad option(%d)\n", mode);
        break;
    }
}

// cc: MASPSX
void func_800680B4(u_long *addr, u_long size) {
    func_800681D0();
    *D_800769F0 |= 0x88;
    *D_800769B8 = (u_long)(addr + 1);
    *D_800769BC = ((size >> 5) << 16) | 0x20;
    *D_800769E8 = *addr;
    *D_800769C0 = 0x1000201;
}

// cc: MASPSX
void func_80068144(u_long *addr, u_long size) {
    func_80068264();
    *D_800769F0 |= 0x88;
    *D_800769CC = 0;
    *D_800769C4 = (u_long)addr;
    *D_800769C8 = ((size >> 5) << 16) | 0x20;
    *D_800769CC = 0x1000200;
}

// cc: MASPSX
int func_800681D0(void) {
    volatile int cnt = 0x100000;

    while (*D_800769EC & 0x20000000) {
        if (--cnt == -1) {
            func_80068310("MDEC_in_sync");
            return -1;
        }
    }
    return 0;
}

// cc: MASPSX
int func_80068264(void) {
    volatile int cnt = 0x100000;

    while (*D_800769CC & 0x1000000) {
        if (--cnt == -1) {
            func_80068310("MDEC_out_sync");
            return -1;
        }
    }
    return 0;
}

// cc: MASPSX
u_long func_800682F8(void) {
    return *D_800769EC;
}

// cc: MASPSX
int func_80068310(char *s) {
    printf("%s timeout:\n", s);
    *D_800769EC = 0x80000000;
    *D_800769C0 = 0;
    *D_800769CC = 0;
    *D_800769CC;
    *D_800769EC = 0x60000000;
    return 0;
}

// cc: MASPSX
int func_80068C64(long chan, long block, u_char *buf) {
    u_char rbuf[128];
    u_char *p;
    u_char *rp;
    u_char sum;
    int i;
    int n;
    u_char *q;
    int k;

    i = 0;
    p = buf;
    sum = 0;
    for (n = 0; n < 127; n++) {
        sum ^= *p++;
    }
    *p = sum;
    while (1) {
        if (i >= 8) {
            return 0;
        }
        func_80068884();
        if (func_80068874(chan, block, buf) != 1) {
            return 0;
        }
        while (!(func_80069034(chan >> 4) & 1)) {
        }
        rp = rbuf;
        bzero(rp, 128);
        func_80068884();
        if (func_80069024(chan, block, rp) == 1) {
            while (!(func_80069034(chan >> 4) & 1)) {
            }
        }
        q = rbuf;
        sum = 0;
        for (k = 0; k < 127; k++) {
            sum ^= *q++;
        }
        if (buf[127] == sum) {
            return 1;
        }
        i++;
    }
}

// cc: MASPSX
long func_8006ABB0(long *fcb, long a1, long a2) {
    if (*fcb == 0) {
        *fcb = 1;
    }
    restore_device(D_801DDC40);
    return D_801DDC40(fcb, a1, a2);
}

// cc: MASPSX
int func_8006AE30(void) {
    EnterCriticalSection();
    D_801DDC74[0] = func_8006AEA8;
    D_801DDC74[1] = func_8006AF10;
    D_801DDC70 = 0;
    D_801DDC7C = 0;
    func_8006AF94(1, &D_801DDC74[-1]);
    func_8006AF84(1, &D_801DDC74[-1]);
    ExitCriticalSection();
    return 1;
}

// cc: MASPSX
int func_8006AEA8(void) {
    volatile int i, j, k;

    D_8007792C[5] = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

// cc: MASPSX
int func_8006AF10(void) {
    if ((D_80077930[1] & 1) == 0 || (D_80077930[0] & 1) == 0) {
        return 0;
    }
    return 1;
}

// cc: MASPSX
long func_8006B0B4(long v) {
    long *p = &D_801DDCA4;
    long old = *p;

    *p = v;
    return old;
}

// cc: MASPSX
int func_8006B0D4(void (*func)()) {
    return DMACallback(3, func);
}

// cc: MASPSX
void func_8006B584(PadPort *p) {
    int i;
    u_char *q;

    if (p->unk49 != 0) {
        p->unk49 = 0;
        p->unk46 = 0;
        p->unkE6 = 0;
        p->unk14 = NULL;
        p->unk18 = NULL;
        p->unkE3 = 0;
        p->unkE4 = 0;
        p->unkE6 = 0;
        p->unkE9 = 0;
        p->unkEA = 0;
        p->unk0 = 0;
        p->unk4 = 0;
        p->unk8 = 0;
        q = p->unk5D;
        for (i = 0; i < 6; i++) {
            *q++ = 0xFF;
        }
    }
}

// cc: MASPSX
void func_8006B5EC(long r) {
    PadPort *p;
    int done;

    do {
        p = &D_801DDCB0[D_800779A0];
        if (r != -9) {
            if (r == 0) {
                *(D_800779B8 + D_800779A0) = 0;
            } else {
                _dirFailAuto(p, r);
                func_8006B6E0(p);
            }
        }
        D_800779A4 = 0;
        D_80077948->ctrl = 0;
        D_800779A0++;
        done = D_800779B4 < D_800779A0 ? 1 : func_8006C0CC(&D_801DDCB0[D_800779A0]);
        r = 0xFFFF;
    } while (!done);
}

// cc: MASPSX
void func_8006B6E0(PadPort *port) {
    u_char cmd = port->cmd;

    port->cmd = 0;
    port->prevCmd = cmd;
}

// cc: MASPSX
int func_8006B6F0(PadPort *p) {
    int i = p->unk45 - 3;

    switch (p->cmd) {
    case 0:
        if (i < 6 && p->unk57[i] == 0) {
            return 0;
        }
        if (i < p->actLen) {
            return p->actTable[i];
        }
        return 0;
    case 0x4D:
        return i < p->len ? p->data[i] : 0xFF;
    }
    return i < p->len ? p->data[i] : 0;
}

// cc: MASPSX
void func_8006B7AC(PadPort *p) {
    int i;
    int j;
    int n;
    int found;
    int power;
    u_char mask;
    u_char *align;
    u_char *act;

    bzero(p->unk57, 6);
    if (p->unkE6 != 0 && p->actTable != NULL) {
        n = p->actLen < 7 ? p->actLen : 6;
        for (i = 0; i < p->unkE9; i++) {
            found = 0;
            mask = p->unk4[i].unk2 ? 0xFF : 1;
            align = p->unk5D;
            act = p->actTable;
            for (j = 0; j < n; align++, j++, act++) {
                if (*align == i && (*act & mask)) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                power = D_800779A8 + p->unk4[i].power;
                if (power < 0x3D) {
                    D_800779A8 = power;
                } else {
                    found = 0;
                }
            }
            if (found) {
                align = p->unk5D;
                act = p->unk57;
                for (j = 0; j < n; j++, act++) {
                    if (*align++ == i) {
                        *act = 1;
                    }
                }
            }
        }
    } else if ((p->unkE8 == 4 || p->unkE8 == 5 || p->unkE8 == 7) && p->unkE6 == 0 && p->actLen >= 2) {
        if ((p->actTable[0] & 0xC0) == 0x40 && (p->actTable[1] & 1) && D_800779A8 + 10 < 0x3D) {
            p->unk57[1] = 1;
            p->unk57[0] = 1;
            D_800779A8 += 10;
        }
    } else if (p->unkE8 == 3) {
        p->unk57[0] = 1;
    } else if (p->unkE6 == 0) {
        for (j = 0; j < 6; j++) {
            p->unk57[j] = 1;
        }
    }
}

// cc: MASPSX
PadPort *func_8006BA28(int port) {
    PadPort *p = D_801DDCB0;

    if (port & 0xF0) {
        p = &D_801DDCB0[1];
    }
    return p;
}

// cc: MASPSX
int func_8006BA48(PadPort *p) {
    if (*p->unk3C == 0xF3) {
        if (p->unkE8 == 0) {
            func_8006D2F8(p, 0);
            return 0;
        }
        if (p->unk46 == 0xFF) {
            func_8006D2F8(p, 0);
            return 0;
        }
        if (p->unk49 == 2) {
            D_80077964(p);
        }
    }
    switch (p->unk46) {
    case 0:
        break;
    case 1:
        func_8006D2F8(p, 1);
        break;
    case 0xFE:
        func_8006D2F8(p, 0);
        break;
    case 0xFF:
        break;
    default:
        if (p->unk14 != NULL) {
            p->unk14(p);
        } else {
            func_8006CA58(p);
        }
        break;
    }
    return 0;
}

// cc: MASPSX
void func_8006BB58(PadPort *p) {
    int old;
    u_char st;
    int i;

    if ((*p->unk3C & 0xF0) == 0) {
        p->unk30[0] = 0xFF;
        p->unk30[1] = 0;
        p->unkE8 = 0;
        p->unk35 = 0;
        D_80077964(p);
        return;
    }
    old = p->unkE8;
    p->unkE8 = *(volatile u_char *)p->unk3C >> 4;
    if (p->unkE8 == 0xF) {
        p->unkE8 = old;
    } else {
        p->unk30[0] = 0;
        p->unk30[1] = p->unk3C[0];
        p->unk35 = p->unk44;
        for (i = 2; i < p->unk44; i++) {
            p->unk30[i] = p->unk3C[i];
        }
    }
    if ((p->unk3C[1] == 0 && (p->unk46 != 1 || p->unk14 != NULL) && p->unk50 == 0) || p->unkE8 != old) {
        D_80077964(p);
    }
    st = p->unk46;
    p->unk4A = 0;
    if (st == 0xFF) {
        return;
    }
    if (st != 0 && p->cmd == 0) {
        return;
    }
    if (st >= 2 && st < 0xFE && *p->unk3C != 0xF3) {
        D_80077964(p);
        return;
    }
    switch (p->unk46) {
    case 0:
        p->unk49 = 1;
        p->unk46++;
        break;
    case 1:
        p->unk47[0] = 0;
        p->unk46++;
        break;
    case 0xFE:
        p->unk46 = 0xFF;
        break;
    default:
        if (p->unk18 != NULL) {
            p->unk46 += p->unk18(p);
        } else {
            p->unk46 += func_8006CADC(p);
        }
        break;
    }
}

// cc: MASPSX
int func_8006BEA4(u_char *p) {
    if (*(u_short *)(p + 0xE6) == 0 || p[0x46] != 0xFF) {
        return 1;
    }
    return 0;
}

// cc: MASPSX
int func_8006BED4(void) {
    if (!(D_800779D4[1] & 1)) {
        return 0;
    }
    if (!(D_800779D4[0] & 1)) {
        return 0;
    }
    if (D_80077988 != NULL) {
        D_80077988();
    }
    return 1;
}

// cc: MASPSX
int func_8006BF3C(void) {
    if (D_800779D8->ctrl & 2) {
        D_800779D8->ctrl = 0;
        return 0;
    }
    D_800779D0 = 1;
    if (D_800779B0 != 0 && D_801DDF30[0] < 150) {
        D_801DDF30[0]++;
    }
    if (D_800779B4 == 0 && D_801DDF30[1] < 150) {
        D_801DDF30[1]++;
    }
    if (D_80077998 != 0 && D_800779B0 <= D_800779B4) {
        D_800779A4 = 0;
        D_800779A0 = D_800779B0;
        if (func_8006C0CC(&D_80077994[D_800779B0]) == 0) {
            D_80077960(0xFFFF);
        }
        D_800779A8 = 0;
        while (D_800779A0 <= D_800779B4) {
            func_8006C400(&D_80077994[D_800779A0]);
        }
        D_800779D8->baud = 0x88;
    }
    return 0;
}

// cc: MASPSX
int func_8006C0CC(PadPort *p) {
    D_800779D8->ctrl = 0x40;
    D_800779D8->ctrl = 0;
    D_800779D8->mode = 0xD;
    D_800779D8->baud = 0x88;
    func_8006D3A0(p->unkE8 == 8 ? 0x50 : 0x91);
    D_800779D8->ctrl = D_800779A0 ? 0x3003 : 0x1003;
    if (D_800779B8[D_800779A0] >= 0) {
        while (D_800779B8[D_800779A0] > 0) {
            D_80077980(&p->unkC[--D_800779B8[D_800779A0]]);
        }
        if (D_800779B8[D_800779A0] == 0) {
            D_800779B8[D_800779A0] = -1;
            D_80077980(p);
            D_80077984(p);
        }
    }
    if (D_800779D8->stat & 0x200) {
        D_800779D8->ctrl |= 0x10;
        if (D_800779D8->stat & 0x200) {
            while (!func_8006D3C0()) {
            }
            D_800779D8->data = 1;
            func_8006D3A0(0x7D0);
            if (!func_8006C990()) {
                return 0;
            }
            func_8006CA20();
            D_800779D8->data;
            func_8006D3A0(0x1AE);
            while (!(*D_800779D4 & 0x80)) {
                if (func_8006D3C0()) {
                    return 0;
                }
            }
            D_800779D8->data = 0x42;
            func_8006D3A0(0x3C);
            if (!func_8006C990()) {
                return 0;
            }
            func_8006CA20();
            D_800779D8->data;
            func_8006D3A0(0x1AE);
            while (!(*D_800779D4 & 0x80)) {
                if (func_8006D3C0()) {
                    return 0;
                }
            }
            D_800779D8->data = 1;
            func_8006D3A0(0x3C);
            if (!func_8006C990()) {
                return 0;
            }
            func_8006CA20();
            D_800779D8->data;
            return 0;
        }
        *D_800779D4 = ~0x80;
    }
    if (p->unk50 != 0 && p->cmd != 0) {
        return 0;
    }
    return 1;
}

// cc: MASPSX
void func_8006C400(PadPort *p) {
    long r;

    r = D_800779E8[D_800779A4++](p);
    if (r >= 0) {
        if (D_800779A4 != 0) {
            if (D_800779A4 != 3 || *p->unk3C != 0x80) {
                func_8006D3A0(0x3C);
                if (func_8006C990() == 0) {
                    D_80077960(-3);
                }
            }
        }
        if (D_800779A4 >= 5) {
            D_800779A4--;
        }
    } else {
        D_80077960(r);
    }
}

// cc: MASPSX
int func_8006C4F0(PadPort *p, int data) {
    volatile SioRegs *sio;
    int rx;
    int baud;
    int id;

    if (data < 0) {
        rx = D_800779D8->data;
        p->unk44 = 0xFF;
        p->unk45 = 1;
        *p->unk40 = ~data;
        sio = D_800779D8;
        while (!(sio->stat & 1)) {
        }
        while (func_8006D3C0() == 0) {
        }
        D_800779D8->data = ~data;
    } else {
        baud = 0x88;
        id = *p->unk3C;
        if ((id >> 4) == 8 && p->unk44 >= 9) {
            baud = 0x22;
        }
        D_801DDF28 = 0x1AE;
        D_801DDF24 = *(volatile u_short *)0x1F801120;
        D_801DDF2C = *(volatile u_short *)0x1F801124;
        if (!(D_800779D8->stat & 2)) {
            volatile SioRegs *rxsio = D_800779D8;

            while (!(rxsio->stat & 2)) {
            }
        }
        rx = D_800779D8->data;
        D_800779D8->baud = baud;
        while (!(*D_800779D4 & 0x80)) {
            if (func_8006D3C0() != 0) {
                return -20;
            }
        }
        D_800779D8->data = data;
        if (baud == 0x22) {
            volatile u_long *irq = D_800779D4;
            volatile SioRegs *ctl = D_800779D8;

            *irq = ~0x80;
            ctl->ctrl |= 0x10;
        }
        p->unk45++;
        p->unk3C[p->unk44] = rx;
        p->unk44++;
    }
    return rx;
}

// cc: MASPSX
int func_8006C714(PadPort *p, long data) {
    volatile SioRegs *sio;
    int baud;
    int id;
    int rx;
    int now;
    int pos;

    baud = 0x88;
    id = *p->unk3C;
    if ((id >> 4) == 8 && p->unk44 >= 9) {
        baud = 0x22;
    }
    sio = D_800779D8;
    do {
    } while (!(sio->stat & 2));
    func_8006D3A0(400);
    rx = D_800779D8->data;
    if (p->unk44 != 0 || (rx >> 4) != 8) {
        D_800779D8->baud = baud;
    } else {
        D_800779D8->baud = 0x22;
    }
    while (!(*D_800779D4 & 0x80)) {
        *(volatile u_short *)0x1F801124;
        now = *(volatile u_short *)0x1F801120;
        if (now < D_801DDF24) {
            if (*(volatile u_short *)0x1F801128 != 0) {
                now += *(volatile u_short *)0x1F801128;
            } else {
                now += 0x10000;
            }
        }
        if (*(volatile u_short *)0x1F801124 & 0x200) {
            if ((now - D_801DDF24) >= D_801DDF28) {
                return -2;
            }
        } else if (((now - D_801DDF24) >> 3) >= D_801DDF28) {
            return -2;
        }
    }
    if (p->unkE8 != 8 && D_800779A4 == 2) {
        func_8006D3A0(60);
        while (func_8006D3C0() == 0) {
        }
    }
    D_800779D8->data = data;
    if (D_800779A4 == 3 && rx == 0x80) {
        volatile u_long *irq = D_800779D4;
        volatile SioRegs *ctl = D_800779D8;

        *irq = ~0x80;
        ctl->ctrl |= 0x10;
    }
    pos = p->unk44;
    p->unk45++;
    if (pos != 0xFF) {
        p->unk3C[p->unk44] = rx;
    }
    p->unk44++;
    return rx;
}

// cc: MASPSX
long func_8006C990(void) {
    volatile u_long *irq = D_800779D4;
    volatile SioRegs *sio = D_800779D8;

    *irq = ~0x80;
    if (sio->stat & 0x80) {
        do {
            if (func_8006D3C0() != 0) {
                return 0;
            }
        } while (D_800779D8->stat & 0x80);
    }
    D_800779D8->ctrl |= 0x10;
    return 1;
}

// cc: MASPSX
void func_8006CA20(void) {
    while (!(D_800779D8->stat & 2)) {
    }
}

// cc: MASPSX
void func_8006CA48(PadPort *port, u_char cmd, u_char *data, u_char len) {
    port->cmd = cmd;
    port->data = data;
    port->len = len;
}

// cc: MASPSX
void func_8006CA58(PadPort *port) {
    switch (port->unk46) {
    case 2:
        func_8006D318(port);
        return;
    case 3:
        func_8006D32C(port, port->unkE4);
        return;
    case 4:
        func_8006D36C(port, port->unk47[0]);
        return;
    }
}

// cc: MASPSX
int func_8006CADC(PadPort *p) {
    u_char *buf;
    u_char *res;
    u_short n;

    switch (p->unk46) {
    case 2:
        buf = p->unk3C;
        if (buf[7] != 0) {
            return 0;
        }
        if (p->unkE3 == buf[3] && p->unkE4 == buf[4] && p->unkE9 == buf[5] && p->unkEA == buf[6]) {
            p->unkEE = 0;
        } else {
            p->unkEE = 0xFFFF;
        }
        p->unkE3 = p->unk3C[3];
        p->unkE4 = p->unk3C[4];
        p->unkE6 = 0;
        p->unkE9 = p->unk3C[5];
        p->unkEA = p->unk3C[6];
        p->unkEC = 0;
        if (p->unkEE != 0) {
            return 0;
        }
        p->unkEB = 0;
        break;
    case 3:
        res = p->unk3C;
        if (res[2] != 0 || res[3] != 0) {
            return 0;
        }
        n = (res[4] << 8) + res[5];
        p->unkE6 = n;
        if (p->unkEE != n) {
            p->unkEE = n;
            return 0;
        }
        p->unkEE = 0xFFFF;
        p->unkEB = 0;
        p->unk47[0] = 0;
        break;
    case 4:
        res = p->unk3C;
        if (res[2] != 0 || res[3] != 0) {
            return 0;
        }
        p->unkEC = (u_short)(p->unkEC + 8) + ((res[4] + 3) & ~3);
        if (++p->unk47[0] < p->unkEA) {
            return 0;
        }
        if (func_8006CD4C((u_char *)p) > 0x80) {
            D_80077964(p);
            p->unk46 = 0xFE;
            p->unk49 = 2;
        } else {
            if (p->unkEE != p->unkEC) {
                p->unkEE = p->unkEC;
                p->unk47[0] = 0;
                p->unkEC = 0;
                return 0;
            }
            p->unkEE = 0;
            p->unkEB = 0;
            p->unk46 = 0xFF;
            func_8006CD84(p, p->unk63);
            p->unk46 = 2;
        }
        return 0;
    }
    return 1;
}

// cc: MASPSX
int func_8006CD4C(u_char *p) {
    return (((p[0xE3] + 1) >> 1) << 2) + (u_short)(((p[0xE9] * 5 + 3) & ~3) + 4) + *(u_short *)(p + 0xEC);
}

// cc: MASPSX
int func_8006CD84(PadPort *p, u_char *buf) {
    u_char *size;
    u_char *mem;

    if (buf == NULL || p->unk4 != NULL || D_8007797C() != 0) {
        return 0;
    }
    mem = (u_char *)((((long)buf + 3) >> 2) << 2);
    p->unk49 = 4;
    p->unk0 = (u_short *)mem;
    p->unk46 = 1;
    p->unk14 = func_8006CE58;
    p->unk18 = func_8006CF00;
    p->unk47[0] = 0;
    size = mem + ((p->unkE3 + 1) >> 1) * 4;
    p->unk4 = (PadActInfo *)size;
    p->unk8 = (PadRecvBlock *)(size + ((p->unkE9 * 5 + 3) & 0xFFC));
    return 1;
}

// cc: MASPSX
void func_8006CE58(PadPort *port) {
    switch (port->unk46) {
    case 2:
        func_8006D32C(port, port->unk47[0]);
        return;
    case 3:
        func_8006D34C(port, port->unk47[0]);
        return;
    case 4:
        if (port->unk47[1] == 0) {
            func_8006D36C(port, port->unk47[0]);
            return;
        }
        func_8006D38C(port);
        return;
    }
}

// cc: MASPSX
int func_8006CF00(PadPort *p) {
    u_char *res;
    u_char *buf;
    PadActInfo *act;
    PadRecvBlock *blk;
    u_char *src;
    int n;
    int b5;

    switch (p->unk46) {
    case 2:
        res = p->unk3C;
        if (res[2] != 0) {
            return 0;
        }
        if (res[3] != 0) {
            return 0;
        }
        p->unk0[p->unk47[0]] = (res[4] << 8) + res[5];
        if (p->unkEE != p->unk0[p->unk47[0]]) {
            p->unkEE = p->unk0[p->unk47[0]];
            return 0;
        }
        p->unkEE = 0;
        p->unkEB = 0;
        if (++p->unk47[0] < p->unkE3) {
            return 0;
        }
        p->unk47[0] = 0;
        break;
    case 3:
        buf = p->unk3C;
        if (buf[2] != 0) {
            return 0;
        }
        if (buf[3] != 0) {
            return 0;
        }
        act = &p->unk4[p->unk47[0]];
        if (act->unk0 == buf[4] && act->unk1 == (buf[5] & 0x7F) && act->unk2 == buf[6] &&
            act->power == buf[7] && act->unk4 == (b5 = buf[5]) >> 7) {
            p->unkEE = 0;
        } else {
            p->unkEE = 0xFFFF;
        }
        act->unk0 = p->unk3C[4];
        act->unk1 = p->unk3C[5] & 0x7F;
        act->unk2 = p->unk3C[6];
        act->power = p->unk3C[7];
        b5 = p->unk3C[5];
        act->unk4 = b5 >> 7;
        if (p->unkEE != 0) {
            return 0;
        }
        p->unkEB = 0;
        if (++p->unk47[0] < p->unkE9) {
            return 0;
        }
        p->unk47[0] = 0;
        p->unk47[1] = 0;
        break;
    case 4:
        buf = p->unk3C;
        if (buf[2] != 0) {
            p->unk47[1] = 0;
            return 0;
        }
        blk = &p->unk8[p->unk47[0]];
        if (p->unk47[1] == 0) {
            blk->len = p->unk47[1] = buf[4];
            src = p->unk3C + 5;
            n = 3;
            if (p->unk47[0] == 0) {
                D_801DDF20 = blk->data = (u_char *)&p->unk8[p->unkEA];
            } else {
                D_801DDF20 = blk->data = blk[-1].data + ((blk[-1].len + 3) & ~3);
            }
        } else {
            n = 5;
            src = buf + 3;
        }
        while (n--) {
            if (p->unk47[1] == 0) {
                break;
            }
            if (D_801DDF20 >= p->unk63 + sizeof(p->unk63)) {
                p->unk47[0] = 0;
                p->unk47[1] = 0;
                return 0;
            }
            if (*D_801DDF20 != *src) {
                p->unkEE = 0xFFFF;
            }
            *D_801DDF20++ = *src++;
            p->unk47[1]--;
        }
        if (p->unk47[1] != 0) {
            return 0;
        }
        if (p->unkEE != 0) {
            p->unkEE = 0;
            p->unk47[1] = 0;
            return 0;
        }
        if (++p->unk47[0] >= p->unkEA) {
            p->unk49 = 6;
            p->unk46 = 0xFE;
            p->unkEB = 0;
            return 0;
        }
        p->unk47[1] = 0;
        p->unkEB = 0;
        return 0;
    }
    return 1;
}

// cc: MASPSX
void func_8006D2F8(PadPort *port, u_char param) {
    port->cmd = 0x43;
    port->data = &port->param;
    port->param = param;
    port->len = 1;
}

// cc: MASPSX
void func_8006D318(PadPort *port) {
    port->cmd = 0x45;
    port->data = NULL;
    port->len = 0;
}

// cc: MASPSX
void func_8006D32C(PadPort *port, u_char param) {
    port->cmd = 0x4C;
    port->data = &port->param;
    port->param = param;
    port->len = 1;
}

// cc: MASPSX
void func_8006D34C(PadPort *port, u_char param) {
    port->cmd = 0x46;
    port->data = &port->param;
    port->param = param;
    port->len = 1;
}

// cc: MASPSX
void func_8006D36C(PadPort *port, u_char param) {
    port->cmd = 0x47;
    port->data = &port->param;
    port->param = param;
    port->len = 1;
}

// cc: MASPSX
void func_8006D38C(PadPort *port) {
    port->cmd = 0x4B;
    port->data = NULL;
    port->len = 0;
}

// cc: MASPSX
void func_8006D3A0(int wait) {
    D_801DDF28 = wait;
    D_801DDF24 = *(volatile u_short *)0x1F801120;
}

// cc: MASPSX
int func_8006D3C0(void) {
    int t;

    t = *(volatile u_short *)0x1F801120;
    if (t < D_801DDF24) {
        if (*(volatile u_short *)0x1F801128 != 0) {
            t += *(volatile u_short *)0x1F801128;
        } else {
            t += 0x10000;
        }
    }
    if (*(volatile u_short *)0x1F801124 & 0x200) {
        return (t - D_801DDF24) >= D_801DDF28;
    }
    return ((t - D_801DDF24) >> 3) >= D_801DDF28;
}

// cc: MASPSX
void func_8006D460(PadPort *p) {
    D_800779E0 = D_80077978(p);
    *p->unk3C = 0;
    func_8006C4F0(p, -2);
}

// cc: MASPSX
int func_8006D4A8(PadPort *p) {
    if (D_800779A0 == D_800779B0 && D_8007799C != 0) {
        D_80077990();
        D_8007798C();
    }
    if (D_800779E0 != 0) {
        D_80077978(p->unkC);
        D_80077978(p->unkC + 1);
    }
    if (p->cmd != 0) {
        return func_8006C714(p, p->cmd);
    }
    return func_8006C714(p, 0x42);
}

// cc: MASPSX
int func_8006D580(PadPort *p) {
    int r;

    if (D_800779E0 != 0) {
        D_80077978(p->unkC + 2);
        D_80077978(p->unkC + 3);
    }
    r = func_8006C714(p, p->cmd != 0 ? 0 : D_800779AC);
    if (r >= 0) {
        D_800779DC = (r & 0xF) * 2;
        if (D_800779DC == 0) {
            D_800779DC = 0x20;
        }
        r = 0;
    }
    return r;
}

// cc: MASPSX
int func_8006D62C(PadPort *p) {
    int r;
    int type;
    long flag;

    flag = 0;
    if (D_800779AC != 0) {
        type = *p->unk3C;
        if ((type >> 4) == 8) {
            flag = p->cmd == 0;
        }
    }
    D_800779E4 = flag;
    if (D_800779E4 == 0 && p->cmd == 0 && p->prevCmd == 0 && (p == p->unk10 || p->unk39 == 0) && *p->unk30 == 0) {
        D_8007796C(p);
    }
    r = func_8006C714(p, D_80077968(p, D_800779E4));
    if (r == 0x5A || r == 0 || r < 0) {
        return r;
    }
    return -4;
}

// cc: MASPSX
static __inline__ void hook_device(void) {
    DevEntry *dev;
    DevEntry *table = DEV_TABLE;
    u_long count = DEV_TABLE_SIZE / sizeof(DevEntry);

    for (dev = table; dev < table + count; dev++) {
        if (dev->name != NULL && strcmp(dev->name, D_801DDC48) == 0) {
            dev->func = func_8006ABB0;
            return;
        }
    }
}

// cc: MASPSX
static __inline__ void restore_device(long (*func)()) {
    DevEntry *dev;
    DevEntry *table = DEV_TABLE;
    u_long count = DEV_TABLE_SIZE / sizeof(DevEntry);

    for (dev = table; dev < table + count; dev++) {
        if (dev->name != NULL && strcmp(dev->name, D_801DDC48) == 0) {
            dev->func = func;
            return;
        }
    }
}
