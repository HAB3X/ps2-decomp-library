/* common: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.7.
static inline int VSyncTicks(void) { return *(volatile int *)&ticks; }
