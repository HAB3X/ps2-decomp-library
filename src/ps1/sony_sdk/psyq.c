/* psyq: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
long AverageSZ3(void) {
    long otz;

    gte_avsz3_b();
    gte_stotz_val(otz);
    return otz;
}

// cc: unknown
long AverageSZ4(void) {
    long otz;

    gte_avsz4_b();
    gte_stotz_val(otz);
    return otz;
}

// cc: unknown
void CLIPEvbf(void) {
}

// cc: unknown
u_long DrawMode(int dfe, int dtd, u_short tpage) {
    u_long mode;
    u_long tp;

    /* retail keeps the 320-wide test and the tpage word in one register: reuse tp */
    tp = g_GraphType == 1 || g_GraphType == 2;
    if (tp) {
        mode = 0xE1000000;
        if (dtd)
            mode |= 0x800;
        tp = tpage & 0x27FF;
        if (dfe)
            tp |= 0x1000;
    } else {
        mode = 0xE1000000;
        if (dtd)
            mode |= 0x200;
        tp = tpage & 0x9FF;
        if (dfe)
            tp |= 0x400;
    }
    return mode | tp;
}

// cc: unknown
int GpuSendWordsByCpu(u_long *src, int n) {
    int i;

    *g_GpuGp1Port = 0x04000000;
    for (i = n - 1; i != -1; i--)
        *g_GpuGp0Port = *src++;
    return 0;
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

// cc: unknown
void MatrixNormal(MATRIX *m, MATRIX *n) {
    register long t0 __asm__("$8");
    register long t1 __asm__("$9");
    register long t2 __asm__("$10");

    __asm__ volatile (".set\tnoreorder\n\t"
                      "lh\t$8, 0( $4 )\n\t"
                      "lh\t$9, 2( $4 )\n\t"
                      "lh\t$10, 4( $4 )\n\t"
                      "lh\t$11, 6( $4 )\n\t"
                      "lh\t$12, 8( $4 )\n\t"
                      "lh\t$13, 10( $4 )\n\t"
                      "cfc2\t$2, $0\n\t"
                      "cfc2\t$3, $2\n\t"
                      "cfc2\t$6, $4\n\t"
                      "ctc2\t$8, $0\n\t"
                      "ctc2\t$9, $2\n\t"
                      "ctc2\t$10, $4\n\t"
                      "mtc2\t$13, $11\n\t"
                      "mtc2\t$11, $9\n\t"
                      "mtc2\t$12, $10\n\t"
                      "nop\n\t"
                      ".word\t0x4b78000c\n\t"
                      "mfc2\t$15, $25\n\t"
                      "mfc2\t$24, $26\n\t"
                      "mfc2\t$25, $27\n\t"
                      "ctc2\t$11, $0\n\t"
                      "ctc2\t$12, $2\n\t"
                      "ctc2\t$13, $4\n\t"
                      "nop\n\t"
                      ".word\t0x4b78000c\n\t"
                      "mtc2\t$11, $0\n\t"
                      "mtc2\t$12, $1\n\t"
                      "mtc2\t$13, $2\n\t"
                      "mfc2\t$8, $25\n\t"
                      "mfc2\t$9, $26\n\t"
                      "mfc2\t$10, $27\n\t"
                      "ctc2\t$2, $0\n\t"
                      "ctc2\t$3, $2\n\t"
                      "ctc2\t$6, $4\n\t"
                      "addu\t$7, $31, $zero\n\t"
                      "jal\tfunc_80048DD8\n\t"
                      "nop\n\t"
                      "sh\t$8, 0( $5 )\n\t"
                      "sh\t$9, 2( $5 )\n\t"
                      "sh\t$10, 4( $5 )\n\t"
                      "mfc2\t$8, $0\n\t"
                      "mfc2\t$9, $1\n\t"
                      "mfc2\t$10, $2\n\t"
                      "jal\tfunc_80048DD8\n\t"
                      "nop\n\t"
                      "sh\t$8, 6( $5 )\n\t"
                      "sh\t$9, 8( $5 )\n\t"
                      "sh\t$10, 10( $5 )\n\t"
                      "addu\t$8, $15, $zero\n\t"
                      "addu\t$9, $24, $zero\n\t"
                      "jal\tfunc_80048DD8\n\t"
                      "addu\t$10, $25, $zero\n\t"
                      "addu\t$31, $7, $zero\n\t"
                      ".set\treorder"
                      : "=r"(t0), "=r"(t1), "=r"(t2)
                      :
                      : "$2", "$3", "$6", "$7", "$11", "$12", "$13", "$15",
                        "$24", "$25", "memory");
    n->m[2][0] = t0;
    n->m[2][1] = t1;
    n->m[2][2] = t2;
}

// cc: unknown
void NormalLightCol(SVECTOR *v0, CVECTOR *v1, CVECTOR *v2) {
    gte_ldv0(v0);
    gte_ldrgb(v1);
    gte_nop();
    gte_nccs_b();
    gte_strgb(v2);
}

// cc: unknown
void PCclose(int fd) {
    __asm__ volatile("move $5, %0\n\tbreak 260" : : "r"(fd));
}

// cc: unknown
int PCcreate(char *pathname, int mode) {
    register int status asm("$2");
    int value;
    int noError;

    __asm__ volatile("move $5, %2\n\tmove $6, $zero\n\tbreak 258"
                     : "=r"(status), "=r"(value) : "r"(pathname));
    noError = 0;
    if (status != noError) {
        return -1;
        do {
        } while (noError); /* dead: keeps the -1 arm as the fall-through */
    } else {
        return value;
    }
}

// cc: unknown
int PCinit(void) {
    __asm__ volatile("break 257");
}

// cc: unknown
int PClseek(int fd, int offset, int mode) {
    register int status asm("$2");
    int value;
    int noError;

    __asm__ volatile("move $7, %4\n\tmove $6, %3\n\tmove $5, %2\n\tbreak 263"
                     : "=r"(status), "=r"(value) : "r"(fd), "r"(offset), "r"(mode));
    noError = 0;
    if (status != noError) {
        return -1;
        do {
        } while (noError); /* dead: keeps the -1 arm as the fall-through */
    } else {
        return value;
    }
}

// cc: unknown
int PCopen(char *name, int flags, int perms) {
    register int status asm("$2");
    int value;
    int noError;

    __asm__ volatile("move $6, %3\n\tmove $5, %2\n\tbreak 259"
                     : "=r"(status), "=r"(value) : "r"(name), "r"(flags));
    noError = 0;
    if (status != noError) {
        return -1;
        do {
        } while (noError); /* dead: keeps the -1 arm as the fall-through */
    } else {
        return value;
    }
}

// cc: unknown
int PCread(int fd, char *buff, int len) {
    register char *pBuff asm("$19");
    int nLeft;
    int nTotal;
    int nChunk;
    int nWritten;

    pBuff = buff;
    nLeft = len;
    nTotal = 0;
    if (nLeft != 0) {
        do {
            nChunk = nLeft;
            if ((u_int)nLeft > 0x8000)
                nChunk = 0x8000;
            nWritten = _SN_read(0, fd, nChunk, pBuff);
            nTotal += nWritten;
            if (nWritten == -1)
                return -1;
            pBuff += nWritten;
            nLeft -= nWritten;
            if (nWritten < nChunk)
                break;
        } while (nLeft != 0);
    }
    return nTotal;
}

// cc: unknown
int PCwrite(int fd, char *buff, int len) {
    register char *pBuff asm("$19");
    int nLeft;
    int nTotal;
    int nChunk;
    int nWritten;

    pBuff = buff;
    nLeft = len;
    nTotal = 0;
    if (nLeft != 0) {
        do {
            nChunk = nLeft;
            if ((u_int)nLeft > 0x8000)
                nChunk = 0x8000;
            nWritten = func_8004C530(0, fd, nChunk, pBuff);
            nTotal += nWritten;
            if (nWritten == -1)
                return -1;
            pBuff += nWritten;
            nLeft -= nWritten;
            if (nWritten < nChunk)
                break;
        } while (nLeft != 0);
    }
    return nTotal;
}

// cc: unknown
void ReadGeomOffset(long *pOfsX, long *pOfsY) {
    gte_ReadGeomOffset_gpr(pOfsX, pOfsY);
}

// cc: unknown
void SendPAD(void) {
    _SendPAD();
}

// cc: unknown
int SetGraphQue(int que) {
    u_char *pQue = &g_GraphQue;
    int nPrev = *pQue;

    if (g_GraphDebugLevel >= 2)
        g_GpuPrintf(&D_80019104, que);

    if (que != *pQue) {
        g_GpuSysFuncs->unk34(1);
        *pQue = que;
        DMACallback(2, 0);
    }
    return nPrev;
}

// cc: unknown
int Sprintf(char* pDst, char* pFormat, ...) {
    char work[SPRINTF_WORK_SIZE];
    SprintfFormat fmt;
    va_list ap;
    char* p;
    const char* pDigit;
    s32 c;
    s32 count;
    s32 len;
    u32 value;

    count = 0;
    va_start(ap, pFormat);
    c = *pFormat;
    while (c != 0) {
        if (c != '%') {
            pDst[count++] = c;
            goto next;
        }
        fmt = g_SprintfFormatDefault;
        for (;;) {
            c = *++pFormat;
            if (c == '-') {
                fmt.u.flags |= SPRINTF_FLAG_LEFT;
                continue;
            }
            if (c == '+') {
                fmt.u.flags |= SPRINTF_FLAG_PLUS;
                continue;
            }
            if (c == ' ') {
                fmt.u.byte.sign = ' ';
                continue;
            }
            if (c == '#') {
                fmt.u.flags |= SPRINTF_FLAG_ALT;
                continue;
            }
            if (c == '0') {
                fmt.u.flags |= SPRINTF_FLAG_ZERO;
                continue;
            }
            break;
        }
        if (c == '*') {
            fmt.width = va_arg(*((va_list*)&ap), s32);
            if (fmt.width < 0) {
                fmt.width = -fmt.width;
                fmt.u.flags |= SPRINTF_FLAG_LEFT;
            }
            c = *++pFormat;
        } else {
            while ((u32) (c - '0') < 10) {
                fmt.width = fmt.width * 10 + (c - '0');
                c = *++pFormat;
            }
        }
        if (c == '.') {
            c = *++pFormat;
            if (c == '*') {
                fmt.prec = va_arg(*((va_list*)&ap), s32);
                c = *++pFormat;
            } else {
                while ((u32) (c - '0') < 10) {
                    fmt.prec = fmt.prec * 10 + (c - '0');
                    c = *++pFormat;
                }
            }
            if (fmt.prec >= 0)
                fmt.u.flags |= SPRINTF_FLAG_PRECSET;
        }
        p = &work[SPRINTF_WORK_SIZE];
        if (fmt.u.flags & SPRINTF_FLAG_LEFT)
            fmt.u.flags &= ~SPRINTF_FLAG_ZERO;

    again:
        switch (c) {
            case 'h':
                fmt.u.flags |= SPRINTF_FLAG_SHORT;
                c = *++pFormat;
                goto again;

            case 'l':
                fmt.u.flags |= SPRINTF_FLAG_LONG;
                c = *++pFormat;
                goto again;

            case 'L':
                fmt.u.flags |= SPRINTF_FLAG_LONGDBL;
                c = *++pFormat;
                goto again;

            case 'd':
            case 'i':
                do {
                    value = va_arg(*((va_list*)&ap), s32);
                } while (0);
                if (fmt.u.flags & SPRINTF_FLAG_SHORT)
                    value = (s16) value;
                if ((s32) value < 0) {
                    value = -value;
                    fmt.u.byte.sign = '-';
                } else if (fmt.u.flags & SPRINTF_FLAG_PLUS) {
                    fmt.u.byte.sign = '+';
                }
                goto decimal;

            case 'u':
                do {
                    value = va_arg(*((va_list*)&ap), s32);
                } while (0);
                if (fmt.u.flags & SPRINTF_FLAG_SHORT)
                    value &= 0xFFFF;
                fmt.u.byte.sign = 0;

            decimal:
                if (!(fmt.u.flags & SPRINTF_FLAG_PRECSET)) {
                    if (fmt.u.flags & SPRINTF_FLAG_ZERO) {
                        fmt.prec = fmt.width;
                        if (fmt.u.byte.sign != 0)
                            fmt.prec--;
                    }
                    if (fmt.prec <= 0)
                        fmt.prec = 1;
                }
                len = 0;
                while (value != 0) {
                    *--p = value % 10 + '0';
                    value /= 10;
                    len++;
                }
                while (len < fmt.prec) {
                    *--p = '0';
                    len++;
                }
                if (fmt.u.byte.sign != 0) {
                    *--p = fmt.u.byte.sign;
                    len++;
                }
                goto copyOut;

            case 'o':
                do {
                    value = va_arg(*((va_list*)&ap), s32);
                } while (0);
                if (fmt.u.flags & SPRINTF_FLAG_SHORT)
                    value &= 0xFFFF;
                if (!(fmt.u.flags & SPRINTF_FLAG_PRECSET)) {
                    if (fmt.u.flags & SPRINTF_FLAG_ZERO)
                        fmt.prec = fmt.width;
                    if (fmt.prec <= 0)
                        fmt.prec = 1;
                }
                len = 0;
                while (value != 0) {
                    *--p = (value & 7) + '0';
                    value >>= 3;
                    len++;
                }
                if ((fmt.u.flags & SPRINTF_FLAG_ALT) && len != 0 && *p != '0') {
                    *--p = '0';
                    len++;
                }
                while (len < fmt.prec) {
                    *--p = '0';
                    len++;
                }
                goto copyOut;

            case 'p':
                fmt.prec = 8;
                fmt.u.flags |= SPRINTF_FLAG_PRECSET | SPRINTF_FLAG_LONG;
                // fall through

            case 'X':
                pDigit = D_80018BF0;
                goto hex;

            case 'x':
                pDigit = D_80018C04;

            hex:
                do {
                    value = va_arg(*((va_list*)&ap), s32);
                } while (0);
                if (fmt.u.flags & SPRINTF_FLAG_SHORT)
                    value &= 0xFFFF;
                if (!(fmt.u.flags & SPRINTF_FLAG_PRECSET)) {
                    if (fmt.u.flags & SPRINTF_FLAG_ZERO) {
                        fmt.prec = fmt.width;
                        if (fmt.u.flags & SPRINTF_FLAG_ALT)
                            fmt.prec -= 2;
                    }
                    if (fmt.prec <= 0)
                        fmt.prec = 1;
                }
                len = 0;
                while (value != 0) {
                    *--p = pDigit[value & 0xF];
                    value >>= 4;
                    len++;
                }
                while (len < fmt.prec) {
                    *--p = '0';
                    len++;
                }
                if (fmt.u.flags & SPRINTF_FLAG_ALT) {
                    *--p = c;
                    *--p = '0';
                    len += 2;
                }
                goto copyOut;

            case 'c':
                *--p = (char) va_arg(*((va_list*)&ap), s32);
                len = 1;
                goto copyOut;

            case 's':
                p = va_arg(*((va_list*)&ap), char*);
                if (fmt.u.flags & SPRINTF_FLAG_ALT) {
                    len = *(u8*) p;
                    p++;
                    if ((fmt.u.flags & SPRINTF_FLAG_PRECSET) && fmt.prec < len)
                        len = fmt.prec;
                } else if (!(fmt.u.flags & SPRINTF_FLAG_PRECSET)) {
                    len = strlen(p);
                } else {
                    char* pEnd;

                    pEnd = memchr(p, 0, fmt.prec);
                    if (pEnd != NULL)
                        len = pEnd - p;
                    else
                        len = fmt.prec;
                }
                goto copyOut;

            case 'n':
                p = va_arg(*((va_list*)&ap), char*);
                if (fmt.u.flags & SPRINTF_FLAG_SHORT)
                    *(s16*) p = count;
                else
                    *(s32*) p = count;
                goto next;

            default:
                if (c != '%')
                    goto done;
                pDst[count++] = c;
                goto next;
        }

    copyOut:
        if (len < fmt.width) {
            if (!(fmt.u.flags & SPRINTF_FLAG_LEFT)) {
                do {
                    pDst[count++] = ' ';
                } while (len < --fmt.width);
            }
        }
        memmove(pDst + count, p, len);
        count += len;
        if (len < fmt.width) {
            do {
                pDst[count++] = ' ';
            } while (++len < fmt.width);
        }

    next:
        c = *++pFormat;
    }

done:
    pDst[count] = 0;
    return count;
}

// cc: unknown
VECTOR *SquareSL0(SVECTOR *v0, VECTOR *v1) {
    gte_ldsv(v0);
    gte_nop();
    gte_sqr0_b();
    gte_stlvl(v1);
    return v1;
}

// cc: unknown
VECTOR *SquareSL12(SVECTOR *v0, VECTOR *v1) {
    gte_ldsv(v0);
    gte_nop();
    gte_sqr12_b();
    gte_stlvl(v1);
    return v1;
}

// cc: unknown
SVECTOR *SquareSS0(SVECTOR *v0, SVECTOR *v1) {
    gte_ldsv(v0);
    gte_nop();
    gte_sqr0_b();
    gte_stsv(v1);
    return v1;
}

// cc: unknown
SVECTOR *SquareSS12(SVECTOR *v0, SVECTOR *v1) {
    gte_ldsv(v0);
    gte_nop();
    gte_sqr12_b();
    gte_stsv(v1);
    return v1;
}

// cc: unknown
int _SN_read(int fd, int cmd, int nbytes, char *buff) {
    register int status asm("$2");
    int value;
    int noError;

    __asm__ volatile("break 261" : "=r"(status), "=r"(value));
    noError = 0;
    if (status != noError) {
        return -1;
        do {
        } while (noError); /* dead: keeps the -1 arm as the fall-through */
    } else {
        return value;
    }
}

// cc: unknown
void _SendPAD(void) {
    (*g_PadSendHook)();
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

// cc: unknown
int func_8004092C(void) {
    u_long *pEntry;

    EnterCriticalSection();
    // the entry handed to the interrupt handler starts 4 bytes before the handlers
    pEntry = &D_8005A204;
    pEntry[0] = (u_long)func_800409E4;
    D_8005A208 = (u_long)func_80040A4C;
    D_8005A200 = 0;
    D_8005A20C = 0;
    SysDeqIntRP(1, pEntry - 1);
    SysEnqIntRP(1, pEntry - 1);
    ExitCriticalSection();
    return 1;
}

// cc: unknown
int func_800409AC(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &D_8005A200);
    ExitCriticalSection();
    return 1;
}

// cc: unknown
int func_800409E4(void) {
    volatile int nDelay;
    s32 pad[2]; // unused: reproduces the original's 0x8-byte frame

    *(u_short*)(D_80056418 + 0xA) = 0;
    for (nDelay = 10; --nDelay != -1;)
        ;
    return 0;
}

// cc: unknown
int func_80040A4C(void) {
    u_long *pEntry = D_8005641C;

    if ((pEntry[1] & 1) == 0)
        return 0;
    if (pEntry[0] & 1)
        return 1;
    return 0;
}

// cc: unknown
long func_80040CBC(long value) {
    long* pHook = &D_80062640;
    long old = *pHook;

    *pHook = value;
    return old;
}

// cc: unknown
long func_80040CD0(long value) {
    long* pHook = &D_80062644;
    long old = *pHook;

    *pHook = value;
    return old;
}

// cc: unknown
void* func_80040CE4(void (*pCallbackFn)()) {
    DMACallback(3, pCallbackFn);
}

// cc: unknown
void func_8004546C(DR_MODE *p, RECT *pt) {
    setlen(p, 2);
    *(u_long*)&p->code[0] = func_80045BCC(pt->x, pt->y);
    *(u_long*)&p->code[1] = 0;
}

// cc: unknown
void func_80045534(DR_ENV *drEnv, DRAWENV *env) {
    DR_ENV *p = drEnv;
    RECT rect;
    int n;

    p->code[0] = func_80045A34(env->clip.x, env->clip.y);
    p->code[1] = func_80045B00((s16)(env->clip.w + env->clip.x - 1), (s16)(env->clip.y + env->clip.h - 1));
    p->code[2] = func_80045BCC(env->ofs[0], env->ofs[1]);
    p->code[3] = DrawMode(env->dfe, env->dtd, env->tpage);
    p->code[4] = func_80045C10(&env->tw);
    p->code[5] = 0xE6000000;
    n = 7;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        rect.w = rect.w < 0 ? 0 : (rect.w > g_GpuScreenWidth - 1 ? g_GpuScreenWidth - 1 : rect.w);
        rect.h = rect.h < 0 ? 0 : (rect.h > g_GpuScreenHeight - 1 ? g_GpuScreenHeight - 1 : rect.h);
        rect.x -= env->ofs[0];
        rect.y -= env->ofs[1];
        ((u_long *)p)[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
        ((u_long *)p)[n++] = *(u_long *)&rect.x;
        ((u_long *)p)[n++] = *(u_long *)&rect.w;
        rect.x += env->ofs[0];
        rect.y += env->ofs[1];
    }
    setlen(p, n - 1);
}

// cc: unknown
void func_8004574C(DR_ENV *drEnv, DRAWENV *env) {
    DR_ENV *p = drEnv;
    RECT rect;
    int n;

    p->code[0] = func_80045A34(env->clip.x, env->clip.y);
    p->code[1] = func_80045B00((s16)(env->clip.w + env->clip.x - 1), (s16)(env->clip.y + env->clip.h - 1));
    p->code[2] = func_80045BCC(env->ofs[0], env->ofs[1]);
    p->code[3] = DrawMode(env->dfe, env->dtd, env->tpage);
    p->code[4] = func_80045C10(&env->tw);
    p->code[5] = 0xE6000000;
    n = 7;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        rect.w = rect.w < 0 ? 0 : (rect.w > g_GpuScreenWidth - 1 ? g_GpuScreenWidth - 1 : rect.w);
        rect.h = rect.h < 0 ? 0 : (rect.h > g_GpuScreenHeight - 1 ? g_GpuScreenHeight - 1 : rect.h);
        if ((rect.x & 0x3F) != 0 || (rect.w & 0x3F) != 0) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            ((u_long *)p)[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u_long *)p)[n++] = *(u_long *)&rect.x;
            ((u_long *)p)[n++] = *(u_long *)&rect.w;
            rect.x += env->ofs[0];
            rect.y += env->ofs[1];
        } else {
            ((u_long *)p)[n++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u_long *)p)[n++] = *(u_long *)&rect.x;
            ((u_long *)p)[n++] = *(u_long *)&rect.w;
        }
    }
    setlen(p, n - 1);
}

