/* libcd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
s32 CD_cachefile(s32 arg0) {
    LBA sp18;
    u8* ptr;
    s32 i;
    short* namePtr;

    if (arg0 == D_80032DB0) {
        return 1;
    }

    if (cd_read(1, (D_80039884 - 1)[arg0].unk8.addr, load_buf) != 1) {
        if (D_80032AB0 > 0) {
            printf("CD_cachefile: dir not found\n");
        }
        return -1;
    }
    if (D_80032AB0 > 1) {
        printf("CD_cachefile: searching...\n");
    }
    i = 0;
    ptr = load_buf;
    while (ptr < load_buf + 0x800) {
        if (ptr[0] == 0) {
            break;
        }
        sp18.i = ((LBA*)&ptr[2])->i;
        CdIntToPos(sp18.addr, &file[i].pos);
        ((LBA*)&file[i].size)->i = ((LBA*)&ptr[0xA])->i;
        switch (i) {
        case 0:
            namePtr = file[i].name;
            strcpy(namePtr, ".");
            break;
        case 1:
            namePtr = file[i].name;
            strcpy(namePtr, "..");
            break;
        default:
            memcpy2(file[i].name, &ptr[0x21], ptr[0x20]);
            file[i].name[ptr[0x20]] = '\0';
            break;
        }
        if (D_80032AB0 > 1) {
            printf("\t(%02x:%02x:%02x) %8d %s\n", file[i].pos.minute,
                   file[i].pos.second, file[i].pos.sector, file[i].size,
                   file[i].name);
        }
        ptr += ptr[0];
        if (++i >= CdlMAXFILE) {
            break;
        }
    }
    D_80032DB0 = arg0;
    if (i < CdlMAXFILE) {
        file[i].name[0] = '\0';
    }
    if (D_80032AB0 > 1) {
        printf("CD_cachefile: %d files found\n", i);
    }
    return 1;
}

// cc: cc1-psx-26
int CD_cw(u8 com, u8* param, u_char* result, s32 arg3) {
    int i;

    if (D_80032AB0 > 1) {
        printf("%s...\n", D_80032AC8[com]);
    }
    if ((D_80032CE8[com] != 0) && (param == NULL)) {
        if (D_80032AB0 > 0) {
            printf("%s: no param\n", D_80032AC8[com]);
        }
        return -2;
    }
    CD_sync(CdlSync, NULL);
    if (com == CdlSetloc) {
        for (i = 0; i < 4; i++) {
            CD_pos[i] = param[i];
        }
    }
    Intr.sync = CdlNoIntr;
    if (D_80032BE8[com]) {
        Intr.ready = CdlNoIntr;
    }
    *libcd_CDRegister0 = 0;
    for (i = 0; i < D_80032BE8[com + 0x40]; i++) {
        *libcd_CDRegister2 = param[i];
    }
    CD_com = com;
    *libcd_CDRegister1 = com;
    if (arg3 != 0) {
        return 0;
    }

    set_alarm("CD_cw");

    while (Intr.sync == CdlNoIntr) {
        if (get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            callback();
        }
    }
    if (Intr.sync == CdlComplete && com == CdlSetmode) {
        CD_mode = *param;
    }

    _memcpy(result, &D_80039260, sizeof(Result_t));

    return -(Intr.sync == CdlDiskError);
}

// cc: cc1-psx-26
int CD_datasync(int mode) {
    int ret;

    set_alarm("CD_datasync");
    while (true) {
        if (get_alarm()) {
            ret = -1;
            break;
        }
        if (!(*D_80032DAC & 0x01000000)) {
            ret = 0;
            break;
        }
        if (mode != 0) {
            ret = 1;
            break;
        }
    }
    return ret;
}

// cc: cc1-psx-26
int CD_flush(void) {
    *libcd_CDRegister0 = 1;
    while (*libcd_CDRegister3 & 7) {
        *libcd_CDRegister0 = 1;
        *libcd_CDRegister3 = 7;
        *libcd_CDRegister2 = 7;
    }

    Intr.ready = Intr.c = CdlNoIntr;
    Intr.sync = CdlComplete;
    *libcd_CDRegister0 = 0;
    *libcd_CDRegister3 = 0;
    *D_80032D78 = 0x1325;
}

// cc: cc1-psx-26
int CD_getsector(void* buffer, size_t size) {
    *libcd_CDRegister0 = 0;
    *libcd_CDRegister3 = 0x80;
    *D_80032D9C = 0x20943;
    *D_80032D78 = 0x1323;
    *D_80032DA0 |= 0x8000;
    *D_80032DA4 = buffer;
    *D_80032DA8 = size | 0x10000;
    while (!(*libcd_CDRegister0 & 0x40)) {
    };
    *D_80032DAC = 0x11000000;
    while (*D_80032DAC & 0x01000000) {
    };
    *D_80032D78 = 0x1325;
    return 0;
}

// cc: maspsx
int CD_getsector2(void *destination, int words) {
    volatile u32 readback;
    volatile u8 *index;

    *g_CdRegIndexBase = 0;
    *g_CdRegResponse = 0x80;
    *g_CdRegDelaySize = 0x21020843;
    *g_CdRegRequest = 0x1325;
    *g_CdRegDmaPcr |= 0x8000;
    *g_CdRegDmaMadr = destination;
    *g_CdRegDmaBcr = words | 0x10000;
    index = g_CdRegIndexBase;
    if (!(*index & 0x40)) {
        do {
        } while (!(*index & 0x40));
    }
    *g_CdRegDmaControl = 0x11400100;
    readback = *g_CdRegDmaControl;
    return 0;
}

// cc: cc1-psx-26
int CD_init(void) {
    puts("CD_init:");
    printf("addr=%08x\n", &D_80032D84);
    CD_com = 0;
    CD_mode = 0;
    CD_cbready = NULL;
    CD_cbsync = NULL;
    CD_status1 = 0;
    CD_status = 0;
    ResetCallback();
    InterruptCallback(2, callback);

    *libcd_CDRegister0 = 1;
    while (*libcd_CDRegister3 & 7) {
        *libcd_CDRegister0 = 1;
        *libcd_CDRegister3 = 7;
        *libcd_CDRegister2 = 7;
    }

    Intr.ready = Intr.c = CdlNoIntr;
    Intr.sync = CdlComplete;

    *libcd_CDRegister0 = 0;
    *libcd_CDRegister3 = 0;
    *D_80032D78 = 0x1325;

    CD_cw(CdlNop, NULL, NULL, 0);
    if (CD_status & CdlStatShellOpen) {
        CD_cw(CdlNop, NULL, NULL, 0);
    }

    if (CD_cw(CdlReset, NULL, NULL, 0)) {
        return -1;
    }

    if (CD_cw(CdlDemute, NULL, NULL, 0)) {
        return -1;
    }

    if (CD_sync(CdlSync, NULL) != CdlComplete) {
        return -1;
    }
    return 0;
}

// cc: cc1-psx-26
void CD_initintr(void) {
    CD_cbready = NULL;
    CD_cbsync = NULL;
    CD_status1 = 0;
    CD_status = 0;
    ResetCallback();
    InterruptCallback(2, callback);
}

// cc: cc1-psx-26
int CD_initvol(void) {
    CdlATV vol;

    if (D_80032D7C->main_volx.left == 0 && D_80032D7C->main_volx.right == 0) {
        D_80032D7C->main_vol.left = 0x3FFF;
        D_80032D7C->main_vol.right = 0x3FFF;
    }

    D_80032D7C->cd_vol.left = 0x3FFF;
    D_80032D7C->cd_vol.right = 0x3FFF;
    D_80032D7C->spucnt = 0xC001;
    vol.val0 = vol.val2 = 0x80;
    vol.val1 = vol.val3 = 0;
    *libcd_CDRegister0 = 2;
    *libcd_CDRegister2 = vol.val0;
    *libcd_CDRegister3 = vol.val1;
    *libcd_CDRegister0 = 3;
    *libcd_CDRegister1 = vol.val2;
    *libcd_CDRegister2 = vol.val3;
    *libcd_CDRegister3 = 0x20;

    return 0;
}

// cc: cc1-psx-26
s32 CD_newmedia(void) {
    LBA pathTableLBA;
    u8* pathTablePtr;
    s32 i;

    if (cd_read(1, 0x10, load_buf) != 1) {
        if (D_80032AB0 > 0) {
            printf("CD_newmedia: Read error in cd_read(PVD)\n");
        }
        return 0;
    }
    if (strncmp(&load_buf[1], "CD001", 5) != 0) {
        if (D_80032AB0 > 0) {
            printf("CD_newmedia: Disc format error in cd_read(PVD)\n");
        }
        return 0;
    }

    (&pathTableLBA)->i = ((LBA*)(&load_buf[0x8C]))->i;
    if (cd_read(1, pathTableLBA.addr, load_buf) != 1) {
        if (D_80032AB0 > 0) {
            printf("CD_newmedia: Read error (PT:%08x)\n", pathTableLBA.addr);
        }
        return 0;
    }
    if (D_80032AB0 > 1) {
        printf("CD_newmedia: sarching dir..\n");
    }
    do {
        i = 0;
        pathTablePtr = load_buf;
        while (pathTablePtr < load_buf + 0x800) {
            if (pathTablePtr[0] == 0) {
                break;
            }
            D_80039884[i].unk8.i = ((LBA*)(&pathTablePtr[2]))->i;
            D_80039884[i].unk4 = pathTablePtr[6];
            D_80039884[i].unk0 = i + 1;

            memcpy2(D_80039884[i].unkC, &pathTablePtr[8], pathTablePtr[0]);
            D_80039884[i].unkC[pathTablePtr[0]] = '\0';
            pathTablePtr += 8 + pathTablePtr[0] + pathTablePtr[0] % 2;
            if (D_80032AB0 > 1) {
                printf("\t%08x,%04x,%04x,%s\n", D_80039884[i].unk8.addr,
                       D_80039884[i].unk0, D_80039884[i].unk4,
                       D_80039884[i].unkC);
            }
            if (++i >= CdlMAXDIR) {
                break;
            }
        }
        if (i < CdlMAXDIR) {
            D_80039884[i].unk4 = 0;
        }
    } while (0);

    D_80032DB0 = 0;
    if (D_80032AB0 > 1) {
        printf("CD_newmedia: %d dir entries found\n", i);
    }
    return 1;
}

// cc: gcc-2.5.7
s32 CD_read(void)
{
    u8 mode;
    g_cd_ready_cb = NULL;
    g_cd_sync_cb = NULL;
    while (g_cd_read_state.state-- > 0) {
        if (g_cd_read_state.state < 7) {
            puts(g_str_bios_init_cd_read_retry);
            BIOS_Printf(g_str_bios_init_d_pos_02x_02x, g_cd_read_state.state, g_cd_read_retry_cnt[0], g_cd_read_retry_cnt[1], g_cd_read_retry_cnt[2]);
            cd_sync_disc();
            if (CD_cw(9, NULL, NULL, 0) != 0) {
                continue;
            }
            if (CD_cw(2, g_cd_read_retry_cnt, NULL, 0) != 0) {
                continue;
            }
        }
        cd_reset_hw();
        if ((mode = g_cd_read_state.mode) != g_cd_read_mode_val) {
            if (CD_cw(0x0E, &mode, NULL, 0) != 0) {
                continue;
            }
        }
        g_cd_ready_cb = cb_read;
        g_cd_read_state.cursor = g_cd_read_state.count;
        CD_cw(6, NULL, NULL, 1);
        g_cd_read_state.remaining = g_cd_read_state.buffer;
        g_cd_read_state.time = VSync(-1) + 0x1E0;
        return g_cd_read_state.remaining;
    }
    return g_cd_read_state.remaining = -1;
}

// cc: gcc-2.5.7
s32 CD_readsync(s32 mode, u8 *result)
{
    cd_set_timeout(g_str_cd_com_sync);
    while (1) {
        if (cd_check_timeout() != 0) {
            return;
        }
        if (CheckCallback() != 0) {
            cd_poll_interrupts();
        }
        cd_publish_response(result, g_cd_ready_result_buf);
        if (VSync(-1) > g_cd_read_state.time + 0x3C) {
            CD_read();
        }
        if (g_cd_read_state.remaining == 0) {
            CD_datasync(0);
        }
        if (mode == 0 && g_cd_read_state.remaining > 0) {
            continue;
        }
        return g_cd_read_state.remaining;
    }
}

// cc: cc1-psx-26
int CD_ready(int mode, u_char* result) {
    int i;
    int c;
    int ready;

    set_alarm("CD_ready");
    while (true) {
        if (get_alarm()) {
            return -1;
        }
        if (CheckCallback()) {
            callback();
        }
        c = Intr.c;
        if (c != 0) {
            Intr.c = 0;
            _memcpy(result, &D_80039270, sizeof(Result_t));
            return c;
        }
        ready = Intr.ready;
        if (ready != 0) {
            Intr.ready = 0;
            _memcpy(result, &D_80039268, sizeof(Result_t));
            return ready;
        }
        if (mode != 0) {
            return 0;
        }
    }
}

// cc: gcc-2.5.7
s32 CD_reset(void)
{
    puts(g_str_bios_init_cd_init);
    BIOS_Printf(g_str_bios_init_addr_08x_n, g_spu_voice_reg_base);
    g_cd_com_flags_tab[0] = 0;
    g_cd_read_mode_val = 0;
    cd_init_callbacks();
    cd_reset_hw();
    CD_cw(1, NULL, NULL, 0);
    if (g_cd_read_sectors & 0x10) {
        CD_cw(1, NULL, NULL, 0);
    }
    cd_sync_disc();
    if (CD_cw(0x0A, NULL, NULL, 0) != 0) {
        return -1;
    }
    if (CD_cw(0x0C, NULL, NULL, 0) != 0) {
        return -1;
    }
    return -(CD_sync(0, NULL) != 2);
}

// cc: cc1-psx-26
s32 CD_searchdir(s32 arg0, char* arg1) {
    s32 i;

    for (i = 0; i < CdlMAXDIR; i++) {
        if (D_80039884[i].unk4 == 0) {
            return -1;
        }
        if (D_80039884[i].unk4 != arg0) {
            continue;
        }
        if (strcmp(arg1, D_80039884[i].unkC) == 0) {
            return i + 1;
        }
    }
    return -1;
}

// cc: cc1-psx-26
void CD_set_test_parmnum(int parmNum) { D_80032CE8[25] = parmNum; }

// cc: cc1-psx-26
int CD_sync(int mode, u_char* result) {
    int i;
    int sync;

    set_alarm("CD_sync");

    while (true) {
        if (get_alarm()) {
            return -1;
        }

        if (CheckCallback()) {
            callback();
        }

        sync = Intr.sync;
        if (sync == CdlComplete || sync == CdlDiskError) {
            Intr.sync = CdlComplete;
            _memcpy(result, &D_80039260, sizeof(Result_t));
            return sync;
        }

        if (mode != 0) {
            return 0;
        }
    }
}

// cc: cc1-psx-26
int CD_vol(CdlATV* vol) {
    *libcd_CDRegister0 = 2;
    *libcd_CDRegister2 = vol->val0;
    *libcd_CDRegister3 = vol->val1;
    *libcd_CDRegister0 = 3;
    *libcd_CDRegister1 = vol->val2;
    *libcd_CDRegister2 = vol->val3;
    *libcd_CDRegister3 = 0x20;
    return 0;
}

// cc: maspsx
int CdControlF_Impl(int command, void *parameters) {
    int retries;
    void *parameter;
    int one;
    int command_word;
    int command_byte;
    CdlCB saved_callback;
    u32 *command_flags;
    int status;
    int exhausted;
    u32 *flag_table;

    saved_callback = g_CdSyncCallback;
    retries = command;
    parameter = parameters;
    command_word = retries;
    retries = 3;
    one = 1;
    command_byte = command_word & 0xFF;
    flag_table = g_CdCommandHasParam;
    command_flags = &flag_table[command_byte];
    status = 0;
    exhausted = -1;

    do {
        g_CdSyncCallback = 0;
        if (command_byte != one && (*(u8 *)&g_CdStatus & 0x10) != 0) {
            CD_cw(1, 0, 0, 0);
        }
        if (parameter != 0 && command_flags[0] != 0 &&
            CD_cw(2, parameter, 0, 0) != 0) {
            continue;
        }
        g_CdSyncCallback = saved_callback;
        if (CD_cw(command_word & 0xFF, parameter, 0, 1) == 0) {
            goto done;
        }
    } while (--retries != exhausted);

    g_CdSyncCallback = saved_callback;
    status = -1;
done:
    return status + 1;
}

// cc: maspsx
int CdControl_Impl(int cmd, void *param, u8 *extra) {
    register int tries;
    register void *param_reg;
    register u8 *extra_reg;
    register int cmd_reg;
    register int cmd_byte;
    register CdlCB saved asm("$21");
    register u32 *slot;
    register int ret asm("$23");
    register int minus_one;
    register int one asm("$8");
    register u32 *table;

    param_reg = param;
    extra_reg = extra;
    tries = cmd;
    cmd_reg = tries;
    tries = 3;
    cmd_byte = cmd_reg & 0xFF;
    table = g_CdCommandHasParam;

    saved = g_CdSyncCallback;
    slot = &table[cmd_byte];
    ret = 0;

    minus_one = -1;

    do {
        g_CdSyncCallback = 0;
        one = 1;
        if (cmd_byte != one && (*(u8 *)&g_CdStatus & 0x10) != 0) {
            register int command = 1;
            register void *payload;
            register u8 *result;

            payload = 0;
            result = 0;
            CD_cw(command, payload, result, 0);
        }
        if (param_reg != 0 && slot[0] != 0) {
            if (CD_cw(2, param_reg, extra_reg, 0) != 0) {
                continue;
            }
        }
        g_CdSyncCallback = saved;
        if (CD_cw(cmd_reg & 0xFF, param_reg, extra_reg, 0) != 0) {
            continue;
        }
        return ret + 1;

    } while (--tries != minus_one);
    g_CdSyncCallback = saved;
    ret = -1;
    asm volatile("" : "=r"(ret) : "0"(ret));
    return ret + 1;
}

// cc: maspsx
int CdGetSector2(void *address, int size) {
    return CD_getsector2(address, size) == 0;
}

// cc: PsyQ 4.0
void CdReadBreak(void) {
    if (cd_read_state.tslmode & 1) {
        CdDataSync(0);
    }
    cd_read_state.cnt = 0;
    CdSyncCallback(cd_read_state.cbsync);
    CdReadyCallback(cd_read_state.cbready);
    if (cd_read_state.tslmode & 1) {
        CdDataCallback(cd_read_state.cbdata);
    }
    CdControlF(CdlPause, 0);
}

// cc: PsyQ 4.0
s32 CdReadMode(s32 mode) {
    s32 old = cd_read_state.tslmode;
    cd_read_state.tslmode = mode;
    return old;
}

// cc: cc1-psx-26
CdlFILE* CdSearchFile(CdlFILE* fp, char* name) {
    char buf[32];
    int var_a0;
    int i;
    char* namePtr;
    char* bufPtr;

    if (D_80032DB4 != CD_nopen) {
        if (CD_newmedia() == 0) {
            return NULL;
        }
        D_80032DB4 = CD_nopen;
    }
    var_a0 = 1;
    if (name[0] != '\\') {
        return NULL;
    }
    buf[0] = 0;
    namePtr = name;
    for (i = 0; i < CdlMAXLEVEL; i++) {
        bufPtr = &buf;
        while (*namePtr != '\\') {
            if (*namePtr == 0) {
                goto out;
            }
            *bufPtr++ = *namePtr++;
        }
        if (*namePtr == 0) {
            goto out;
        }
        namePtr++;
        *bufPtr = 0;
        var_a0 = CD_searchdir(var_a0, buf);
        if (var_a0 == -1) {
            buf[0] = 0;
            break;
        }
    }
out:
    if (i >= CdlMAXLEVEL) {
        if (D_80032AB0 > 0) {
            printf("%s: path level (%d) error\n", name, i);
        }
        return NULL;
    }
    if (buf[0] == 0) {
        if (D_80032AB0 > 0) {
            printf("%s: dir was not found\n", name);
        }
        return NULL;
    }
    *bufPtr = 0;
    if (CD_cachefile(var_a0) == 0) {
        if (D_80032AB0 > 0) {
            printf("CdSearchFile: disc error\n");
        }
        return NULL;
    }
    if (D_80032AB0 > 1) {
        printf("CdSearchFile: searching %s...\n", buf);
    }
    for (i = 0; i < CdlMAXFILE; i++) {
        if (file[i].name[0] == 0) {
            break;
        }
        if (_cmp(file[i].name, buf)) {
            if (D_80032AB0 > 1) {
                printf("%s:  found\n", buf);
            }
            *fp = file[i];
            return &file[i];
        }
    }
    if (D_80032AB0 > 0) {
        printf("%s: not found\n", buf);
    }
    return NULL;
}

// cc: maspsx
static inline int ENCODE_BCD(int value) {
    return ((value / 10) << 4) + (value % 10);
}

// cc: cc1-psx-26
void StCdInterrupt(void) {
    volatile s16 subroutine_arg8[4];
    CdlLOC loc;
    u_char result[8];
    u32* var_a1;
    s32 var_t0;
    u32* var_a0;
    u32 var_v1_2;
    u32 var_v1_3;
    u8* var_v1;

    if (D_800730D4 == 1) {
        return;
    }
    if ((D_8003C764 != 0) && (*D_80032E88 & 0x01000000)) {
        D_8003C908 = true;
        if (D_800987A8 != 0) {
            D_800978FC++;
        }
        D_80032EB0 = 1;
        return;
    }
    if (CdReady(1, result) == CdlDiskError) {
        return;
    }
    subroutine_arg8[1] = result[0];
    subroutine_arg8[2] = result[1];
    if (subroutine_arg8[1] & 4) {
        D_80032EB0 = 3;
        return;
    }
    D_8003B68C = (u16*)&D_800987C8[D_80097954];
    if (D_8003B68C[0] != 0) {
        if (D_800987A8 != 0) {
            D_800978FC++;
        }
        D_80032EB0 = 4;
        return;
    }
    *libcd_CDRegister0 = 0;
    *libcd_CDRegister3 = 0;
    *libcd_CDRegister0 = 0;
    *libcd_CDRegister3 = 0x80;
    *D_80032E78 = 0x20943;
    *D_80032E7C = 0x1323;
    if (D_8003C768 == 0) {
        var_v1 = (u8*)&subroutine_arg8[4];
        do {
            *var_v1++ = *libcd_CDRegister2;
        } while (var_v1 < &subroutine_arg8[6]);
        for (var_v1_2 = 0; var_v1_2 < 8; var_v1_2++) {
            *libcd_CDRegister2;
        }
    }
    var_t0 = 0x11000000;
    if (D_800987A8 != 0) {
        mem2mem(D_8003B68C, (D_800978FC << 0xB) + D_800987A8, 8, 0);
    } else {
        dma_execute(3, D_8003B68C, 0, 8, var_t0, 0, 0);
    }
    while (*D_80032E98 & 0x01000000) {
    }
    ((StHEADER*)D_8003B68C)->loc = loc;
    *D_80032E78 = 0x20843;
    *D_80032E7C = 0x1325;
    if ((D_800987C0 == 1) && (D_8006BAF4 != 0)) {
        if (D_8006BAF4 != D_8003B68C[4]) {
            D_8003B68C[0] = 0;
            if (D_800987A8 != 0) {
                D_800978FC++;
            }
            return;
        }
        D_800987C0 = 0;
    }
    if ((D_8003B68C[0] != 0x160) ||
        (((D_8003B68C[1] >> 0xA) & 0x1F) != D_80072BCC)) {
        if (D_800987A8 != 0) {
            D_800978FC = 0;
        } else {
            D_8003B68C[0];
        }
        D_80032EB0 = 5;
        D_8003B68C[0] = 0;
        return;
    }
    if ((D_8003C75C != D_8003B68C[2]) ||
        ((D_8003C0FC != 0) && (D_8003C0FC != D_8003B68C[4]))) {
        D_8003C0FC = 0;
        D_8003C75C = 0;
        init_ring_status(D_80097958, D_80097954 - D_80097958);
        D_80097954 = D_80097958;
        D_8003B68C[0] = 0;
        if (D_800987A8 != 0) {
            D_800978FC++;
        }
        D_80032EB0 = 6;
        return;
    }
    if (D_8003B68C[2] == 0) {
        D_8003C75C = 0;
        D_8003C0FC = D_8003B68C[4];
        if ((D_800987B8 != 0) && (D_8003C0FC >= D_800987B8)) {
            D_8003C0FC = 0;
            D_8003C75C = 0;
            init_ring_status(D_80097958, D_80097954 - D_80097958);
            D_80097954 = D_80097958;
            D_8003B68C[0] = 0;
            D_800987C0 = 1;
            if (D_8003C8C0 != NULL) {
                D_8003C8C0();
            }
            if (D_800987A8 != 0) {
                D_800978FC++;
            }
            D_80032EB0 = 7;
            return;
        }
        if ((u32)(D_80098894 - D_80097954 - 1) < D_8003B68C[3]) {
            if (D_800987B8 == 0) {
                D_8003B68C[0] = 1;
                D_800987C0 = 1;
                if (D_8003C8C0 != NULL) {
                    D_8003C8C0();
                }
                if (D_800987A8 != 0) {
                    D_800978FC++;
                }
                D_80032EB0 = 8;
                return;
            }
            if ((s16)D_800987C8->id != 0) {
                D_8003B68C[0] = 0;
                if (D_800987A8 != 0) {
                    D_800978FC++;
                }
                D_80032EB0 = 9;
                return;
            }
            D_8003B68C[0] = 1;
            var_a1 = D_800987C8;
            var_a0 = D_8003B68C;
            D_80097954 = 0;
            for (var_v1_3 = 0; var_v1_3 < 8; var_v1_3++) {
                *var_a1++ = *var_a0++;
            }
            D_8003B68C = D_800987C8;
        }
        D_80097958 = D_80097954;
    }
    D_80032EB0 = 10;
    D_8003C75C++;
    D_800987C4 = &D_800987C8[D_80098894] + (D_80097954 * 0x3F);

    if (D_8003C764 != 0) {
        var_t0 = 0x11000000;
        *D_80032E78 = 0x20943;
        *D_80032E7C = 0x1323;
    } else {
        *D_80032E78 = 0x21020843;
        var_t0 = 0x11400100;
    }
    if ((D_8003B68C[3] - 1) == D_8003B68C[2]) {
        D_800730D4 = 1;
        if (D_800987A8 != 0) {
            mem2mem(
                D_800987C4, (D_800978FC << 0xB) + D_800987A8 + 0x20, 0x1F8, 1);
            D_800978FC++;
        } else {
            dma_execute(3, D_800987C4, 0, 0x1F8, var_t0, 1, 0);
        }
        D_8003C75C = 0;
        D_8003C0FC = 0;
        D_80072BCC = D_8006BAF0;
    } else {
        if (D_800987A8 != 0) {
            mem2mem(
                D_800987C4, (D_800978FC << 0xB) + D_800987A8 + 0x20, 0x1F8, 0);
            D_800978FC++;
        } else {
            dma_execute(3, D_800987C4, 0, 0x1F8, var_t0, 0, 0);
        }
    }
    *D_80032E7C = 0x1325;
    D_8003B68C[0] = 3;
    D_80097954 += 1;
    if ((D_800987A8 != 0) && (D_800730D4 != 0)) {
        data_ready_callback();
    }
}

// cc: cc1-psx-26
static inline void StCdInterrupt2(u_char intr, u_char* result) {
    StCdInterrupt();
}

// cc: cc1-psx-26
void StClearRing(void) {
    D_80097960 = 0;
    D_80097958 = 0;
    D_80097954 = 0;
    D_800730D4 = 0;
    init_ring_status(0, D_80098894);
    D_8003C908 = 0;
    D_8003C75C = 0;
    D_8003C0FC = 0;
}

// cc: cc1-psx-26
u_long StFreeRing(u_long* base) {
    s32 temp_a1;
    s32 i;
    s16 nSectors;
    StHEADER* temp_v0;

    temp_a1 = (base - (u_long*)&D_800987C8[D_80098894]) / 504;
    temp_v0 = &D_800987C8[temp_a1];
    nSectors = D_800987C8[temp_a1].nSectors;
    if ((s16)temp_v0->id != 4) {
        return 1;
    }
    for (i = 0; i < nSectors; i++) {
        *((s16*)&D_800987C8[i + temp_a1]) = 0;
    }
    D_80097960 = i + temp_a1;
    return 0;
}

// cc: cc1-psx-26
s32 StGetBackloc(CdlLOC* loc) {
    if (D_8003C768) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&fp_2) + 1, loc);
    return D_8003B688;
}

// cc: cc1-psx-26
u_long StGetNext(u_long** addr, u_long** header) {
    volatile StHEADER* ptr = &D_800987C8[D_80097960];
    if (ptr->id == 1) {
        D_80097960 = 0;
        if (D_800987B8 != 0) {
            ptr->id = 0;
        }
        ptr = &D_800987C8[D_80097960];
    }
    if (ptr->id == 2) {
        ptr->id = 4;
        *addr = &D_800987C8[D_80098894] + (D_80097960 * 0x3F);
        *header = ptr;
        return 0;
    } else {
        return 1;
    }
}

// cc: GCC 2.6.3
void StRingStatus(s16* free_sectors, s16* read_sectors) {
    s32 index = g_psyq_cd_stream_ring_sectors;
    StHEADER* record;
    *free_sectors = 0;
    *read_sectors = g_psyq_cd_stream_write_index - g_psyq_cd_stream_read_index;
    if (*read_sectors < 0) {
        for (index--; index >= 0; index--) {
            record = &g_psyq_cd_stream_ring[index];
            if (record->id == StREWIND)
                break;
        }
        index++;
        *read_sectors += index;
    }
    for (index--; index >= 0; index--) {
        record = &g_psyq_cd_stream_ring[index];
        if (record->id == StFREE) {
            (*free_sectors)++;
        }
    }
}

// cc: cc1-psx-26
void StSetMask(u_long mask, u_long start, u_long end) {
    D_800987C0 = mask;
    D_8006BAF4 = start;
    D_800987B8 = end;
}

// cc: cc1-psx-26
void StSetRing(u_long* ring_addr, u_long ring_size) {
    D_800987C8 = (StHEADER*)ring_addr;
    D_80098894 = ring_size;
    StClearRing();
}

// cc: cc1-psx-26
void StSetStream(u_long mode, u_long start_frame, u_long end_frame,
                 void (*func1)(), void (*func2)()) {
    StSetMask(1U, start_frame, end_frame);
    D_800987A8 = 0;
    D_8003C8BC = func1;
    D_8003C764 = mode & 1;
    D_80072BCC = 0;
    D_8006BAF0 = 0;
    D_8003C75C = 0;
    D_8003C0FC = 0;
    D_8003C8C0 = func2;
}

// cc: cc1-psx-26
void StUnSetRing() {
    EnterCriticalSection();
    CdDataCallback(NULL);
    CdReadyCallback(NULL);
    *libcd_CDRegister0 = 0;
    *libcd_CDRegister3 = 0;
    ExitCriticalSection();
}

// cc: cc1-psx-26
int _cmp(const char* str1, const char* str2) {
    return strncmp(str1, str2, 0xC) == 0;
}

// cc: cc1-psx-26
static inline void _memcpy(void* _dst, void* _src, size_t _size) {
    char* pDst = (char*)_dst;
    char* pSrc = (char*)_src;

    if (pDst == NULL) {
        return;
    }

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

// cc: cc1-psx-26
static inline void callback(void) {
    int interrupt;
    unsigned char temp_s1;

    temp_s1 = *libcd_CDRegister0 & 3;

    while (true) {
        interrupt = getintr();
        if (interrupt == 0) {
            break;
        }

        if ((interrupt & 4) && CD_cbready != NULL) {
            CD_cbready(Intr.ready, &D_80039268);
        }
        if ((interrupt & 2) && CD_cbsync != NULL) {
            CD_cbsync(Intr.sync, &D_80039260);
        }
    }
    *libcd_CDRegister0 = temp_s1;
}

// cc: PsyQ 4.0
void cb_data(void) {
    cd_read_state.p += cd_read_state.size;
    cd_read_state.cnt--;
    cd_read_state.pos++;
    if (cd_read_state.cnt != 0) {
        return;
    }
    CdSyncCallback(cd_read_state.cbsync);
    CdReadyCallback(cd_read_state.cbready);
    if (cd_read_state.tslmode & 1) {
        CdDataCallback(cd_read_state.cbdata);
    }
    CdControlF(CdlPause, 0);
    if (CD_ReadCallbackFunc != 0) {
        CD_ReadCallbackFunc(CdlComplete, cd_read_state.result);
    }
}

// cc: cc1-psx-26
void cb_read(u_char arg0, u_char* result) {
    int pos[3];

    if (arg0 == 1) {
        if (D_80032DBC.unk14 > 0) {
            if (D_80032DBC.unk10 == 0x200) {
                CdGetSector(pos, 3);
                if (CdPosToInt(pos) != D_80032DBC.unk20) {
                    puts("CdRead: sector error\n");
                    D_80032DBC.unk14 = -1;
                }
            }
            CdGetSector(D_80032DBC.unk8, D_80032DBC.unk10);
            D_80032DBC.unk8 += D_80032DBC.unk10;
            D_80032DBC.unk14--;
            D_80032DBC.unk20++;
        }
    } else {
        D_80032DBC.unk14 = -1;
    }
    D_80032DBC.unk18 = VSync(-1);
    if (D_80032DBC.unk14 < 0) {
        cd_read_retry(true);
    }
    if (VSync(-1) > D_80032DBC.unk1C + 1200) {
        D_80032DBC.unk14 = -1;
    }
    if (D_80032DBC.unk14 && VSync(-1) <= D_80032DBC.unk1C + 1200) {
        return;
    }
    CdSyncCallback(D_80032DBC.sync);
    CdReadyCallback(D_80032DBC.ready);
    CdControl(CdlPause, NULL, NULL);
    if (CD_ReadCallbackFunc != NULL) {
        CD_ReadCallbackFunc(
            D_80032DBC.unk14 == 0 ? CdlComplete : CdlDiskError, result);
    }
}

// cc: gcc-2.5.7
void cd_callback(void) {
    s32 event;
    s32 pending;
    u8 bank;
    volatile u8 *ready_status;

    bank = *g_cd_reg0 & 3;
    ready_status=g_cd_in_callback;
loop_1:
    pending = getintr();
    event = pending;
    if (pending != 0) {
        pending = event;
        if (event & 4) {
            if (g_cd_ready_cb[0] != NULL) {
                g_cd_ready_cb[0](ready_status[0], g_cd_ready_result_buf);
            }
            pending = event;
        }
        if (((pending & 2) != 0) && (g_cd_sync_cb[0] != NULL)) {
            g_cd_sync_cb[0](g_cd_status[0], g_cd_sync_result_buf);
        }
        goto loop_1;
    }
    *g_cd_reg0 = bank;
}

// cc: gcc-2.5.7
static inline s32 cd_check_timeout(void)
{
    if (VSync(-1) > g_cd_timeout_deadline || g_cd_timeout_ticks++ > 0x1E0000) {
        puts(g_str_bios_com_cd_timeout);
        BIOS_Printf(g_str_bios_com_s_s_sync_s, g_cd_timeout_cmd_name[0], g_cd_com_str_ptrs[g_cd_com_flags_tab[0]], g_cd_intr_str_ptrs[g_cd_status.sync], g_cd_intr_str_ptrs[g_cd_status.ready]);
        CD_initvol();
        return -1;
    }
    return 0;
}

// cc: GCC 2.6.3
static __inline__ void cd_copy_result(u8* destination, const volatile u8* source, u32 size) {
    u8* output = destination;
    const volatile u8* input = source;
    if (!output)
        return;
    while (size--)
        *output++ = *input++;
}

// cc: cc1-psx-26
static inline cd_cw(u8 com, u8* param, u_char* result, s32 arg3) {
    CdlCB old = CD_cbsync;
    int count = 4;

    while (count--) {
        CD_cbsync = NULL;
        if (com != CdlNop && (CdStatus() & CdlStatShellOpen)) {
            CD_cw(CdlNop, NULL, NULL, 0);
        }
        if (param == NULL || D_80032A24[com] == 0 ||
            !CD_cw(CdlSetloc, param, result, 0)) {
            CD_cbsync = old;
            if (!CD_cw(com, param, result, arg3)) {
                return 0;
            }
        }
    }

    CD_cbsync = old;
    return -1;
}

// cc: gcc-2.5.7
static inline void cd_init_callbacks(void)
{
    s32 *ptr = (s32 *)&g_cd_read_state;
    s32 count = 9;
    g_cd_ready_cb = NULL;
    g_cd_sync_cb = NULL;
    g_cd_read_buf_ptr = 0;
    g_cd_read_sectors = 0;
    do {
        *ptr = 0;
        count--;
        ptr++;
    } while (count != -1);
    ResetCallback();
    InterruptCallback(2, &cd_callback);
}

// cc: gcc-2.5.7
static inline void cd_poll_interrupts(void)
{
    s32 event;
    u8 bank = *g_cd_reg0 & 3;
    while ((event = getintr()) != 0) {
        if ((event & 4) && g_cd_ready_cb != NULL) {
            g_cd_ready_cb(g_cd_status.ready, g_cd_ready_result_buf);
        }
        if ((event & 2) && g_cd_sync_cb != NULL) {
            g_cd_sync_cb(g_cd_status.sync, g_cd_sync_result_buf);
        }
    }
    *g_cd_reg0 = bank;
}

// cc: gcc-2.5.7
static inline void cd_publish_response(u8 *dst, u8 *src)
{
    s32 count;
    if (dst != NULL) {
        s32 end;
        count = 7;
        end = -1;
        do {
            u8 val = *src++;
            count--;
            *dst++ = val;
        } while (count != end);
    }
}

// cc: cc1-psx-26
int cd_read(int sectors, int arg1, u_long* buf) {
    CdlLOC p;

    CdIntToPos(arg1, &p);
    CdControl(CdlSetloc, &p, NULL);
    CdRead(sectors, buf, CdlModeSpeed | CdlModeSpeedNormal);
    return CdReadSync(CdlSync, NULL) == 0;
}

// cc: cc1-psx-26
int cd_read_retry(int retry) {
    char mode;
    int mode2;
    CdSyncCallback(NULL);
    CdReadyCallback(NULL);
    if (CdStatus() & CdlStatShellOpen) {
        if ((VSync(-1) % 0x40) == 0) {
            puts("CdRead: Shell open...\n");
        }
        CdControlF(CdlNop, NULL);
        D_80032DBC.unk1C = VSync(-1);
        D_80032DBC.unk14 = -1;
        return D_80032DBC.unk14;
    }
    if (retry) {
        puts("CdRead: retry...\n");
        CdControl(CdlPause, NULL, NULL);
        if (!CdControl(CdlSetloc, CdLastPos(), NULL)) {
            return D_80032DBC.unk14 = -1;
        }
    }
    CdFlush();
    mode2 = D_80032DBC.mode;
    mode = mode2; // FAKE
    if ((char)mode2 != CdMode() || retry) {
        if (!CdControl(CdlSetmode, &mode, NULL)) {
            D_80032DBC.unk14 = -1;
            return D_80032DBC.unk14;
        }
    }
    D_80032DBC.unk20 = CdPosToInt(CdLastPos());
    CdReadyCallback(&cb_read);
    D_80032DBC.unk8 = D_80032DBC.unk4;
    CdControlF(CdlReadN, NULL);
    D_80032DBC.unk14 = D_80032DBC.sectors;
    D_80032DBC.unk18 = VSync(-1);
    return D_80032DBC.unk14;
}

// cc: gcc-2.5.7
static inline void cd_reset_hw(void)
{
    *g_cd_reg0 = 1;
    while (*g_cd_reg3_ptr & 7) {
        *g_cd_reg0 = 1;
        *g_cd_reg3_ptr = 7;
        *g_cd_reg2_ptr = 7;
    }
    g_cd_read_mode_val = 0;
    g_cd_status.ready = (g_cd_status.data = 0);
    g_cd_status.sync = 2;
    *g_cd_reg0 = 0;
    *g_cd_reg3_ptr = 0;
    *g_cd_com_delay_reg = 0x1325;
}

// cc: gcc-2.5.7
static inline void cd_set_timeout(const char *name)
{
    g_cd_timeout_deadline = VSync(-1) + 0x1E0;
    g_cd_timeout_ticks = 0;
    g_cd_timeout_cmd_name[0] = name;
}

// cc: gcc-2.5.7
static inline void cd_sync_disc(void)
{
    CdCallback saved_callback;
    s32 poll_count = 0;

    if (g_cd_sync_disc_state < g_cd_read_retry_max) {
        saved_callback = g_cd_sync_cb;
        g_cd_sync_cb = NULL;
        while (g_cd_read_sectors & 0x10) {
            if ((poll_count++ & 0xFF) == 0) {
                puts(g_str_bios_init_cd_opening_n);
            }
            CD_cw(1, NULL, NULL, 0);
        }
        while (CD_cw(0x16, g_cd_sync_disc_mode, NULL, 0) != 0) {
            CD_cw(1, NULL, NULL, 0);
            puts(g_str_bios_init_cd_closing_n);
        }
        g_cd_sync_cb = saved_callback;
        g_cd_sync_disc_state = g_cd_read_retry_max;
    }
}

// cc: cc1-psx-26
void data_ready_callback(void) {
    StHEADER* ptr = &D_800987C8[D_80097958];
    do {
    } while (0);

    ptr->id = 2;
    fp_2 = ptr->loc;
    D_8003B688 = ptr->frameCount;
    D_80097958 = D_80097954;
    if (D_8003C8BC != NULL) {
        D_8003C8BC();
    }
    D_800730D4 = 0;
}

// cc: maspsx
static inline int data_timed_out(const char **commands, const char **events,
                                 int limit, CdInterruptEvents *state) {
    if (VSync(-1) > g_CdTimeoutDeadlineVsync || g_CdTimeoutPollCount++ > limit) {
        puts(g_CdTimeoutText);
        printf(g_CdTimeoutDetailFormat, g_CdTimeoutFuncName, commands[g_CdLastCom],
               events[state->sync], events[state->ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: cc1-psx-26
static inline void def_cbread(u_char intr, u_char* result) {
    DeliverEvent(HwCdRom, EvSpDR);
}

// cc: cc1-psx-26
static inline void def_cbready(u_char intr, u_char* result) {
    DeliverEvent(HwCdRom, EvSpDR);
}

// cc: cc1-psx-26
static inline void def_cbsync(u_char intr, u_char* result) {
    DeliverEvent(HwCdRom, EvSpCOMP);
}

// cc: maspsx
void dma_execute(int channel, void *address, int blockCount, int blockSize,
                 volatile u32 control, u8 interrupt, int reserved) {
    int i = 0;
    register CdDmaInterruptRegister *interruptRegister asm("$3");
    u32 bits;
    u32 blockControl;
    register int shift asm("$6");
    volatile u32 readback;
    int priorityBit;
    volatile u32 *dma;

    while (*(volatile u32 *)(0x1F801088 + (channel << 4)) & 0x01000000) {
        if (i == 0x10000) {
            printf(g_CdDmaStatusErrorFormat,
                   *(volatile u32 *)(0x1F801088 + (channel << 4)));
            break;
        }
        i++;
    }

    bits = 1;
    if (interrupt == bits) {
        interruptRegister = g_CdDmaInterruptRegPtr;
        bits = interruptRegister->fields.enableControl | (bits << channel);
    } else {
        interruptRegister = g_CdDmaInterruptRegPtr;
        bits = interruptRegister->fields.enableControl & ~(bits << channel);
    }
    interruptRegister->fields.enableControl = bits;
    if (channel) {
        readback = g_CdDmaInterruptRegPtr->word;
    } else {
        readback = g_CdDmaInterruptRegPtr->word;
    }

    shift = channel << 2;
    asm volatile("" : "=r"(shift) : "0"(shift));
    shift += 3;
    priorityBit = 1 << shift;
    shift = *g_CdDmaControlRegPtr;
    dma = (volatile u32 *)0x1F801080;
    dma += channel << 2;
    blockControl = (blockCount << 16) | blockSize;
    *g_CdDmaControlRegPtr = shift | priorityBit;
    *dma++ = PSX_ADDRESS(address);
    *dma++ = blockControl;

    while (!(*g_CdStIntrIndexRegPtr & 0x40)) {
    }

    if (address) {
        *dma = control;
        readback = *dma;
    } else {
        *dma = control;
        readback = *dma;
    }
}

// cc: cc1-psx-26
static inline int get_alarm(void) {
    if (((Alarm_t*)&Alarm)->unk0 < VSync(-1) ||
        ((Alarm_t*)&Alarm)->unk4++ > 0x3C0000) {
        puts("CD timeout: ");
        printf("%s:(%s) Sync=%s, Ready=%s\n", ((Alarm_t*)&Alarm)->unk8,
               D_80032AC8[CD_com], D_80032B48[Intr.sync],
               D_80032B48[Intr.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: cc1-psx-26
int getintr(void) {
    volatile char nReg;
    volatile Result_t buf;
    int i, j;
    int bHasError;

    *libcd_CDRegister0 = 1;

    nReg = *libcd_CDRegister3 & 0x7;

    if (nReg == 0) {
        return 0;
    }

    bHasError = 0;

    while (nReg != (*libcd_CDRegister3 & 7)) {
        nReg = *libcd_CDRegister3 & 0x7;
    }

    for (i = 0; i < 8; i++) {
        if ((*libcd_CDRegister0 & 0x20) == 0) {
            break;
        }
        buf[i] = *libcd_CDRegister1;
    }
    for (j = i; j < 8; j++) {
        buf[j] = 0;
    }

    *libcd_CDRegister0 = 1;
    *libcd_CDRegister3 = 7;
    *libcd_CDRegister2 = 7;
    if (nReg != 3 || D_80032C68[CD_com]) {
        if (!(CD_status & CdlStatShellOpen) && (buf[0] & CdlStatShellOpen)) {
            CD_nopen++;
        }
        CD_status = buf[0];
        CD_status1 = buf[1];
        bHasError = CD_status;
        bHasError &= (CdlStatError | CdlStatSeekError | CdlStatIdError |
                      CdlStatShellOpen);
    }
    if (nReg == 5) {
        puts("DiskError: ");
        if (D_80032AB0 > 0) {
            printf("com=%s,code=(%02x:%02x)\n", D_80032AC8[CD_com], CD_status,
                   CD_status1);
        }
    }
    switch (nReg) {
    case 3:
        if (bHasError) {
            Intr.sync = CdlDiskError;
            _memcpy(&D_80039260, &buf, sizeof(Result_t));
            return 2;
        }
        if (D_80032B68[CD_com]) {
            Intr.sync = CdlAcknowledge;
            _memcpy(&D_80039260, &buf, sizeof(Result_t));
            return 1;
        }
        Intr.sync = CdlComplete;
        _memcpy(&D_80039260, &buf, sizeof(Result_t));
        return 2;
    case 2:
        Intr.sync = bHasError ? CdlDiskError : CdlComplete;
        _memcpy(&D_80039260, &buf, sizeof(Result_t));
        return 2;
    case 1:
        if (bHasError && i == 1) {
            bHasError = 0;
        }
        Intr.ready = bHasError ? CdlDiskError : CdlDataReady;
        _memcpy(&D_80039268, &buf, sizeof(Result_t));
        *libcd_CDRegister0 = 0;
        *libcd_CDRegister3 = 0;
        return 4;
    case 4:
        Intr.ready = Intr.c = CdlDataEnd;
        _memcpy(&D_80039270, &buf, sizeof(Result_t));
        _memcpy(&D_80039268, &buf, sizeof(Result_t));
        return 4;
    case 5:
        Intr.sync = Intr.ready = CdlDiskError;
        _memcpy(&D_80039260, &buf, sizeof(Result_t));
        _memcpy(&D_80039268, &buf, sizeof(Result_t));
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", nReg);
        return 0;
    }
}

// cc: cc1-psx-26
int init_ring_status(s32 arg0, u32 arg1) {
    s32 i;

    for (i = 0; i < arg1; i++) {
        *((s32*)&D_800987C8[i + arg0]) = 0;
    }
}

// cc: cc1-psx-26
void mem2mem(s32* dst, s32* src, u32 num, u32 arg3) {
    u32 i;
    for (i = 0; i < num; i++) {
        *dst++ = *src++;
    }
}

// cc: cc1-psx-26
static void memcpy2(char* dst, char* src, size_t size) {
    while (size--) {
        *dst++ = *src++;
    }
}

// cc: GCC 2.6.3
void psyq_cd_stream_ready_callback(u8 unused_event, u8* unused_result) {
    StCdInterrupt();
}

// cc: cc1-psx-26
static inline void set_alarm(char* name) {
    // schedule timeout for 960 vblanks from now
    ((Alarm_t*)&Alarm)->unk0 = VSync(-1) + 960;
    ((Alarm_t*)&Alarm)->unk4 = 0;
    ((Alarm_t*)&Alarm)->unk8 = name;
}
