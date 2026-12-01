/* gcc-2_8_1: PS1 libgcc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void **__eh_pcnthrow () {
  static void *buf[2] = {
    &__eh_pc,
    &__throw
  };
  return buf;
}

// cc: MASPSX
void __start() {}

// cc: MASPSX
void mainCRTStartup() {}
