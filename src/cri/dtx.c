/* dtx: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
Sint32 dtx_create_rmt(Sint32 a, Sint32 b, Sint32 c, Sint32 d) {
    D_007561C0[0] = a;
    D_007561C0[1] = b;
    D_007561C0[2] = c;
    D_007561C0[3] = d;
    func_003B3128(&D_003D8D40, 2, 0, D_007561C0, sizeof(Sint32) * 4, D_007562C0, sizeof(Sint32), 0, 0);
    return D_007562C0[0];
}

// cc: ee-gcc2.96 -O2 -G0
void dtx_destroy_rmt(void *dtx) {
    D_007561C0[0] = (Sint32)dtx;
    func_003B3128(&D_003D8D40, 3, 0, D_007561C0, sizeof(Uint32), D_007562C0, 0, 0, 0);
}

// cc: ee-gcc2.96 -O2 -G0
void dtx_def_sndcbf(int a0, char *a1, int a2) {
    int i;
    for (i = 0; i < a2; i++) {
        a1[i] = (char)-0x56;
    }
    func_003A6C58(a1, &D_004541C0, D_003D84B4);
    D_003D84B4 = D_003D84B4 + 1;
}

// cc: ee-gcc2.96 -O2 -G0
void DTX_Destroy(DtxObj *dtx)
{
    dtx->flag = 0;
    while (dtx->state == 1) {
        DTX_ExecServer();
    }
    dtx_destroy_rmt(dtx->server);
    memset(dtx, 0, sizeof(DtxObj));
}

// cc: ee-gcc2.96 -O2 -G0
void DTX_ExecHndl(DtxObj *dtx)
{
    dtx_exechndl_cnt++;
    if (dtx->state == 1) {
        if (dtx->count < dtx->peer->count) {
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            dtx->recv(dtx->recv_obj, dtx->eewk, dtx->size);
            dtx->count = dtx->peer->count;
            dtx->state = 0;
        }
    }
    if (dtx->state == 0 && dtx->flag == 1) {
        if (dtx_send_sw == 1) {
            dtx->send(dtx->send_obj, dtx->eewk, dtx->size);
            dtx->count++;
            dtx->peer->count = dtx->count;
            SyncDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size + 63);
            dtx->dma.data = (unsigned int)dtx->eewk & 0x0fffffff;
            dtx->dma.addr = dtx->iopwk;
            dtx->dma.size = dtx->wklen;
            dtx->dma.mode = 0;
            dtx->dmaid = sceSifSetDma(&dtx->dma, 1);
            dtx->state = 1;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void DTX_Init(void)
{
    int i;
    int end;                        /* the delay loop runs i down to this; a local, so the -1 is set before i */

    if (D_003D84BC == 0) {
        for (;;) {
            if (sceSifBindRpc(&D_003D8D40, D_003D84A4, 0) < 0) {
                func_003260C8(D_00454270);
                for (;;) ;
            }
            if (D_003D8D40.serve != 0) break;
            end = -1;
            for (i = 0xFFFF; i != end; i -= 4) ;
        }
    }
    D_003D84BC++;
}

// cc: ee-gcc2.96 -O2 -G0
int DTX_CallUrpc(int cmd, int *in, int nin, int *out, int nout)
{
    int i;

    Forward33B568_33B658();
    for (i = 0; i < nin; i++) D_007561C0[i] = in[i];
    func_003B3128(D_003D8D40, cmd + 0x400, 0, D_007561C0, nin * 4,
                  D_007562C0, nout * 4, 0, 0);
    for (i = 0; i < nout; i++) out[i] = D_007562C0[i];
    Forward33B5C8_33B670();
    return D_007562C0[0];
}
