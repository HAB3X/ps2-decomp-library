/* kernel: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void exit(int code)
{
    int fd;

    for (fd = 0; fd != NFCB; fd++)
        close(fd);
#ifdef BIOS_DTLH2000
    KernelRedirect();           /* (sic) no argument */
#else
    KernelRedirect(ktty_flag);
#endif
    A__exit(code);
}

// cc: unknown
char getc(int fd)
{
    char c;
    int unused[2];
    int n;

    if ((n = read(fd, &c, 1)) <= 0)
        return -1;
    return c & 0xFF;
}

// cc: unknown
char getchar(void)
{
    char c;

    read(0, &c, 1);
    return c & 0x7F;
}

// cc: unknown
char *gets(char *buf)
{
    char *p;
    char c;

    p = buf;
    for (;;) {
        c = getchar();
        switch (c) {
        case 22:                /* ^V: literal next */
            c = getchar();
            if (p < buf + 125) {
                *p++ = c;
                putchar(c);
            } else {
                putchar(7);
            }
            break;
        case '\n':
        case '\r':
            putchar('\n');
            *p = '\0';
            return buf;
        case 8:
        case 0x7F:
            if (buf < p) {
                p--;
                putchar(8);
                putchar(' ');
                putchar(8);
            }
            break;
        case '\t':
            c = ' ';
        default:
            if (isprint(c) && p < buf + 125) {
                *p++ = c;
                putchar(c);
            } else {
                putchar(7);
            }
            break;
        }
    }
}

// cc: unknown
int isatty(int fd)
{
    struct FCB *f;

    f = get_fcb(fd);
    return f != NULL && (f->dcb->flags & 2) != 0;
}

// cc: unknown
void putc(char c, int fd)
{
    write(fd, &c, 1);
}

// cc: unknown
int rename(char *old, char *new)
{
    struct FCB *f1, *f2;
    char *r1, *r2;
    struct DCB *d1, *d2;
    int u1, u2;
#ifndef BIOS_DTLH2000
    int r;
#endif

#ifdef BIOS_DTLH2000
    if ((f1 = alloc_fcb()) == NULL)
        return -1;
    if ((f2 = alloc_fcb()) == NULL)
        return -1;
    if ((r1 = split_path(old, &d1, &u1)) == (char *)-1)
        return -1;
    if ((r2 = split_path(old, &d2, &u2)) == (char *)-1)     /* (sic) old, not new */
        return -1;
    f1->unit = u1;
    f1->dcb = d1;
    f2->unit = u2;
    f2->dcb = d2;
    return (*(int (*)())d1->firstfile)(f1, r1, f2, r2);   /* (sic) firstfile, not rename */
#else
    if ((f1 = alloc_fcb()) == NULL) {
        kerrno = 24;
        return 0;
    }
    if ((f2 = alloc_fcb()) == NULL) {
        kerrno = 24;
        f1->status = 0;
        return 0;
    }
    if ((r1 = split_path(old, &d1, &u1)) == (char *)-1) {
        kerrno = 19;
        goto fail;
    }
    r2 = split_path(new, &d2, &u2);
    if (d1 != d2) {
        kerrno = 18;
        goto fail;
    }
    if (r2 == (char *)-1) {
        kerrno = 19;
        goto fail;
    }
    f1->unit = u1;
    f1->dcb = d1;
    f2->unit = u2;
    f2->dcb = d2;
    r = (*d1->rename)(f1, r1, f2, r2);
    f2->status = 0;
    f1->status = 0;
    if (r != 0) {
        kerrno = f1->errno;
        return 0;
    }
    return 1;
fail:
    f2->status = 0;
    f1->status = 0;
    return 0;
#endif
}
