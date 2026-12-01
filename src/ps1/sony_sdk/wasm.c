/* wasm: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.7.2
int CdControlBlocking(int com, unsigned char *param, unsigned char *result) {
  return CdControlB(com, param, result);
}

// cc: gcc 2.7.2
int CdControlForce(unsigned char com, unsigned char *param) {
  return CdControlF(com, param);
}

// cc: gcc 2.7.2
void MemCardCloseSession(void) {}

// cc: gcc 2.7.2
int MemCardCreateFile(int chan, char *name, int blocks) {
  Card *c = card(chan);
  int free_blocks[N_BLOCKS], n = 0;

  if (c == NULL) {
    return McErrCardNotExist;
  }
  if (!card_formatted(c)) {
    return McErrNotFormat;
  }
  if (find_file(c, name) != 0) {
    return McErrAlreadyExist;
  }
  for (int b = 1; b < N_BLOCKS && n < blocks; b++) {
    if ((get32(frame(c, 0, b)) & 0xF0) == DIR_FREE) {
      free_blocks[n++] = b;
    }
  }
  if (blocks < 1 || n < blocks) {
    return McErrBlockFull;
  }
  for (int i = 0; i < n; i++) {
    int state = i == 0 ? DIR_FIRST : i == n - 1 ? DIR_LAST : DIR_MIDDLE;
    int next = i == n - 1 ? DIR_NO_NEXT : free_blocks[i + 1] - 1;

    set_dir(frame(c, 0, free_blocks[i]), state,
            i == 0 ? (unsigned)(blocks * BLOCK) : 0, next,
            i == 0 ? name : NULL);
    memset(c->data + free_blocks[i] * BLOCK, 0, BLOCK);
  }
  card_save(c);
  return McErrNone;
}

// cc: gcc 2.7.2
int MemCardFormat(int chan) {
  Card *c = card(chan);

  if (c == NULL) {
    return McErrCardNotExist;
  }
  card_format(c);
  card_save(c);
  return McErrNone;
}

// cc: gcc 2.7.2
void MemCardLoad(int chan) {
  Card *c = card(chan);

  mc_finish(McFuncAccept, c == NULL            ? McErrCardNotExist
                          : !card_formatted(c) ? McErrNotFormat
                                               : McErrNone);
}

// cc: gcc 2.7.2
void MemCardOpenSession(void) {}

// cc: gcc 2.7.2
void MemCardRead(int chan, char *name, void *buf, int ofs, int size) {
  mc_finish(McFuncReadFile, file_op(chan, name, buf, ofs, size, 0));
}

// cc: gcc 2.7.2
void MemCardReset(int mode) { (void)mode; }

// cc: gcc 2.7.2
int MemCardSync(int mode, int *cmd, int *result) {
  (void)mode;
  if (mc_cmd < 0) {
    return -1;
  }
  if (cmd) {
    *cmd = mc_cmd;
  }
  if (result) {
    *result = mc_result;
  }
  mc_cmd = -1;
  return 1;
}

// cc: gcc 2.7.2
void MemCardWrite(int chan, char *name, void *buf, int ofs, int size) {
  mc_finish(McFuncWriteFile, file_op(chan, name, buf, ofs, size, 1));
}

// cc: gcc 2.7.2
int PadInfoMode(int socket, int term, int offs) {
  (void)socket;
  (void)term;
  (void)offs;
  return 0;
}

// cc: gcc 2.7.2
void PadInitDirect(unsigned char *report1, unsigned char *report2) {
  InitPAD((char *)report1, PAD_REPORT_LEN, (char *)report2, PAD_REPORT_LEN);
  StartPAD();
}

// cc: gcc 2.7.2
int PadSetMainMode(int socket, int offs, int lock) {
  (void)socket;
  (void)offs;
  (void)lock;
  return 1;
}

// cc: gcc 2.7.2
void PadStopCom(void) {}

// cc: gcc 2.7.2
void _96_init(void) { SHIM_LOG("_96_init: ignored\n"); }
