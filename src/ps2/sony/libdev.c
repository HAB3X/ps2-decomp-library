/* libdev: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111 -O2
int sceDevVu1PutCnd(sceDevVu1Cnd *cnd)
{
    Vu1RegData data;
    u_int i;

    if (sceVuCheckBusy()) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        data.qword = cnd->vf[i];
        sceVu0MemWriteQ(VU1_VF_ADDR + i, &data);
    }
    data.qword = 0;
    data.dword[0] = cnd->status;
    sceVu0MemWriteQ(VU1_STATUS_ADDR, &data);
    data.dword[0] = cnd->mac;
    sceVu0MemWriteQ(VU1_MAC_ADDR, &data);
    data.dword[0] = cnd->clipping;
    sceVu0MemWriteQ(VU1_CLIPPING_ADDR, &data);
    data.dword[0] = cnd->r;
    sceVu0MemWriteQ(VU1_R_ADDR, &data);
    data.dword[0] = cnd->i;
    sceVu0MemWriteQ(VU1_I_ADDR, &data);
    data.dword[0] = cnd->q;
    sceVu0MemWriteQ(VU1_Q_ADDR, &data);
    data.dword[0] = cnd->p;
    sceVu0MemWriteQ(VU1_P_ADDR, &data);
    for (i = 0; i < 16; i++) {
        data.dword[0] = cnd->vi[i];
        sceVu0MemWriteQ(VU1_VI_ADDR + i, &data);
    }
    return 1;
}
