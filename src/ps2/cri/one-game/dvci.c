/* dvci: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
CVF_FS_ERRFN dvg_ci_err_func;
void *dvg_ci_err_obj;

// 100% matching!
void dvci_call_errfn(DVCI dvci, const char *msg)
{
    if (dvg_ci_err_func != NULL) 
    {
        dvg_ci_err_func(dvg_ci_err_obj, (const Sint8*)msg, dvci);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void (*dvg_ci_err_func)(void*, const Char8*, void*);
extern void* dvg_ci_err_obj;

void dvci_call_errfn(void* obj, const Char8* msg) {
    if (dvg_ci_err_func != NULL) {
        dvg_ci_err_func(dvg_ci_err_obj, msg, obj);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Char8 conv_cmp_003DC578(s8);

Sint32 dvci_charicmp(Char8 a, Char8 b) {
    if (conv_cmp_003DC578(a) == conv_cmp_003DC578(b)) {
        return 0;
    } else {
        return -1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void dvci_to_large_to_yen(Sint8 *fname);                    

// 100% matching!
void dvci_conv_fname(const Sint8 *spath, Sint8 *tpath)
{
    memset(tpath, 0, 297);
    
    strcpy(tpath, spath);

    if (strcmp(spath + (strlen(spath) - 2), ";1") != 0) 
    {
        strcat(tpath, ";1");
    }

    dvci_to_large_to_yen(tpath);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern Char8 dvg_ci_root_dir[];

void dvci_conv_fname(const Char8* fname, Char8* path) {
    Char8 first_char;

    strcpy(path, dvg_ci_root_dir);
    first_char = fname[0];

    if ((first_char != '/') && (first_char != '\\')) {
        strcat(path, "\\");
    }
    
    strcat(path, fname);

    if (strcmp(path + strlen(path) - 2, ";1") != 0) {
        strcat(path, ";1");
    }

    dvci_to_large_to_yen(path);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
/* Return the lower 32-bit word of a file’s size.
 *
 * The PS2 build keeps two entry-points that do the same work:
 *  - dvci_getfilesize32()  – main routine
 *  - dvci_filesize_lower() – thin alias used by older call-sites
 *
 * The hand-written MIPS64 stub in dvci_filesize_lower.s
 * just preserves the caller’s register state and tail-jumps to
 * dvci_getfilesize32(), so the equivalent C is one line.
 */
Sint32 dvci_filesize_lower(const Char8 *fname)
{
    /* dvci_getfilesize32() already returns a 32-bit value,
       so no masking is necessary – the name simply clarifies
       that callers only care about the low word. */
    return dvci_getfilesize32(fname);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
/* Return the upper 32 bits of a file’s size (in bytes).
 *
 * On PS2 the original hand-written MIPS64 stub was only two
 * instructions:
 *
 *     daddu  $v0, $zero, $zero   # clear return value
 *     jr     $ra                 # return
 *
 * The function therefore **always returns 0**, because the
 * game never ships files larger than 4 GiB and only the lower
 * word (handled by dvci_getfilesize32) is needed.
 *
 * Translating that literal behaviour to C keeps the object file
 * byte-identical once re-assembled.
 */
Sint32 dvci_filesize_upper(const Char8 *fname)
{
    (void)fname;          /* parameter is unused */
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// 100% matching!
static void dvci_free(DVCI dvci)
{
    memset(dvci, 0, sizeof(DVS_CI_OBJ));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void dvci_free(DVG_CI dvg_ci) {
    memset(dvg_ci, 0, sizeof(DVG_CI_OBJ));
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static void get_fp_from_fname(sceCdlFILE *fp, const Sint8 *fname, void *inf, Sint32 num);               
static DVCI_FLIST_TBL dvg_flist_tbl;

// 100% matching!
void dvci_get_fstate(const Sint8 *fname, sceCdlFILE *fp)
{
    fp->lsn = 0;
    
    fp->size = 0;
    
    if (dvg_flist_tbl.finf != NULL) 
    {
        get_fp_from_fname(fp, fname, dvg_flist_tbl.finf, dvg_flist_tbl.num);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void get_fp_from_fname(sceCdlFILE*, s8*, Sint32, Sint32);    /* extern */
extern s8 D_0055D318;
extern Sint32 dvg_ci_dbg_out_lv;

Sint32 dvci_get_fstate(Char8* fname, sceCdlFILE* fp) {
    if (strcmp("DVD-ROM", fname) == 0) {
        fp->lsn = 0;
        fp->size = -1;

        if (dvg_ci_dbg_out_lv != 2) {
            scePrintf("DVCI: CD/DVD-ROM Image opened%c\n", '.');
        }

        return 1;
    }

    fp->lsn = 0;
    fp->size = 0;

    if (dvg_flist_tbl.unk0 != NULL) {
        get_fp_from_fname(fp, fname, dvg_flist_tbl.unk0, dvg_flist_tbl.unk4);
    }

    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 dvCiCdSearchFile(sceCdlFILE*, s8*);             /* extern */

Sint32 dvci_getfilesize32(const Char8* fname) {
    sceCdlFILE fp;
    
    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        SRD_SetHistory(0x8400);
        sceCdSync(0);
        SRD_SetHistory(0x8401);

        if (dvCiCdSearchFile(&fp, dvg_ci_fname) == 0) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf("DVCI: sceCdSearchFile failed. \"%s\"\n", dvg_ci_fname);
            }

            return 0;
        }
    }

    return fp.size;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static DVCI_FLIST_TBL dvg_flist_tbl;

// 100% matching!
void dvci_init_flist(void) 
{
    *(Sint64*)&dvg_flist_tbl = 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

extern DVG_FLIST_TBL dvg_flist_tbl;

void dvci_init_flist() {
    memset(&dvg_flist_tbl, 0, sizeof(DVG_FLIST_TBL));
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 dvci_charicmp(s8, s8);                          /* extern */

Sint32 dvci_stricmp(const Char8* a, const Char8* b) {
    Sint32 len_a = strlen(a);
    Sint32 i;

    if (len_a != strlen(b)) {
        return -1;
    }

    for (i = 0; i < len_a; i++) {
        if (dvci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }

    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// 100% matching!
void dvci_wait(void)
{
    Sint32 i;

    for (i = 0; i < 32768; i++);
}
