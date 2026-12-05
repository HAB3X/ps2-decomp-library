/* libc: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01 -O2 -G0
int atoi(void *str)
{
    return (int)strtol(str, 0, 0xA);
}

// cc: ee-gcc2.96 -O2 -G0
void *_calloc_r(Reent *rptr, unsigned int n, unsigned int elem_size)
{
    mchunkptr p;
    INTERNAL_SIZE_T csz;
    INTERNAL_SIZE_T sz = n * elem_size;
    void *mem = _malloc_r(rptr, sz);

    if (mem == 0) {
        return 0;
    } else {
        p = mem2chunk(mem);
        csz = chunksize(p);
        MALLOC_ZERO(mem, csz - SIZE_SZ);
        return mem;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int _close_r(Reent *ptr, int fd)
{
    int ret;
    errno = 0;
    ret = close(fd);
    if (ret == -1) {
        if (errno != 0) {
            ptr->err = errno;
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
static int quorem(_Bigint *b, _Bigint *S)
{
    int n;
    int borrow, y;
    unsigned int carry, q, ys;
    unsigned int *bx, *bxe, *sx, *sxe;
    int z;
    unsigned int si, zs;

    n = S->_wds;
    if (b->_wds < n) {
        return 0;
    }
    sx = S->_x;
    sxe = sx + --n;
    bx = b->_x;
    bxe = bx + n;
    q = *bxe / (*sxe + 1);
    if (q) {
        borrow = 0;
        carry = 0;
        do {
            si = *sx++;
            ys = (si & 0xFFFF) * q + carry;
            zs = (si >> 16) * q + (ys >> 16);
            carry = zs >> 16;
            y = (*bx & 0xFFFF) - (ys & 0xFFFF) + borrow;
            borrow = y >> 16;
            z = (*bx >> 16) - (zs & 0xFFFF) + borrow;
            borrow = z >> 16;
            ((unsigned short *)bx)[1] = (unsigned short)z;
            ((unsigned short *)bx)[0] = (unsigned short)y;
            bx++;
        } while (sx <= sxe);
        if (!*bxe) {
            bx = b->_x;
            while (--bxe > bx && !*bxe) {
                --n;
            }
            b->_wds = n;
        }
    }
    if (__mcmp(b, S) >= 0) {
        q++;
        borrow = 0;
        carry = 0;
        bx = b->_x;
        sx = S->_x;
        do {
            si = *sx++;
            ys = (si & 0xFFFF) + carry;
            zs = (si >> 16) + (ys >> 16);
            carry = zs >> 16;
            y = (*bx & 0xFFFF) - (ys & 0xFFFF) + borrow;
            borrow = y >> 16;
            z = (*bx >> 16) - (zs & 0xFFFF) + borrow;
            borrow = z >> 16;
            ((unsigned short *)bx)[1] = (unsigned short)z;
            ((unsigned short *)bx)[0] = (unsigned short)y;
            bx++;
        } while (sx <= sxe);
        bx = b->_x;
        bxe = bx + n;
        if (!*bxe) {
            while (--bxe > bx && !*bxe) {
                --n;
            }
            b->_wds = n;
        }
    }
    return q;
}

// cc: ee-gcc2.96 -O2 -G0
int Libc_Fclose(FILE_X * fp)
{
  int r;

  if (fp == 0)
    return (0);
  CHECK_INIT (fp);
  if (fp->_flags == 0)
    return (0);
  r = fp->_flags & 0x0008 ? fflush (fp) : 0;
  if (fp->_close != 0 && (*fp->_close) (fp->_cookie) < 0)
    r = -1;
  if (fp->_flags & 0x0080)
    _free_r (fp->_data, (char *) fp->_bf_base);
  if (HASUB (fp))
    FREEUB (fp);
  if (HASLB (fp))
    FREELB (fp);
  fp->_flags = 0;
  return (r);
}

// cc: ee-gcc2.96 -O2 -G0
s32 fflush(void *stream)
{
    FILE *fp = stream;
    u8 *cursor;
    s32 remaining;
    s32 status;

    if (fp == NULL)
        return _fwalk(_impure_ptr, fflush);
    /* Same initialization phase as __swsetup; see levers/control-flow.md. */
    do {
        if (fp->_data == NULL)
            fp->_data = _impure_ptr;
        if (fp->_data->__sdidinit == 0)
            __sinit(fp->_data);
    } while (0);
    /* Live status scratch; see levers/cross-block-locals.md. */
    status = fp->_flags;
    if ((status & 8) == 0 || (cursor = fp->_bf._base) == NULL)
        return 0;
    remaining = fp->_p - cursor;
    fp->_p = cursor;
    fp->_w = (status & 3) ? 0 : fp->_bf._size;
    for (; remaining > 0; remaining -= status, cursor += status) {
        status = fp->_write(fp->_cookie, (char *)cursor, remaining);
        if (status <= 0) {
            fp->_flags |= 0x40;
            return -1;
        }
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
// formerly: Libc_Fgets
char *fgets(char *buf, int n, FILE_001235F8 *fp)
{
    unsigned int len;
    char *s;
    unsigned char *p, *t;

    if (n < 2)
        return 0;

    s = buf;
    n--;
    do {
        if ((len = fp->_r) <= 0) {
            if (__srefill(fp)) {
                if (s == buf)
                    return 0;
                break;
            }
            len = fp->_r;
        }
        p = fp->_p;
        if (len > n)
            len = n;
        t = (unsigned char *)Libc_Memchr((void *)p, '\n', len);
        if (t != 0) {
            len = ++t - p;
            fp->_r -= len;
            fp->_p = t;
            (void)memcpy((void *)s, (void *)p, len);
            s[len] = 0;
            return buf;
        }
        fp->_r -= len;
        fp->_p += len;
        (void)memcpy((void *)s, (void *)p, len);
        s += len;
    } while ((n -= len) != 0);
    *s = 0;
    return buf;
}

// cc: ee-gcc2.96 -O2 -G0
void *__sfmoreglue(void *ptr, int n)
{
    int sz;
    char *p;
    char *body;
    sz = n * 0x58;
    p = (char *)_malloc_r(ptr, sz + 0xC);
    if (p == 0) {
        return 0;
    }
    body = p + 0xC;
    *(int *)(p + 0x4) = n;
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x8) = (int)body;
    memset(body, 0, sz);
    return p;
}

// cc: ee-gcc2.96 -O2 -G0
Fil *__sfp(Reent *d)
{
    Fil *fp;
    int n;
    Glue *g;

    if (!d->sdidinit) {
        __sinit(d);
    }

    for (g = &d->glue;; g = g->next) {
        for (fp = g->iobs, n = g->niobs; --n >= 0; fp++) {
            if (fp->flags == 0) {
                goto found;
            }
        }
        if (g->next == 0 && (g->next = (Glue *)__sfmoreglue(d, NDYNAMIC)) == 0) {
            break;
        }
    }
    d->err = ENOMEM;
    return 0;

found:
    fp->flags = 1;
    fp->file = -1;
    fp->data = d;
    fp->p = 0;
    fp->w = 0;
    fp->r = 0;
    fp->bf.base = 0;
    fp->bf.size = 0;
    fp->lbfsize = 0;
    fp->ub.base = 0;
    fp->ub.size = 0;
    fp->lb.base = 0;
    fp->lb.size = 0;
    return fp;
}

