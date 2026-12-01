/* lain_mcrd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
int MemCardAccept(int chan)
{
    finish(McFuncAccept, accept_result(chan));
    return 1;
}

// cc: ASPSX
MemCB MemCardCallback(MemCB func)
{
    MemCB old = s_callback;
    s_callback = func;
    return old;
}

// cc: ASPSX
void MemCardClose(void)
{
    s_openChan = -1;
    s_openBlock = -1;
}

// cc: ASPSX
int MemCardDeleteFile(int chan, char *file)
{
    int r = accept_result(chan);
    if (r != McErrNone)
        return r;
    int i = find_file(chan, file);
    if (i < 0)
        return McErrFileNotExist;
    while (i >= 1 && i < NUM_BLOCKS)
    {
        unsigned char *f = frame(chan, i);
        int next = f[8] | f[9] << 8;
        f[0] = (f[0] & 0x0F) | ATTR_FREE;
        fix_checksum(f);
        i = next == 0xFFFF ? -1 : next + 1;
    }
    return card_save(chan) ? McErrNone : McErrCardInvalid;
}

// cc: ASPSX
void MemCardEnd(void) {}

// cc: ASPSX
int MemCardExist(int chan)
{
    int r = (chan >= 0 && chan <= 1 && s_card[chan].present) ? McErrNone : McErrCardNotExist;
    finish(McFuncExist, r);
    return 1;
}

// cc: ASPSX
int MemCardGetDirentry(int chan, char *name, struct DIRENTRY *dir, int *files, int ofs, int max)
{
    int n = 0;
    (void)name;
    if (card_load(chan) && card_formatted(chan))
    {
        for (int i = 1; i < NUM_BLOCKS && n < max; i++)
        {
            unsigned char *f = frame(chan, i);
            if (f[0] != ATTR_FIRST)
                continue;
            if (ofs-- > 0)
                continue;
            memset(&dir[n], 0, sizeof dir[n]);
            memcpy(dir[n].name, f + 0x0A, 20);
            dir[n].size = (int)(f[4] | f[5] << 8 | f[6] << 16 | f[7] << 24);
            n++;
        }
    }
    *files = n;
    return 0;
}

// cc: ASPSX
void MemCardInit(int val)
{
    (void)val;
    s_cmds = s_result = -1;
    s_done = 0;
}

// cc: ASPSX
int MemCardOpen(int chan, char *file, int flag)
{
    int r = accept_result(chan);
    (void)flag;
    if (r != McErrNone)
        return r;
    int i = find_file(chan, file);
    if (i < 0)
        return McErrFileNotExist;
    s_openChan = chan;
    s_openBlock = i;
    s_openSize = (int)(frame(chan, i)[4] | frame(chan, i)[5] << 8 | frame(chan, i)[6] << 16 | frame(chan, i)[7] << 24);
    return McErrNone;
}

// cc: ASPSX
int MemCardReadData(unsigned int *adrs, int ofs, int bytes)
{
    finish(McFuncReadData, transfer(adrs, ofs, bytes, 0));
    return 1;
}

// cc: ASPSX
int MemCardReadFile(int chan, char *file, unsigned int *adrs, int ofs, int bytes)
{
    int r = MemCardOpen(chan, file, 1);
    if (r == McErrNone)
    {
        r = transfer(adrs, ofs, bytes, 0);
        MemCardClose();
    }
    finish(McFuncReadFile, r);
    return 1;
}

// cc: ASPSX
void MemCardStart(void)
{
    s_started = 1;
}

// cc: ASPSX
void MemCardStop(void)
{
    s_started = 0;
}

// cc: ASPSX
int MemCardUnformat(int chan)
{
    if (chan < 0 || chan > 1 || !card_load(chan))
        return McErrCardNotExist;
    memset(s_card[chan].data, 0, CARD_SIZE);
    return card_save(chan) ? McErrNone : McErrCardInvalid;
}

// cc: ASPSX
int MemCardWriteData(unsigned int *adrs, int ofs, int bytes)
{
    finish(McFuncWriteData, transfer(adrs, ofs, bytes, 1));
    return 1;
}

// cc: ASPSX
int MemCardWriteFile(int chan, char *file, unsigned int *adrs, int ofs, int bytes)
{
    int r = MemCardOpen(chan, file, 2);
    if (r == McErrNone)
    {
        r = transfer(adrs, ofs, bytes, 1);
        MemCardClose();
    }
    finish(McFuncWriteFile, r);
    return 1;
}