// cc: unknown
u_long func_80045A34(s16 x, s16 y) {
    u_long ret;
    u_long code;
    u_long fld;

    limitRange(x, 0, g_GpuScreenWidth - 1);
    limitRange(y, 0, g_GpuScreenHeight - 1);
    if (g_GraphType != 1 && g_GraphType != 2) {
        fld = y & 0x3FF;
        fld = fld << 10;
        code = x & 0x3FF;
    } else if (fld || x) {
        fld = y & 0xFFF;
        fld = fld << 12;
        code = x & 0xFFF;
    } else {
        fld = y & 0xFFF;
        fld = fld << 12;
        code = x & 0xFFF;
    }
    ret = code | 0xE3000000;
    return fld | ret;
}

// cc: unknown
u_long func_80045B00(s16 x, s16 y) {
    u_long ret;
    u_long code;
    u_long fld;

    limitRange(x, 0, g_GpuScreenWidth - 1);
    limitRange(y, 0, g_GpuScreenHeight - 1);
    if (g_GraphType != 1 && g_GraphType != 2) {
        fld = y & 0x3FF;
        fld = fld << 10;
        code = x & 0x3FF;
    } else if (fld || x) {
        fld = y & 0xFFF;
        fld = fld << 12;
        code = x & 0xFFF;
    } else {
        fld = y & 0xFFF;
        fld = fld << 12;
        code = x & 0xFFF;
    }
    ret = code | 0xE4000000;
    return fld | ret;
}

