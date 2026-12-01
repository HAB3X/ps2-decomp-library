/* satz: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
void func_06032E88(unsigned int value) { seed = value; }

// cc: cc1-psx-26
int sotn_rand(void) {
    seed = seed * 0x41C64E6D + 0x3039;
    return (seed >> 16) & 0x7FFF;
}
