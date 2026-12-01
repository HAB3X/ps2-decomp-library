/* big-stack: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PsyQ 3.7
static int read(int fd, void * buf, int count) {
    return count;
}

// cc: PsyQ 3.7
static int write(int fd, void * buf, int count) {
    return count;
}
