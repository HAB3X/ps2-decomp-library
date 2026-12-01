/* o2: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc2.7.2
int rand(void) {
    int temp;
    
    temp = D_8006C9C8 * 0x41C64E6D;
    D_8006C9C8 = temp + 0x3039;
    return ((unsigned int)D_8006C9C8 >> 16) & 0x7FFF;
}
