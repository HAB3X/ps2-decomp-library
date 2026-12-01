/* eacpsxz: PS1 libm functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.7.
LINK_STRIPPED int hypot(int x, int y) { return x > y ? x : y; }