// cc: unknown
u_long func_80045BCC(int x, int y) {
    u_short code;
    u_long fld;
    u_long ret;

    if (g_GraphType != 1 && g_GraphType != 2) {
        fld = y & 0x7FF;
        fld = fld << 11;
        code = x & 0x7FF;
    } else {
        fld = y & 0xFFF;
        fld = fld << 12;
        code = x & 0xFFF;
    }
    if (g_GraphType || y) {
        ret = code | 0xE5000000;
        return fld | ret;
    } else {
        ret = code | 0xE5000000;
        return fld | ret;
    }
}

// cc: unknown
u_long func_80045C10(RECT *tw) {
    u_long t[4]; /* load-bearing: the four dead stack stores of retail's frame */
    u_long ret;

    if (tw == 0) {
        ret = 0;
        goto done;
    }
    t[0] = (tw->x & 0xFF) >> 3;
    t[2] = (~(tw->w - 1) & 0xFF) >> 3;
    t[1] = (tw->y & 0xFF) >> 3;
    t[3] = (~(tw->h - 1) & 0xFF) >> 3;
    ret = 0xE2000000 | (t[1] << 15) | (t[0] << 10) | (t[3] << 5) | t[2];
done:
    return ret;
}

// cc: unknown
u_long func_80045C94(RECT *p) {
    int v;
    int x;
    int t;

    switch (g_GraphType) {
    case 1:
        if (g_GraphReverse) {
            v = p->w;
            x = p->x;
            t = 0x400;
            goto tw;
        }
        break;
    tw:
        t = t - v;
        return t - x;
    case 2:
        if (g_GraphReverse) {
            v = p->w / 2;
            x = p->x;
            do {
            } while (0);
            t = 0x400;
            goto tw;
        }
        v = p->x;
        return v / 2;
    }
    return p->x;
}

