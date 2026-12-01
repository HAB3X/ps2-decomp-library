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
void MemCardWrite(int chan, char *name, void *buf, int ofs, int size) {
  mc_finish(McFuncWriteFile, file_op(chan, name, buf, ofs, size, 1));
}
