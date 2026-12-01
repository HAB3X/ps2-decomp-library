/* gfx: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
int RotTransPersOrigin(void) {
    short a[3];
    int b, c, d;
    a[0] = 0;
    a[1] = 0;
    a[2] = 0;
    return RotTransPers(a, &b, &c, &d);
}