// cc: unknown
u_long func_80045D44(void) {
    return *g_GpuGp1Port;
}

// cc: unknown
int func_80045D5C(u_long *ot, int n) {
    *g_GpuDmaDpcr |= 0x08000000;
    *g_GpuDma6Chcr = 0;
    *g_GpuDma6Madr = (u_long)&ot[n - 1];
    *g_GpuDma6Bcr = n;
    *g_GpuDma6Chcr = 0x11000002;
    func_80046EFC();
    while (*g_GpuDma6Chcr & 0x1000000) {
        if (func_80046F30())
            return -1;
    }
    return n;
}

// cc: unknown
int func_80045E44(RECT *rect, u_long color) {
    limitRange(rect->w, 0, g_GpuScreenWidth - 1);
    limitRange(rect->h, 0, g_GpuScreenHeight - 1);

    /* A 0x60 fill is shifted by the drawing offset, so the draw area has to be set
       to the whole screen first and put back afterwards; a rectangle aligned to 64
       fills unscaled (0x02) and needs neither. */
    if ((rect->x & 0x3F) != 0 || (rect->w & 0x3F) != 0) {
        /* load-bearing: written inline, cc1 folds 0xE1000000 onto the status read
           and the result lands in the wrong register (96.03%) */
        u_long drawMode;

        drawMode = (color >> 31 << 10) | 0xE1000000;
        g_GpuClearPacket[0] = 0x08000000 | ((u_long)g_GpuClearRestorePacket & 0xFFFFFF);
        g_GpuClearPacket[1] = 0xE3000000;
        g_GpuClearPacket[2] = 0xE4FFFFFF;
        g_GpuClearPacket[3] = 0xE5000000;
        g_GpuClearPacket[4] = 0xE6000000;
        g_GpuClearPacket[5] = (*g_GpuGp1Port & 0x7FF) | drawMode;
        g_GpuClearPacket[6] = 0x60000000 | (color & 0xFFFFFF);
        g_GpuClearPacket[7] = *(u_long *)&rect->x;
        g_GpuClearPacket[8] = *(u_long *)&rect->w;
        g_GpuClearRestorePacket[0] = 0x03FFFFFF;
        g_GpuClearRestorePacket[1] = 0xE3000000 | func_80046638(3);
        g_GpuClearRestorePacket[2] = 0xE4000000 | func_80046638(4);
        g_GpuClearRestorePacket[3] = 0xE5000000 | func_80046638(5);
    } else {
        /* load-bearing: written inline, cc1 folds 0xE1000000 onto the status read
           and the result lands in the wrong register (96.03%) */
        u_long drawMode;

        drawMode = (color >> 31 << 10) | 0xE1000000;
        g_GpuClearPacket[0] = 0x05FFFFFF;
        g_GpuClearPacket[1] = 0xE6000000;
        g_GpuClearPacket[2] = (*g_GpuGp1Port & 0x7FF) | drawMode;
        g_GpuClearPacket[3] = 0x02000000 | (color & 0xFFFFFF);
        g_GpuClearPacket[4] = *(u_long *)&rect->x;
        g_GpuClearPacket[5] = *(u_long *)&rect->w;
    }
    func_800465EC((u_long)g_GpuClearPacket);
    return 0;
}

// cc: unknown
int func_800460A0(RECT *rect, u_long *p) {
    int total;
    int size;
    int blocks;
    int rest;
    int mode;

    func_80046EFC();
    mode = 0;
    rect->w = rect->w < 0 ? 0 : (rect->w > g_GpuScreenWidth ? g_GpuScreenWidth : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > g_GpuScreenHeight ? g_GpuScreenHeight : rect->h);
    total = rect->w * rect->h + 1;
    size = total / 2;
    if (size <= 0)
        return -1;
    rest = size >> 4;
    rest = size - rest * 16;
    blocks = size >> 4;
    while (!(*g_GpuGp1Port & 0x04000000)) {
        if (func_80046F30())
            return -1;
    }
    *g_GpuGp1Port = 0x04000000;
    *g_GpuGp0Port = 0x01000000;
    *g_GpuGp0Port = mode ? 0xB0000000 : 0xA0000000;
    *g_GpuGp0Port = *(u_long *)&rect->x;
    *g_GpuGp0Port = *(u_long *)&rect->w;
    while (--rest != -1)
        *g_GpuGp0Port = *p++;
    if (blocks != 0) {
        *g_GpuGp1Port = 0x04000002;
        *g_GpuDma2Madr = (u_long)p;
        *g_GpuDma2Bcr = (blocks << 16) | 0x10;
        *g_GpuDma2Chcr = 0x01000201;
    }
    return 0;
}

// cc: unknown
int func_800462DC(RECT *rect, u_long *p) {
    int total;
    int size;
    int blocks;
    int rest;

    func_80046EFC();
    rect->w = rect->w < 0 ? 0 : (rect->w > g_GpuScreenWidth ? g_GpuScreenWidth : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > g_GpuScreenHeight ? g_GpuScreenHeight : rect->h);
    total = rect->w * rect->h + 1;
    size = total / 2;
    if (size <= 0)
        return -1;
    /* load-bearing: rest doubles as the block count so cc1 keeps the copy */
    rest = size >> 4;
    rest = size - rest * 16;
    blocks = size >> 4;
    while (!(*g_GpuGp1Port & 0x04000000)) {
        if (func_80046F30())
            return -1;
    }
    *g_GpuGp1Port = 0x04000000;
    *g_GpuGp0Port = 0x01000000;
    *g_GpuGp0Port = 0xC0000000;
    *g_GpuGp0Port = *(u_long *)&rect->x;
    *g_GpuGp0Port = *(u_long *)&rect->w;
    while (!(*g_GpuGp1Port & 0x08000000)) {
        if (func_80046F30())
            return -1;
    }
    while (--rest != -1)
        *p++ = *g_GpuGp0Port;
    if (blocks != 0) {
        *g_GpuGp1Port = 0x04000003;
        *g_GpuDma2Madr = (u_long)p;
        *g_GpuDma2Bcr = (blocks << 16) | 0x10;
        *g_GpuDma2Chcr = 0x01000200;
    }
    return 0;
}

