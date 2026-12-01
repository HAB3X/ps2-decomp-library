/* htci: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void htci_wait(void)
{
    int count;
    /* matching construct: hand search — GCC deletes this empty loop when the test is `count >= 0` */
    for (count = 0x1FFF; count > -1; count -= 32) {
    }
}

// cc: ee-gcc2.96 -O2 -G0
int htci_is_exec_hn(void) {
    signed char *p = D_003D9FE0;
    int i;
    for (i = 0; i < 13; i++) {
        if (p[0] == 1 && p[2] == 2) return 1;
        p += 0x30;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int htci_is_exec_hn_one(HtCiFile *h)
{
    int result;
    int ret;
    SRD_SetHistory(0x4000);
    result = SRD_SceIoctl(h->fd, 1, &h->end_fg);
    SRD_SetHistory(0x4001);
    ret = 0;
    if (result >= 0) {
        ret = h->end_fg != 1;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
void htci_zero_padding(struct H_zp *hn)
{
    long long tot = ((long long)hn->f1C + hn->f24) << 11;
    if ((unsigned long long)hn->f8 < (unsigned long long)tot) {
        int rest = (int)(tot - hn->f8);
        func_003A52F0(hn->f20 + (hn->f24 << 11) - rest, 0, rest);
    }
}

// cc: ee-gcc2.96 -O2 -G0
long htci_get_fsize_opened(int fd)
{
    long result;
    SRD_SetHistory(0x4700);
    result = SRD_SceLseek(fd, 0, 0);
    SRD_SetHistory(0x4701);
    if (result < 0) {
        return 0;
    }
    SRD_SetHistory(0x4800);
    result = SRD_SceLseek(fd, 0, 2);
    SRD_SetHistory(0x4801);
    if (result < 0) {
        return 0;
    }
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
struct E_htci *htci_alloc(void)
{
    struct E_htci *ret = 0;
    int i;
    for (i = 0; i < 13; i++) {
        if (D_003D9FE0[i].used == 0) ret = &D_003D9FE0[i];
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int htci_getnumtr_lower(void *a0) {
    unsigned long long t = (unsigned long long)((long long)*(int *)((char *)a0 + 0x28) << 11);
    unsigned long long u = *(unsigned long long *)((char *)a0 + 0x8);
    if (u < t) t = u;
    return (int)(t & 0xFFFFFFFFu);
}

// cc: ee-gcc2.96 -O2 -G0
int htci_filesize_lower(void *hn)
{
    return (int)(Forward334310_334B20(hn) & 0xFFFFFFFFLL);
}

// cc: ee-gcc2.96 -O2 -G0
int htci_is_inc_colon(char *o) {
    unsigned int len = strlen(o);
    unsigned int n = len > 0x10 ? 0x10 : len;
    unsigned int i;
    for (i = 0; i < n; i++) {
        if (o[i] == ':') return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int htci_is_bgn_host(char *fname)
{
    char buf[6];

    func_003A52F0(buf, 0, 6);
    *(struct B4_htci *)buf = *(struct B4_htci *)fname;
    buf[5] = 0;
    return func_003A5678(buf, D_004549F8) == 0;
}

// cc: ee-gcc2.96 -O2 -G0
void htci_conv_fname(const char *name, char *out)
{
    char c;
    int len;
    int i;
    out[0] = 0;
    if (htci_is_inc_colon(name) == 0) {
        strcpy(out, htci_prefix);
    }
    if (htci_is_bgn_host(out) == 1) {
        strcat(out, htci_root_dir);
        c = htci_root_dir[strlen(htci_root_dir) - 1];
        if (c != '\\' && c != '/' && c != 0 && name[0] != '\\' && name[0] != '/') {
            strcat(out, "/");
        }
    }
    strcat(out, name);
    len = strlen(out);
    for (i = 0; i < len; i++) {
        if (out[i] == '\\') {
            out[i] = '/';
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
int htci_analysis_flist(char *buf, char *list, int n, int nameLen)
{
    int i;
    int start;
    int count;
    int len;
    char *dst;
    i = 0;
    count = 0;
    start = 0;
    while (list[i] != 0) {
        if (list[i] == '\\') {
            list[i] = '/';
        }
        if (list[i] == '\n' || list[i] == '\r' || list[i] == 0) {
            if (list[i + 1] == '\n' || list[i + 1] == '\r' || list[i + 1] == 0) {
                i++;
            }
            len = i - start;
            if (list[i - 1] == '\n' || list[i - 1] == '\r') {
                list[i - 1] = 0;
            }
            dst = buf + (n * sizeof(HtCiFileLoc) + count * (nameLen + 1));
            memcpy(dst, list + start, len);
            if (dst[len - 1] != 0) {
                dst[len] = 0;
            }
            start = i + 1;
            count++;
            if (count == n) {
                break;
            }
        }
        i++;
    }
    if (htci_dir_table.files == 0) {
        htci_dir_table.files = (int)buf;
        htci_dir_table.nfiles = count;
        htci_dir_table.nent = n;
        htci_dir_table.namelen = nameLen;
    }
    return count;
}

// cc: ee-gcc2.96 -O2 -G0
int htci_load_flist(char *name, void *buf)
{
    char path[0x100];
    int fd;
    long size;
    int r;

    func_003A52F0(path, 0, 0x100);
    func_00334D68(name, path);
    PushGlobalD8478History_331C78(0x6000);
    fd = SRD_SceOpen(path, 1);
    PushGlobalD8478History_331C78(0x6001);
    if (fd < 0)
        return 0;
    PushGlobalD8478History_331C78(0x6100);
    size = func_00331DB8(fd, 0, 2);
    PushGlobalD8478History_331C78(0x6101);
    if (size < 0)
        return 0;
    PushGlobalD8478History_331C78(0x6200);
    r = func_00331DB8(fd, 0, 0);
    PushGlobalD8478History_331C78(0x6201);
    if (r < 0)
        return 0;
    if (size > 0x1000)
        size = 0x1000;
    PushGlobalD8478History_331C78(0x6300);
    r = func_00331FA8(fd, buf, size);
    PushGlobalD8478History_331C78(0x6301);
    if (r < 0) {
        PushGlobalD8478History_331C78(0x6500);
        SRD_SceClose(fd);
        PushGlobalD8478History_331C78(0x6501);
        return 0;
    }
    PushGlobalD8478History_331C78(0x6400);
    SRD_SceClose(fd);
    PushGlobalD8478History_331C78(0x6401);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
void htci_get_finf(char *name, int *out) {
    out[0] = 0;
    out[1] = 0;
    if (D_003DA380[0] != 0) func_003350F0(out, name, D_003DA380[0], D_003DA380[1]);
}
