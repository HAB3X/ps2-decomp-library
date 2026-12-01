/* libgraph: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceGsResetPath(void)
{
    unsigned int status = 0;

    VIF1_FBRST = 1;
    VIF1_ERR = 2;
    __asm__("sync.l");
    __asm__("cfc2 %0, $vi28\n"
            "ori  %0, %0, 0x0200\n"
            "ctc2 %0, $vi28\n"
            "sync.p\n"
            : : "r"(status));
    VIF1_FIFO = *(quadword *)&init_vif_regs[0];
    VIF1_FIFO = *(quadword *)&init_vif_regs[4];
    GIF_CTRL = 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceGsPutDispEnv(void *disp)
{
    long *s = (long *)disp;
    if (sceGsGetGParam()->version == 1) {
        *GS_PMODE = s[0];
        *GS_DISPFB1 = s[2];
        *GS_DISPLAY1 = s[3];
        *GS_EXTDATA = s[4];
    } else {
        *GS_PMODE = s[0];
        *GS_SMODE2 = s[1];
        *GS_DISPFB2 = s[2];
        *GS_DISPLAY2 = s[3];
        *GS_BGCOLOR = s[4];
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
short sceGszbufaddr(short psm, short width, short height)
{
    GParam *gp;
    int h;
    int w;

    gp = (GParam *)sceGsGetGParam();
    h = (width + 0x3F) / 0x40;
    if (psm & 2)
        w = (height + 0x3F) / 0x40;
    else
        w = (height + 0x1F) / 0x20;
    if (gp->inter == 1 && gp->ffmd == 0)
        return h * w;
    return h * w * 2;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGsSetDefDrawEnv(sceGsDrawEnv *env, short psm, short w, short h, short ztst, short zpsm)
{
    env->frame_addr = 0x4C;
    env->frame = ((s_long128)(((w + 0x3F) >> 6) & 0x3F) << 16) | ((s_long128)(psm & 0xF) << 24);
    env->zbuf_addr = 0x4E;
    if (ztst == 0) {
        env->zbuf = (s_long128)(short)sceGszbufaddr(psm, w, h) | ((s_long128)(zpsm & 0xF) << 24) |
                    ((s_long128)1 << 32);
    } else {
        env->zbuf = (s_long128)(short)sceGszbufaddr(psm, w, h) | ((s_long128)(zpsm & 0xF) << 24);
    }
    env->xyoffset_addr = 0x18;
    env->xyoffset =
        (((s_long128)0x800 - (short)(w >> 1)) << 4) | (((s_long128)0x800 - (short)(h >> 1)) << 36);
    env->scissor_addr = 0x40;
    env->scissor = ((s_long128)(w - 1) << 16) | ((s_long128)(h - 1) << 48);
    env->prmodecont_addr = 0x1A;
    env->prmodecont |= 1;
    env->colclamp_addr = 0x46;
    env->colclamp |= 1;
    env->dthe_addr = 0x45;
    if (psm & 2) {
        env->dthe |= 1;
    } else {
        env->dthe &= ~1;
    }
    env->test_addr = 0x47;
    if (ztst) {
        env->test = ((s_long128)(ztst & 3) << 17) | 0x00010000;
    } else {
        env->test = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 8;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGsSetDefClear(sceGsClear *cl, short ztst, short x, short y, short w, short h,
                     unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                     unsigned int z)
{
    cl->test_1_addr = 0x47;
    cl->test_1 = 0x00030000;
    cl->prim_addr = 0;
    cl->prim = 6;
    cl->rgbaq_addr = 1;
    cl->rgbaq = (u_long128)r | ((u_long128)g << 8) | ((u_long128)b << 16) | ((u_long128)a << 24) |
                ((u_long128)0x3F800000 << 32);
    cl->xyz2_0_addr = 5;
    cl->xyz2_0 = (u_long128)(x << 4) | ((u_long128)(y << 4) << 16) | ((u_long128)z << 32);
    cl->xyz2_1_addr = 5;
    cl->xyz2_1 =
        (u_long128)((x + w) << 4) | ((u_long128)((y + h) << 4) << 16) | ((u_long128)z << 32);
    cl->test_1r_addr = 0x47;
    if (ztst) {
        cl->test_1r = ((u_long128)(ztst & 3) << 17) | 0x00010000;
    } else {
        cl->test_1r = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 6;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGsPutDrawEnv(void *pkt)
{
    unsigned int count;
    int qwc;

    count = 0;
    while (*D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    qwc = *(long long *)pkt & 0x7FFF;
    *D2_QWC = qwc + 1;
    if (((unsigned int)pkt & 0x70000000) == 0x70000000)
        *D2_MADR = ((unsigned int)pkt & 0xFFFFFFF) | 0x80000000;
    else
        *D2_MADR = (unsigned int)pkt & 0xFFFFFFF;
    *D2_CHCR = 0x101;
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceGsSetDefDBuff(sceGsDBuff *db, short psm, short w, short h, short ztst, short zpsm,
                      short flag)
{
    GParam *gp = sceGsGetGParam();
    int zb;
    short fbp;

    sceGsSetDefDispEnv(&db->disp0, psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp1, psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztst, zpsm);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztst, zpsm);
    if (flag) {
        sceGsSetDefClear(&db->clear0, ztst, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0,
                         0);
        sceGsSetDefClear(&db->clear1, ztst, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0,
                         0);
    }

    *(u_int128 *)&db->giftag0 = 0;
    *(u_int128 *)&db->giftag1 = 0;
    db->giftag0.NLOOP = flag ? 0xE : 8;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 0xE;
    db->giftag1.NLOOP = flag ? 0xE : 8;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 0xE;

    zb = sceGszbufaddr(psm, w, h);
    if ((gp->inter == 1 && gp->ffmd == 1) || gp->inter == 0) {
        fbp = zb >> 1;
        db->disp1.dispfb.FBP = fbp;
        db->draw0.frame.FBP = zb >> 1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGsSwapDBuff(void *db, int id)
{
    int s0 = id & 1;
    int ret;
    sceGsPutDispEnv((char *)db + s0 * 0x28);
    if (!s0)
        goto zero_path;
    ret = sceGsPutDrawEnv((char *)db + 0x140);
    goto done;
zero_path:
    ret = sceGsPutDrawEnv((char *)db + 0x50);
done:
    return ret;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGsSyncV(int mode)
{
    sceGsGParam *gp = sceGsGetGParam();
    long c;

    if (gp->intcUsed == 0) {
        VSync();
        if (gp->inter != 1) {
            return 1;
        }
        return (int)((*GS_CSR >> 13) & 1);
    }
    c = VSync2();
    c = (c >> 13) & 1;
    if (gp->inter != 1) {
        return 1;
    }
    return (int)c;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGsSetDefLoadImage(LoadImage *di, short dbp, short dbw, short dpsm, short dsax, short dsay,
                         short rrw, short rrh)
{
    int size = 0;

    switch (dpsm) {
    case 0:
    case 48:
        size = (rrw * rrh) >> 2;
        break;
    case 1:
    case 49:
        size = (rrw * rrh * 3) >> 4;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        size = (rrw * rrh) >> 3;
        break;
    case 19:
    case 27:
        size = (rrw * rrh) >> 4;
        break;
    case 20:
    case 36:
    case 44:
        size = (rrw * rrh) >> 5;
        break;
    }
    if (size > 0x7FFF) {
        printf("sceGsSetDefLoadImage: too big size\r\n");
        return 0;
    }
    *(u128 *)&di->gif = 0;
    di->gif.nloop = 4;
    di->gif.nreg = 1;
    di->gif.regs0 = 0xE;
    di->bitbltbuf = ((long long)dbp << 32) | ((long long)dbw << 48) | ((long long)dpsm << 56);
    di->abitbltbuf = 0x50;
    di->trxpos = ((long long)dsax << 32) | ((long long)dsay << 48);
    di->atrxpos = 0x51;
    di->trxreg = (long long)rrw | ((long long)rrh << 32);
    di->atrxreg = 0x52;
    di->trxdir = 0;
    di->atrxdir = 0x53;
    *(u128 *)&di->gif2 = 0;
    di->gif2.nloop = size;
    di->gif2.eop = 1;
    di->gif2.flg = 2;
    SYNC();
    return 6;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceGsExecLoadImage(void *pkt, void *img)
{
    unsigned int i = 0;

    while (*D2_CHCR & 0x100) {
        if (i++ > 0x1000000) {
            printf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    *D2_QWC = 6;
    if (((unsigned int)pkt & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)pkt & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (unsigned int)pkt & 0x0FFFFFFF;
    }
    *D2_CHCR = 0x101;
    while (*D2_CHCR & 0x100) {
        if (i++ > 0x1000000) {
            printf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    *D2_QWC = (int)(*(long *)((char *)pkt + 0x50) & 0x7FFF);
    if (((unsigned int)img & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)img & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (unsigned int)img & 0x0FFFFFFF;
    }
    *D2_CHCR = 0x101;
    return 0;
}