// cc: unknown
void func_80046560(u_long value) {
    *g_GpuGp1Port = value;
    g_GpuOpcodeShadow[value >> 24] = value;
}

// cc: unknown
u_char func_80046588(int index) {
    return g_GpuOpcodeShadow[index];
}

// cc: unknown
void func_800465EC(u_long value) {
    *g_GpuGp1Port = 0x04000002;
    *g_GpuDma2Madr = value;
    *g_GpuDma2Bcr = 0;
    *g_GpuDma2Chcr = 0x01000401;
}

// cc: unknown
u_long func_80046638(u_long value) {
    *g_GpuGp1Port = value | 0x10000000;
    return *g_GpuGp0Port & 0xFFFFFF;
}

// cc: unknown
int func_8004668C(void (*pFunc)(u_long *p0, u_long *p1), u_long *p, int n, u_long *arg) {
    int i;

    func_80046EFC();

    while (((g_GpuQueueTail + 1) & 0x3F) == g_GpuQueueHead) {
        if (func_80046F30() != 0)
            return -1;
        func_8004696C();
    }

    g_GpuQueueIntrMask = SetIntrMask(0);
    g_DrawSyncCallbackPending = 1;

    if (g_GraphQue == 0 || (g_GpuQueueTail == g_GpuQueueHead && !(*g_GpuDma2Chcr & 0x1000000)
            && g_DrawSyncCallbackFn == 0)) {
        while (!(*g_GpuGp1Port & 0x4000000))
            ;

        pFunc(p, arg);
        D_800569C4[0] = (u_long)pFunc;
        D_800569C8 = (u_long)p;
        D_800569CC = (u_long)arg;
        SetIntrMask(g_GpuQueueIntrMask);
        return 0;
    }

    DMACallback(2, (void (*)())func_8004696C);

    if (n != 0) {
        for (i = 0; i < n / 4; i++)
            D_8006BE40[g_GpuQueueTail][i] = p[i];
        D_8006BE38[g_GpuQueueTail][0] = &D_8006BE40[g_GpuQueueTail][0];
    } else {
        D_8006BE38[g_GpuQueueTail][0] = p;
    }
    D_8006BE3C[g_GpuQueueTail][0] = arg;
    do {
    } while (0);
    g_GpuQueueTable[g_GpuQueueTail][0] = pFunc;
    do {
    } while (0);
    g_GpuQueueTail = (g_GpuQueueTail + 1) & 0x3F;

    SetIntrMask(g_GpuQueueIntrMask);
    func_8004696C();

    return (g_GpuQueueTail - g_GpuQueueHead) & 0x3F;
}

// cc: unknown
int func_8004696C(void) {
    u_long *pQue;
    volatile u_long *pPending;

    if (*g_GpuDma2Chcr & 0x1000000)
        return 1;

    g_SavedIntrMask = SetIntrMask(0);

    if (g_GpuQueueTail != g_GpuQueueHead && !(*g_GpuDma2Chcr & 0x1000000)) {
        pQue = &D_800569C4;
        do {
            if (((g_GpuQueueHead + 1) & 0x3F) == g_GpuQueueTail) {
                if (!g_DrawSyncCallbackFn)
                    DMACallback(2, 0);
            }

            while (!(*g_GpuGp1Port & 0x4000000))
                ;

            g_GpuQueueTable[g_GpuQueueHead][0](D_8006BE38[g_GpuQueueHead][0],
                    D_8006BE3C[g_GpuQueueHead][0]);
            do {
                *pQue = (u_long)g_GpuQueueTable[g_GpuQueueHead][0];
            } while (0);
            do {
                D_800569C8 = (u_long)D_8006BE38[g_GpuQueueHead][0];
            } while (0);
            do {
                D_800569CC = (u_long)D_8006BE3C[g_GpuQueueHead][0];
            } while (0);
            g_GpuQueueHead = (g_GpuQueueHead + 1) & 0x3F;
        } while (g_GpuQueueTail != g_GpuQueueHead && !(*g_GpuDma2Chcr & 0x1000000));
    }

    SetIntrMask(g_SavedIntrMask);

    if (g_GpuQueueTail == g_GpuQueueHead && !(*g_GpuDma2Chcr & 0x1000000)) {
        pPending = &g_DrawSyncCallbackPending;
        if (*pPending && g_DrawSyncCallbackFn) {
            *pPending = 0;
            g_DrawSyncCallbackFn();
        }
    }

    return (g_GpuQueueTail - g_GpuQueueHead) & 0x3F;
}

// cc: unknown
int func_80046C58(u_long mode) {
    u_char v;

    g_GpuSavedIntrMask = SetIntrMask(0);
    g_GpuQueueHead = 0;
    g_GpuQueueTail = g_GpuQueueHead;

    v = mode & 7;
    switch (v) {
    case 5:
    case 0:
        *g_GpuDma2Chcr = 0x401;
        *g_GpuDmaDpcr |= 0x800;
        *g_GpuGp1Port = 0;
        func_80047178(g_GpuOpcodeShadow, 0, 0x100);
        func_80047178(g_GpuQueueTable, 0, 0x1800);
        break;
    case 1:
    case 3:
        *g_GpuDma2Chcr = 0x401;
        *g_GpuDmaDpcr |= 0x800;
        *g_GpuGp1Port = 0x2000000;
        *g_GpuGp1Port = 0x1000000;
        break;
    }

    SetIntrMask(g_GpuSavedIntrMask);

    if ((mode & 7) == 0)
        return func_8004709C(mode);

    return 0;
}

// cc: unknown
int func_80046DB4(int mode) {
    u_long n;

    if (mode == 0) {
        func_80046EFC();

        while (g_GpuQueueTail != g_GpuQueueHead) {
            func_8004696C();
            if (func_80046F30() != 0)
                return -1;
        }

        while ((*g_GpuDma2Chcr & 0x1000000) || !(*g_GpuGp1Port & 0x4000000)) {
            if (func_80046F30() != 0)
                return -1;
        }

        return 0;
    }

    n = (g_GpuQueueTail - g_GpuQueueHead) & 0x3F;
    if (n != 0)
        func_8004696C();

    if ((*g_GpuDma2Chcr & 0x1000000) || !(*g_GpuGp1Port & 0x4000000)) {
        if (n == 0)
            return 1;
        return n;
    }

    return n;
}

// cc: unknown
void func_80046EFC(void) {
    g_GpuTimeoutDeadline = Vsync(-1) + 0xF0;
    g_GpuTimeoutCount = 0;
}

// cc: unknown
int func_80046F30(void) {
    u_long dma2ChcrWord;
    int queued;

    if (g_GpuTimeoutDeadline < Vsync(-1) || g_GpuTimeoutCount++ > 0xF0000) {
        (void)*g_GpuGp1Port;
        queued = g_GpuQueueTail;
        queued = queued - g_GpuQueueHead;
        printf(D_80019240, queued & 0x3F, *g_GpuGp1Port,
               *g_GpuDma2Chcr, *g_GpuDma2Madr);
        dma2ChcrWord = D_800569C8;
        printf(D_80019274, D_800569C4[0], dma2ChcrWord, D_800569CC);
        g_GpuSavedIntrMask = SetIntrMask(0);
        g_GpuQueueHead = 0;
        g_GpuQueueTail = g_GpuQueueHead;
        *g_GpuDma2Chcr = 0x401;
        *g_GpuDmaDpcr |= 0x800;
        *g_GpuGp1Port = 0x2000000;
        *g_GpuGp1Port = 0x1000000;
        SetIntrMask(g_GpuSavedIntrMask);
        return -1;
    }

    return 0;
}

