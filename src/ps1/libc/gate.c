/* gate: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.7.2
void srand(unsigned int seed) { (void)seed; }
