/* sjx: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sjx_rcvcbf(void *unused, struct SJX *p)
{
    int i, n;
    if (p == 0) for (;;) ;
    n = p->n;
    Forward33B658_3389F8();
    for (i = 0; i < n; i++) {
        struct E *e = &p->e[i];
        if (e->f0 == 0) {
            O *o = e->f4->f4;
            o->vt->f20(o, e->f1, e->f8);
        }
    }
    Forward33B670_338A10();
}

// cc: ee-gcc2.96 -O2 -G0
void SJX_Finish(void) {
    int *p;
    int s0;
    int v0;
    p = &D_003E8DD4;
    v0 = *p - 1;
    *p = v0;
    if (v0 != 0) {
        return;
    }
    s0 = D_003E9068;
    DTX_Destroy(s0);
    D_003E9068 = 0;
    s0 = D_003E8DDC;
    if (s0 != 0) {
        Tramp_sceSifFreeSysMemory_3B5A50(s0);
        D_003E8DDC = 0;
    }
    DTX_Finish();
}

// cc: ee-gcc2.96 -O2 -G0
SJX SJX_Create(SJ sjsrc, SJ sjdst, Sint32 lin)
{
    SJX sjx;
    Sint32 i;
    Sint32 buf[4];

    for (i = 0; i < 32; i++) {
        sjx = &D_003E8DE8[i];
        if (sjx->used == 0) {
            break;
        }
    }
    if (i == 32) {
        return 0;
    }
    func_003A52F0(sjx, 0, sizeof(SJX_OBJ));
    sjx->sjsrc = sjsrc;
    sjx->lin = lin;
    sjx->sjdst = sjdst;
    buf[0] = (Sint32)sjsrc;
    buf[1] = (Sint32)sjdst;
    buf[2] = lin;
    buf[3] = (Sint32)sjx;
    sjx->iopsjx = (void *)DTX_CallUrpc(0, buf, 4, buf, 1);
    if (sjx->iopsjx == 0) {
        func_003260C8(D_00455E20);
        return 0;
    }
    sjx->used = 1;
    return sjx;
}

// cc: ee-gcc2.96 -O2 -G0
void SJX_Destroy(struct SJX *p)
{
    int buf[1];
    buf[0] = p->f10;
    DTX_CallUrpc(1, buf, 1, 0, 0);
    p->f0 = 0;
}
