/* host: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.7.2
int DrawSync(int mode) {
  (void)mode;
  return Draw_ExequeSync();
}

// cc: gcc 2.7.2
int StoreImage(void *rect, void *p) {
  Draw_StoreImage(rect, p);
  return 0;
}