// cc: ee-gcc2.96 -O2 -G0
// formerly: Newlib_Sflags
int __sflags(struct reent_00123A28* ptr, const char* mode, int* optr)
{
  register int ret, m, o;

  switch (mode[0])
    {
    case 'r':
      ret = 0x0004;
      m = 0;
      o = 0;
      break;

    case 'w':
      ret = 0x0008;
      m = 1;
      o = 0x200 | 0x400;
      break;

    case 'a':
      ret = 0x0008 | 0x0100;
      m = 1;
      o = 0x200 | 0x8;
      break;

    default:
      ptr->_errno = 22;
      return (0);
    }
  if (mode[1] && (mode[1] == '+' || mode[2] == '+'))
    {
      ret = 0x0010;
      m = 2;
    }
  *optr = m | o;
  return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int fread(char *dst, int size, int count, Fil *s)
{
    unsigned int total = count * size;
    int len;
    unsigned int avail;
    unsigned int total_orig;
    char *p;

    if (total == 0) {
        return 0;
    }
    len = s->r;
    if (len < 0) {
        s->r = 0;
        len = 0;
    }
    avail = len;
    total_orig = total;
    p = dst;
    if (avail < total) {
        do {
            memcpy(p, s->p, avail);
            total -= avail;
            p += avail;
            s->p += avail;
            if (__srefill(s) != 0) {
                return (total_orig - total) / size;
            }
            avail = s->r;
        } while (avail < total);
    }
    memcpy(p, s->p, total);
    s->r -= total;
    s->p += total;
    return count;
}

// cc: ee-gcc2.96 -O2 -G0
void _free_r(Reent *self, void *mem)
{
    mchunkptr p;
    INTERNAL_SIZE_T hd;
    INTERNAL_SIZE_T sz;
    int idx;
    mchunkptr next;
    INTERNAL_SIZE_T nextsz;
    INTERNAL_SIZE_T prevsz;
    mchunkptr bck;
    mchunkptr fwd;
    int islr;

    if (mem == 0) {
        return;
    }

    __malloc_lock(self);
    p = mem2chunk(mem);
    hd = p->size;

    sz = hd & ~PREV_INUSE;
    next = chunk_at_offset(p, sz);
    nextsz = chunksize(next);

    if (next == top) {
        sz += nextsz;

        if (!(hd & PREV_INUSE)) {
            prevsz = p->prev_size;
            p = chunk_at_offset(p, -((long)prevsz));
            sz += prevsz;
            unlink(p, bck, fwd);
        }

        set_head(p, sz | PREV_INUSE);
        top = p;
        if ((unsigned long)(sz) >= (unsigned long)__malloc_trim_threshold) {
            _malloc_trim_r(self, __malloc_top_pad);
        }
        __malloc_unlock(self);
        return;
    }

    set_head(next, nextsz);

    islr = 0;

    if (!(hd & PREV_INUSE)) {
        prevsz = p->prev_size;
        p = chunk_at_offset(p, -((long)prevsz));
        sz += prevsz;

        if (p->fd == last_remainder) {
            islr = 1;
        } else {
            unlink(p, bck, fwd);
        }
    }

    if (!(inuse_bit_at_offset(next, nextsz))) {
        sz += nextsz;

        if (!islr && next->fd == last_remainder) {
            islr = 1;
            link_last_remainder(p);
        } else {
            unlink(next, bck, fwd);
        }
    }

    set_head(p, sz | PREV_INUSE);
    set_foot(p, sz);
    if (!islr) {
        frontlink(p, sz, idx, bck, fwd);
    }

    __malloc_unlock(self);
}

// cc: ee-gcc2.96 -O2 -G0
int _malloc_trim_r(Reent *reent_ptr, unsigned int pad)
{
    long top_size;     /* Amount of top-most memory */
    long extra;        /* Amount to release */
    char *current_brk; /* address returned by pre-check sbrk call */
    char *new_brk;     /* address returned by negative sbrk call */
    unsigned long pagesz = malloc_getpagesize;

    __malloc_lock(reent_ptr);
    top_size = chunksize(top);
    extra = ((top_size - pad - MINSIZE + (pagesz - 1)) / pagesz - 1) * pagesz;

    if (extra < (long)pagesz) { /* Not enough memory to release */
        __malloc_unlock(reent_ptr);
        return 0;
    } else {
        /* Test to make sure no one else called sbrk */
        current_brk = (char *)(_sbrk_r(reent_ptr, 0));
        if (current_brk != (char *)(top) + top_size) {
            __malloc_unlock(reent_ptr);
            return 0;
        } else {
            new_brk = (char *)(_sbrk_r(reent_ptr, -extra));
            if (new_brk == (char *)(-1)) { /* sbrk failed? */
                /* Try to figure out what we have */
                current_brk = (char *)(_sbrk_r(reent_ptr, 0));
                top_size = current_brk - (char *)top;
                if (top_size >= (long)MINSIZE) { /* if not, we are very very dead! */
                    __malloc_current_mallinfo.arena = current_brk - __malloc_sbrk_base;
                    set_head(top, top_size | PREV_INUSE);
                }
                __malloc_unlock(reent_ptr);
                return 0;
            } else {
                /* Success. Adjust top accordingly. */
                set_head(top, (top_size - extra) | PREV_INUSE);
                __malloc_current_mallinfo.arena -= extra;
                __malloc_unlock(reent_ptr);
                return 1;
            }
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
// formerly: Libc_Fseek
int fseek(register FILE *fp, long offset, int whence)
{
    struct _reent *ptr;
    fpos_t (*seekfn)(void *, fpos_t, int);
    fpos_t target, curoff;
    unsigned int n;
    struct stat st;
    int havepos;

    CHECK_INIT(fp);
    ptr = fp->_data;
    if (fp->_flags & 0x100 && fp->_flags & 0x8)
        fflush(fp);
    if ((seekfn = fp->_seek) == 0) {
        ptr->_errno = 29;
        return -1;
    }
    switch (whence) {
    case 1:
        fflush(fp);
        if (fp->_flags & 0x1000)
            curoff = fp->_offset;
        else {
            curoff = (*seekfn)(fp->_cookie, (fpos_t)0, 1);
            if (curoff == -1L)
                return -1;
        }
        if (fp->_flags & 0x4) {
            curoff -= fp->_r;
            if (HASUB(fp))
                curoff -= fp->_ur;
        } else if (fp->_flags & 0x8 && fp->_p != 0)
            curoff += fp->_p - fp->_bf._base;
        offset += curoff;
        whence = 0;
        havepos = 1;
        break;
    case 0:
    case 2:
        havepos = 0;
        break;
    default:
        ptr->_errno = 22;
        return -1;
    }

    if (fp->_bf._base == 0)
        Newlib_Smakebuf(fp);
    if (fp->_flags & (0x8 | 0x10 | 0x2 | 0x800))
        goto dumb;
    if ((fp->_flags & 0x400) == 0) {
        if (seekfn != Newlib_Sseek
            || fp->_file < 0
            || Newlib_FstatR(ptr, fp->_file, &st)
            || (st.st_mode & 0170000) != 0100000) {
            fp->_flags |= 0x800;
            goto dumb;
        }
        fp->_blksize = 1024;
        fp->_flags |= 0x400;
    }

    if (whence == 0)
        target = offset;
    else {
        if (Newlib_FstatR(ptr, fp->_file, &st))
            goto dumb;
        target = st.st_size + offset;
    }

    if (!havepos) {
        if (fp->_flags & 0x1000)
            curoff = fp->_offset;
        else {
            curoff = (*seekfn)(fp->_cookie, 0L, 1);
            if (curoff == POS_ERR)
                goto dumb;
        }
        curoff -= fp->_r;
        if (HASUB(fp))
            curoff -= fp->_ur;
    }

    if (HASUB(fp)) {
        curoff += fp->_r;
        n = fp->_up - fp->_bf._base;
        curoff -= n;
        n += fp->_ur;
    } else {
        n = fp->_p - fp->_bf._base;
        curoff -= n;
        n += fp->_r;
    }

    if ((fp->_flags & 0x2000) == 0 &&
        target >= curoff && target < curoff + n) {
        register int o = target - curoff;

        fp->_p = fp->_bf._base + o;
        fp->_r = n - o;
        if (HASUB(fp))
            FREEUB(fp);
        fp->_flags &= ~0x20;
        return 0;
    }

    curoff = target & ~(fp->_blksize - 1);
    if ((*seekfn)(fp->_cookie, curoff, 0) == POS_ERR)
        goto dumb;
    fp->_r = 0;
    if (HASUB(fp))
        FREEUB(fp);
    fp->_flags &= ~0x20;
    n = target - curoff;
    if (n) {
        if (__srefill(fp) || fp->_r < n)
            goto dumb;
        fp->_p += n;
        fp->_r -= n;
    }
    return 0;

dumb:
    if (fflush(fp) || (*seekfn)(fp->_cookie, offset, whence) == POS_ERR)
        return -1;
    if (HASUB(fp))
        FREEUB(fp);
    fp->_p = fp->_bf._base;
    fp->_r = 0;
    fp->_flags &= ~0x20;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int _fstat_r(Reent *ptr, int fd, struct stat *pstat)
{
    int ret;
    errno = 0;
    ret = fstat(fd, pstat);
    if (ret == -1) {
        if (errno != 0) {
            ptr->err = errno;
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
// formerly: Libc_Ftell
long ftell(register FILE_X * fp)
{
  long pos;

  CHECK_INIT (fp);

  if (fp->_seek == 0)
    {
      fp->_data->_errno = 29;
      return -1L;
    }

  fflush (fp);
  if (fp->_flags & 0x1000)
    pos = fp->_offset;
  else
    {
      pos = (*fp->_seek) (fp->_cookie, (long) 0, 1);
      if (pos == -1L)
	return pos;
    }
  if (fp->_flags & 0x0004)
    {
      pos -= fp->_r;
      if (HASUB (fp))
	pos -= fp->_ur;
    }
  else if (fp->_flags & 0x0008 && fp->_p != 0)
    {
      pos += fp->_p - fp->_bf_base;
    }

  return pos;
}

// cc: ee-gcc2.96 -O2 -G0
int __sfvwrite(Fil *fp, struct __suio *uio)
{
    unsigned int len;
    const char *p;
    struct __siov *iov;
    int w, s;
    char *nl;
    int nlknown, nldist;

    if ((len = uio->uio_resid) == 0) {
        return 0;
    }
    if (((fp->flags & __SWR) == 0 || fp->bf.base == 0) && __swsetup(fp)) {
        return EOF;
    }

    iov = uio->uio_iov;
    len = 0;
    w = 0;
    if (fp->flags & __SNBF) {
        do {
            GETIOV(;);
            w = (*fp->write)(fp->cookie, p, MIN(len, BUFSIZ));
            if (w <= 0) {
                goto err;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    } else if ((fp->flags & __SLBF) == 0) {
        do {
            GETIOV(;);
            w = fp->w;
            if (fp->flags & __SSTR) {
                if (len < w) {
                    w = len;
                }
                COPY(w);
                fp->w -= w;
                fp->p += w;
                w = len;
            } else if (fp->p > fp->bf.base && len > w) {
                COPY(w);
                fp->p += w;
                if (fflush(fp)) {
                    goto err;
                }
            } else if (len >= (w = fp->bf.size)) {
                w = (*fp->write)(fp->cookie, p, w);
                if (w <= 0) {
                    goto err;
                }
            } else {
                w = len;
                COPY(w);
                fp->w -= w;
                fp->p += w;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    } else {
        nlknown = 0;
        do {
            GETIOV(nlknown = 0);
            if (!nlknown) {
                nl = memchr((void *)p, '\n', len);
                nldist = nl ? nl + 1 - p : len + 1;
                nlknown = 1;
            }
            s = MIN(len, nldist);
            w = fp->w + fp->bf.size;
            if (fp->p > fp->bf.base && s > w) {
                COPY(w);
                fp->p += w;
                if (fflush(fp)) {
                    goto err;
                }
            } else if (s >= (w = fp->bf.size)) {
                w = (*fp->write)(fp->cookie, p, w);
                if (w <= 0) {
                    goto err;
                }
            } else {
                w = s;
                COPY(w);
                fp->w -= w;
                fp->p += w;
            }
            if ((nldist -= w) == 0) {
                if (fflush(fp)) {
                    goto err;
                }
                nlknown = 0;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    }
    return 0;

err:
    fp->flags |= __SERR;
    return EOF;
}

// cc: ee-gcc2.96 -O2 -G0
int _fwalk(Reent *ptr, int (*function)())
{
    Fil *fp;
    int n, ret = 0;
    Glue *g;

    for (g = &ptr->glue; g != 0; g = g->next)
        for (fp = g->iobs, n = g->niobs; --n >= 0; fp++)
            if (fp->flags != 0)
                ret |= function(fp);

    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
char *Newlib_FindenvR(void *reent_ptr, const char *name, int *offset)
{
    int len;
    char **p;
    const char *c;
    Newlib_EnvLock(reent_ptr);
    if (*D_00489440 == 0)
        return 0;
    c = name;
    len = 0;
    while (*c && *c != '=') {
        c++;
        len++;
    }
    for (p = *D_00489440; *p; ++p)
        if (!Libc_Strncmp(*p, name, len))
            if (*(c = *p + len) == '=') {
                *offset = p - *D_00489440;
                Newlib_EnvUnlock(reent_ptr);
                return (char *)(++c);
            }
    Newlib_EnvUnlock(reent_ptr);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
char *_setlocale_r(struct Reent *data, int category, const char *locale)
{
    static char lc_ctype[8] = "C";
    static char last_lc_ctype[8] = "C";

    if (locale == 0)
        goto no_check;
    if (strcmp(locale, "C") == 0)
        goto found;
    if (strcmp(locale, "") != 0)
        return 0;
found:
    data->current_category = category;
    data->current_locale = locale;
no_check:
    return "C";
}

// cc: ee-gcc2.96 -O2 -G0
long _lseek_r(Reent *ptr, int fd, long pos, int whence)
{
    long ret;
    errno = 0;
    ret = lseek(fd, pos, whence);
    if (ret == -1) {
        if (errno != 0) {
            ptr->err = errno;
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
void __smakebuf(Fil *fp)
{
    unsigned int size;
    int couldbetty;
    void *p;
    struct stat st;

    if (fp->flags & __SNBF) {
        fp->bf.base = fp->p = fp->nbuf;
        fp->bf.size = 1;
        return;
    }
    if (fp->file < 0 || _fstat_r(fp->data, fp->file, &st) < 0) {
        couldbetty = 0;
        size = BUFSIZ;
        fp->flags |= __SNPT;
    } else {
        couldbetty = (st.st_mode & S_IFMT) == S_IFCHR;
        size = BUFSIZ;
        if ((st.st_mode & S_IFMT) == S_IFREG && fp->seek == __sseek) {
            fp->blksize = size;
            fp->flags |= __SOPT;
        } else {
            fp->flags |= __SNPT;
        }
    }
    if ((p = _malloc_r(fp->data, size)) == 0) {
        fp->flags |= __SNBF;
        fp->bf.base = fp->p = fp->nbuf;
        fp->bf.size = 1;
        return;
    }
    fp->data->cleanup = (void *)_cleanup_r;
    fp->flags |= __SMOD;
    fp->bf.base = fp->p = (unsigned char *)p;
    fp->bf.size = size;
    if (couldbetty && isatty(fp->file)) {
        fp->flags |= __SLBF;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void* Newlib_MemalignR(struct _reent* reent_ptr, size_t alignment, size_t bytes)
{
    INTERNAL_SIZE_T nb;
    char* m;
    mchunkptr p;
    char* brk;
    mchunkptr newp;
    INTERNAL_SIZE_T newsize;
    INTERNAL_SIZE_T leadsize;
    mchunkptr remainder;
    long remainder_size;

    if (alignment <= MALLOC_ALIGNMENT) return _malloc_r(reent_ptr, bytes);

    if (alignment < MINSIZE) alignment = MINSIZE;

    nb = request2size(bytes);
    m = (char*)(_malloc_r(reent_ptr, nb + alignment + MINSIZE));

    if (m == 0) return 0;

    Newlib_MallocLock(reent_ptr);

    p = mem2chunk(m);

    if (Libgcc_Umoddi3((unsigned long)(m), alignment) != 0)
    {
        brk = (char*)mem2chunk(((unsigned long)(m + alignment - 1)) & -((signed) alignment));
        if ((long)(brk - (char*)(p)) < (long)MINSIZE) brk = brk + alignment;

        newp = (mchunkptr)brk;
        leadsize = brk - (char*)(p);
        newsize = chunksize(p) - leadsize;

        set_head(newp, newsize | PREV_INUSE);
        set_inuse_bit_at_offset(newp, newsize);
        set_head_size(p, leadsize);
        _free_r(reent_ptr, chunk2mem(p));
        p = newp;
    }

    remainder_size = long_sub_size_t(chunksize(p), nb);

    if (remainder_size >= (long)MINSIZE)
    {
        remainder = chunk_at_offset(p, nb);
        set_head(remainder, remainder_size | PREV_INUSE);
        set_head_size(p, nb);
        _free_r(reent_ptr, chunk2mem(remainder));
    }

    Newlib_MallocUnlock(reent_ptr);
    return chunk2mem(p);
}

// cc: ee-gcc2.96 -O2 -G0
static void malloc_extend_top(Reent *reent_ptr, INTERNAL_SIZE_T nb)
{
    char *brk;
    INTERNAL_SIZE_T front_misalign;
    INTERNAL_SIZE_T correction;
    char *new_brk;
    INTERNAL_SIZE_T top_size;

    mchunkptr old_top = top;
    INTERNAL_SIZE_T old_top_size = chunksize(old_top);
    char *old_end = (char *)(chunk_at_offset(old_top, old_top_size));

    INTERNAL_SIZE_T sbrk_size = nb + top_pad + MINSIZE;
    unsigned long pagesz = malloc_getpagesize;

    if (sbrk_base != (char *)(-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);

    brk = (char *)(MORECORE(sbrk_size));

    if (brk == (char *)(MORECORE_FAILURE) || (brk < old_end && old_top != initial_top))
        return;

    sbrked_mem += sbrk_size;

    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | PREV_INUSE);
    } else {
        if (sbrk_base == (char *)(-1))
            sbrk_base = brk;
        else
            sbrked_mem += brk - (char *)old_end;

        front_misalign = (POINTER_UINT)chunk2mem(brk) & MALLOC_ALIGN_MASK;
        if (front_misalign > 0) {
            correction = (MALLOC_ALIGNMENT)-front_misalign;
            brk += correction;
        } else
            correction = 0;

        correction += pagesz - ((POINTER_UINT)(brk + sbrk_size) & (pagesz - 1));

        new_brk = (char *)(MORECORE(correction));
        if (new_brk == (char *)(MORECORE_FAILURE))
            return;

        sbrked_mem += correction;

        top = (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | PREV_INUSE);

        if (old_top != initial_top) {
            if (old_top_size < MINSIZE) {
                set_head(top, PREV_INUSE);
                return;
            }

            old_top_size = (old_top_size - 3 * SIZE_SZ) & ~MALLOC_ALIGN_MASK;
            set_head_size(old_top, old_top_size);
            chunk_at_offset(old_top, old_top_size)->size = SIZE_SZ | PREV_INUSE;
            chunk_at_offset(old_top, old_top_size + SIZE_SZ)->size = SIZE_SZ | PREV_INUSE;
            if (old_top_size >= MINSIZE)
                _free_r(reent_ptr, chunk2mem(old_top));
        }
    }

    if ((unsigned long)sbrked_mem > (unsigned long)max_sbrked_mem)
        max_sbrked_mem = sbrked_mem;
    if ((unsigned long)(sbrked_mem) > (unsigned long)max_total_mem)
        max_total_mem = sbrked_mem;
}

// cc: ee-gcc2.96 -O2 -G0
void *_malloc_r(Reent *reent_ptr, int bytes)
{
    mchunkptr victim;
    INTERNAL_SIZE_T victim_size;
    int idx;
    mbinptr bin;
    mchunkptr remainder;
    long remainder_size;
    int remainder_index;
    unsigned long block;
    int startidx;
    mchunkptr fwd;
    mchunkptr bck;
    mbinptr q;

    INTERNAL_SIZE_T nb = request2size(bytes);

    __malloc_lock(reent_ptr);

    if (is_small_request(nb)) {
        idx = smallbin_index(nb);

        q = bin_at(idx);
        victim = last(q);

        if (victim != q) {
            victim_size = chunksize(victim);
            unlink(victim, bck, fwd);
            set_inuse_bit_at_offset(victim, victim_size);
            __malloc_unlock(reent_ptr);
            return chunk2mem(victim);
        }

        idx += 2;

    } else {
        idx = bin_index(nb);
        bin = bin_at(idx);

        for (victim = last(bin); victim != bin; victim = victim->bk) {
            victim_size = chunksize(victim);
            remainder_size = long_sub_size_t(victim_size, nb);

            if (remainder_size >= (long)MINSIZE) {
                --idx;
                break;
            }

            else if (remainder_size >= 0) {
                unlink(victim, bck, fwd);
                set_inuse_bit_at_offset(victim, victim_size);
                __malloc_unlock(reent_ptr);
                return chunk2mem(victim);
            }
        }

        ++idx;
    }

    if ((victim = last_remainder->fd) != last_remainder) {
        victim_size = chunksize(victim);
        remainder_size = long_sub_size_t(victim_size, nb);

        if (remainder_size >= (long)MINSIZE) {
            remainder = chunk_at_offset(victim, nb);
            set_head(victim, nb | PREV_INUSE);
            link_last_remainder(remainder);
            set_head(remainder, remainder_size | PREV_INUSE);
            set_foot(remainder, remainder_size);
            __malloc_unlock(reent_ptr);
            return chunk2mem(victim);
        }

        clear_last_remainder;

        if (remainder_size >= 0) {
            set_inuse_bit_at_offset(victim, victim_size);
            __malloc_unlock(reent_ptr);
            return chunk2mem(victim);
        }

        frontlink(victim, victim_size, remainder_index, bck, fwd);
    }

    if ((block = idx2binblock(idx)) <= binblocks) {
        if ((block & binblocks) == 0) {
            idx = (idx & ~(BINBLOCKWIDTH - 1)) + BINBLOCKWIDTH;
            block <<= 1;
            while ((block & binblocks) == 0) {
                idx += BINBLOCKWIDTH;
                block <<= 1;
            }
        }

        for (;;) {
            startidx = idx;
            q = bin = bin_at(idx);

            do {
                for (victim = last(bin); victim != bin; victim = victim->bk) {
                    victim_size = chunksize(victim);
                    remainder_size = long_sub_size_t(victim_size, nb);

                    if (remainder_size >= (long)MINSIZE) {
                        remainder = chunk_at_offset(victim, nb);
                        set_head(victim, nb | PREV_INUSE);
                        unlink(victim, bck, fwd);
                        link_last_remainder(remainder);
                        set_head(remainder, remainder_size | PREV_INUSE);
                        set_foot(remainder, remainder_size);
                        __malloc_unlock(reent_ptr);
                        return chunk2mem(victim);
                    }

                    else if (remainder_size >= 0) {
                        set_inuse_bit_at_offset(victim, victim_size);
                        unlink(victim, bck, fwd);
                        __malloc_unlock(reent_ptr);
                        return chunk2mem(victim);
                    }
                }

                bin = next_bin(bin);

                if (idx < MAX_SMALLBIN) {
                    bin = next_bin(bin);
                    ++idx;
                }
            } while ((++idx & (BINBLOCKWIDTH - 1)) != 0);

            do {
                if ((startidx & (BINBLOCKWIDTH - 1)) == 0) {
                    binblocks &= ~block;
                    break;
                }
                --startidx;
                q = prev_bin(q);
            } while (first(q) == q);

            if ((block <<= 1) <= binblocks && (block != 0)) {
                while ((block & binblocks) == 0) {
                    idx += BINBLOCKWIDTH;
                    block <<= 1;
                }
            } else
                break;
        }
    }

    remainder_size = long_sub_size_t(chunksize(top), nb);
    if (chunksize(top) < nb || remainder_size < (long)MINSIZE) {
        malloc_extend_top(reent_ptr, nb);
        remainder_size = long_sub_size_t(chunksize(top), nb);
        if (chunksize(top) < nb || remainder_size < (long)MINSIZE) {
            __malloc_unlock(reent_ptr);
            return 0;
        }
    }

    victim = top;
    set_head(victim, nb | PREV_INUSE);
    top = chunk_at_offset(victim, nb);
    set_head(top, remainder_size | PREV_INUSE);
    __malloc_unlock(reent_ptr);
    return chunk2mem(victim);
}

// cc: ee-gcc2.96 -O2 -G0
int _mbtowc_r(struct Reent *r, int *pwc, const char *s, int n, int *state)
{
    int dummy;
    int *p = &dummy;
    unsigned char *t = (unsigned char *)s;
    if (pwc != 0)
        p = pwc;
    if (t == 0)
        goto zero;
    if (n != 0)
        goto store;
    return -1;
zero:
    return 0;
store:
    *p = *t;
    return *t != 0;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_Balloc(Reent *ptr, int k)
{
    _Bigint *rv;
    int x;

    if (ptr->freelist == 0) {
        ptr->freelist = (_Bigint **)_calloc_r(ptr, 4, 16);
        if (ptr->freelist == 0) {
            return 0;
        }
    }
    rv = ptr->freelist[k];
    if (rv != 0) {
        ptr->freelist[k] = rv->_next;
    } else {
        x = 1 << k;
        rv = (_Bigint *)_calloc_r(ptr, 1, sizeof(_Bigint) + (x - 1) * sizeof(int));
        if (rv == 0) {
            return 0;
        }
        rv->_k = k;
        rv->_maxwds = x;
    }
    rv->_sign = rv->_wds = 0;
    return rv;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void _Bfree(Reent *ptr, _Bigint *v)
{
    if (v) {
        v->_next = ptr->freelist[v->_k];
        ptr->freelist[v->_k] = v;
    }
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_multadd(Reent *ptr, _Bigint *b, int m, int a)
{
    _Bigint *b1;
    unsigned int *x;
    unsigned int xi, y, z;
    int i, wds;

    wds = b->_wds;
    x = b->_x;
    i = 0;
    do {
        xi = *x;
        y = (xi & 0xFFFF) * m + a;
        z = (xi >> 16) * m + (y >> 16);
        a = (int)(z >> 16);
        *x++ = (z << 16) + (y & 0xFFFF);
    } while (++i < wds);
    if (a != 0) {
        if (wds >= b->_maxwds) {
            b1 = _Balloc(ptr, b->_k + 1);
            memcpy((char *)&b1->_sign, (char *)&b->_sign, b->_wds * 4 + 8);
            _Bfree(ptr, b);
            b = b1;
        }
        b->_x[wds++] = a;
        b->_wds = wds;
    }
    return b;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_s2b(Reent *ptr, const char *s, int nd0, int nd, unsigned int y9)
{
    _Bigint *b;
    int i, k;
    int x, y;

    x = (nd + 8) / 9;
    for (k = 0, y = 1; x > y; y <<= 1, k++)
        ;
    b = _Balloc(ptr, k);
    b->_x[0] = y9;
    b->_wds = 1;
    i = 9;
    if (9 < nd0) {
        s += 9;
        do
            b = _multadd(ptr, b, 10, *s++ - '0');
        while (++i < nd0);
        s++;
    } else
        s += 10;
    for (; i < nd; i++)
        b = _multadd(ptr, b, 10, *s++ - '0');
    return b;
}

// cc: ee-gcc2.96 -O2 -G0
int _lo0bits(unsigned int *y)
{
    unsigned int v = *y;
    int n;
    if (v & 7) {
        if (v & 1) {
            return 0;
        }
        if (v & 2) {
            *y = v >> 1;
            return 1;
        }
        *y = v >> 2;
        return 2;
    }
    n = 0;
    if ((v & 0xFFFF) == 0) {
        n = 0x10;
        v >>= 16;
    }
    if ((v & 0xFF) == 0) {
        n += 8;
        v >>= 8;
    }
    if ((v & 0xF) == 0) {
        n += 4;
        v >>= 4;
    }
    if ((v & 3) == 0) {
        n += 2;
        v >>= 2;
    }
    if (v & 1) {
        *y = v;
    } else {
        v >>= 1;
        n += 1;
        if (v == 0) {
            return 0x20;
        }
        *y = v;
    }
    return n;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_i2b(Reent *ptr, int i)
{
    _Bigint *b;

    b = _Balloc(ptr, 1);
    b->_x[0] = i;
    b->_wds = 1;
    return b;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_multiply(Reent *ptr, _Bigint *a, _Bigint *b)
{
    _Bigint *c;
    int k, wa, wb, wc;
    unsigned int carry, *x, *xa, *xae, *xb, *xbe, *xc, *xc0, y, z;
    unsigned int z2;

    if (a->_wds < b->_wds) {
        c = a;
        a = b;
        b = c;
    }
    k = a->_k;
    wa = a->_wds;
    wb = b->_wds;
    wc = wa + wb;
    if (wc > a->_maxwds) {
        k++;
    }
    c = _Balloc(ptr, k);
    for (x = c->_x, xa = x + wc; x < xa; x++) {
        *x = 0;
    }
    xa = a->_x;
    xae = xa + wa;
    xb = b->_x;
    xbe = xb + wb;
    xc0 = c->_x;
    for (; xb < xbe; xb++, xc0++) {
        if ((y = *xb & 0xFFFF) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            do {
                z = (*x & 0xFFFF) * y + (*xc & 0xFFFF) + carry;
                carry = z >> 16;
                z2 = (*x++ >> 16) * y + (*xc >> 16) + carry;
                carry = z2 >> 16;
                Storeinc(xc, z2, z);
            } while (x < xae);
            *xc = carry;
        }
        if ((y = *xb >> 16) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            z2 = *xc;
            do {
                z = (*x & 0xFFFF) * y + (*xc >> 16) + carry;
                carry = z >> 16;
                Storeinc(xc, z, z2);
                z2 = (*x++ >> 16) * y + (*xc & 0xFFFF) + carry;
                carry = z2 >> 16;
            } while (x < xae);
            *xc = z2;
        }
    }
    for (xc0 = c->_x, xc = xc0 + wc; wc > 0 && *--xc == 0; wc--) {
        ;
    }
    c->_wds = wc;
    return c;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_pow5mult(Reent *ptr, _Bigint *b, int k)
{
    _Bigint *b1;
    _Bigint *p5;
    _Bigint *p51;
    int i;
    static const int p05[3] = {5, 25, 125};

    i = k & 3;
    if (i != 0) {
        b = _multadd(ptr, b, p05[i - 1], 0);
    }
    k >>= 2;
    if (k == 0) {
        return b;
    }
    p5 = ptr->p5s;
    if (p5 == 0) {
        p5 = ptr->p5s = _i2b(ptr, 625);
        p5->_next = 0;
    }
    for (;;) {
        if (k & 1) {
            b1 = _multiply(ptr, b, p5);
            _Bfree(ptr, b);
            b = b1;
        }
        k >>= 1;
        if (k == 0) {
            break;
        }
        p51 = p5->_next;
        if (p51 == 0) {
            p51 = p5->_next = _multiply(ptr, p5, p5);
            p51->_next = 0;
        }
        p5 = p51;
    }
    return b;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_lshift(Reent *ptr, _Bigint *b, int k)
{
    int i, k1, n, n1;
    _Bigint *b1;
    unsigned int *x, *x1, *xe, z;

    n = k >> 5;
    k1 = b->_k;
    n1 = n + b->_wds + 1;
    for (i = b->_maxwds; n1 > i; i <<= 1) {
        k1++;
    }
    b1 = _Balloc(ptr, k1);
    x1 = b1->_x;
    for (i = 0; i < n; i++) {
        *x1++ = 0;
    }
    x = b->_x;
    xe = x + b->_wds;
    if (k &= 0x1F) {
        k1 = 32 - k;
        z = 0;
        do {
            *x1++ = *x << k | z;
            z = *x++ >> k1;
        } while (x < xe);
        if ((*x1 = z) != 0) {
            ++n1;
        }
    } else {
        do {
            *x1++ = *x++;
        } while (x < xe);
    }
    b1->_wds = n1 - 1;
    _Bfree(ptr, b);
    return b1;
}

// cc: ee-gcc2.96 -O2 -G0
int __mcmp(_Bigint *a, _Bigint *b)
{
    unsigned int *xa, *xa0, *xb, *xb0;
    int i, j;

    i = a->_wds;
    j = b->_wds;
    if (i -= j)
        return i;
    xa0 = a->_x;
    xa = xa0 + j;
    xb0 = b->_x;
    xb = xb0 + j;
    for (;;) {
        if (*--xa != *--xb)
            return *xa < *xb ? -1 : 1;
        if (xa <= xa0)
            break;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *__mdiff(Reent *ptr, _Bigint *a, _Bigint *b)
{
    _Bigint *c;
    int i, wa, wb;
    int borrow, y, z;
    unsigned int *xa, *xae, *xb, *xbe, *xc;

    i = __mcmp(a, b);
    if (i == 0) {
        c = _Balloc(ptr, 0);
        c->_wds = 1;
        c->_x[0] = 0;
        return c;
    }
    if (i < 0) {
        c = a;
        a = b;
        b = c;
        i = 1;
    } else {
        i = 0;
    }
    c = _Balloc(ptr, a->_k);
    c->_sign = i;
    wa = a->_wds;
    xa = a->_x;
    xae = xa + wa;
    wb = b->_wds;
    xb = b->_x;
    xbe = xb + wb;
    xc = c->_x;
    borrow = 0;
    do {
        y = (*xa & 0xFFFF) - (*xb & 0xFFFF) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) - (*xb++ >> 16) + borrow;
        borrow = z >> 16;
        Storeinc(xc, z, y);
    } while (xb < xbe);
    while (xa < xae) {
        y = (*xa & 0xFFFF) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) + borrow;
        borrow = z >> 16;
        Storeinc(xc, z, y);
    }
    while (*--xc == 0) {
        wa--;
    }
    c->_wds = wa;
    return c;
}

// cc: ee-gcc2.96 -O2 -G0
double Newlib_Ulp(double _x)
{
    int L;
    union double_union x, a;
    x.d = _x;
    L = (word0(x) & 0x7ff00000) - (53 - 1) * 0x100000;
    if (L > 0) {
        word0(a) = L;
        word1(a) = 0;
    } else {
        L = -L >> 20;
        if (L < 20) {
            word0(a) = 0x80000 >> L;
            word1(a) = 0;
        } else {
            word0(a) = 0;
            L -= 20;
            word1(a) = L >= 31 ? 1 : 1 << (31 - L);
        }
    }
    {
        /* asm label only (no instruction): stops delay-slot filling of the return move, as retail line notes did */
        register double r __asm__("$2") = a.d;
        __asm__ __volatile__("1:" : "+r"(r));
        return r;
    }
}

// cc: ee-gcc2.96 -O2 -G0
double _b2d(_Bigint *a, int *e)
{
    unsigned int *xa, *xa0, w, y, z;
    int k;
    MpDouble d;

    xa0 = a->_x;
    xa = xa0 + a->_wds;
    y = *--xa;
    k = _hi0bits(y);
    *e = 32 - k;
    if (k < 11) {
        word0(d) = 0x3FF00000 | y >> (11 - k);
        w = xa > xa0 ? *--xa : 0;
        word1(d) = y << (21 + k) | w >> (11 - k);
    } else {
        z = xa > xa0 ? *--xa : 0;
        k -= 11;
        if (k != 0) {
            word0(d) = 0x3FF00000 | y << k | z >> (32 - k);
            y = xa > xa0 ? *--xa : 0;
            word1(d) = z << k | y >> (32 - k);
        } else {
            word0(d) = 0x3FF00000 | y;
            word1(d) = z;
        }
    }
    return d.d;
}

// cc: ee-gcc2.96 -O2 -G0
_Bigint *_d2b(_reent *r, f64 d, s32 *e, s32 *bitsOut) {
    libcDoubleBits_t value;
    _Bigint *b;
    u32 highMantissa;
    u32 *limbs;
    s32 exponent;
    s32 trailingBits;
    s32 wordCount;

    b = _Balloc(r, 1);
    value.value = d;
    limbs = b->x;
    highMantissa = value.word[1] & 0xFFFFF;
    value.word[1] &= 0x7FFFFFFF;
    exponent = value.word[1] >> 20;
    if (exponent != 0) {
        highMantissa |= 0x100000;
    }
    /* Target-specific allocation aid: the real raw low-word snapshot uses
     * $5 only through the test and stack copy, before _lo0bits can clobber it.
     * This constrains reconstruction, not the historical source spelling. */
    {
        FAKEMATCH_ASM_REG(u32, rawLowWord, "$5") = value.word[0];
        FAKEMATCH_ASM_LIVE(rawLowWord);
        if (rawLowWord != 0) {
            u32 lowWord = rawLowWord;
            trailingBits = _lo0bits(&lowWord);
            if (trailingBits != 0) {
                limbs[0] = lowWord | (highMantissa << (32 - trailingBits));
                highMantissa >>= trailingBits;
            } else {
                limbs[0] = lowWord;
            }
            wordCount = b->wds = (limbs[1] = highMantissa) != 0 ? 2 : 1;
        } else {
            trailingBits = _lo0bits(&highMantissa) + 32;
            limbs[0] = highMantissa;
            wordCount = b->wds = 1;
        }
    }
    if (exponent != 0) {
        *e = (exponent + trailingBits) - 0x433;
        *bitsOut = 0x35 - trailingBits;
    } else {
        *e = trailingBits - 0x432;
        *bitsOut = (wordCount << 5) - _hi0bits(limbs[wordCount - 1]);
    }
    return b;
}

// cc: ee-gcc2.96 -O2 -G0
double Newlib_Ratio(_Bigint *a, _Bigint *b)
{
    union double_union da, db;
    int k, ka, kb;

    da.d = Newlib_B2d(a, &ka);
    db.d = Newlib_B2d(b, &kb);
    k = ka - kb + 32 * (a->_wds - b->_wds);
    if (k > 0)
        word0(da) += k * Exp_msk1;
    else {
        k = -k;
        word0(db) += k * Exp_msk1;
    }
    return SoftFloat_DoubleDivide(da.d, db.d);
}

// cc: ee-gcc2.96 -O2 -G0
double _mprec_log10(int dig)
{
    double v = 1.0;

    if (dig < 24) {
        return __mprec_tens[dig];
    }
    while (dig > 0) {
        v *= 10;
        dig--;
    }
    return v;
}

// cc: ee-gcc2.96 -O2 -G0
long _lseek_r(Reent *ptr, int fd, long pos, int whence)
{
    long ret;
    errno = 0;
    ret = lseek(fd, pos, whence);
    if (ret == -1) {
        if (errno != 0) {
            ptr->err = errno;
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int _printf_r(Reent *ptr, const char *fmt, ...)
{
    char *ap = (char *)__builtin_next_arg(fmt) - 0x30;
    return _vfprintf_r(ptr, ptr->out, fmt, ap);
}

// cc: ee-gcc2.96 -O2 -G0
int printf(const char *fmt, ...)
{
    void *args = (char *)__builtin_next_arg(fmt) - 0x38;
    int s = (int)_impure_ptr;
    *(int *)(*(int *)(s + 8) + 0x54) = s;
    return vfprintf(*(int *)(s + 8), fmt, args);
}

// cc: ee-gcc2.96 -O2 -G0
long _read_r(Reent *ptr, int fd, void *buf, int cnt)
{
    long ret;
    errno = 0;
    ret = read(fd, buf, cnt);
    if (ret == -1) {
        if (errno != 0) {
            ptr->err = errno;
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
void *_realloc_r(Reent *reent_ptr, void *oldmem, unsigned int bytes)
{
    INTERNAL_SIZE_T nb;

    mchunkptr oldp;
    INTERNAL_SIZE_T oldsize;

    mchunkptr newp;
    INTERNAL_SIZE_T newsize;
    void *newmem;

    mchunkptr next;
    INTERNAL_SIZE_T nextsize;

    mchunkptr prev;
    INTERNAL_SIZE_T prevsize;

    mchunkptr remainder;
    INTERNAL_SIZE_T remainder_size;

    mchunkptr bck;
    mchunkptr fwd;

    if (oldmem == 0)
        return _malloc_r(reent_ptr, bytes);

    __malloc_lock(reent_ptr);

    newp = oldp = mem2chunk(oldmem);
    newsize = oldsize = chunksize(oldp);

    nb = request2size(bytes);

    if ((long)(oldsize) < (long)(nb)) {
        next = chunk_at_offset(oldp, oldsize);
        if (next == top || !inuse(next)) {
            nextsize = chunksize(next);

            if (next == top) {
                if ((long)(nextsize + newsize) >= (long)(nb + MINSIZE)) {
                    newsize += nextsize;
                    top = chunk_at_offset(oldp, nb);
                    set_head(top, (newsize - nb) | PREV_INUSE);
                    set_head_size(oldp, nb);
                    __malloc_unlock(reent_ptr);
                    return chunk2mem(oldp);
                }
            }

            else if (((long)(nextsize + newsize) >= (long)(nb))) {
                unlink(next, bck, fwd);
                newsize += nextsize;
                goto split;
            }
        } else {
            next = 0;
            nextsize = 0;
        }

        if (!prev_inuse(oldp)) {
            prev = prev_chunk(oldp);
            prevsize = chunksize(prev);

            if (next != 0) {
                if (next == top) {
                    if ((long)(nextsize + prevsize + newsize) >= (long)(nb + MINSIZE)) {
                        unlink(prev, bck, fwd);
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = chunk2mem(newp);
                        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                        top = chunk_at_offset(newp, nb);
                        set_head(top, (newsize - nb) | PREV_INUSE);
                        set_head_size(newp, nb);
                        __malloc_unlock(reent_ptr);
                        return newmem;
                    }
                }

                else if (((long)(nextsize + prevsize + newsize) >= (long)(nb))) {
                    unlink(next, bck, fwd);
                    unlink(prev, bck, fwd);
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = chunk2mem(newp);
                    MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                    goto split;
                }
            }

            if (prev != 0 && (long)(prevsize + newsize) >= (long)nb) {
                unlink(prev, bck, fwd);
                newp = prev;
                newsize += prevsize;
                newmem = chunk2mem(newp);
                MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                goto split;
            }
        }

        newmem = _malloc_r(reent_ptr, bytes);

        if (newmem == 0) {
            __malloc_unlock(reent_ptr);
            return 0;
        }

        if ((newp = mem2chunk(newmem)) == next_chunk(oldp)) {
            newsize += chunksize(newp);
            newp = oldp;
            goto split;
        }

        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
        _free_r(reent_ptr, oldmem);
        __malloc_unlock(reent_ptr);
        return newmem;
    }

split:

    remainder_size = long_sub_size_t(newsize, nb);

    if (remainder_size >= (long)MINSIZE) {
        remainder = chunk_at_offset(newp, nb);
        set_head_size(newp, nb);
        set_head(remainder, remainder_size | PREV_INUSE);
        set_inuse_bit_at_offset(remainder, remainder_size);
        _free_r(reent_ptr, chunk2mem(remainder));
    } else {
        set_head_size(newp, newsize);
        set_inuse_bit_at_offset(newp, newsize);
    }

    __malloc_unlock(reent_ptr);
    return chunk2mem(newp);
}

// cc: ee-gcc2.96 -O2 -G0
int __srefill(Fil *fp)
{
    /* newlib's CHECK_INIT(fp), a do-while-zero macro wrapper */
    do {
        if (fp->data == 0)
            fp->data = _impure_ptr;
        if (!fp->data->sdidinit)
            __sinit(fp->data);
    } while (0);

    fp->r = 0;

    if (fp->flags & 0x20)
        return -1;

    if ((fp->flags & 0x4) == 0) {
        if ((fp->flags & 0x10) == 0)
            return -1;
        if (fp->flags & 0x8) {
            if (fflush(fp))
                return -1;
            fp->flags &= ~0x8;
            fp->w = 0;
            fp->lbfsize = 0;
        }
        fp->flags |= 0x4;
    } else {
        if (fp->ub.base != 0) {
            if (fp->ub.base != fp->ubuf)
                _free_r(fp->data, fp->ub.base);
            fp->ub.base = 0;
            if ((fp->r = fp->ur) != 0) {
                fp->p = fp->up;
                return 0;
            }
        }
    }

    if (fp->bf.base == 0)
        __smakebuf(fp);

    if (fp->flags & 3)
        _fwalk(fp->data, lflush);
    fp->p = fp->bf.base;
    fp->r = (*fp->read)(fp->cookie, (char *)fp->p, fp->bf.size);
    fp->flags &= ~0x2000;
    if (fp->r <= 0) {
        if (fp->r == 0)
            fp->flags |= 0x20;
        else {
            fp->r = 0;
            fp->flags |= 0x40;
        }
        return -1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int isinf(long long x)
{
    int lx, hx;
    do {
        lx = (int)x;
        hx = (int)(x >> 32);
    } while (0);
    hx &= 0x7fffffff;
    hx |= ((unsigned int)(lx | (-lx))) >> 31;
    hx = 0x7ff00000 - hx;
    return 1 - (int)(((unsigned int)(hx | (-hx))) >> 31);
}

// cc: ee-gcc2.96 -O2 -G0
int isnan(long long x)
{
    int lx, hx;
    do {
        lx = (int)x;
        hx = (int)(x >> 32);
    } while (0);
    hx &= 0x7fffffff;
    hx |= ((unsigned int)(lx | (-lx))) >> 31;
    hx = 0x7ff00000 - hx;
    do {
        return ((unsigned int)hx) >> 31;
    } while (0);
}

// cc: ee-gcc2.96 -O2 -G0
int _close_r(Reent *ptr, int fd)
{
    int ret;
    errno = 0;
    ret = close(fd);
    if (ret == -1) {
        if (errno != 0) {
            ptr->err = errno;
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int _sprintf_r(void *ptr, int str, int fmt, ...)
{
    char buf[0x60];
    char *va = (char *)__builtin_next_arg(fmt) - 40;
    int n;
    *(int *)(buf + 0x0) = str;
    *(int *)(buf + 0x8) = 0x7FFFFFFF;
    *(short *)(buf + 0xC) = 0x208;
    *(int *)(buf + 0x10) = str;
    *(int *)(buf + 0x14) = 0x7FFFFFFF;
    *(int *)(buf + 0x54) = (int)ptr;
    n = vfprintf(buf, fmt, va);
    *(char *)(*(int *)(buf + 0x0)) = 0;
    return n;
}

// cc: ee-gcc2.96 -O2 -G0
int sprintf(char *str, const char *fmt, ...)
{
    char buf[0x60];
    char *va = (char *)__builtin_next_arg(fmt) - 48;
    int n;
    *(int *)(buf + 0x0) = (int)str;
    *(int *)(buf + 0x8) = 0x7FFFFFFF;
    *(short *)(buf + 0xC) = 0x208;
    *(int *)(buf + 0x10) = (int)str;
    *(int *)(buf + 0x14) = 0x7FFFFFFF;
    *(int *)(buf + 0x54) = (int)_impure_ptr;
    n = vfprintf(buf, fmt, va);
    *(char *)(*(int *)(buf + 0x0)) = 0;
    return n;
}

// cc: ee-gcc2.96 -O2 -G0
int sscanf(const char *str, const char *fmt, ...)
{
    Fil f;
    char *va;
    f.flags = 4;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.r = strlen(str);
    f.read = eofread;
    f.ub.base = 0;
    f.lb.base = 0;
    f.data = _impure_ptr;
    va = (char *)__builtin_next_arg(fmt) - 48;
    return __svfscanf(&f, fmt, va);
}

// cc: ee-gcc2.96 -O2 -G0
int __sread(void *cookie, char *buf, int n)
{
    Fil *fp = (Fil *)cookie;
    int ret;

    ret = _read_r(fp->data, fp->file, buf, n);
    if (ret >= 0) {
        fp->offset += ret;
    } else {
        fp->flags &= ~__SOFF;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int __swrite(void *cookie, const char *buf, int n)
{
    Fil *fp = (Fil *)cookie;

    if (fp->flags & __SAPP) {
        (void)_lseek_r(fp->data, fp->file, 0, SEEK_END);
    }
    fp->flags &= ~__SOFF;
    return _write_r(fp->data, fp->file, buf, n);
}

// cc: ee-gcc2.96 -O2 -G0
long __sseek(void *cookie, long offset, int whence)
{
    Fil *fp = (Fil *)cookie;
    long ret;

    ret = _lseek_r(fp->data, fp->file, offset, whence);
    if (ret == -1L) {
        fp->flags &= ~__SOFF;
    } else {
        fp->flags |= __SOFF;
        fp->offset = ret;
    }
    return ret;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
char *strrchr(const char *s, int i)
{
    const char *last = 0;
    char c = i;

    while (*s) {
        if (*s == c) {
            last = s;
        }
        s++;
    }

    if (*s == c) {
        last = s;
    }

    return (char *)last;
}

// cc: ee-gcc2.96 -O2 -G0
int strtok_r(int str, int sep, int lastp)
{
    char *s = (char *)str;
    char *delim = (char *)sep;
    char **last = (char **)lastp;
    char *spanp;
    char *tok;
    int c;
    int sc;

    if (s == 0 && (s = *last) == 0) {
        return 0;
    }

cont:
    c = *s++;
    for (spanp = delim; (sc = *spanp++) != 0;) {
        if (c == sc) {
            goto cont;
        }
    }

    if (c == 0) {
        *last = 0;
        return 0;
    }
    tok = s - 1;

    for (;;) {
        c = *s++;
        spanp = delim;
        do {
            if ((sc = *spanp++) == c) {
                if (c == 0) {
                    s = 0;
                } else {
                    s[-1] = 0;
                }
                *last = s;
                return (int)tok;
            }
        } while (sc != 0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
long _strtol_r(struct _reent *rptr, const char *nptr, char **endptr, int base)
{
    register const char *s = nptr;
    register unsigned long acc;
    register int c;
    register unsigned long cutoff;
    register int neg = 0, any, cutlim;

    do {
        c = *s++;
    } while ((_ctype_ + 1)[c] & _S);
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0) {
        base = c == '0' ? 8 : 10;
    }

    cutoff = neg ? -(unsigned long)LONG_MIN : LONG_MAX;
    cutlim = cutoff % (unsigned long)base;
    cutoff /= (unsigned long)base;
    for (acc = 0, any = 0;; c = *s++) {
        if ((_ctype_ + 1)[c] & _N) {
            c -= '0';
        } else if ((_ctype_ + 1)[c] & (_U | _L)) {
            c -= ((_ctype_ + 1)[c] & _U) ? 'A' - 10 : 'a' - 10;
        } else {
            break;
        }
        if (c >= base) {
            break;
        }
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim)) {
            any = -1;
        } else {
            any = 1;
            acc *= base;
            acc += c;
        }
    }
    if (any < 0) {
        acc = neg ? LONG_MIN : LONG_MAX;
        rptr->_errno = ERANGE;
    } else if (neg) {
        acc = -acc;
    }
    if (endptr != 0) {
        *endptr = (char *)(any ? s - 1 : nptr);
    }
    return acc;
}

// cc: ee-gcc2.96 -O2 -G0
long strtol(const char *s, char **ptr, int base)
{
    return _strtol_r((struct _reent *)_impure_ptr, s, ptr, base);
}

// cc: ee-gcc2.96 -O2 -G0
unsigned long _strtoul_r(struct _reent *rptr, const char *nptr, char **endptr, int base)
{
    register const char *s = nptr;
    register unsigned long acc;
    register int c;
    register unsigned long cutoff;
    register int neg = 0, any, cutlim;

    do {
        c = *s++;
    } while ((_ctype_ + 1)[c] & _S);
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0) {
        base = c == '0' ? 8 : 10;
    }
    cutoff = ULONG_MAX / (unsigned long)base;
    cutlim = ULONG_MAX % (unsigned long)base;
    for (acc = 0, any = 0;; c = *s++) {
        if ((_ctype_ + 1)[c] & _N) {
            c -= '0';
        } else if ((_ctype_ + 1)[c] & (_U | _L)) {
            c -= ((_ctype_ + 1)[c] & _U) ? 'A' - 10 : 'a' - 10;
        } else {
            break;
        }
        if (c >= base) {
            break;
        }
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim)) {
            any = -1;
        } else {
            any = 1;
            acc *= base;
            acc += c;
        }
    }
    if (any < 0) {
        acc = ULONG_MAX;
        rptr->_errno = ERANGE;
    } else if (neg) {
        acc = -acc;
    }
    if (endptr != 0) {
        *endptr = (char *)(any ? s - 1 : nptr);
    }
    return acc;
}

// cc: ee-gcc2.96 -O2 -G0
long strtol(const char *s, char **ptr, int base)
{
    return _strtol_r((struct _reent *)_impure_ptr, s, ptr, base);
}

// cc: ee-gcc2.96 -O2 -G0
int __submore(Fil *fp)
{
    int i;
    unsigned char *p;

    if (fp->ub.base == fp->ubuf) {
        p = (unsigned char *)_malloc_r(fp->data, 0x400);
        if (p == 0)
            return -1;
        fp->ub.base = p;
        fp->ub.size = 0x400;
        p += 0x400 - 3;
        for (i = 3; --i >= 0;)
            p[i] = fp->ubuf[i];
        fp->p = p;
        return 0;
    }
    i = fp->ub.size;
    p = (unsigned char *)_realloc_r(fp->data, fp->ub.base, i << 1);
    if (p == 0)
        return -1;
    memcpy(p + i, p, i);
    fp->p = p + i;
    fp->ub.base = p;
    fp->ub.size = i << 1;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ungetc(int c, Fil *fp)
{
    if (c == -1)
        return -1;
    /* newlib's CHECK_INIT(fp), a do-while-zero macro wrapper */
    do {
        if (fp->data == 0)
            fp->data = _impure_ptr;
        if (fp->data->sdidinit == 0)
            __sinit(fp->data);
    } while (0);
    fp->flags &= ~0x20;
    if ((fp->flags & 4) == 0) {
        if ((fp->flags & 0x10) == 0)
            return -1;
        if (fp->flags & 8) {
            if (fflush(fp))
                return -1;
            fp->flags &= ~8;
            fp->w = 0;
            fp->lbfsize = 0;
        }
        fp->flags |= 4;
    }
    c = (unsigned char)c;
    if (fp->ub.base != 0) {
        if (fp->r >= fp->ub.size && __submore(fp))
            return -1;
        *--fp->p = c;
        fp->r += 1;
        return c;
    }
    if (fp->bf.base != 0 && fp->p > fp->bf.base && fp->p[-1] == c) {
        fp->p -= 1;
        fp->r += 1;
        return c;
    }
    fp->ur = fp->r;
    fp->up = fp->p;
    fp->ub.base = fp->ubuf;
    fp->ub.size = 3;
    fp->ubuf[2] = c;
    fp->p = &fp->ubuf[2];
    fp->r = 1;
    return c;
}

// cc: ee-gcc2.96 -O2 -G0
int __sprint(Fil *fp, struct __suio *uio)
{
    int err;

    if (uio->uio_resid == 0) {
        uio->uio_iovcnt = 0;
        return 0;
    }
    err = __sfvwrite(fp, uio);
    uio->uio_resid = 0;
    uio->uio_iovcnt = 0;
    return err;
}

// cc: ee-gcc2.96 -O2 -G0
int __sbprintf(Fil *fp, char *fmt, void *ap)
{
    Fil fake;
    unsigned char buf[0x400];
    int ret;

    /* copy the important variables */
    fake.data = fp->data;
    fake.flags = fp->flags & ~2;
    fake.file = fp->file;
    fake.cookie = fp->cookie;
    fake.write = fp->write;

    /* set up the buffer */
    fake.bf.base = fake.p = (char *)buf;
    fake.bf.size = fake.w = sizeof(buf);
    fake.lbfsize = 0;

    /* do the work, then copy any error status */
    ret = vfiprintf((char *)&fake, fmt, ap);
    if (ret >= 0 && fflush(&fake)) {
        ret = -1;
    }
    if (fake.flags & 0x40) {
        fp->flags |= 0x40;
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int vfiprintf(char *fp, char *fmt0, void *ap)
{
    /* newlib's CHECK_INIT(fp), a do-while-zero macro wrapper */
    do {
        if (*(Reent **)(fp + 0x54) == 0)
            *(Reent **)(fp + 0x54) = _impure_ptr;
        if ((*(Reent **)(fp + 0x54))->sdidinit == 0)
            __sinit(*(Reent **)(fp + 0x54));
    } while (0);
    return _vfiprintf_r(*(Reent **)(fp + 0x54), (Fil *)fp, fmt0, ap);
}

// cc: ee-gcc2.96 -O2 -G0
char *__sccl(char *tab, char *fmt)
{
    int c;
    int n;
    int v;

    c = *fmt++;
    if (c == '^') {
        v = 1;
        c = *fmt++;
    } else {
        v = 0;
    }

    for (n = 0; n < 256; n++) {
        tab[n] = v;
    }
    if (c == 0) {
        return fmt - 1;
    }

    v = 1 - v;
    for (;;) {
        tab[c] = v;
    doswitch:
        n = *fmt++;
        switch (n) {
        case 0:
            return fmt - 1;

        case '-':
            n = *fmt;
            if (n == ']' || n < c) {
                c = '-';
                break;
            }
            fmt++;
            do {
                tab[++c] = v;
            } while (c < n);
            goto doswitch;

        case ']':
            return fmt;

        default:
            c = n;
            break;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
int vsprintf(char *out, const char *fmt, char *ap)
{
    char s[0x60];
    int n;
    *(void **)(s + 0x0) = out;
    *(int *)(s + 0x8) = 0x7FFFFFFF;
    *(short *)(s + 0xC) = 0x208;
    *(void **)(s + 0x10) = out;
    *(int *)(s + 0x14) = 0x7FFFFFFF;
    *(int *)(s + 0x54) = (int)_impure_ptr;
    n = vfprintf(s, fmt, ap);
    *(char *)(*(void **)(s + 0x0)) = 0;
    return n;
}

// cc: ee-gcc2.96 -O2 -G0
long _read_r(Reent *ptr, int fd, void *buf, int cnt)
{
    long ret;
    errno = 0;
    ret = read(fd, buf, cnt);
    if (ret == -1) {
        if (errno != 0) {
            ptr->err = errno;
        }
    }
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int __swsetup(Fil *fp)
{
    do {
        if (fp->data == 0) {
            fp->data = _impure_ptr;
        }
        if (!fp->data->sdidinit) {
            __sinit(fp->data);
        }
    } while (0);

    if ((fp->flags & 8) == 0) {
        if ((fp->flags & 0x10) == 0) {
            return -1;
        }
        if (fp->flags & 4) {
            if (fp->ub.base != 0) {
                if (fp->ub.base != fp->ubuf) {
                    _free_r(fp->data, fp->ub.base);
                }
                fp->ub.base = 0;
            }
            fp->flags &= ~0x24;
            fp->r = 0;
            fp->p = fp->bf.base;
        }
        fp->flags |= 8;
    }

    if (fp->bf.base == 0) {
        __smakebuf(fp);
    }
    if (fp->flags & 1) {
        fp->w = 0;
        fp->lbfsize = -fp->bf.size;
    } else {
        fp->w = (fp->flags & 2) ? 0 : fp->bf.size;
    }
    return 0;
}