// cc: unknown
int func_8004709C(u_long mode) {
    *g_GpuGp1Port = 0x10000007;

    if ((*g_GpuGp0Port & 0xFFFFFF) != 2) {
        *g_GpuGp0Port = (*g_GpuGp1Port & 0x3FFF) | 0xE1001000;
        (void)*g_GpuGp0Port; // the status port is read back to flush the write
        if (!(*g_GpuGp1Port & 0x1000))
            return 0;
        if (!(mode & 8))
            return 1;
        *g_GpuGp1Port = 0x20000504;
        return 2;
    }

    if (!(mode & 8))
        return 3;

    *g_GpuGp1Port = 0x09000001;
    return 4;
}

// cc: unknown
void func_80047178(void *p, int value, int n) {
    u_char *pByte = p;

    while (n-- != 0)
        *pByte++ = value;
}

// cc: unknown
TmdPrimObject *func_8004726C(TmdPrimObject *pObj) {
    TmdVector *pVert;
    TmdVector *pNorm;
    int size;

    if ((size = func_800477D0((TmdPrimPacket *)g_TmdPrimBase, pObj)) < 0)
        return 0;

    pVert = (TmdVector *)g_TmdVertBase;
    pNorm = (TmdVector *)g_TmdNormBase;
    pObj->vertBase = (u_long)pVert;
    pObj->normBase = (u_long)pNorm;

    pObj->norms[0].x = pNorm[pObj->normIndex[0]].x;
    pObj->norms[0].y = pNorm[pObj->normIndex[0]].y;
    pObj->norms[0].z = pNorm[pObj->normIndex[0]].z;
    pObj->norms[1].x = pNorm[pObj->normIndex[1]].x;
    pObj->norms[1].y = pNorm[pObj->normIndex[1]].y;
    pObj->norms[1].z = pNorm[pObj->normIndex[1]].z;
    pObj->norms[2].x = pNorm[pObj->normIndex[2]].x;
    pObj->norms[2].y = pNorm[pObj->normIndex[2]].y;
    pObj->norms[2].z = pNorm[pObj->normIndex[2]].z;

    // advancing the prim pointer between the two copies is what retail does
    g_TmdPrimBase = (u_long *)((u_char *)g_TmdPrimBase + size);

    pObj->norms[3].x = pNorm[pObj->normIndex[3]].x;
    pObj->norms[3].y = pNorm[pObj->normIndex[3]].y;
    pObj->norms[3].z = pNorm[pObj->normIndex[3]].z;

    pObj->verts[0].x = pVert[pObj->vertIndex[0]].x;
    pObj->verts[0].y = pVert[pObj->vertIndex[0]].y;
    pObj->verts[0].z = pVert[pObj->vertIndex[0]].z;
    pObj->verts[1].x = pVert[pObj->vertIndex[1]].x;
    pObj->verts[1].y = pVert[pObj->vertIndex[1]].y;
    pObj->verts[1].z = pVert[pObj->vertIndex[1]].z;
    pObj->verts[2].x = pVert[pObj->vertIndex[2]].x;
    pObj->verts[2].y = pVert[pObj->vertIndex[2]].y;
    pObj->verts[2].z = pVert[pObj->vertIndex[2]].z;
    pObj->verts[3].x = pVert[pObj->vertIndex[3]].x;
    pObj->verts[3].y = pVert[pObj->vertIndex[3]].y;
    pObj->verts[3].z = pVert[pObj->vertIndex[3]].z;

    return pObj;
}

// cc: unknown
int func_80047518(u_long *p, TIM_IMAGE *tim) {
    int clutSize;
    int size;

    if (*p++ != 0x10)
        return -1;

    tim->mode = *p++;

    if (GetGraphDebug() == 2)
        printf(g_StrTimIdFormat, 0x10);
    if (GetGraphDebug() == 2)
        printf(g_StrTimModeFormat, tim->mode);
    if (GetGraphDebug() == 2)
        printf(g_StrTimAddrFormat, p);

    if (tim->mode & 8) {
        clutSize = *p >> 2;
        tim->crect = (RECT *)(p + 1);
        tim->caddr = (u_long *)(p + 3);
        p += clutSize;
    } else {
        tim->crect = 0;
        tim->caddr = 0;
        clutSize = 0;
    }

    size = (*p >> 2) + 2;
    tim->prect = (RECT *)(p + 1);
    tim->paddr = (u_long *)(p + 3);
    return clutSize + size;
}

// cc: unknown
u_long func_80047638(u_long *tmd, int obj_no, u_long *pPrim, u_long *pVert, u_long *pNorm) {
    TmdObj *pObj = (TmdObj *)((u_char *)tmd + 0xC);

    if (GetGraphDebug() == 2)
        printf(g_StrTmdAnalyzing);
    if (GetGraphDebug() == 2)
        printf(g_StrTmdObjectFormat, tmd[0], tmd[1], tmd[2], obj_no);
    if (GetGraphDebug() == 2)
        printf(g_StrTmdVertFormat, pObj[obj_no].vertop, pObj[obj_no].vern);
    if (GetGraphDebug() == 2)
        printf(g_StrTmdNormFormat, pObj[obj_no].nortop, pObj[obj_no].norn);
    if (GetGraphDebug() == 2)
        printf(g_StrTmdPrimFormat, pObj[obj_no].primtop, pObj[obj_no].primn);

    *pVert = (u_long)((u_char *)pObj + pObj[obj_no].vertop);
    *pNorm = (u_long)((u_char *)pObj + pObj[obj_no].nortop);
    *pPrim = (u_long)((u_char *)pObj + pObj[obj_no].primtop);

    return pObj[obj_no].primn;
}

