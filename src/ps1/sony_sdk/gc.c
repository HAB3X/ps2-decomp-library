/* gc: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.8.1
int ChangeTh(long a)
{
    assert(a >= 0 && a < NUM_THFUNC);
    if (thfunc[a] != NULL) {
        thfunc[a]();
    }
    return 1;
}

// cc: gcc-2.8.1
int CloseTh(long a)
{
    assert(a >= 0 && a < NUM_THFUNC);
    thfunc[a] = NULL;
    return 0;
}

// cc: gcc-2.8.1
int LoadImage(RECT* rect, unsigned long* p)
{
    RECT parts[NUM_VRAM_PAGES];
    unsigned short pages[NUM_VRAM_PAGES];
    unsigned short page;
    int n = split_by_page(rect, parts, pages);
    int i;

    for (i = 0; i < n; i++) {
        page = pages[i];
        gc_load_page_rect(page, &parts[i], p, rect, parts[i].x + (page % 16) * 64 - rect->x,
            parts[i].y + (page / 16) * 256 - rect->y);
    }
    return 0;
}

// cc: gcc-2.8.1
long OpenTh(long (*func)(void), unsigned long sp, unsigned long gp)
{
    long i;

    for (i = 0; i < NUM_THFUNC; i++) {
        if (thfunc[i] == NULL) {
            thfunc[i] = func;
            return i;
        }
    }
    return -1;
}

// cc: gcc-2.8.1
void SsInit(void)
{
}

// cc: gcc-2.8.1
short SsIsEos(short access_num, short seq_num)
{
    return 1;
}

// cc: gcc-2.8.1
void SsSepClose(short sep_access_num)
{
}

// cc: gcc-2.8.1
short SsSepOpenJ(unsigned long* addr, short vab_id, short seq_num)
{
    return 1;
}

// cc: gcc-2.8.1
void SsSepPlay(short access_num, short seq_num, char play_mode, short l_count)
{
}

// cc: gcc-2.8.1
void SsSepStop(short access_num, short seq_num)
{
}

// cc: gcc-2.8.1
void SsSeqPlay(short access_num, char play_mode, short l_count)
{
}

// cc: gcc-2.8.1
void SsSeqStop(short access_num)
{
}

// cc: gcc-2.8.1
void SsSetMVol(short voll, short volr)
{
}

// cc: gcc-2.8.1
void SsSetSerialAttr(char s_num, char attr, char mode)
{
}

// cc: gcc-2.8.1
void SsSetSerialVol(char s_num, short voll, short volr)
{
}

// cc: gcc-2.8.1
void SsSetTableSize(char* table, short s_max, short t_max)
{
}

// cc: gcc-2.8.1
void SsSetTickMode(long tick_mode)
{
}

// cc: gcc-2.8.1
void SsStart(void)
{
}

// cc: gcc-2.8.1
void SsUtSetReverbDepth(short ldepth, short rdepth)
{
}

// cc: gcc-2.8.1
short SsUtSetReverbType(short type)
{
    return 1;
}

// cc: gcc-2.8.1
void SsVabClose(short vab_id)
{
}

// cc: gcc-2.8.1
void fn_4_D6508(void)
{
}

// cc: gcc-2.8.1
void fn_4_D650C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6510(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6514(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6518(void)
{
}

// cc: gcc-2.8.1
void fn_4_D651C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6520(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6524(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6528(void)
{
}

// cc: gcc-2.8.1
void fn_4_D652C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6530(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6534(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6538(void)
{
}

// cc: gcc-2.8.1
void fn_4_D653C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6540(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6544(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6548(void)
{
}

// cc: gcc-2.8.1
void fn_4_D654C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6550(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6554(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6558(void)
{
}

// cc: gcc-2.8.1
void fn_4_D655C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6560(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6564(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6568(void)
{
}

// cc: gcc-2.8.1
void fn_4_D656C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6570(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6574(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6578(void)
{
}

// cc: gcc-2.8.1
void fn_4_D657C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6580(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6584(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6588(void)
{
}

// cc: gcc-2.8.1
void fn_4_D658C(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6590(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6594(void)
{
}

// cc: gcc-2.8.1
void fn_4_D6598(void)
{
}

// cc: gcc-2.8.1
long fn_4_D659C(void)
{
    return 0;
}

// cc: gcc-2.8.1
long fn_4_D65F8(void)
{
    return 1;
}

// cc: gcc-2.8.1
void fn_4_D6600(void)
{
}
