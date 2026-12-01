/* shims: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq.
int CdRemove(void) { return 0; }

// cc: psyq.
void FUN_8006bac4(void) {}

// cc: psyq.
void SysDeqIntRP(int p, void *q) {}

// cc: psyq.
void SysEnqIntRP(int p, void *q) {}

// cc: psyq.
static void call_psx(void *fn) {
    void (*f)(void) = (void (*)(void))fn;
    if ((u32)fn >= 0x80000000u && (u32)fn < 0x80200000u) f = (void (*)(void))port_resolve_call((u32)fn, "event handler");
    f();
}

// cc: psyq.
static void cd_after_read(u8 *buf, int n) {
    u8 *lo = (u8 *)port_ram,
       *hi = lo + (PORT_OVL_END - 0x80000000u);
    u8 *olo = (u8 *)port_x000_image;
    if ((buf >= lo && buf < hi) && (cd_last_id >= 0 && cd_last_id < 20 || buf >= olo)) {
        if (buf + n > hi) n = hi - buf;
        /* the language's overlay over its MAIN0 twin, which may be longer than the read */
        if (port_lang && buf >= olo) {
            int c = port_lang_overlay_loaded(buf, n, cd_last_id);
            if (c > n) n = c;
        }
        port_relocate_overlay(buf, n);
    }
}

// cc: psyq.
static void cd_check_loc(const u8 *param, int lba) {
    unsigned off = (unsigned)(param - FILE_LINKS);
    int in_table = off < 1119 * 8 && (off & 7) == 0;
    if (port_trace_cd) port_printf("[port] cd: Setloc %02x:%02x:%02x -> lba %d (%s %u)\n", param[0], param[1], param[2], lba,
                                   in_table ? "FILE_LINKS id" : "param at", in_table ? off / 8 : (unsigned)(unsigned long)param);
    if (lba >= 0 && lba < cd_sector_count) return;
    if (cd_bad_locs++ > 20) return;
    port_printf("[port] CD Setloc %02x:%02x:%02x = lba %d is outside the image (%d sectors): ", param[0], param[1], param[2], lba, cd_sector_count);
    if (in_table) port_printf("FILE_LINKS[%u] (a load record with that file id is garbage: KUSEG/page-0 reads?)\n", off / 8);
    else port_printf("the parameter is at %p, not in FILE_LINKS (a corrupt CdlLOC)\n", param);
}

// cc: psyq.
static const char *cd_cue_fallback(const char *dir, const char *cuename, const char *want) {
    static char found[512];
    char stem[512], only[512] = "";
    int nimg = 0, hit = 0;
    snprintf(stem, sizeof stem, "%s", cuename);
    if (strlen(stem) > 4) strcpy(stem + strlen(stem) - 4, ".bin");
    DIR *d = opendir(dir);
    if (!d) return 0;
    struct dirent *e;
    while ((e = readdir(d))) {
        const char *n = e->d_name;
        if (cd_ieq(n, want)) {
            snprintf(found, sizeof found, "%s", n);
            hit = 2;
            break;
        }
        if (cd_ieq(n, stem) && hit < 1) {
            snprintf(found, sizeof found, "%s", n);
            hit = 1;
        }
        if (cd_iends(n, ".bin") || cd_iends(n, ".img") || cd_iends(n, ".iso")) {
            nimg++;
            snprintf(only, sizeof only, "%s", n);
        }
    }
    closedir(d);
    if (hit) return found;
    if (nimg == 1) {
        snprintf(found, sizeof found, "%s", only);
        return found;
    }
    return 0;
}

// cc: psyq.
static int cd_data_read_sector(int lba, u8 *d, int bytes) {
    CdRange *r = cd_range_of(lba);
    if (!r) return -2;                                     /* outside every range */
    long long sec = lba - r->lba;
    if (r->stored == 2352) {
        long long off = sec * 2352 + (bytes == 2048 ? 24 : 12);
        if (off + bytes > (long long)r->bytes) return -2;
        FILE *f = cd_range_file(r);
        if (!f) return -1;
        int got = port_pread(f, d, bytes, off);
        if (got < 0 || (got < bytes && ferror(f))) return -1;
        clearerr(f);
        /* shrunk file: zero padding */
        if (got < bytes) memset(d + (got > 0 ? got : 0), 0, bytes - (got > 0 ? got : 0));
        return 0;
    }
    /* stored as 2048-byte user data: the whole last sector exists on the disc as data + zero padding */
    long long off = sec * 2048;
    int avail = off >= (long long)r->bytes ? 0
                : (int)((long long)r->bytes - off > 2048 ? 2048 : (long long)r->bytes - off);
    u8 *user = bytes == 2048 ? d : d + 12;
    if (bytes != 2048) memset(d, 0, bytes);
    /* the file on disk may be shorter than the manifest says (a patched file that shrank, e.g. a WFM with fewer
       glyphs): the disc would still deliver whole sectors, so a short read is zero padding, not a failure */
    if (avail) {
        FILE *f = cd_range_file(r);
        if (!f) return -1;
        int got = port_pread(f, user, avail, off);
        if (got < 0) {
            if (ferror(f)) return -1;
            got = 0;
        }
        if (got < avail && ferror(f)) return -1;
        clearerr(f);
        avail = got;
    }
    if (avail < 2048) memset(user + avail, 0, 2048 - avail);
    return 0;
}

// cc: psyq.
static int cd_dir_find(int lba, int size, const char *name, int *elba, int *esize, int *isdir) {
    int n = (int)strlen(name);
    for (int s = 0; s < (size + 2047) / 2048; s++) {
        u8 sec[2048];
        if (port_cd_read_sectors(lba + s, 1, sec, 2048)) return 0;
        int p = 0;
        while (p < 2048 && sec[p]) {
            int len = sec[p],
                nl = sec[p + 32];
            const u8 *nm = sec + p + 33;
            int k = nl;
            if (k >= 2 && nm[k - 2] == ';') k -= 2;
            if (k == n && !memcmp(nm, name, n)) {
                *elba = sec[p + 2] | sec[p + 3] << 8 | sec[p + 4] << 16 | sec[p + 5] << 24;
                *esize = sec[p + 10] | sec[p + 11] << 8 | sec[p + 12] << 16 | sec[p + 13] << 24;
                *isdir = sec[p + 25] & 2;
                return 1;
            }
            p += len;
        }
    }
    return 0;
}

// cc: psyq.
static int cd_iends(const char *a, const char *e) {
    size_t n = strlen(a),
           m = strlen(e);
    return n >= m && cd_ieq(a + n - m, e);
}

// cc: psyq.
static int cd_ieq(const char *a, const char *b) {
    while (*a && *b && (*a | 32) == (*b | 32)) a++, b++;
    return !*a && !*b;
}

// cc: psyq.
static FILE *cd_range_file(CdRange *r) {
    if (r->fp) return r->fp;
    CdRange *old = cd_open_ranges[cd_open_next];
    if (old && old->fp) {
        fclose(old->fp);
        old->fp = 0;
    }
    r->fp = fopen(port_data_fullpath(r->path), "rb");
    if (!r->fp) {
        port_printf("[port] data: cannot open %s (os error %d)\n", port_data_fullpath(r->path), port_last_error());
        return 0;
    }
    cd_open_ranges[cd_open_next] = r;
    cd_open_next = (cd_open_next + 1) % 8;
    cd_data_open_count++;
    return r->fp;
}

// cc: psyq.
static CdRange *cd_range_of(int lba) {
    int lo = 0,
        hi = cd_nranges - 1;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (lba < cd_ranges[m].lba) hi = m - 1;
        else if (lba >= cd_ranges[m].lba + cd_ranges[m].sectors) lo = m + 1;
        else return &cd_ranges[m];
    }
    return 0;
}