// cc: unknown
int func_800477D0(TmdPrimPacket *pPrim, TmdPrimObject *pObj) {
    u_long type;

    memset(pObj, 0, sizeof(*pObj));

    type = pPrim->tag;
    pObj->tag = type;

    switch (type & GPU_PRIM_ID_MASK) {
    case 0x20000304:
    case 0x20020304:
        if (GetGraphDebug() == 2)
            printf(g_StrPrimF3L); // "F3L "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x4];
        pObj->colors[1].g = pPrim->bytes[0x5];
        pObj->colors[1].b = pPrim->bytes[0x6];
        pObj->colors[2].r = pPrim->bytes[0x4];
        pObj->colors[2].g = pPrim->bytes[0x5];
        pObj->colors[2].b = pPrim->bytes[0x6];
        pObj->vertIndex[0] = pPrim->shorts[0x5];
        pObj->vertIndex[1] = pPrim->shorts[0x6];
        pObj->vertIndex[2] = pPrim->shorts[0x7];
        pObj->normIndex[0] = pPrim->shorts[0x4];
        pObj->normIndex[1] = pPrim->shorts[0x4];
        pObj->normIndex[2] = pPrim->shorts[0x4];
        return 16;
    case 0x30000406:
    case 0x30020406:
        if (GetGraphDebug() == 2)
            printf(D_80019340); // "G3L "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x4];
        pObj->colors[1].g = pPrim->bytes[0x5];
        pObj->colors[1].b = pPrim->bytes[0x6];
        pObj->colors[2].r = pPrim->bytes[0x4];
        pObj->colors[2].g = pPrim->bytes[0x5];
        pObj->colors[2].b = pPrim->bytes[0x6];
        pObj->vertIndex[0] = pPrim->shorts[0x5];
        pObj->vertIndex[1] = pPrim->shorts[0x7];
        pObj->vertIndex[2] = pPrim->shorts[0x9];
        pObj->normIndex[0] = pPrim->shorts[0x4];
        pObj->normIndex[1] = pPrim->shorts[0x6];
        pObj->normIndex[2] = pPrim->shorts[0x8];
        return 20;
    case 0x24000507:
    case 0x24020507:
        if (GetGraphDebug() == 2)
            printf(D_80019348); // "FT3L "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->vertIndex[0] = pPrim->shorts[0x9];
        pObj->vertIndex[1] = pPrim->shorts[0xA];
        pObj->vertIndex[2] = pPrim->shorts[0xB];
        pObj->normIndex[0] = pPrim->shorts[0x8];
        pObj->normIndex[1] = pPrim->shorts[0x8];
        pObj->normIndex[2] = pPrim->shorts[0x8];
        return 24;
    case 0x34000609:
    case 0x34020609:
        if (GetGraphDebug() == 2)
            printf(D_80019350); // "GT3L "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->vertIndex[0] = pPrim->shorts[0x9];
        pObj->vertIndex[1] = pPrim->shorts[0xB];
        pObj->vertIndex[2] = pPrim->shorts[0xD];
        pObj->normIndex[0] = pPrim->shorts[0x8];
        pObj->normIndex[1] = pPrim->shorts[0xA];
        pObj->normIndex[2] = pPrim->shorts[0xC];
        return 28;
    case 0x21010304:
    case 0x21030304:
        if (GetGraphDebug() == 2)
            printf(D_80019358); // "F3 "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x4];
        pObj->colors[1].g = pPrim->bytes[0x5];
        pObj->colors[1].b = pPrim->bytes[0x6];
        pObj->colors[2].r = pPrim->bytes[0x4];
        pObj->colors[2].g = pPrim->bytes[0x5];
        pObj->colors[2].b = pPrim->bytes[0x6];
        pObj->vertIndex[0] = pPrim->shorts[0x4];
        pObj->vertIndex[1] = pPrim->shorts[0x5];
        pObj->vertIndex[2] = pPrim->shorts[0x6];
        return 16;
    case 0x31010506:
    case 0x31030506:
        if (GetGraphDebug() == 2)
            printf(D_8001935C); // "G3 "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x8];
        pObj->colors[1].g = pPrim->bytes[0x9];
        pObj->colors[1].b = pPrim->bytes[0xA];
        pObj->colors[2].r = pPrim->bytes[0xC];
        pObj->colors[2].g = pPrim->bytes[0xD];
        pObj->colors[2].b = pPrim->bytes[0xE];
        pObj->vertIndex[0] = pPrim->shorts[0x8];
        pObj->vertIndex[1] = pPrim->shorts[0x9];
        pObj->vertIndex[2] = pPrim->shorts[0xA];
        return 24;
    case 0x25010607:
    case 0x25030607:
        if (GetGraphDebug() == 2)
            printf(D_80019360); // "FT3 "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->colors[0].r = pPrim->bytes[0x10];
        pObj->colors[0].g = pPrim->bytes[0x11];
        pObj->colors[0].b = pPrim->bytes[0x12];
        pObj->colors[1].r = pPrim->bytes[0x10];
        pObj->colors[1].g = pPrim->bytes[0x11];
        pObj->colors[1].b = pPrim->bytes[0x12];
        pObj->colors[2].r = pPrim->bytes[0x10];
        pObj->colors[2].g = pPrim->bytes[0x11];
        pObj->colors[2].b = pPrim->bytes[0x12];
        pObj->vertIndex[0] = pPrim->shorts[0xA];
        pObj->vertIndex[1] = pPrim->shorts[0xB];
        pObj->vertIndex[2] = pPrim->shorts[0xC];
        return 28;
    case 0x35010809:
    case 0x35030809:
        if (GetGraphDebug() == 2)
            printf(D_80019368); // "GT3 "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->vertIndex[0] = pPrim->shorts[0xE];
        pObj->vertIndex[1] = pPrim->shorts[0xF];
        pObj->vertIndex[2] = pPrim->shorts[0x10];
        pObj->colors[0].r = pPrim->bytes[0x10];
        pObj->colors[0].g = pPrim->bytes[0x11];
        pObj->colors[0].b = pPrim->bytes[0x12];
        pObj->colors[1].r = pPrim->bytes[0x14];
        pObj->colors[1].g = pPrim->bytes[0x15];
        pObj->colors[1].b = pPrim->bytes[0x16];
        pObj->colors[2].r = pPrim->bytes[0x18];
        pObj->colors[2].g = pPrim->bytes[0x19];
        pObj->colors[2].b = pPrim->bytes[0x1A];
        return 36;
    case 0x28000405:
    case 0x28020405:
        if (GetGraphDebug() == 2)
            printf(D_80019370); // "F4L "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x4];
        pObj->colors[1].g = pPrim->bytes[0x5];
        pObj->colors[1].b = pPrim->bytes[0x6];
        pObj->colors[2].r = pPrim->bytes[0x4];
        pObj->colors[2].g = pPrim->bytes[0x5];
        pObj->colors[2].b = pPrim->bytes[0x6];
        pObj->colors[3].r = pPrim->bytes[0x4];
        pObj->colors[3].g = pPrim->bytes[0x5];
        pObj->colors[3].b = pPrim->bytes[0x6];
        pObj->vertIndex[0] = pPrim->shorts[0x5];
        pObj->vertIndex[1] = pPrim->shorts[0x6];
        pObj->vertIndex[2] = pPrim->shorts[0x7];
        pObj->vertIndex[3] = pPrim->shorts[0x8];
        pObj->normIndex[0] = pPrim->shorts[0x4];
        pObj->normIndex[1] = pPrim->shorts[0x4];
        pObj->normIndex[2] = pPrim->shorts[0x4];
        pObj->normIndex[3] = pPrim->shorts[0x4];
        return 20;
    case 0x38000508:
    case 0x38020508:
        if (GetGraphDebug() == 2)
            printf(D_80019378); // "G4L "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x4];
        pObj->colors[1].g = pPrim->bytes[0x5];
        pObj->colors[1].b = pPrim->bytes[0x6];
        pObj->colors[2].r = pPrim->bytes[0x4];
        pObj->colors[2].g = pPrim->bytes[0x5];
        pObj->colors[2].b = pPrim->bytes[0x6];
        pObj->colors[3].r = pPrim->bytes[0x4];
        pObj->colors[3].g = pPrim->bytes[0x5];
        pObj->colors[3].b = pPrim->bytes[0x6];
        pObj->vertIndex[0] = pPrim->shorts[0x5];
        pObj->vertIndex[1] = pPrim->shorts[0x7];
        pObj->vertIndex[2] = pPrim->shorts[0x9];
        pObj->vertIndex[3] = pPrim->shorts[0xB];
        pObj->normIndex[0] = pPrim->shorts[0x4];
        pObj->normIndex[1] = pPrim->shorts[0x6];
        pObj->normIndex[2] = pPrim->shorts[0x8];
        pObj->normIndex[3] = pPrim->shorts[0xA];
        return 24;
    case 0x2C000709:
    case 0x2C020709:
        if (GetGraphDebug() == 2)
            printf(D_80019380); // "FT4L "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->unk18[6] = pPrim->bytes[0x10];
        pObj->unk18[7] = pPrim->bytes[0x11];
        pObj->vertIndex[0] = pPrim->shorts[0xB];
        pObj->vertIndex[1] = pPrim->shorts[0xC];
        pObj->vertIndex[2] = pPrim->shorts[0xD];
        pObj->vertIndex[3] = pPrim->shorts[0xE];
        pObj->normIndex[0] = pPrim->shorts[0xA];
        pObj->normIndex[1] = pPrim->shorts[0xA];
        pObj->normIndex[2] = pPrim->shorts[0xA];
        pObj->normIndex[3] = pPrim->shorts[0xA];
        return 32;
    case 0x3C00080C:
    case 0x3C02080C:
        if (GetGraphDebug() == 2)
            printf(D_80019388); // "GT4L "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->unk18[6] = pPrim->bytes[0x10];
        pObj->unk18[7] = pPrim->bytes[0x11];
        pObj->vertIndex[0] = pPrim->shorts[0xB];
        pObj->vertIndex[1] = pPrim->shorts[0xD];
        pObj->vertIndex[2] = pPrim->shorts[0xF];
        pObj->vertIndex[3] = pPrim->shorts[0x11];
        pObj->normIndex[0] = pPrim->shorts[0xA];
        pObj->normIndex[1] = pPrim->shorts[0xC];
        pObj->normIndex[2] = pPrim->shorts[0xE];
        pObj->normIndex[3] = pPrim->shorts[0x10];
        return 36;
    case 0x29010305:
    case 0x29030305:
        if (GetGraphDebug() == 2)
            printf(D_80019390); // "F4 "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x4];
        pObj->colors[1].g = pPrim->bytes[0x5];
        pObj->colors[1].b = pPrim->bytes[0x6];
        pObj->colors[2].r = pPrim->bytes[0x4];
        pObj->colors[2].g = pPrim->bytes[0x5];
        pObj->colors[2].b = pPrim->bytes[0x6];
        pObj->colors[3].r = pPrim->bytes[0x4];
        pObj->colors[3].g = pPrim->bytes[0x5];
        pObj->colors[3].b = pPrim->bytes[0x6];
        pObj->vertIndex[0] = pPrim->shorts[0x4];
        pObj->vertIndex[1] = pPrim->shorts[0x5];
        pObj->vertIndex[2] = pPrim->shorts[0x6];
        pObj->vertIndex[3] = pPrim->shorts[0x7];
        return 16;
    case 0x39010608:
    case 0x39030608:
        if (GetGraphDebug() == 2)
            printf(D_80019394); // "G4 "
        pObj->colors[0].r = pPrim->bytes[0x4];
        pObj->colors[0].g = pPrim->bytes[0x5];
        pObj->colors[0].b = pPrim->bytes[0x6];
        pObj->colors[1].r = pPrim->bytes[0x8];
        pObj->colors[1].g = pPrim->bytes[0x9];
        pObj->colors[1].b = pPrim->bytes[0xA];
        pObj->colors[2].r = pPrim->bytes[0xC];
        pObj->colors[2].g = pPrim->bytes[0xD];
        pObj->colors[2].b = pPrim->bytes[0xE];
        pObj->colors[3].r = pPrim->bytes[0x10];
        pObj->colors[3].g = pPrim->bytes[0x11];
        pObj->colors[3].b = pPrim->bytes[0x12];
        pObj->vertIndex[0] = pPrim->shorts[0xA];
        pObj->vertIndex[1] = pPrim->shorts[0xB];
        pObj->vertIndex[2] = pPrim->shorts[0xC];
        pObj->vertIndex[3] = pPrim->shorts[0xD];
        return 28;
    case 0x2D010709:
    case 0x2D030709:
        if (GetGraphDebug() == 2)
            printf(D_80019398); // "FT4 "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->unk18[6] = pPrim->bytes[0x10];
        pObj->unk18[7] = pPrim->bytes[0x11];
        pObj->colors[0].r = pPrim->bytes[0x14];
        pObj->colors[0].g = pPrim->bytes[0x15];
        pObj->colors[0].b = pPrim->bytes[0x16];
        pObj->colors[1].r = pPrim->bytes[0x14];
        pObj->colors[1].g = pPrim->bytes[0x15];
        pObj->colors[1].b = pPrim->bytes[0x16];
        pObj->colors[2].r = pPrim->bytes[0x14];
        pObj->colors[2].g = pPrim->bytes[0x15];
        pObj->colors[2].b = pPrim->bytes[0x16];
        pObj->colors[3].r = pPrim->bytes[0x14];
        pObj->colors[3].g = pPrim->bytes[0x15];
        pObj->colors[3].b = pPrim->bytes[0x16];
        pObj->vertIndex[0] = pPrim->shorts[0xC];
        pObj->vertIndex[1] = pPrim->shorts[0xD];
        pObj->vertIndex[2] = pPrim->shorts[0xE];
        pObj->vertIndex[3] = pPrim->shorts[0xF];
        return 32;
    case 0x3D010A0C:
    case 0x3D030A0C:
        if (GetGraphDebug() == 2)
            printf(D_800193A0); // "GT4 "
        pObj->unk14 = pPrim->shorts[0x5];
        pObj->unk16 = pPrim->shorts[0x3];
        pObj->unk18[0] = pPrim->bytes[0x4];
        pObj->unk18[1] = pPrim->bytes[0x5];
        pObj->unk18[2] = pPrim->bytes[0x8];
        pObj->unk18[3] = pPrim->bytes[0x9];
        pObj->unk18[4] = pPrim->bytes[0xC];
        pObj->unk18[5] = pPrim->bytes[0xD];
        pObj->unk18[6] = pPrim->bytes[0x10];
        pObj->unk18[7] = pPrim->bytes[0x11];
        pObj->vertIndex[0] = pPrim->shorts[0x12];
        pObj->vertIndex[1] = pPrim->shorts[0x13];
        pObj->vertIndex[2] = pPrim->shorts[0x14];
        pObj->vertIndex[3] = pPrim->shorts[0x15];
        pObj->colors[0].r = pPrim->bytes[0x14];
        pObj->colors[0].g = pPrim->bytes[0x15];
        pObj->colors[0].b = pPrim->bytes[0x16];
        pObj->colors[1].r = pPrim->bytes[0x18];
        pObj->colors[1].g = pPrim->bytes[0x19];
        pObj->colors[1].b = pPrim->bytes[0x1A];
        pObj->colors[2].r = pPrim->bytes[0x1C];
        pObj->colors[2].g = pPrim->bytes[0x1D];
        pObj->colors[2].b = pPrim->bytes[0x1E];
        pObj->colors[3].r = pPrim->bytes[0x20];
        pObj->colors[3].g = pPrim->bytes[0x21];
        pObj->colors[3].b = pPrim->bytes[0x22];
        return 44;
    default:
        printf(g_StrPrimUnsupportedFmt, pObj->tag & GPU_PRIM_ID_MASK);
        return -1;
    }
}

// cc: unknown
void func_80048DD8(void) {
    __asm__ volatile (".set\tnoreorder\n\t"
                      "mtc2\t$8, $9\n\t"
                      "mtc2\t$9, $10\n\t"
                      "mtc2\t$10, $11\n\t"
                      "nop\n\t"
                      ".word\t0x4aa00428\n\t"
                      "mfc2\t$11, $25\n\t"
                      "mfc2\t$12, $26\n\t"
                      "mfc2\t$13, $27\n\t"
                      "add\t$11, $11, $12\n\t"
                      "add\t$2, $11, $13\n\t"
                      "mtc2\t$2, $30\n\t"
                      "nop\n\t"
                      "nop\n\t"
                      "mfc2\t$3, $31\n\t"
                      "addiu\t$at, $zero, -2\n\t"
                      "and\t$3, $3, $at\n\t"
                      "addiu\t$14, $zero, 31\n\t"
                      "sub\t$14, $14, $3\n\t"
                      "addi\t$11, $3, -24\n\t"
                      "bltz\t$11, .L80048E34\n\t"
                      "sra\t$14, $14, 1\n\t"
                      "b\t.L80048E40\n\t"
                      "sllv\t$12, $2, $11\n\t"
                      ".L80048E34:\n\t"
                      "addiu\t$11, $zero, 24\n\t"
                      "sub\t$11, $11, $3\n\t"
                      "srav\t$12, $2, $11\n\t"
                      ".L80048E40:\n\t"
                      "addi\t$12, $12, -64\n\t"
                      "sll\t$12, $12, 1\n\t"
                      "lui\t$13, %%hi(D_80056B94)\n\t"
                      "addu\t$13, $13, $12\n\t"
                      "lh\t$13, %%lo(D_80056B94)($13)\n\t"
                      "nop\n\t"
                      "mtc2\t$13, $8\n\t"
                      "mtc2\t$8, $9\n\t"
                      "mtc2\t$9, $10\n\t"
                      "mtc2\t$10, $11\n\t"
                      "nop\n\t"
                      "nop\n\t"
                      ".word\t0x4b90003d\n\t"
                      "mfc2\t$8, $25\n\t"
                      "mfc2\t$9, $26\n\t"
                      "mfc2\t$10, $27\n\t"
                      "srav\t$8, $8, $14\n\t"
                      "srav\t$9, $9, $14\n\t"
                      "srav\t$10, $10, $14\n\t"
                      ".set\treorder"
                      : : : "$1", "$2", "$3", "$8", "$9", "$10", "$11", "$12",
                          "$13", "$14", "memory");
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

// cc: unknown
void siocons(u_long *p, int x, int y) {
    func_8004668C(p, x, 0, y);
}