// cc: psyq.
static int cd_read_sectors_base(int lba, int count, void *dst, int bytes) {
    u8 *d = dst;
    if (cd_data) {
        int holes = 0;
        for (int i = 0; i < count; i++, d += bytes) {
            int rc = cd_data_read_sector(lba + i, d, bytes);
            if (port_trace_cd)
                port_printf("[port] cd: lba %d (%d/%d) %d bytes from data/%s -> %s\n", lba + i, i + 1, count, bytes,
                            cd_range_of(lba + i) ? cd_range_of(lba + i)->path : "(no file)",
                            rc == 0 ? "ok" : rc == -2 ? "zeros" : "FAILED");
            if (rc == -1) {
                port_printf("[port] CD read failed: lba %d, %d bytes from %s/%s (os error %d)\n", lba + i, bytes,
                            cd_data_dir, cd_range_of(lba + i)->path, port_last_error());
                return -1;
            }
            if (rc == -2) {
                memset(d, 0, bytes);
                holes++;
            }
        }
        if (holes)
            port_printf("[port] data: %d of %d sectors from lba %d are outside every file of the manifest (%d "
                        "sectors): read as zeros\n", holes, count, lba, cd_sector_count);
        return 0;
    }
    if (cd_chd) {
        for (int i = 0; i < count; i++, d += bytes) {
            u8 raw[2352];
            int rc = port_chd_read_raw(lba + i, raw);
            if (port_trace_cd)
                port_printf("[port] cd: lba %d (%d/%d) %d bytes from chd -> %s\n", lba + i, i + 1, count, bytes,
                            rc ? "FAILED" : "ok");
            if (rc) {
                port_printf("[port] CD read failed: lba %d of %s (%d sectors)%s\n", lba + i, cd_image_path,
                            cd_sector_count, rc == -2 ? ": beyond the end of the image" : ": chd decode error");
                return -1;
            }
            memcpy(d, raw + (bytes == 2048 ? 24 : 12), bytes);
        }
        return 0;
    }
    if (!cd_fp) {
        port_printf("[port] CD read of lba %d: no disc image open\n", lba);
        return -1;
    }
    /* Sectors come from a read-ahead of 32 (75 KB of the image in one read): a read is a request to the SD card's
       service on a 3DS, milliseconds each, and the game asks sector by sector: an overlay is 170 of them (its menu
       took a second to open and to close), a movie 10 a frame (most of the 160 ms a frame took there).  What the
       read-ahead cannot give (the image's end, an error) falls to the loop below, which reports it. */
    if (!port_trace_cd) {
        static u8 ra[32 * 2352];
        static int ra_lba = -1, ra_n;
        static FILE *ra_fp;
        const int ss = cd_raw ? 2352 : 2048,
                  skip = cd_raw ? (bytes == 2048 ? 24 : 12) : 0;
        int i = 0;
        if (ra_fp != cd_fp) {
            ra_fp = cd_fp;
            ra_lba = -1;
            ra_n = 0;
        }
        while (i < count && bytes <= ss - skip) {
            int l = lba + i;
            if (ra_lba < 0 || l < ra_lba || l >= ra_lba + ra_n) {
                int got = port_pread(cd_fp, ra, 32 * ss, (long long)l * ss);
                ra_lba = l;
                ra_n = got > 0 ? got / ss : 0;
                if (!ra_n) {
                    ra_lba = -1;
                    break;
                }
            }
            memcpy(d + (size_t)i * bytes, ra + (size_t)(l - ra_lba) * ss + skip, bytes);
            i++;
        }
        if (i == count) return 0;
        lba += i;
        count -= i;
        d += (size_t)i * bytes;
    }
    for (int i = 0; i < count; i++) {
        long long off = cd_raw ? (long long)(lba + i) * 2352 + (bytes == 2048 ? 24 : 12) : (long long)(lba + i) * 2048;
        int got = port_pread(cd_fp, d, bytes, off);
        if (port_trace_cd)
            port_printf("[port] cd: lba %d (%d/%d) %d bytes at offset %lld -> %d%s\n", lba + i, i + 1, count, bytes,
                        off, got, got == bytes ? "" : " FAILED");
        if (got != bytes) {
            port_printf("[port] CD read failed: lba %d, %d bytes at offset %lld of %s (%lld bytes = %d sectors of "
                        "%d), got %d (os error %d)%s\n", lba + i, bytes, off, cd_image_path, cd_image_size,
                        cd_sector_count, cd_raw ? 2352 : 2048, got, port_last_error(),
                        lba + i >= cd_sector_count ? ": beyond the end of the image" : "");
            return -1;
        }
        d += bytes;
    }
    return 0;
}

// cc: psyq.
static void cd_readn(void) {
    int n = 0,
        bytes = (cd_mode & 0x20) ? 2340 : 2048;
    void (*cb)(unsigned char);
    cd_gs_first = 0;
    cd_gs_bytes = 0;
    if (port_verbose || port_trace_cd) port_printf("[port] CdlReadN lba %d (frame %d)\n", cd_pos, port_frame);
    while ((cb = (void (*)(unsigned char))cd_ready_cb) != 0 && n < 0x10000) {
        if (port_cd_read_sectors(cd_pos, 1, cd_sector_buf, bytes)) {
            port_printf("[port] CdlReadN failed at lba %d (frame %d)\n", cd_pos, port_frame);
            cb(5 /* CdlDiskError */);
            break;
        }
        cd_pos++;
        n++;
        cb(1 /* CdlDataReady */);
    }
    cd_reads++;
    cd_sectors += n;
    if (cd_gs_first) cd_after_read(cd_gs_first, cd_gs_bytes);
}

// cc: psyq.
static const char *cd_resolve_cue(const char *path) {
    int n = 0; while (path[n]) n++;
    if (n < 4 || (path[n - 4] != '.') || ((path[n - 3] | 32) != 'c') || ((path[n - 2] | 32) != 'u') ||
        ((path[n - 1] | 32) != 'e')) return path;
    int fd = port_open(path);
    if (fd < 0) return path;
    static char cue[8192];
    int len = port_read(fd, cue, sizeof cue - 1);
    port_close(fd);
    if (len < 0) len = 0;
    cue[len] = 0;
    /* first FILE "..." line (the data track is track 1) */
    for (int i = 0; i + 5 < len; i++) {
        if ((i == 0 || cue[i - 1] == '\n' || cue[i - 1] == ' ' || cue[i - 1] == '\t') &&
            (cue[i] | 32) == 'f' && (cue[i + 1] | 32) == 'i' && (cue[i + 2] | 32) == 'l' && (cue[i + 3] | 32) == 'e' &&
            (cue[i + 4] == ' ' || cue[i + 4] == '\t')) {
            int j = i + 5; while (cue[j] == ' ' || cue[j] == '\t') j++;
            char name[512]; int k = 0;
            if (cue[j] == '"') { j++; while (cue[j] && cue[j] != '"' && k < 511) name[k++] = cue[j++]; }
            else while (cue[j] && cue[j] != ' ' && cue[j] != '\t' && cue[j] != '\r' && cue[j] != '\n' && k < 511) name[k++] = cue[j++];
            name[k] = 0;
            if (!k) break;
            int dir = n; while (dir > 0 && path[dir - 1] != '/' && path[dir - 1] != '\\') dir--;    /* directory of the cue */
            int o = 0;
            int absolute = name[0] == '/' || name[0] == '\\' || (name[0] && name[1] == ':');   /* C:\... on Windows */
            if (!absolute) for (int q = 0; q < dir && o < 1000; q++) cd_bin_path[o++] = path[q];
            for (int q = 0; name[q] && o < 1020; q++) cd_bin_path[o++] = name[q];
            cd_bin_path[o] = 0;
            port_printf("[port] cue sheet %s -> %s\n", path, cd_bin_path);
            return cd_bin_path;
        }
    }
    port_printf("[port] %s: no FILE line found in the cue sheet\n", path);
    return path;
}

// cc: psyq.
static void dump_ram(void) {
    extern int port_create(const char *); extern int port_write(int, const void *, int); extern void port_close(int);
    int fd = port_create(dump_ram_path);
    if (fd < 0) { port_printf("[port] cannot write %s\n", dump_ram_path); return; }
    for (u32 a = 0; a < 0x200000; a += 0x10000) port_write(fd, (const void *)(0x80000000u + a), 0x10000);
    port_write(fd, (const void *)0x1F800000u, 0x400);
    port_close(fd);
}

// cc: psyq.
static u32 hexval(const char **p) {
    u32 v = 0; const char *h = *p;
    if (h[0] == '0' && (h[1] | 32) == 'x') h += 2;
    for (; (*h >= '0' && *h <= '9') || ((*h | 32) >= 'a' && (*h | 32) <= 'f'); h++)
        v = v * 16 + (*h <= '9' ? *h - '0' : (*h | 32) - 'a' + 10);
    *p = h; return v;
}

// cc: psyq.
static u32 isqrt(u32 v) { u32 r = 0, b = 1u << 30; while (b > v) b >>= 2;
    while (b) { if (v >= r + b) { v -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; } return r; }

// cc: psyq.
static void load_matrix(int base, MATRIX *m) {
    port_gte_ctc2(base, PK(m->m[0][0], m->m[0][1])); port_gte_ctc2(base + 1, PK(m->m[0][2], m->m[1][0]));
    port_gte_ctc2(base + 2, PK(m->m[1][1], m->m[1][2])); port_gte_ctc2(base + 3, PK(m->m[2][0], m->m[2][1]));
    port_gte_ctc2(base + 4, (u16)m->m[2][2]);
}

// cc: psyq.
static int loc_to_lba(const u8 *p) { return (bcd(p[0]) * 60 + bcd(p[1])) * 75 + bcd(p[2]) - 150; }

// cc: psyq.
static void menu_open(void) {
    extern void openMenuScreen(short), gameMainTask(void);
    u32 task = 0;
    for (int i = 0; i < 3; i++) {                   /* the task table: the entry running gameMainTask */
        u8 *t = (u8 *)(0x801FD800u + i * 0x70);
        u32 entry = *(u32 *)(t + 0xC);
        if (entry == (u32)gameMainTask || port_lookup(entry) == (void *)gameMainTask) { task = (u32)t; break; }
    }
    if (!task) { port_printf("[port] --menu: gameMainTask is not running\n"); return; }
    u16 *w = (u16 *)(task + 0x48);
    if (w[0] != 1 || w[1] != 1 || w[2] == 3) { port_printf("[port] --menu: task state %d/%d/%d is not gameplay, skipped\n", w[0], w[1], w[2]); return; }
    u32 saved = *(u32 *)0x1F8001D4u;                /* TASK_C: openMenuScreen works on the current task */
    *(u32 *)0x1F8001D4u = task;
    openMenuScreen((short)menu_id);
    *(u32 *)0x1F8001D4u = saved;
    port_printf("[port] frame %d: menu screen %d opened\n", port_frame, menu_id);
}

// cc: psyq.
static u32 poke_addr(const char **p, int *ok) {
    const char *s = *p,
               *e = s;
    int named = 0;
    while ((*e >= '0' && *e <= '9') || ((*e | 32) >= 'a' && (*e | 32) <= 'z') || *e == '_') {
        if (((*e | 32) >= 'g' && (*e | 32) <= 'z' && !(e == s + 1 && *s == '0' && (*e | 32) == 'x')) || *e == '_')
            named = 1;
        e++;
    }
    *ok = 1;
    if (!named) return hexval(p);
    u32 a = port_addr_of_name(s, (int)(e - s));
    if (!a) {
        port_printf("[port] --poke: unknown name %.*s (ignored)\n", (int)(e - s), s);
        *ok = 0;
    }
    if (*e == '+') {
        e++;
        a += hexval(&e);
    }
    *p = e;
    return a;
}

// cc: psyq.
unsigned int port_addr_of_name(const char *n, int len) {
    static const struct {
        const char *name;
        u32 addr;
    } names[] = {
        {"GAME", PORT_A_GAME}, {"GVARS", PORT_A_GVARS}, {"PLAYER", PORT_A_PLAYER}, {"SCRIPT_FLAGS", PORT_A_SCRIPT_FLAGS},
        {"IS_DEBUG_MODE_ENABLED", PORT_A_IS_DEBUG_MODE_ENABLED}};
    for (unsigned i = 0; i < sizeof names / sizeof names[0]; i++)
        if ((int)strlen(names[i].name) == len && !memcmp(names[i].name, n, len)) return names[i].addr;
    return 0;
}

// cc: psyq.
void port_cd_close(void) {
    if (cd_fp) {
        fclose(cd_fp);
        cd_fp = 0;
    }
    if (cd_chd) {
        port_chd_close();
        cd_chd = 0;
    }
    if (cd_data) {
        for (int i = 0; i < cd_nranges; i++) {
            if (cd_ranges[i].fp) fclose(cd_ranges[i].fp);
            free(cd_ranges[i].path);
        }
        free(cd_ranges);
        cd_ranges = 0;
        cd_nranges = 0;
        cd_data = 0;
        memset(cd_open_ranges, 0, sizeof cd_open_ranges);
        cd_open_next = 0;
    }
    cd_sector_count = 0;
}

// cc: psyq.
int port_cd_fd_get(void) { return cd_fd; }

// cc: psyq.
void port_cd_fd_set(int fd) { cd_fd = fd; }

// cc: psyq.
int port_cd_open(const char *path) {
    path = cd_resolve_cue(path);
    cd_fd = port_open(path);
    if (cd_fd < 0) return -1;
    cd_image_path = path;
    long long n = cd_image_size = port_filesize(cd_fd);
    u8 head[16] = { 0 }, pvd[8] = { 0 };
    port_pread(cd_fd, head, 16, 0);
    static const u8 sync[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };
    int has_sync = 1;
    for (int i = 0; i < 12; i++) if (head[i] != sync[i]) has_sync = 0;
    int has_pvd = port_pread(cd_fd, pvd, 8, 16 * 2048) == 8 && pvd[1] == 'C' && pvd[2] == 'D' && pvd[3] == '0' && pvd[4] == '0' && pvd[5] == '1';
    /* sizes stay below 2^32 (a CD is at most ~800 MB); the freestanding runtime has no 64-bit division helper */
    unsigned size32 = n > 0xFFFFFFFFll ? 0xFFFFFFFFu : (unsigned)n;
    unsigned rest = size32 % 2352;
    cd_raw = has_sync ? 1 : has_pvd ? 0 : rest == 0;
    cd_sector_count = (int)(size32 / (cd_raw ? 2352 : 2048));
    port_printf("[port] disc image %s: %lld bytes, %s sectors (%d), %s\n", path, n, cd_raw ? "raw 2352" : "cooked 2048",
                cd_sector_count, has_sync ? "sync pattern found" : has_pvd ? "ISO9660 PVD at 16*2048" : cd_raw ? "no sync pattern: size is a multiple of 2352" : "no sync pattern, no PVD: assumed cooked");
    if (cd_raw && rest) port_printf("[port] warning: %u trailing bytes beyond the last raw sector (several tracks in one file?)\n", rest);
    /* self-check: sector 16 is the primary volume descriptor */
    u8 sec[2048];
    if (port_cd_read_sectors(16, 1, sec, 2048) || sec[0] != 1 || sec[1] != 'C' || sec[2] != 'D' || sec[3] != '0' || sec[4] != '0' || sec[5] != '1')
        port_printf("[port] warning: sector 16 of %s is not an ISO9660 primary volume descriptor (%02x %02x %02x %02x %02x %02x): "
                    "wrong sector size or not a data track image\n", path, sec[0], sec[1], sec[2], sec[3], sec[4], sec[5]);
    else if (port_verbose || port_trace_cd) port_printf("[port] disc self-check: PVD ok, volume \"%.32s\"\n", sec + 40);
    return 0;
}

// cc: psyq.
int port_cd_open_data(const char *dir) {
    snprintf(cd_data_dir, sizeof cd_data_dir, "%s", dir);
    FILE *f = fopen(port_data_fullpath("manifest.txt"), "rb");
    if (!f) return -1;
    static char line[1200];
    if (!fgets(line, sizeof line, f) || strncmp(line, "tombi-data ", 11)) {
        port_printf("[port] data: %s is not a tombi-data manifest\n", port_data_fullpath("manifest.txt"));
        fclose(f);
        return -1;
    }
    int cap = 0;
    char sha[48] = "", boot_sha[48] = "", serial[32] = "", boot[64] = "";
    cd_nranges = 0;
    while (fgets(line, sizeof line, f)) {
        if (!strncmp(line, "sectors ", 8)) cd_sector_count = atoi(line + 8);
        else if (!strncmp(line, "main0_sha1 ", 11)) { sscanf(line + 11, "%47s", sha); }
        else if (!strncmp(line, "boot_sha1 ", 10)) { sscanf(line + 10, "%47s", boot_sha); }
        else if (!strncmp(line, "serial ", 7)) { sscanf(line + 7, "%31s", serial); }
        else if (!strncmp(line, "boot ", 5)) { sscanf(line + 5, "%63s", boot); }
        else if (!strncmp(line, "file ", 5)) {
            int lba, n, stored;
            unsigned bytes;
            char path[1024];
            if (sscanf(line + 5, "%d %d %d %u %1023[^\r\n]", &lba, &n, &stored, &bytes, path) != 5) continue;
            if (stored != 2048 && stored != 2352) {
                port_printf("[port] data: manifest: unsupported sector size %d for %s\n", stored, path);
                continue;
            }
            if (cd_nranges == cap) {
                cap = cap ? cap * 2 : 256;
                cd_ranges = realloc(cd_ranges, cap * sizeof *cd_ranges);
            }
            CdRange *r = &cd_ranges[cd_nranges++];
            r->lba = lba;
            r->sectors = n;
            r->stored = stored;
            r->bytes = bytes;
            r->fp = 0;
            r->path = malloc(strlen(path) + 1);
            strcpy(r->path, path);
        }
    }
    fclose(f);
    /* sorted by LBA (the manifest is written sorted; make sure, bsearch depends on it) */
    for (int i = 1; i < cd_nranges; i++) for (int j = i; j > 0 && cd_ranges[j].lba < cd_ranges[j - 1].lba; j--) {
        CdRange t = cd_ranges[j];
        cd_ranges[j] = cd_ranges[j - 1];
        cd_ranges[j - 1] = t;
    }
    if (!cd_nranges) {
        port_printf("[port] data: %s lists no file\n", port_data_fullpath("manifest.txt"));
        return -1;
    }
    cd_data = 1;
    cd_raw = 1;
    cd_image_path = cd_data_dir;
    if (!cd_sector_count) cd_sector_count = cd_ranges[cd_nranges - 1].lba + cd_ranges[cd_nranges - 1].sectors;
    cd_image_size = (long long)cd_sector_count * 2352;
    /* the game version of the folder: the boot executable's sha1 (tools/extract_data.py; an older manifest has
       MAIN0's only).  This binary is one version's (its data image and every address come from that version's
       executable): a folder of another known version is refused, an unknown one is only warned about, as before */
    if (!boot_sha[0]) snprintf(boot_sha, sizeof boot_sha, "%s", sha);
    {
        static const struct {
            const char *sha1, *serial, *name;
        } known[] = {
            {"bec8dc5f4116f5e497f2337eef8c523ff6dee8fc", "SCES-01331", "Tombi! (PAL)"},
            {"81cbc79f0230aeb4252e058039f47ac95a777f5a", "SCUS-94236", "Tomba! (USA)"},
            {"07d577698ad31ec1a69b9d7b80a7c3f90b650888", "SLPS-01144", "Ore! Tomba (Japan)"}};
        for (int i = 0; i < (int)(sizeof known / sizeof known[0]); i++)
            if (!strcmp(boot_sha, known[i].sha1) && strcmp(known[i].sha1, PORT_BOOT_SHA1))
                port_fatal("%s holds the disc %s %s, but this build of the port runs %s only (its executable %s): use "
                           "the port's %s build, or extract a %s disc (tools/extract_data.py)", cd_data_dir,
                           known[i].serial, known[i].name, PORT_VERSION_SERIAL, PORT_BOOT_FILE, known[i].serial,
                           PORT_VERSION_SERIAL);
    }
    port_printf("[port] data: %s (%d files, from manifest; %d sectors, %s sha1 %.8s%s%s)\n", cd_data_dir, cd_nranges,
                cd_sector_count, PORT_VERSION_PAL ? "MAIN0" : boot[0] ? boot : "boot", boot_sha, serial[0] ? ", " : "",
                serial);
    if (strcmp(boot_sha, PORT_BOOT_SHA1))
        port_printf("[port] warning: NOT the release this build runs (%s, %s sha1 %.8s)\n", PORT_VERSION_SERIAL,
                    PORT_BOOT_FILE, PORT_BOOT_SHA1);
    /* self-check: the game executable must be there (the port's own image was built from it) */
    {
        FILE *m = fopen(port_data_fullpath(PORT_BOOT_FILE), "rb");
        if (!m) port_printf("[port] warning: %s has no %s\n", cd_data_dir, PORT_BOOT_FILE);
        else fclose(m);
    }
    return 0;
}

// cc: psyq.
unsigned char *port_cd_read_named(const char *path, unsigned *size) {
    *size = 0;
    {
        unsigned char *t = port_tpatch_named(path, size);
        if (t) return t;
    }
    if (cd_data) {
        FILE *f = fopen(port_data_fullpath(path), "rb");
        if (!f) return 0;
        fseeko(f, 0, SEEK_END);
        long long n = ftello(f);
        fseeko(f, 0, SEEK_SET);
        if (n <= 0 || n > 0x4000000) {
            fclose(f);
            return 0;
        }
        unsigned char *d = malloc((size_t)n + 4);
        if (!d || (long long)fread(d, 1, (size_t)n, f) != n) {
            free(d);
            fclose(f);
            return 0;
        }
        fclose(f);
        *size = (unsigned)n;
        return d;
    }
    if (!cd_fp && !cd_chd) return 0;
    u8 pvd[2048];
    if (port_cd_read_sectors(16, 1, pvd, 2048)) return 0;
    int lba = pvd[158] | pvd[159] << 8 | pvd[160] << 16 | pvd[161] << 24,
        sz = pvd[166] | pvd[167] << 8 | pvd[168] << 16 | pvd[169] << 24,
        isdir = 1;
    char comp[64];
    while (*path) {
        const char *e = strchr(path, '/');
        int n = e ? (int)(e - path) : (int)strlen(path);
        if (n <= 0 || n >= (int)sizeof comp || !isdir) return 0;
        memcpy(comp, path, n);
        comp[n] = 0;
        if (!cd_dir_find(lba, sz, comp, &lba, &sz, &isdir)) return 0;
        path += n;
        if (*path == '/') path++;
    }
    if (isdir || sz <= 0 || sz > 0x4000000) return 0;
    int sectors = (sz + 2047) / 2048;
    unsigned char *d = malloc((size_t)sectors * 2048 + 4);
    if (!d || port_cd_read_sectors(lba, sectors, d, 2048)) {
        free(d);
        return 0;
    }
    *size = (unsigned)sz;
    return d;
}

// cc: psyq.
int port_cd_read_sectors(int lba, int count, void *dst, int bytes) {
    u8 *d = dst;
    if (cd_fd < 0) { port_printf("[port] CD read of lba %d: no disc image open\n", lba); return -1; }
    for (int i = 0; i < count; i++) {
        long long off = cd_raw ? (long long)(lba + i) * 2352 + (bytes == 2048 ? 24 : 12) : (long long)(lba + i) * 2048;
        int got = port_pread(cd_fd, d, bytes, off);
        if (port_trace_cd) port_printf("[port] cd: lba %d (%d/%d) %d bytes at offset %lld -> %d%s\n", lba + i, i + 1, count, bytes, off, got,
                                       got == bytes ? "" : " FAILED");
        if (got != bytes) {
            port_printf("[port] CD read failed: lba %d, %d bytes at offset %lld of %s (%lld bytes = %d sectors of %d), got %d (os error %d)%s\n",
                        lba + i, bytes, off, cd_image_path, cd_image_size, cd_sector_count, cd_raw ? 2352 : 2048, got, port_last_error(),
                        lba + i >= cd_sector_count ? ": beyond the end of the image" : "");
            return -1;
        }
        d += bytes;
    }
    return 0;
}

// cc: psyq.
int port_cd_stats(int *sectors) { *sectors = cd_sectors; return cd_reads; }

// cc: psyq.
signed char *port_civ_title(int event_id, unsigned char **src, signed char *p) {
    extern unsigned char D_80080410[];
    extern int port_lang;
    unsigned char *base = *(unsigned char **)((unsigned char *)port_scratch + 0x39C);
    int idx = D_80080410[event_id],
        n = 0,
        k,
        n_lines = 0,
        line_end[8],
        gaps[64],
        j;
    const char *word_list = 0;
    int li = port_lang >= 0 && port_lang < 9 ? port_lang : 0,
        civ;
    if (!base || idx != 0xFF) return p;               /* a real title: the engine's own list */
    civ = port_civ_title_civ;
    /* port-only titles (--cut-content / --civ-test): 0x4C -> text 90, 0x53 -> text 126 (both unreferenced on the disc),
       the others translated from the Japanese per-area lists (tools/port_event_titles.py, notes/secrets.md) */
    if (event_id == 0x4C) {
        idx = 90;
        word_list = civ_title90[li];
    } else if (event_id == 0x53) {
        idx = 126;
        word_list = li == 0 ? "3 5/5 3" : li == 5 ? "5/7" : 0;
    } else {
        for (k = 0; k < PORT_ET_N; k++) if (port_et_events[k] == event_id && port_et_tab[li][k].w) break;
        if (k < PORT_ET_N) {
            *src = (unsigned char *)port_et_tab[li][k].w;
            word_list = port_et_tab[li][k].lay;
            idx = -1;
        } else if (!civ) return p;                      /* outside the rebuilt towns: the engine as it was */
        else idx = 1;
    }
    if (idx >= 0) {
        unsigned char *off = base + *(unsigned short *)(base + 8);
        *src = off + *(unsigned short *)(off + idx * 2);
    }
    while (n < 64 && ((unsigned short *)*src)[n] != 0xFFFF) n++;
    if (!n) return 0;
    for (k = 0; k < n; k++) gaps[k] = 0;
    if (word_list) {                                  /* the language's words, if their letters add up to the text */
        int word, total = 0, word_len[64], n_words = 0, breaks[64];
        for (const char *c = word_list; *c; ) {
            word = 0;
            while (*c >= '0' && *c <= '9') word = word * 10 + *c++ - '0';
            breaks[n_words] = *c == '/';
            word_len[n_words++] = word;
            total += word;
            if (*c) c++;
        }
        if (total == n) {
            for (j = 0, k = 0; j < n_words; j++) {
                if (j && !breaks[j - 1]) gaps[k] = 1;
                if (j && breaks[j - 1]) line_end[n_lines++] = k;
                k += word_len[j];
            }
        }
    }
    if (!n_lines && n > 11) line_end[n_lines++] = (n + 1) / 2;        /* no word list: two halves */
    line_end[n_lines] = n;
    {
        int start = 0, r = 0, o = 0;
        for (int li = 0; li <= n_lines; li++) {
            int end = line_end[li],
                width = 0;
            for (k = start; k < end; k++) width += 2 + (k > start ? gaps[k] : 0);
            int col = -(width / 2),
                row = -2 * (n_lines - li) + (n_lines ? 0 : 0);
            for (k = start; k < end; k++, r++) {
                if (k > start) col += gaps[k];
                int f = r < 6 ? 0x80 | r : 2 + r * 4 / n;
                if ((f & 0xF) > 5) f = 5;
                civ_title_recs[o++] = 0;
                civ_title_recs[o++] = col;
                civ_title_recs[o++] = row;
                civ_title_recs[o++] = f;
                col += 2;
            }
            start = end;
        }
        civ_title_recs[o] = -1;
    }
    port_printf("[port] civ: event 0x%02X title from text %d (%d letters, %d lines)\n", event_id, idx, n, n_lines + 1);
    return civ_title_recs;
}

// cc: psyq.
static const char *port_data_fullpath(const char *rel) {
    static char buf[2048];
    snprintf(buf, sizeof buf, "%s/%s", cd_data_dir, rel);
    return buf;
}

// cc: psyq.
void port_dump_ram_add(const char *s) {
    int f = 0;
    while (*s >= '0' && *s <= '9') f = f * 10 + *s++ - '0';
    if (*s++ != ':') return;
    dump_ram_frame = f; dump_ram_path = s;
}

// cc: psyq.
static int port_last_error(void) { return errno; }

// cc: psyq.
void port_menu_add(const char *s) {
    int f = 0;
    while (*s >= '0' && *s <= '9') f = f * 10 + *s++ - '0';
    if (*s++ != ':') return;
    menu_frame = f; menu_id = 0;
    while (*s >= '0' && *s <= '9') menu_id = menu_id * 10 + *s++ - '0';
}

// cc: psyq.
void port_movie_add(const char *s) {
    int f = 0;
    while (*s >= '0' && *s <= '9') f = f * 10 + *s++ - '0';
    if (*s++ != ':') return;
    movie_frame = f;
    movie_id = 0;
    while (*s >= '0' && *s <= '9') movie_id = movie_id * 10 + *s++ - '0';
}

// cc: psyq.
void port_pacing_report(void) {
    if (port_realtime && vb_total_n > 1) {
        unsigned long long t = port_time_us() - vb_total_t0;
        if (t)
            port_printf("[port] paced: %llu vblanks in %llu.%03llu s = %llu.%02llu vblank/s overall\n", vb_total_n,
                        t / 1000000ull, t / 1000 % 1000, vb_total_n * 1000000ull / t,
                        vb_total_n * 100000000ull / t % 100);
        if (port_show_fps >= 2) vb_hist_print("at exit");
    }
}

// cc: psyq.
int port_play_time_tick(void)
{
    static int n;
    if (port_hz != 60 || !PORT_VERSION_PAL) return 1;      /* (an NTSC version counts 1/60 s natively) */
    if (++n < 6) return 1;
    n = 0;
    return 0;
}

// cc: psyq.
void port_poke_add(const char *s) { port_poke_add_every(s, 0); }

// cc: psyq.
void port_poke_add_every(const char *s, int every) {
    if (n_pokes == 32) return;
    int f = 0;
    while (*s >= '0' && *s <= '9') f = f * 10 + *s++ - '0';
    if (*s++ != ':') return;
    pokes[n_pokes].frame = every ? -(f > 0 ? f : 1) : f;
    pokes[n_pokes].addr = hexval(&s);
    if (*s++ != ':') return;
    pokes[n_pokes].value = hexval(&s);
    pokes[n_pokes].size = *s == ':' ? s[1] - '0' : 1;
    pokes[n_pokes].count = 1;
    if (*s == ':') { s += 2; if (*s == 'x') { int c = 0; s++; while (*s >= '0' && *s <= '9') c = c * 10 + *s++ - '0'; if (c > 0) pokes[n_pokes].count = c; } }
    n_pokes++;
}

// cc: psyq.
void port_poke_reset(void) { n_pokes = 0; dump_ram_path = 0; menu_frame = 0; }

// cc: psyq.
static int port_pread(FILE *f, void *buf, int n, long long off) {
    if (fseeko(f, off, SEEK_SET)) return -1;
    return (int)fread(buf, 1, n, f);
}

// cc: psyq.
void port_quit(int code) {
    extern void port_low_report(void); extern int port_realtime;
    if (port_realtime && vb_total_n > 1) {
        unsigned long long t = port_time_us() - vb_total_t0;
        if (t) port_printf("[port] paced: %llu vblanks in %llu.%03llu s = %llu.%02llu vblank/s overall\n", vb_total_n, t / 1000000ull, t / 1000 % 1000,
                           vb_total_n * 1000000ull / t, vb_total_n * 100000000ull / t % 100);
        if (port_show_fps >= 2) vb_hist_print("at exit");
    }
    port_low_report();
    port_exit(code);
}

// cc: psyq.
void port_realtime_reset(void) { vblank_epoch_us = 0; vblank_n = 0; { extern void port_sound_realtime_reset(void); port_sound_realtime_reset(); } }

// cc: psyq.
int port_st_frame_dims(const void *bs, int *w, int *h, int *bytes) {
    /* the end placeholder: no picture */
    if (bs == (const void *)fake_st_frame) {
        *w = *h = 0;
        *bytes = sizeof fake_st_frame;
        return 1;
    }
    if (!st_last.addr || bs != (const void *)st_last.addr) return 0;
    *w = st_last.w;
    *h = st_last.h;
    *bytes = st_last.bytes;
    return 1;
}

// cc: psyq.
void port_st_stop(void) {
    if (st_active)
        port_printf("[port] st: stream stopped at frame %d: %d frames handed out in %d vblanks (%d sectors read, ring "
                    "full on %d vblanks, mode %02x, %d/s)\n", port_frame, st_handed, port_frame - st_start_vblank,
                    st_lba - st_start_lba, st_full, cd_mode, (cd_mode & 0x80) ? 150 : 75);
    if (st_active) {
        extern unsigned long long port_mdec_us[2];
        extern unsigned port_mdec_n[2];
        const unsigned nf = port_mdec_n[0] ? port_mdec_n[0] : 1;
        port_printf("[port] st: decoding: %u frames, ms each: %llu.%llu the codes (DecDCTvlc), %llu.%llu the pictures "
                    "(%u words)\n", port_mdec_n[0], port_mdec_us[0] / nf / 1000, port_mdec_us[0] / nf / 100 % 10,
                    port_mdec_us[1] / nf / 1000, port_mdec_us[1] / nf / 100 % 10, port_mdec_n[1] / nf);
        port_mdec_us[0] = port_mdec_us[1] = 0;
        port_mdec_n[0] = port_mdec_n[1] = 0;
    }
    st_active = 0;
    port_sound_xa_end();
}

// cc: psyq.
void port_st_vblank(void) {
    if (!st_active || !st_ring || st_ended) return;
#ifdef __3DS__
    {   /* by the clock, not by the vblank: the decoder takes more than a vblank's time there, and a movie fed per
           vblank would play in slow motion (6.7 s of logo in 16); late frames are dropped, as the drive drops them */
        static unsigned long long last;
        unsigned long long now = port_time_us(),
                           dt = last && now - last < 200000 ? now - last : 1000000ull / (unsigned)port_hz;
        last = now;
        st_budget += (int)(((cd_mode & 0x80) ? 150 : 75) * dt * (unsigned)port_hz / 1000000ull);
    }
#else
    st_budget += (cd_mode & 0x80) ? 150 : 75;         /* sectors per second: 75 at single speed, 150 at double */
#endif
    /* a full ring's worth at most: the drive would have dropped the rest */
    int cap = port_hz * st_ring_n;
    if (st_budget > cap) st_budget = cap;
    while (st_budget >= port_hz && !st_ended) {
        if (!st_deliver()) {
            st_full++;
            break;
        }
        st_budget -= port_hz;
    }
}

// cc: psyq.
void port_test_item_add(const char *s) {
    int f = 0;
    while (*s >= '0' && *s <= '9') f = f * 10 + *s++ - '0';
    if (*s++ != ':') return;
    item_frame = f;
    item_id = 0;
    item_b = 0;
    while (*s >= '0' && *s <= '9') item_id = item_id * 10 + *s++ - '0';
    if (*s++ == ':') while (*s >= '0' && *s <= '9') item_b = item_b * 10 + *s++ - '0';
}

// cc: psyq.
void port_test_message_add(const char *s) {
    int f = 0;
    while (*s >= '0' && *s <= '9') f = f * 10 + *s++ - '0';
    if (*s++ != ':') return;
    msg_frame = f;
    msg_k = 0;
    msg_l = 0;
    while (*s >= '0' && *s <= '9') msg_k = msg_k * 10 + *s++ - '0';
    if (*s++ == ':') while (*s >= '0' && *s <= '9') msg_l = msg_l * 10 + *s++ - '0';
}

// cc: psyq.
void port_title_add(const char *s) {
    int f = 0;
    while (*s >= '0' && *s <= '9') f = f * 10 + *s++ - '0';
    if (*s++ != ':') return;
    title_frame = f;
    title_id = (int)strtol(s, (char **)&s, 0);
    title_start = !strcmp(s, ":start") ? 1 : !strcmp(s, ":done") ? 2 : 0;
}

// cc: psyq.
int port_title_layout(int completed, const signed char *p, const unsigned char *src, short *out) {
    extern unsigned short D_800804E0[];
    extern struct {
        unsigned short x, y;
    } D_800804EC[];
    extern int port_title_k;
    extern unsigned short port_title_e0[16];
    extern struct {
        unsigned short x, y;
    } port_title_ec[16];
    unsigned short tg[PORT_TT_MAX], bg[PORT_TT_MAX];
    short gap[PORT_TT_MAX], tx[PORT_TT_MAX], ty[PORT_TT_MAX], bx[PORT_TT_MAX], by[PORT_TT_MAX];
    int nt = 0, nb = 0, k;
    const unsigned short *w = (const unsigned short *)src;
    int ff = 0;
    if ((nt = tt_tail(w, tg, gap)) > 0) ff = 1, tt_place(nt, gap, tx, ty, TT_MAXCOL);
    else if (p) {
        for (k = 0; p[4 * k] != -1 && k < PORT_TT_MAX; k++) {
            if (p[4 * k + 2] >= 40) continue;          /* a hidden record (title shorter than its list): no letter */
            tg[nt] = w[k] & 0xFFF;
            tx[nt] = p[4 * k + 1] * 10;
            ty[nt] = p[4 * k + 2] * 14;
            nt++;
        }
    } else {
        nt = tt_words(w, PORT_TT_MAX);
        for (k = 0; k < nt; k++) {
            tg[k] = w[k] & 0xFFF;
            gap[k] = 0;
        }
        tt_place(nt, gap, tx, ty, TT_MAXCOL);
    }
    if (completed == 1) {
        unsigned char *base = *(unsigned char **)((unsigned char *)port_scratch + 0x39C);
        const unsigned short *d0 = 0;
        if (base) {
            unsigned char *off = base + *(unsigned short *)(base + 8);
            d0 = (const unsigned short *)(off + *(unsigned short *)off);
        }
        if (d0 && (nb = tt_tail(d0, bg, gap)) > 0) {
            for (k = 1; k < nb; k++) gap[k] &= 0xFF;   /* one line: a break is a space */
            tt_place(nb, gap, bx, by, TT_MAXCOL);
        } else {
            int K = port_title_k ? port_title_k : 6;
            for (k = 0; k < K && nb < PORT_TT_MAX; k++) {
                unsigned short gid = port_title_k ? port_title_e0[k] : D_800804E0[k];
                short x = (short)(port_title_k ? port_title_ec[k].x : D_800804EC[k].x),
                      y = (short)(port_title_k ? port_title_ec[k].y : D_800804EC[k].y);
                if (y == 400) continue;                /* a letter the banner does not show (shorter text) */
                bg[nb] = gid;
                bx[nb] = x;
                by[nb] = 0;
                nb++;
            }
            if (nb) {                                  /* centred on x 0 */
                int lo = bx[0],
                    hi = bx[0];
                for (k = 1; k < nb; k++) {
                    if (bx[k] < lo) lo = bx[k];
                    if (bx[k] > hi) hi = bx[k];
                }
                int sh = (lo + hi) / 2;
                for (k = 0; k < nb; k++) bx[k] -= sh;
            }
        }
    }
    int n = nt > nb ? nt : nb;
    if (n > PORT_TT_MAX) n = PORT_TT_MAX;
    for (k = 0; k < n; k++) {
        short *o = out + k * PORT_TT_N;
        o[TT_HAS] = k < nt;
        o[TT_G] = k < nt ? tg[k] : 0;
        o[TT_X] = k < nt ? tx[k] : 0;
        o[TT_Y] = k < nt ? ty[k] : 0;
        o[TT_BG] = k < nb ? bg[k] : nb ? bg[0] : tg[0];
        o[TT_BX] = k < nb ? bx[k] : 0;
        o[TT_BY] = k < nb ? by[k] : 0;
        o[TT_FLAG] = k < nb ? 0x80 | (k & 0x7F) : 2;  /* bit 7: becomes a banner letter (l8Type01MoveStep step 6) */
    }
    if (port_verbose)
        port_printf("[port] event title: %d letters%s, banner %d letters%s, %d tiles\n", nt, ff ? " (free-form)" : "",
                    nb, completed == 1 ? "" : " (not completed)", n);
    return n;
}

// cc: psyq.
void port_title_tick(void) {
    if (!title_due) return;
    title_due = 0;
    if (title_start == 2) {
        extern void FUN_8005aa74(int, int, int, int);
        /* as setEventComplete does: the title, then the "completed" banner */
        FUN_8005aa74(title_id, 1, 1, 0);
        port_printf("[port] frame %d: event title 0x%02X spawned completed\n", port_frame, title_id);
    } else if (title_start) {
        extern unsigned char SCRIPT_FLAGS[];
        extern unsigned char setEventStarted(int, int, int);
        SCRIPT_FLAGS[title_id] = 0;
        setEventStarted(title_id, 0, 0);
        port_printf("[port] frame %d: event 0x%02X started (setEventStarted)\n", port_frame, title_id);
    } else {
        extern void FUN_8005aa74(int, int, int, int);
        FUN_8005aa74(title_id, 0, 120, 0);
        port_printf("[port] frame %d: event title 0x%02X spawned\n", port_frame, title_id);
    }
}

// cc: psyq.
void port_vblank(void) {
    { extern void port_state_vblank(void); port_state_vblank(); }
    if (port_stall_frame && port_frame + 1 == port_stall_frame) port_sleep_us((unsigned long long)port_stall_ms * 1000);
    if (port_realtime) {
        /* absolute schedule from one epoch (no relative sleeps: their rounding would accumulate into a faster or
           slower game).  Late by more than one period (a slow frame, the viewer pipe blocked): the schedule is
           re-anchored to now, so at most one vblank runs without waiting and the game drops to real time instead of
           running a burst of fast frames to catch up. */
        unsigned long long now = port_time_us(), period = 1000000ull / (unsigned)port_hz;
        if (!vblank_epoch_us) { vblank_epoch_us = now; vblank_n = 0; }
        vblank_n++;
        unsigned long long due = vblank_epoch_us + (unsigned long long)vblank_n * 1000000ull / (unsigned)port_hz;
        if (now > due + period) { vblank_epoch_us = now - (unsigned long long)vblank_n * 1000000ull / (unsigned)port_hz; due = now; }
        else if (due > now) port_sleep_until_us(due);
        {
            unsigned long long t = port_time_us();
            if (!vb_total_t0) vb_total_t0 = t;
            vb_total_n++;
            if (vb_last_us) { unsigned long long d = t - vb_last_us; vb_hist[vb_bucket(d)]++; if (d > vb_max_us) vb_max_us = d; }
            vb_last_us = t;
        }
        if (port_show_fps) {
            static unsigned long long t0; static int n0;
            unsigned long long t = port_time_us();
            if (!t0) { t0 = t; n0 = port_frame; }
            else if (t - t0 >= 1000000ull) {
                extern int port_sound_samples_last_second(void);
                int smp = port_sound_samples_last_second();
                port_printf("[port] fps: %d.%02d vblank/s (frame %d, %d audio samples/s)\n",
                            (int)((port_frame - n0) * 100000000ull / (t - t0) / 100), (int)((port_frame - n0) * 100000000ull / (t - t0) % 100),
                            port_frame, smp);
                if (port_show_fps >= 2) vb_hist_print("this second");
                t0 = t; n0 = port_frame;
            }
        }
    }
    port_frame++;
    for (int i = 0; i < n_pokes; i++)
        if (pokes[i].frame == port_frame || (pokes[i].frame < 0 && port_frame % -pokes[i].frame == 0)) {
            u32 a = pokes[i].addr, v = pokes[i].value;
            for (int k = 0; k < pokes[i].count; k++, a += pokes[i].size)   /* SIZExCOUNT: consecutive values */
                if (pokes[i].size == 4) *(u32 *)a = v; else if (pokes[i].size == 2) *(u16 *)a = v; else *(u8 *)a = v;
        }
    if (dump_ram_path && port_frame == dump_ram_frame) dump_ram();
    if (menu_frame && port_frame == menu_frame) menu_open();
    {   /* FIFOs: open the video pipe, then the audio pipe, before anything is written (a player such as ffmpeg
           opens its inputs in that order and would wait forever on the second one) */
        extern void port_pipe_video_open(void), port_pipe_audio_open(void);
        static int opened;
        if (!opened) { opened = 1; port_pipe_video_open(); port_pipe_audio_open(); }
    }
    { extern void port_pad_vblank(void); port_pad_vblank(); }
    if (port_vsync_event_fn) call_psx(port_vsync_event_fn);
    if (vsync_cb) call_psx((void *)vsync_cb);
    /* sound first: with both pipes on, a player that interleaves audio and video by timestamp finds the
       audio of this vblank already buffered while it reads the (larger) video frame */
    { extern void port_sound_vblank(void); port_sound_vblank(); }
    port_gpu_vblank();
    {   /* -v: report area / section changes and (every 50 frames) where the player is */
        static int last = -1;
        int cur = *(u16 *)0x8009C960u << 16 | *(u16 *)0x8009C962u;
        u32 hp = *(u32 *)(0x800A6038u + 0x40);
        int px = (hp >= 0x80000000u && hp < 0x80200000u) ? *(s16 *)(hp + 2) : -1;
        int py = *(s16 *)(0x800A6038u + 0x16);
        if (port_verbose && (cur != last || port_verbose >= 3 || port_frame % (port_verbose >= 2 ? 10 : 50) == 0))
            port_printf("[port] frame %d: area %d section %d, player at %d,%d%s", port_frame, cur >> 16, cur & 0xFFFF,
                        px, py, cur != last ? " (changed)" : "");
        if (port_verbose >= 3) {   /* -v -v -v: mode.step.state, air state (ac), velY, and the held/bitten object */
            u8 *pl = (u8 *)0x800A6038u;
            u32 held = *(u32 *)(pl + 0xE4);
            port_printf(" %d.%d.%d ac=%d vy=%d", pl[4], pl[5], pl[6], pl[0xAC], *(s16 *)(pl + 0x7E));
            if (pl[0xAC] == 2 && held >= 0x80000000u && held < 0x80200000u) {
                u32 hh = *(u32 *)(held + 0x40);
                port_printf(" held=%02x@%d,%d", *(u8 *)(held + 2),
                            (hh >= 0x80000000u && hh < 0x80200000u) ? *(s16 *)(hh + 2) : -1, *(s16 *)(held + 0x16));
            }
        }
        if (port_verbose >= 3) {   /* ... and the active category-2 type-2 objects (AREA00: koma pigs): x,y mode.step.state ac */
            u32 lst = 0x800A6610u;   /* the layer list (initLayer1DrawList): entries grow downwards from the base */
            for (int i = 1; i < 64; i++) {
                u32 q = *(u32 *)(lst - 4 * i);
                if (q < 0x80000000u || q >= 0x80200000u) break;
                u8 *b = (u8 *)q; u32 qh = *(u32 *)(b + 0x40);
                if ((b[0] & 1) && b[2] == 2)
                    port_printf(" pig@%d,%d %d.%d.%d ac=%d", (qh >= 0x80000000u && qh < 0x80200000u) ? *(s16 *)(qh + 2) : -1,
                                *(s16 *)(b + 0x16), b[4], b[5], b[6], b[0xAC]);
            }
        }
        if (port_verbose && (cur != last || port_verbose >= 3 || port_frame % (port_verbose >= 2 ? 10 : 50) == 0))
            port_printf("\n");
        last = cur;
    }
    if (port_frame % 100 == 0) {
        extern int port_cd_stats(int *);
        extern int port_gpu_lists(void), port_gpu_packets(void);
        int secs, reads = port_cd_stats(&secs);
        port_printf("[port] frame %d: %d CD reads (%d sectors), %d ordering tables drawn (%d packets); tasks:",
                    port_frame, reads, secs, port_gpu_lists(), port_gpu_packets());
        for (int i = 0; i < 3; i++) {
            u8 *t = (u8 *)(0x801FD800u + i * 0x70);
            u32 entry = *(u32 *)(t + 0xC);
            const char *nm = "-";
            for (int k = 0; k < port_funcmap_count; k++)
                if (port_funcmap[k].fn == (void *)entry || port_funcmap[k].addr == entry) { nm = port_funcmap[k].name; break; }
            port_printf(" [%d st=%d %s step=%d.%d]", i, *(s16 *)t, nm, *(u16 *)(t + 0x48), *(u16 *)(t + 0x4A));
        }
        port_printf(" gameState=%02x\n", *(u8 *)0x1F8001CC);
    }
    if (port_max_frames && port_frame >= port_max_frames) {
        extern void port_stub_report(void);
        port_printf("[port] reached %d frames, stopping\n", port_frame);
        port_stub_report();
        { extern void port_check_report(void); port_check_report(); }
        { extern void port_audio_close(void); port_audio_close(); }
        port_quit(0);
    }
}

// cc: psyq.
static void sin_init(void) {
    if (sintab[1024]) return;
    for (int i = 0; i <= 1024; i++) {
        double x = i * (3.14159265358979323846 / 2048.0), t = x, s = x;
        for (int k = 1; k < 12; k++) { t *= -x * x / ((2 * k) * (2 * k + 1)); s += t; }
        sintab[i] = (s16)(s * 4096.0 + 0.5);
    }
}

// cc: psyq.
static int st_deliver(void) {
    if (!st_have_pending) {
        int bytes = cd_raw ? 2340 : 2048;
        if (port_cd_read_sectors(st_lba, 1, st_pending, bytes)) {
            st_ended = 1;
            return 0;
        }
        st_lba++;
        st_have_pending = 1;
        if (cd_raw) {
            /* 4-byte header, 8-byte subheader: file, channel, submode, coding */
            u8 submode = st_pending[6];
            /* Form 2 / audio: XA, to the CD input of the SPU, not to the ring */
            if (submode & 0x24) {
                if ((submode & 4)
                    && (!(cd_mode & 0x08) || (st_pending[4] == cd_filter_file && st_pending[5] == cd_filter_chan)))
                    port_sound_xa_sector(st_pending[7], st_pending + 12);
                st_have_pending = 0;
                return 1;
            }
        }
    }
    const u8 *sec = cd_raw ? st_pending + 12 : st_pending;
    const StHEADER *h = (const StHEADER *)sec;
    if (h->id != 0x160 || h->type != 0x8001 || h->nSectors == 0 || h->secCount >= h->nSectors) {
        st_have_pending = 0;
        if (++st_misses > 64) {
            st_ended = 1;
            port_sound_xa_end();
            if (port_verbose) port_printf("[port] st: stream ended at lba %d (%d frames)\n", st_lba, st_frames);
        }
        return 1;
    }
    st_misses = 0;
    if (st_mask) {                                    /* StSetStream: discard up to the start frame */
        if (h->frameCount != st_start_frame) {
            st_have_pending = 0;
            return 1;
        }
        st_mask = 0;
    }
    if (st_end_frame && h->frameCount >= st_end_frame) {
        st_have_pending = 0;
        st_ended = 1;
        return 1;
    }
    if (h->secCount == 0) {
        int need = h->nSectors;
        if (need > st_ring_n - 1) {
            st_have_pending = 0;
            port_printf("[port] st: a frame of %d sectors does not fit the ring of %d\n", need, st_ring_n);
            return 1;
        }
        if (st_ring_n - st_wr - 1 < need) {           /* does not fit before the end: mark the wrap, start at 0 */
            if (st_ring[st_wr].id != 0) return 0;
            for (int i = 0; i < need; i++) if (st_ring[i].id != 0) return 0;
            st_ring[st_wr].id = 1;
            st_wr = 0;
        } else
            for (int i = 0; i < need; i++) if (st_ring[st_wr + i].id != 0) return 0;
        st_frame_start = st_wr;
        st_chunk_expect = 0;
        st_cur_frame = h->frameCount;
    } else if (h->secCount != st_chunk_expect || h->frameCount != st_cur_frame) {
        /* out of sequence (a sector lost): drop the frame being assembled */
        for (int i = st_frame_start; i < st_wr; i++) st_ring[i].id = 0;
        st_wr = st_frame_start;
        st_chunk_expect = 0;
        st_have_pending = 0;
        return 1;
    }
    st_log_sector(h);
    memcpy(&st_ring[st_wr], h, 32);
    memcpy(st_slot(st_wr), sec + 32, ST_SLOT);
    st_ring[st_wr].id = 3;
    st_wr++;
    st_chunk_expect++;
    st_have_pending = 0;
    if (h->secCount == h->nSectors - 1) {              /* the frame is complete */
        st_ring[st_frame_start].id = 2;
        st_frames++;
        st_frame_start = st_wr;
        if (st_cb_ready) st_cb_ready();
    }
    return 1;
}

// cc: psyq.
static int st_end_header(void **a, void **b) {
    fake_st_header.frameCount = 0x7FFFFFFF;
    fake_st_header.width = 320;
    fake_st_header.height = 240;
    *a = fake_st_frame;
    *b = &fake_st_header;
    if (st_cb_end) st_cb_end();
    return 0;
}

// cc: psyq.
static void st_log_sector(const StHEADER *h) {
    if (port_verbose >= 2 || port_trace_cd)
        port_printf("[port] st: lba %d frame %u chunk %u/%u %ux%u v%u q%u size %u (frame %d)\n", st_lba - 1,
                    h->frameCount, h->secCount, h->nSectors, h->width, h->height, h->version, h->q, h->frameSize,
                    port_frame);
}

// cc: psyq.
static int st_skipped(void) {
    return port_skip_all || port_skip_movies == 1 || (port_skip_movies == 2 && !port_in_game)
           || (port_skip_movies == 3 && st_count > 1);
}

// cc: psyq.
static u8 *st_slot(int i) { return (u8 *)st_ring + st_ring_n * 32 + i * ST_SLOT; }

// cc: psyq.
static void st_stop(void) { port_st_stop(); }

// cc: psyq.
static void tt_place(int n, const short *gap, short *px, short *py, int maxcol) {
    int start[PORT_TT_MAX + 1], g2[PORT_TT_MAX], nl = 0, k;
    for (k = 0; k < n; k++) g2[k] = gap[k] & 0xFF;
    /* explicit lines, then greedy wrap of each at word starts */
    for (k = 0; k < n; ) {
        int e = k + 1;
        while (e < n && !(gap[e] & 0x100)) e++;
        int ls = k, w = 2, lastws = -1;
        start[nl++] = ls;
        for (int j = k + 1; j < e; j++) {
            int add = 2 + g2[j];
            if (g2[j]) lastws = j;
            if (w + add > maxcol) {
                int b = lastws > ls ? lastws : j;      /* break at the last word start, or inside a too-long word */
                start[nl++] = b;
                ls = b;
                lastws = -1;
                w = 2;
                for (int q = b + 1; q <= j; q++) {
                    w += 2 + g2[q];
                    if (g2[q]) lastws = q;
                }
                continue;
            }
            w += add;
        }
        k = e;
    }
    start[nl] = n;
    for (int li = 0; li < nl; li++) {
        int a = start[li],
            b = start[li + 1],
            w = 0;
        for (k = a; k < b; k++) w += 2 + (k > a ? g2[k] : 0);
        int col = -(w / 2),
            row = -2 * (nl - 1 - li);
        for (k = a; k < b; k++) {
            if (k > a) col += g2[k];
            px[k] = col * 10;
            py[k] = row * 14;
            col += 2;
        }
    }
}

// cc: psyq.
static int tt_tail(const unsigned short *w, unsigned short *g, short *gap) {
    int n = tt_words(w, 256),
        t,
        k;
    for (t = 0; t < n && w[t] != TT_TAIL; t++) ;
    if (t >= n) return 0;
    int m = n - t;                                     /* marker + (letters - 1) codes */
    if (m > PORT_TT_MAX || m > t + 1) return 0;
    for (k = 0; k < m; k++) {
        g[k] = w[k] & 0xFFF;
        gap[k] = k ? (short)w[t + k] : 0;
    }
    return m;
}

// cc: psyq.
static int tt_words(const unsigned short *w, int max) {
    int n = 0;
    while (n < max && w[n] != 0xFFFF && w[n] != 0xFFFE) n++;
    return n;
}

// cc: psyq.
static int vb_bucket(unsigned long long us) {
    unsigned ms = (unsigned)((us + 500) / 1000);   /* nearest ms */
    return ms < 10 ? 0 : ms < 15 ? 1 : ms < 18 ? 2 : ms < 20 ? 3 : ms < 22 ? 4 : ms < 25 ? 5 : ms < 30 ? 6 : ms < 40 ? 7 : ms < 60 ? 8 : ms < 100 ? 9 : ms < 200 ? 10 : 11;
}

// cc: psyq.
static void vb_hist_print(const char *when) {
    char line[320]; int n = 0;
    for (int i = 0; i < 12; i++) if (vb_hist[i]) {
        const char *s = vb_names[i]; while (*s && n < 300) line[n++] = *s++;
        line[n++] = ':';
        unsigned v = vb_hist[i]; char b[12]; int k = 0; do { b[k++] = '0' + v % 10; v /= 10; } while (v);
        while (k && n < 300) line[n++] = b[--k];
        line[n++] = ' ';
    }
    line[n] = 0;
    port_printf("[port] vblank intervals (ms:count) %s: %s max %d.%d ms\n", when, line, (int)(vb_max_us / 1000), (int)(vb_max_us / 100 % 10));
    for (int i = 0; i < 12; i++) vb_hist[i] = 0;
    vb_max_us = 0;
}
