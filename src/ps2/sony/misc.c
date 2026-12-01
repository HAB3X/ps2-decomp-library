/* misc: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void cdvd_exit(void)
{
    int oldstat;

    if (D_003F8654) {
        D_003F86A0 = -1;
        SignalSema(*(volatile int *)&D_003F8660);
    }
    DeleteSema(D_003F8668);
    DeleteSema(D_003F866C);
    DeleteSema(D_003F8670);
    DeleteSema(D_003F8660);
    oldstat = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (oldstat)
        EIntr();
}

// cc: ee-gcc2.9-991111 -O2 -G0
void _sceCd_Poff_Intr(void)
{
    void *oldgp;

    if (D_0077C3C8 != 0) {
        if (D_003F8664 == 0) {
            GH_SWAPGP_MEM(oldgp, D_0077C3CC);
            D_0077C3C8(D_0077C3D0);
            GH_PUTGP(oldgp);
        }
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
int PowerOffCB(void)
{
    int oldstat;

    D_003F8664 = 1;
    oldstat = DIntr();
    func_003B2488(0x80000012, _sceCd_Poff_Intr, 0);
    if (oldstat)
        EIntr();
    D_003F8664 = 0;
    D_003F8688 = 1;
    return 1;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_00398DA0(int mode)
{
    if (mode == 0) {
        if (D_003F8640[4] > 0)
            func_003B1F28(D_0045E2A0);
        while (D_003F8674 || sceSifCheckStatRpc(&D_003F9810))
            DelayThread(4000);
        return 0;
    }
    if (D_003F8674 || sceSifCheckStatRpc(&D_003F9810))
        return 1;
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int sceCdSyncS(int mode)
{
    if (mode == 0) {
        if (D_003F8640[4] > 0)
            func_003B1F28(D_0045E2B0);
        while (sceSifCheckStatRpc(&D_003FA1C0))
            DelayThread(4000);
        return 0;
    }
    return sceSifCheckStatRpc(&D_003FA1C0);
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_00399BD8(int media)
{
    int *sd = D_003F9C80;

    int r;

    if (!func_00398EB0(0x22))
        return 0;
    D_003F9C80[0] = media;
    func_003B2850(sd, 4);

    if (func_003B3128(&D_003FA1C0, D_003FA1E8, 0, sd, D_003FA1EC,
                      D_003F9840, D_003FA1F0, 0, 0) < 0) {
        SignalSema(D_003F866C);
        return 0;
    }
    r = *(int *)((u_int)D_003F9840 | 0x20000000);
    SignalSema(D_003F866C);
    return r;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
unsigned int CheckAddress(unsigned int addr)
{
    if ((addr >> 28) == 7) {
        addr &= 0xFFFFFFF;
        addr |= 0x80000000;
    }
    return addr;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void func_003970C8(char *p, int n) {
    int i;

    for (i = n - 1; i != -1; i--) {
        *p = 0;
        p++;
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
int sceDmaGetChan(unsigned int i)
{
    if (i < 0xA) {
        return *(int *)(i * 4 + (int)&D_003F8580[4]);
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int func_00397128(int mode)
{
    sceDmaEnv env;
    int i;
    int old;

    old = D_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (D_0045DFE0[i] != 0) {
            volatile unsigned int *p = D_003F8590[i];

            p[0x80 / 4] = 0;
            p[0x00 / 4] = 0;
            p[0x30 / 4] = 0;
            p[0x10 / 4] = 0;
            p[0x50 / 4] = 0;
            p[0x40 / 4] = 0;
        }
    }
    D_STAT = 0xFF1F;
    D_STAT = D_STAT & 0xFF1F0000;
    func_003970C8(&env, 0x14);
    sceDmaPutEnv(&env);
    if (mode == 1)
        D_CTRL = D_CTRL | 1;
    return old;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceDmaPutEnv(sceDmaEnv *env)
{
    u_int ctrl;
    u_int pcr;
    u_int sqwc;
    u_int rbor;
    u_int rbsr;

    ctrl = D_CTRL;
    pcr = D_PCR;
    sqwc = D_SQWC;
    rbor = D_RBOR;
    rbsr = D_RBSR;
    if (env->sts >= 10)
        return -1;
    if (env->std >= 10)
        return -2;
    if (env->mfd >= 10)
        return -3;
    if (env->rcycle >= 7)
        return -4;
    ctrl = (ctrl & ~0x30) | (D_0045E008[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (D_0045E018[env->std] << 6);
    ctrl = (ctrl & ~0xC) | (D_0045E028[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (u_int)env->rbadr;
    rbsr = env->rbmsk;
    D_CTRL = ctrl;
    D_PCR = pcr;
    D_SQWC = sqwc;
    D_RBOR = rbor;
    D_RBSR = rbsr;
    D_0077C090 = *env;
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void sceDmaSend(sceDmaChan *chan, void *tag)
{
    unsigned int addr = CheckAddress((unsigned int)tag);
    WaitDma(chan);
    if ((unsigned int)chan->tadr != 0xFFFFFFFFU)
        chan->tadr = (void *)addr;
    chan->qwc = 0;
    chan->chcr = (chan->chcr & ~0xC) | 0x105;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void sceDmaSendN(sceDmaChan *chan, void *addr, int qwc)
{
    unsigned int src = CheckAddress((unsigned int)addr);
    WaitDma(chan);
    if ((unsigned int)chan->madr != 0xFFFFFFFFU)
        chan->madr = (void *)src;
    chan->qwc = qwc;
    chan->chcr = (chan->chcr & ~0xC) | 0x101;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void sceDmaRecvN(sceDmaChan *chan, void *addr, int qwc) {
    unsigned int dst = CheckAddress((unsigned int)addr);
    int chcr;
    WaitDma(chan);
    if ((unsigned int)chan->madr != 0xFFFFFFFFU)
        chan->madr = (void *)dst;
    chan->qwc = qwc;
    chcr = chan->chcr & ~0xC;   /* normal mode */
    chan->chcr = (chcr & ~1) | 0x100; /* into memory, start */
}

// cc: ee-gcc2.9-991111 -O2 -G0
int sceDmaSync(volatile sceDmaChan *chan, int mode, int timeout)
{
    if (mode == 1) {
        unsigned int chcr = chan->chcr;  /* STR, bit 8, is read with a logical shift */
        return (chcr >> 8) & 1;
    }
    WaitDma(chan);
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
unsigned int sceDmaPause(volatile sceDmaChan *chan)
{
    int oldstat;
    unsigned int en;
    unsigned int chcr;

    oldstat = DIntr();
    en = D_ENABLER;
    if (!(en & 0x10000)) {
        D_ENABLEW = en | 0x10000;
    }
    D_CTRL;
    chcr = chan->chcr;
    chan->chcr = chcr & 0xFFFFFEFF;
    D_ENABLEW = en;
    if (oldstat) {
        EIntr();
    }
    return chcr;
}

// cc: ee-gcc2.96 -O2 -G0
void func_003970C8(char *p, int n) {
    int i;

    for (i = n - 1; i != -1; i--) {
        *p = 0;
        p++;
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
void *calloc(unsigned int n, unsigned int size)
{
    void *result;

    __malloc_lock(_REENT);
    result = _calloc_r(_REENT, n, size);
    __malloc_unlock(_REENT);
    return result;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
void exit(int code)
{
    struct _atexit *p;
    int n;

    for (p = _REENT->_atexit; p; p = p->_next) {
        for (n = p->_ind; --n >= 0;) {
            (*p->_fns[n])();
        }
    }
    if (_REENT->__cleanup) {
        (*_REENT->__cleanup)(_REENT);
    }
    _exit(code);
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
void std(FILE *ptr, int flags, int file, struct _reent *data)
{
    ptr->_p = 0;
    ptr->_r = 0;
    ptr->_w = 0;
    ptr->_flags = flags;
    ptr->_file = file;
    ptr->_bf._base = 0;
    ptr->_bf._size = 0;
    ptr->_lbfsize = 0;
    ptr->_cookie = ptr;
    ptr->_read = __sread;
    ptr->_write = __swrite;
    ptr->_seek = __sseek;
    ptr->_close = __sclose;
    ptr->_data = data;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
void __sinit(struct _reent *s)
{
    s->__cleanup = _cleanup_r;
    s->__sdidinit = 1;
    std(&s->__sf[0], __SRD, 0, s);
    std(&s->__sf[1], __SWR | __SLBF, 1, s);
    std(&s->__sf[2], __SWR | __SNBF, 2, s);
    s->__sglue._next = 0;
    s->__sglue._niobs = 3;
    s->__sglue._iobs = s->__sf;
}

// cc: ee-gcc2.96 -O2 -G0
int iosSPrintf(char *buf, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    return vsprintf(buf, fmt, ap);
}

// cc: ee-gcc2.96 -O2 -G0
unsigned int fwrite(const void *buf, unsigned int size, unsigned int count, FILE *fp)
{
  unsigned int n;
  struct __suio uio;
  struct __siov iov;

  iov._iov_base = (void *) buf;
  uio.uio_resid = iov._iov_len = n = count * size;
  uio.uio_iov = &iov;
  uio.uio_iovcnt = 1;

  /*
   * The usual case is success (__sfvwrite returns 0);
   * skip the divide if this happens, since divides are
   * generally slow and since this occurs whenever size==0.
   */

  if (__sfvwrite (fp, &uio) == 0)
    return count;
  return (n - uio.uio_resid) / size;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
char *getenv(const char *name)
{
    int offset;

    return _findenv_r(_REENT, name, &offset);
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
void *calloc(unsigned int n, unsigned int size)
{
    void *result;

    __malloc_lock(_REENT);
    result = _calloc_r(_REENT, n, size);
    __malloc_unlock(_REENT);
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
void *func_003A7C70(unsigned int n)
{
    void *r;
    __malloc_lock(D_003FA62C);
    r = func_003AC2F8(D_003FA62C, n);
    __malloc_unlock(D_003FA62C);
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
void UpdateGlobalPtrWithParam_3A7CC0(void *p) {
    __malloc_lock(D_003FA62C);
    func_003ACA28(D_003FA62C, p);
    __malloc_unlock(D_003FA62C);
}

// cc: ee-gcc2.96 -O2 -G0
void __malloc_lock(void *r)
{
    int tid;

    tid = GetThreadId();
    if (D_003FA990 == tid) {
        D_003FA994++;
        return;
    }
    WaitSema(D_003FAF18);
    D_003FA990 = tid;
    D_003FA994++;
}

// cc: ee-gcc2.96 -O2 -G0
void isysObjSignalSema(void)
{
    int *p = &D_00040D60;
    if (--*p == 0) {
        D_00040D5C = -1;
        SignalSema(B_000BF6CC);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int func_003AEB38(unsigned int x) {
    int k = 0;
    if (!(x & 0xffff0000)) { k = 16; x <<= 16; }
    if (!(x & 0xff000000)) { k += 8;  x <<= 8; }
    if (!(x & 0xf0000000)) { k += 4;  x <<= 4; }
    if (!(x & 0xc0000000)) { k += 2;  x <<= 2; }
    if (!(x & 0x80000000)) {
        k++;
        if (!(x & 0x40000000)) return 32;
    }
    return k;
}

// cc: ee-gcc2.96 -O2 -G0
void qsort(void *a, size_t n, size_t es, cmp_t *cmp)
{
    char *pa, *pb, *pc, *pd, *pl, *pm, *pn;
    int d, r, swaptype, swap_cnt;

loop:
    SWAPINIT(a, es);
    swap_cnt = 0;
    if (n < 7) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es)
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es)
                swap(pl, pl - es);
        return;
    }
    pm = (char *)a + (n / 2) * es;
    if (n > 7) {
        pl = a;
        pn = (char *)a + (n - 1) * es;
        if (n > 40) {
            d = (n / 8) * es;
            pl = med3(pl, pl + d, pl + 2 * d, cmp);
            pm = med3(pm - d, pm, pm + d, cmp);
            pn = med3(pn - 2 * d, pn - d, pn, cmp);
        }
        pm = med3(pl, pm, pn, cmp);
    }
    swap(a, pm);
    pa = pb = (char *)a + es;

    pc = pd = (char *)a + (n - 1) * es;
    for (;;) {
        while (pb <= pc && (r = cmp(pb, a)) <= 0) {
            if (r == 0) {
                swap_cnt = 1;
                swap(pa, pb);
                pa += es;
            }
            pb += es;
        }
        while (pb <= pc && (r = cmp(pc, a)) >= 0) {
            if (r == 0) {
                swap_cnt = 1;
                swap(pc, pd);
                pd -= es;
            }
            pc -= es;
        }
        if (pb > pc)
            break;
        swap(pb, pc);
        swap_cnt = 1;
        pb += es;
        pc -= es;
    }
    if (swap_cnt == 0) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es)
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es)
                swap(pl, pl - es);
        return;
    }

    pn = (char *)a + n * es;
    r = min(pa - (char *)a, pb - pa);
    vecswap(a, pb - r, r);
    r = min(pd - pc, pn - pd - es);
    vecswap(pb, pn - r, r);
    if ((r = pb - pa) > es)
        qsort(a, r / es, es, cmp);
    if ((r = pd - pc) > es) {
        a = pn - r;
        n = r / es;
        goto loop;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int rand(void)
{
    Reent *r = _impure_ptr;
    r->next = r->next * 0x5851F42D4C957F2DUL + 1;
    return (int)((r->next >> 32) & 0x7FFFFFFF);
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
void *calloc(unsigned int n, unsigned int size)
{
    void *result;

    __malloc_lock(_REENT);
    result = _calloc_r(_REENT, n, size);
    __malloc_unlock(_REENT);
    return result;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
int lflush(FILE *fp)
{
    if ((fp->_flags & (__SLBF | __SWR)) == (__SLBF | __SWR)) {
        return fflush(fp);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
float copysignf(float x, float y)
{
    unsigned int ix, iy;

    GET_FLOAT_WORD(ix, x);
    GET_FLOAT_WORD(iy, y);
    SET_FLOAT_WORD(x, (ix & 0x7fffffff) | (iy & 0x80000000));
    return x;
}

// cc: ee-gcc2.96 -O2 -G0
float scalbnf(float x, int n)
{
    int k, ix;
    unsigned int hx;

    GET_FLOAT_WORD(ix, x);
    hx = ix & 0x7fffffff;
    k = hx >> 23; /* extract exponent */
    if (hx < 0x00800000) {
        return x;
    }
    k = k + n;
    if (k > 0xff) {
        return huge * copysignf(huge, x); /* overflow */
    }
    if (k > 0) {
        /* normal result */
        SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
        return x;
    }
    if (n > 50000) {
        /* in case integer overflow in n+k */
        return huge * copysignf(huge, x); /* overflow */
    } else {
        return tiny * copysignf(tiny, x); /* underflow */
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
int strcasecmp(const char *s1, const char *s2)
{
  while (*s1 != '\0' && tolower(*s1) == tolower(*s2))
    {
      s1++;
      s2++;
    }

  return tolower(*(unsigned char *) s1) - tolower(*(unsigned char *) s2);
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
unsigned int strcspn(const char *string, const char *reject) {
    const char *start = string;
    const char *candidate;

    while (*string) {
        for (candidate = reject; *candidate; candidate++) {
            if (*string == *candidate) {
                break;
            }
        }
        if (*candidate) {
            break;
        }
        string++;
    }
    return string - start;
}

// cc: ee-gcc2.96 -O2 -G0
char *strstr(const char *searchstring, const char *compare)
{
    if (*searchstring == 0) {
        if (*compare) {
            return (char *)0;
        }
        return (char *)searchstring;
    }

    while (*searchstring) {
        size_t i;
        i = 0;

        while (1) {
            if (compare[i] == 0) {
                return (char *)searchstring;
            }

            if (compare[i] != searchstring[i]) {
                break;
            }
            i++;
        }
        searchstring++;
    }

    return (char *)0;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
float strtodf(const char *s00, char **se)
{
  return strtod (s00, se);
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
char * cvt(struct _reent *data, double value, int ndigits, int flags, char *sign, int *decpt, int ch, int *length)
{
        int mode, dsgn;
        char *digits, *bp, *rve;
        union double_union tmp;
        if (ch == 'f') {
                mode = 3;
        } else {
                if (ch == 'e' || ch == 'E') {
                        ndigits++;
                }
                mode = 2;
        }
        tmp.d = value;
        if ((tmp.i[1]) & ((__uint32_t)0x80000000L)) {
                value = -value;
                *sign = '-';
        } else
                *sign = '\000';
        digits = _dtoa_r(data, value, mode, ndigits, decpt, &dsgn, &rve);
        if ((ch != 'g' && ch != 'G') || flags & 0x001) {
                bp = digits + ndigits;
                if (ch == 'f') {
                        if (*digits == '0' && value)
                                *decpt = -ndigits + 1;
                        bp += *decpt;
                }
                if (value == 0)
                        rve = bp;
                while (rve < bp)
                        *rve++ = '0';
        }
        *length = rve - digits;
        return (digits);
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
int exponent(char *p0, int exp, int fmtch)
{
        register char *p, *t;
        char expbuf[308];
        p = p0;
        *p++ = fmtch;
        if (exp < 0) {
                exp = -exp;
                *p++ = '-';
        }
        else
                *p++ = '+';
        t = expbuf + 308;
        if (exp > 9) {
                do {
                        *--t = ((exp % 10) + '0');
                } while ((exp /= 10) > 9);
                *--t = ((exp) + '0');
                for (; t < expbuf + 308; *p++ = *t++);
        }
        else {
                *p++ = '0';
                *p++ = ((exp) + '0');
        }
        return (p - p0);
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
int __svfscanf(register FILE *fp, char const *fmt0, va_list ap)
{
  register char *fmt = (char *) fmt0;
  register int c;
  register size_t width;
  register char *p;
  register int n;
  register int flags;
  register char *p0;
  int nassigned;
  int nread;
  int base = 0;
  int nbytes = 1;
  wchar_t wc;
  unsigned long (*ccfn) () = 0;
  char ccltab[256];
  char buf[(308+39+3)];
  char *lptr;
  short *sp;
  int *ip;
  float *flp;
  long double *ldp;
  double *dp;
  long *lp;
  nassigned = 0;
  nread = 0;
  for (;;)
    {
      wc = *fmt;
      fmt += nbytes;
      if (wc == 0)
        return nassigned;
      if (nbytes == 1 && ((_ctype_+1)[(unsigned)(wc)]&010))
        {
          for (;;)
            {
              if ((fp->_r <= 0 && __srefill(fp)))
                return nassigned;
              if (!((_ctype_+1)[(unsigned)(*fp->_p)]&010))
                break;
              nread++, fp->_r--, fp->_p++;
            }
          continue;
        }
      if (wc != '%')
        goto literal;
      width = 0;
      flags = 0;
    again:
      c = *fmt++;
      switch (c)
        {
        case '%':
        literal:
          lptr = fmt - nbytes;
          for (n = 0; n < nbytes; ++n)
            {
              if ((fp->_r <= 0 && __srefill(fp)))
                goto input_failure;
              if (*fp->_p != *lptr)
                goto match_failure;
              fp->_r--, fp->_p++;
              nread++;
              ++lptr;
            }
          continue;
        case '*':
          flags |= 0x08;
          goto again;
        case 'l':
          flags |= 0x01;
          goto again;
        case 'L':
          flags |= 0x02;
          goto again;
        case 'h':
          flags |= 0x04;
          goto again;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
          width = width * 10 + c - '0';
          goto again;
        case 'D':
          flags |= 0x01;
        case 'd':
          c = 3;
          ccfn = (unsigned long (*)())strtol;
          base = 10;
          break;
        case 'i':
          c = 3;
          ccfn = (unsigned long (*)())strtol;
          base = 0;
          break;
        case 'O':
          flags |= 0x01;
        case 'o':
          c = 3;
          ccfn = strtoul;
          base = 8;
          break;
        case 'u':
          c = 3;
          ccfn = strtoul;
          base = 10;
          break;
        case 'X':
        case 'x':
          flags |= 0x100;
          c = 3;
          ccfn = strtoul;
          base = 16;
          break;
        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
          c = 4;
          break;
        case 's':
          c = 2;
          break;
        case '[':
          fmt = __sccl (ccltab, fmt);
          flags |= 0x20;
          c = 1;
          break;
        case 'c':
          flags |= 0x20;
          c = 0;
          break;
        case 'p':
          flags |= 0x10 | 0x100;
          c = 3;
          ccfn = strtoul;
          base = 16;
          break;
        case 'n':
          if (flags & 0x08)
            continue;
          if (flags & 0x04)
            {
              sp = __builtin_va_arg((ap), short *);
              *sp = nread;
            }
          else if (flags & 0x01)
            {
              lp = __builtin_va_arg((ap), long *);
              *lp = nread;
            }
          else
            {
              ip = __builtin_va_arg((ap), int *);
              *ip = nread;
            }
          continue;
        case '\0':
          return (-1);
        default:
          if (((_ctype_+1)[(unsigned)(c)]&01))
            flags |= 0x01;
          c = 3;
          ccfn = (unsigned long (*)())strtol;
          base = 10;
          break;
        }
      if ((fp->_r <= 0 && __srefill(fp)))
        goto input_failure;
      if ((flags & 0x20) == 0)
        {
          while (((_ctype_+1)[(unsigned)(*fp->_p)]&010))
            {
              nread++;
              if (--fp->_r > 0)
                fp->_p++;
              else
              if (__srefill (fp))
                goto input_failure;
            }
        }
      switch (c)
        {
        case 0:
          if (width == 0)
            width = 1;
          if (flags & 0x08)
            {
              size_t sum = 0;
              for (;;)
                {
                  if ((n = fp->_r) < width)
                    {
                      sum += n;
                      width -= n;
                      fp->_p += n;
                      if (__srefill (fp))
                        {
                          if (sum == 0)
                            goto input_failure;
                          break;
                        }
                    }
                  else
                    {
                      sum += width;
                      fp->_r -= width;
                      fp->_p += width;
                      break;
                    }
                }
              nread += sum;
            }
          else
            {
              size_t r = fread ((void *) __builtin_va_arg((ap), char *), 1, width, fp);
              if (r == 0)
                goto input_failure;
              nread += r;
              nassigned++;
            }
          break;
        case 1:
          if (width == 0)
            width = ~0;
          if (flags & 0x08)
            {
              n = 0;
              while (ccltab[*fp->_p])
                {
                  n++, fp->_r--, fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    {
                      if (n == 0)
                        goto input_failure;
                      break;
                    }
                }
              if (n == 0)
                goto match_failure;
            }
          else
            {
              p0 = p = __builtin_va_arg((ap), char *);
              while (ccltab[*fp->_p])
                {
                  fp->_r--;
                  *p++ = *fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    {
                      if (p == p0)
                        goto input_failure;
                      break;
                    }
                }
              n = p - p0;
              if (n == 0)
                goto match_failure;
              *p = 0;
              nassigned++;
            }
          nread += n;
          break;
        case 2:
          if (width == 0)
            width = ~0;
          if (flags & 0x08)
            {
              n = 0;
              while (!((_ctype_+1)[(unsigned)(*fp->_p)]&010))
                {
                  n++, fp->_r--, fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    break;
                }
              nread += n;
            }
          else
            {
              p0 = p = __builtin_va_arg((ap), char *);
              while (!((_ctype_+1)[(unsigned)(*fp->_p)]&010))
                {
                  fp->_r--;
                  *p++ = *fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    break;
                }
              *p = 0;
              nread += p - p0;
              nassigned++;
            }
          continue;
        case 3:
          if (--width > sizeof (buf) - 2)
            width = sizeof (buf) - 2;
          width++;
          flags |= 0x40 | 0x80 | 0x200;
          for (p = buf; width; width--)
            {
              c = *fp->_p;
              switch (c)
                {
                case '0':
                  if (base == 0)
                    {
                      base = 8;
                      flags |= 0x100;
                    }
                  if (flags & 0x200)
                    flags &= ~(0x40 | 0x200 | 0x80);
                  else
                    flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                  base = basefix[base];
                  flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case '8':
                case '9':
                  base = basefix[base];
                  if (base <= 8)
                    break;
                  flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case 'A':
                case 'B':
                case 'C':
                case 'D':
                case 'E':
                case 'F':
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                  if (base <= 10)
                    break;
                  flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case '+':
                case '-':
                  if (flags & 0x40)
                    {
                      flags &= ~0x40;
                      goto ok;
                    }
                  break;
                case 'x':
                case 'X':
                  if (flags & 0x100 && p == buf + 1)
                    {
                      base = 16;
                      flags &= ~0x100;
                      goto ok;
                    }
                  break;
                }
              break;
            ok:
              *p++ = c;
              if (--fp->_r > 0)
                fp->_p++;
              else
              if (__srefill (fp))
                break;
            }
          if (flags & 0x80)
            {
              if (p > buf)
                (void) ungetc (*(char *)-- p, fp);
              goto match_failure;
            }
          c = ((char *) p)[-1];
          if (c == 'x' || c == 'X')
            {
              --p;
                         ungetc (c, fp);
            }
          if ((flags & 0x08) == 0)
            {
              unsigned long res;
              *p = 0;
              res = (*ccfn) (buf, (char **) 0, base);
              if (flags & 0x10)
                *(__builtin_va_arg((ap), void * *)) = (void *) (unsigned long) res;
              else if (flags & 0x04)
                {
                  sp = __builtin_va_arg((ap), short *);
                  *sp = res;
                }
              else if (flags & 0x01)
                {
                  lp = __builtin_va_arg((ap), long *);
                  *lp = res;
                }
              else
                {
                  ip = __builtin_va_arg((ap), int *);
                  *ip = res;
                }
              nassigned++;
            }
          nread += p - buf;
          break;
        case 4:
        {
          long leading_zeroes;
          long zeroes, exp_adjust;
          char *exp_start;
          if (--width > sizeof (buf) - 2)
            width = sizeof (buf) - 2;
          width++;
          flags |= 0x40 | 0x80 | 0x100 | 0x200;
          zeroes = 0;
          exp_adjust = 0;
          for (p = buf; width; )
            {
              c = *fp->_p;
              switch (c)
                {
                case '0':
                  if (flags & 0x80)
                    {
                      flags &= ~0x40;
                      zeroes++;
                      goto fskip;
                    }
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                  flags &= ~(0x40 | 0x80);
                  goto fok;
                case '+':
                case '-':
                  if (flags & 0x40)
                    {
                      flags &= ~0x40;
                      goto fok;
                    }
                  break;
                case '.':
                  if (flags & 0x100)
                    {
                      flags &= ~(0x40 | 0x100);
                      leading_zeroes = zeroes;
                      goto fok;
                    }
                  break;
                case 'e':
                case 'E':
                  if ((flags & (0x80 | 0x200)) == 0x200
                      || ((flags & 0x200) && zeroes))
                    {
                      if (! (flags & 0x100))
                        {
                          exp_adjust = zeroes - leading_zeroes;
                          exp_start = p;
                        }
                      flags =
                        (flags & ~(0x200 | 0x100)) |
                        0x40 | 0x80;
                      zeroes = 0;
                      goto fok;
                    }
                  break;
                }
              break;
            fok:
              *p++ = c;
              width--;
            fskip:
              ++nread;
              if (--fp->_r > 0)
                fp->_p++;
              else
              if (__srefill (fp))
                break;
            }
          if (zeroes)
            flags &= ~0x80;
          if (flags & 0x80)
            {
              if (flags & 0x200)
                {
                  while (p > buf)
                    {
                      ungetc (*(char *)-- p, fp);
                    }
                  goto match_failure;
                }
              c = *(char *)-- p;
              --nread;
              if (c != 'e' && c != 'E')
                {
                  (void) ungetc (c, fp);
                  c = *(char *)-- p;
                  --nread;
                }
              (void) ungetc (c, fp);
            }
          if ((flags & 0x08) == 0)
            {
              double res;
              long new_exp;
              *p = 0;
              if ((flags & (0x100 | 0x200)) == 0x200)
                {
                  exp_adjust = zeroes - leading_zeroes;
                  new_exp = -exp_adjust;
                  exp_start = p;
                }
              else if (exp_adjust)
                new_exp = atol (exp_start + 1) - exp_adjust;
              if (exp_adjust)
                {
                  if (exp_start >= buf + sizeof (buf) - ((8 * sizeof (long) - 1) * 4 / 13 + 2))
                    exp_start = buf + sizeof (buf) - ((8 * sizeof (long) - 1) * 4 / 13 + 2) - 1;
                 sprintf (exp_start, exponent_format, new_exp);
                }
              res = atof (buf);
              if (flags & 0x01)
                {
                  dp = __builtin_va_arg((ap), double *);
                  *dp = res;
                }
              else if (flags & 0x02)
                {
                  ldp = __builtin_va_arg((ap), long double *);
                  *ldp = res;
                }
              else
                {
                  flp = __builtin_va_arg((ap), float *);
                  *flp = res;
                }
              nassigned++;
            }
          break;
        }
        }
    }
input_failure:
  return nassigned ? nassigned : -1;
match_failure:
  return nassigned;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
int vsprintf_r(struct _reent *ptr, char *str, const char *fmt, va_list ap)
{
    int ret;
    FILE f;

    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = INT_MAX;
    f._data = ptr;
    ret = vfprintf(&f, fmt, ap);
    *f._p = 0;
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -fno-exceptions
extern "C" Y1UDI func_00282E40 (Y1UDI u, Y1UDI v)
{
  Y1UDI w;
  (void) Y1UdivmodB (u, v, &w);
  return w;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    sceGsGParam *gp;
    u_short ver;

    switch (mode) {
    case 0:
        gp = GetD003F8560_395388();
        *(volatile u_long *)0x12001000 = 0x200;
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        ver = (u_short)((*(volatile u_long *)0x12001000 >> 16) & 0xFF);
        gp->sceGsVersion = ver;
        GsPutIMR(0xFF00);
        gp->sceGsFFMode = (ffmode != 0);
        if (gp->sceGsVSCfunc != 0) {
            func_003B06D8(2);
            RemoveIntcHandler(2, gp->sceGsVSCid);
            gp->sceGsVSCfunc = 0;
            gp->sceGsVSCid = 0;
        }
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        *(volatile u_long *)0x12001000 = 0x100;
        break;
    case 5:
        gp = GetD003F8560_395388();
        gp->sceGsFFMode = (ffmode != 0);
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        ver = (u_short)((*(volatile u_long *)0x12001000 >> 16) & 0xFF);
        gp->sceGsVersion = ver;
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
int checkModelVersion(void)
{
    char buf[256];
    char *p;
    int fd;
    int i;

    fd = func_003B4220(D_0045DF50, 1);
    if (fd < 0) {
        return -1;
    }
    for (i = 0, p = buf; (unsigned int)i < 256; p++, i++) {
        func_003B4868(fd, p, 1);
        if (*p == 0) {
            break;
        }
    }
    func_003B44B0(fd);
    return func_003A7C48(&buf[i - 9]) > 0x1315670;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy)
{
    sceGsGParam *gp = sceGsGetGParam();
    int ox, oy, ow, oh;

    if (gp->sceGsOutMode != 2 && gp->sceGsOutMode != 3 && checkModelVersion()) {
        func_00240C28(gp->sceGsOutMode, &ox, &oy, &ow, &oh);
    } else {
        ox = oy = ow = oh = 0;
    }
    disp->pmode = 0x66;
    if (gp->sceGsInterMode != 0) {
        if (gp->sceGsFFMode)
            disp->smode2 = 3;
        else
            disp->smode2 = 1;
    } else
        disp->smode2 = 2;
    disp->dispfb = ((unsigned long)(psm & 0xF) << 15) | ((unsigned long)(((w + 63) >> 6) & 0x3F) << 9);
    if (gp->sceGsOutMode == 2) {
        if (gp->sceGsInterMode == 1) {
            int magh = (w + 0x9FF) / w;
            unsigned long yy = (unsigned long)((dy + oy + 0x32) & 0xFFF) << 12;
            long xo = (long)ox + 0x27CL;
            int mw = magh * w;
            int md = dx * magh;
            unsigned long mm = (unsigned long)(magh - 1) << 23;
            unsigned long ww = (unsigned long)(mw - 1) << 32;
            long xx = (xo + md) & 0xFFF;
            unsigned long d;

            if (gp->sceGsFFMode) {
                unsigned long mw2 = mm | ww;
                unsigned long xh = (unsigned long)xx | ((unsigned long)(h * 2 - 1) << 44);
                unsigned long t = mw2 | xh;
                d = t | yy;
            } else {
                unsigned long mw2 = mm | ww;
                unsigned long xh = (unsigned long)xx | ((unsigned long)(h - 1) << 44);
                unsigned long t = mw2 | xh;
                d = t | yy;
            }
            disp->display = d;
        } else {
            int magh = (w + 0x9FF) / w;
            unsigned long mm = (unsigned long)((w + 0x9FF) / w - 1) << 23;
            unsigned long ww = (unsigned long)(((w + 0x9FF) / w * w) - 1) << 32;
            unsigned long yy = (unsigned long)((dy + oy + 0x19) & 0xFFF) << 12;
            long xo = ox + 0x27CL;
            long xx = (xo + dx * magh) & 0xFFF;
            unsigned long mw = mm | ww;
            unsigned long xh = (unsigned long)xx | ((unsigned long)(h - 1) << 44);
            unsigned long t = mw | xh;
            disp->display = t | yy;
        }
    } else if (gp->sceGsOutMode == 3) {
        if (gp->sceGsInterMode == 1) {
            int magh = (w + 0x9FF) / w;
            unsigned long yy = (unsigned long)((dy + oy + 0x48) & 0xFFF) << 12;
            long xo = (long)ox + 0x290L;
            int mw = magh * w;
            int md = dx * magh;
            unsigned long mm = (unsigned long)(magh - 1) << 23;
            unsigned long ww = (unsigned long)(mw - 1) << 32;
            long xx = (xo + md) & 0xFFF;
            unsigned long d;

            if (gp->sceGsFFMode) {
                unsigned long mw2 = mm | ww;
                unsigned long xh = (unsigned long)xx | ((unsigned long)(h * 2 - 1) << 44);
                unsigned long t = mw2 | xh;
                d = t | yy;
            } else {
                unsigned long mw2 = mm | ww;
                unsigned long xh = (unsigned long)xx | ((unsigned long)(h - 1) << 44);
                unsigned long t = mw2 | xh;
                d = t | yy;
            }
            disp->display = d;
        } else {
            int magh = (w + 0x9FF) / w;
            unsigned long mm = (unsigned long)((w + 0x9FF) / w - 1) << 23;
            unsigned long ww = (unsigned long)(((w + 0x9FF) / w * w) - 1) << 32;
            unsigned long yy = (unsigned long)((dy + oy + 0x24) & 0xFFF) << 12;
            long xo = ox + 0x290L;
            long xx = (xo + dx * magh) & 0xFFF;
            unsigned long mw = mm | ww;
            unsigned long xh = (unsigned long)xx | ((unsigned long)(h - 1) << 44);
            unsigned long t = mw | xh;
            disp->display = t | yy;
        }
    } else if (gp->sceGsOutMode == 0x50) {
        long cx = (long)((0x2D0 - w) / 2 * 2) + ox;
        long xo = dx * 2 + 0xE8L;
        unsigned long hh = (unsigned long)(h - 1) << 44;
        unsigned long hw = hh | ((unsigned long)(w * 2 - 1) << 32);
        unsigned long xm = (unsigned long)((cx + xo) & 0xFFF) | ((unsigned long)1 << 23);
        unsigned long t = hw | xm;
        disp->display = t | ((unsigned long)((dy + oy + 0x23) & 0xFFF) << 12);
    } else {
        func_00236960(D_002AB330);
    }
    disp->bgcolor = 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int sceGsSyncVCallback(void *handler) {
    void *s0;
    void *s1;
    int s2;

    s1 = handler;
    s0 = GetD003F8560_395388();
    s2 = *(int *)((char *)s0 + 8);

    if (s1 == 0) {
        func_003B06D8(2);
        RemoveIntcHandler(2, *(int *)((char *)s0 + 0xC));
        *(int *)((char *)s0 + 0xC) = 0;
        *(int *)((char *)s0 + 8) = 0;
    } else {
        if (s2 != 0) {
            func_003B06D8(2);
            RemoveIntcHandler(2, *(int *)((char *)s0 + 0xC));
        }
        *(int *)((char *)s0 + 8) = (int)s1;
        *(int *)((char *)s0 + 0xC) = AddIntcHandler(2, s1, -1);
        func_003B0740(2);
    }
    return s2;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void setD4_CHCR(int a0) {
    int r = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B000 = a0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void func_003BA9F0(int a0) {
    int r = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B400 = a0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void func_003BA9F0(int a0) {
    int r = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B400 = a0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void VSync(void)
{
    int stat;

    stat = DIntr();
    *(volatile u_int *)0x1000F000 = 4;
    GH_SYNC();
    if (stat) {
        EIntr();
    }
    while ((*(volatile u_int *)0x1000F000 & 4) == 0) {
        ;
    }
    stat = DIntr();
    *(volatile u_int *)0x1000F000 = 4;
    GH_SYNC();
    if (stat) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
unsigned long long VSync2(void)
{
    volatile int flag;
    volatile unsigned long long t;
    int di;

    flag = 0;
    SetVSyncFlag(&flag, &t);
    di = DIntr();
    *(volatile int *)0x1000F000 = 4;
    GH_SYNC();
    if (di)
        EIntr();
    while (((*(volatile int *)0x1000F000) & 4) == 0 && flag == 0)
        ;
    di = DIntr();
    *(volatile int *)0x1000F000 = 4;
    GH_SYNC();
    if (di)
        EIntr();
    return t;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void *sbrk(int incr)
{
    u_int stat;
    char *old;
    char *end;

    GH_MFC0_STATUS(stat);
    stat &= 0x10000;
    if (stat) {
        u_int s;
        do {
            GH_DI();
            GH_SYNC_P();
            GH_MFC0_STATUS(s);
        } while (s & 0x10000);
    }
    end = D_003FAE44 + incr;
    if ((char *)EndOfHeap() < end) {
        *Obj0000_Get_D_003FA62C_3A4FB8() = 12;
        if (stat) GH_EI();
        return (void *)0xFFFFFFFF;
    }
    old = D_003FAE44;
    D_003FAE44 = end;
    if (stat) GH_EI();
    return old;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void _sceSDC(unsigned int start, unsigned int end)
{
    int i;
    unsigned int t;

    for (i = 0; i < 0x1000; i += 0x40) {
        GH_SYNC();
        GH_CACHE(0x10, 0x0, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x14, 0x0, i);
            GH_SYNC();
        }
        GH_SYNC();
        GH_CACHE(0x10, 0x1, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x14, 0x1, i);
            GH_SYNC();
        }
        GH_SYNC();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void SyncDCache(void *start, void *end)
{
    unsigned int stat;

    GH_MFC0_STATUS(stat);
    stat &= 0x10000;
    if (stat) {
        DIntr();
    }
    _sceSDC((unsigned int)start & 0xFFFFFFC0, (unsigned int)end & 0xFFFFFFC0);
    if (stat) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void _sceIDC(unsigned int start, unsigned int end)
{
    int i;
    unsigned int t;

    for (i = 0; i < 0x1000; i += 0x40) {
        GH_SYNC();
        GH_CACHE(0x10, 0x0, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x16, 0x0, i);
            GH_SYNC();
        }
        GH_SYNC();
        GH_CACHE(0x10, 0x1, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x16, 0x1, i);
            GH_SYNC();
        }
        GH_SYNC();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void SyncDCache(void *start, void *end)
{
    unsigned int stat;

    GH_MFC0_STATUS(stat);
    stat &= 0x10000;
    if (stat) {
        DIntr();
    }
    _sceSDC((unsigned int)start & 0xFFFFFFC0, (unsigned int)end & 0xFFFFFFC0);
    if (stat) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
int DelayThread(unsigned int usec)
{
    struct SemaParam sp;
    int semid;
    int alid;
    unsigned int stat;

    GH_MFC0_STATUS(stat);
    if ((stat & 0x10000) == 0) {
        return 0x80008008;
    }
    sp.maxCount = 1;
    sp.option = (unsigned int)D_0045FE40;
    sp.initCount = 0;
    semid = CreateSema(&sp);
    if (semid < 0) {
        return 0x80008003;
    }
    alid = func_003B7768(TimerUSec2BusClock(0, usec), (void *)func_003B0D20,
                         (void *)semid);
    if (alid < 0) {
        DeleteSema(semid);
        return alid;
    }
    WaitSema(semid);
    DeleteSema(semid);
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B0D20(int a0, int a1, int a2, int semid)
{
    iSignalSema(semid);
    GH_SYNC();
    GH_EI();
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void func_003B2488(unsigned int fid, void *func, void *data)
{
    if (fid & 0x80000000) {
        D_0077E518.sys_cmd_handlers[fid & 0x7FFFFFFF].func = func;
        D_0077E518.sys_cmd_handlers[fid & 0x7FFFFFFF].data = data;
        D_0077E518.sys_cmd_handlers[fid & 0x7FFFFFFF].gp = GetGp();
    } else {
        D_0077E518.usr_cmd_handlers[fid].func = func;
        D_0077E518.usr_cmd_handlers[fid].data = data;
        D_0077E518.usr_cmd_handlers[fid].gp = GetGp();
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceSifRemoveCmdHandler(int id) {
    if (id < 0) {
        *(int *)(D_0077E524 + (id & 0x7FFFFFFF) * 12) = 0;
    } else {
        *(int *)(D_0077E52C + id * 12) = 0;
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void _request_end(void *packet, void *data)
{
    Pkt *pkt = packet;
    Client *c;

    switch (pkt->cmd) {
    case 0x8000000A:
        c = pkt->client;
        if (c->f1C != 0) {
            void *oldgp = SetGp(c->f18);
            c->f1C(c->f20);
            SetGp(oldgp);
            c = pkt->client;
        }
        break;
    case 0x80000009:
        c = pkt->client;
        c->f24 = pkt->f24;
        c->f14 = pkt->f28;
        break;
    case 0x8000000B:
    default:
        c = pkt->client;
        break;
    }
    if (c->f8 >= 0)
        iSignalSema(c->f8);
    func_003B2B70(c->f0);
    c->f0 = 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
unsigned int func_003B2CD0(int id, int t, int c, sceSifRpcRpkt *p)
{
    return isceSifSendCmd(0x80000008, p, 64, p->src, p->dst, p->size) ? 0 : 0x800;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void func_003B2D10(void *packet, void *q)
{
    sceSifRpcPkt *rq = packet;
    sceSifRpcPkt *p;
    unsigned int mode;
    void *rbuff;
    void *client;

    mode = rq->mode;
    if (mode & 4) {
        p = _sceRpcGetFPacket2(q, mode >> 16);
    } else {
        p = func_003B2B90(q);
    }
    rbuff  = rq->rbuff;
    client = rq->client;
    p->rbuff   = rbuff;
    p->client  = client;
    p->paddr   = (void *)0x8000000C;
    p->receive = rq->paddr;
    p->rsize   = rq->receive;
    p->w2c     = rq->rsize;
    if (isceSifSendCmd(0x80000008, p, 64, rq->paddr, rq->receive, rq->rsize) == 0) {
        func_003B7898(0x800, (void *)func_003B2CD0, p);
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
unsigned int func_003B2E38(int id, int t, int c, void *rd)
{
    return isceSifSendCmd(0x80000008, rd, 64, 0, 0, 0) ? 0 : 0x800;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void _request_bind(void *packet, void *q)
{
    sceSifRpcPkt *cd = packet;
    sceSifRpcPkt *p;
    sceSifServeHdr *sd;

    p = func_003B2B90(q);
    {
        int t1 = cd->f14;
        int t2 = cd->f1C;
        p->f14 = t1;
        p->f1C = t2;
    }
    p->f20 = 0x80000009;
    sd = func_003B2DE8(cd->f20, q);
    if (sd == 0) {
        p->f24 = 0;
        p->f28 = 0;
    } else {
        p->f24 = (int)sd;
        p->f28 = sd->f08;
    }
    if (isceSifSendCmd(0x80000008, p, 0x40, 0, 0, 0) == 0) {
        func_003B7898(0x800, func_003B2E38, p);
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
void _sceFs_Poff_Intr(int a0, PoffCb *cb)
{
    void *oldgp;

    if (cb->fn != 0) {
        GH_SWAPGP_MEM(oldgp, D_00781780);
        cb->fn(cb->arg);
        GH_PUTGP(oldgp);
    }
    GH_SYNC();
    GH_EI();
}

// cc: ee-gcc2.9-991111 -O2 -G0
int sceDopen(const char *name)
{
    Iob *p;
    int fd;

    func_003B3EC8(9);
    if (D_003FAEDC == 0)
        sceFsInit();
    SignalSema_3B3EF8();
    p = new_iob();
    if (p == 0)
        return -19;
    fd = func_003B5120(name, 9);
    if (fd < 0) {
        WaitSema(D_003FAEE8);
        p->f4 = 0;
        SignalSema(D_003FAEE8);
        return fd;
    }
    WaitSema(D_003FAEE8);
    p->f0 = fd;
    fd = p - D_007814C0;
    SignalSema(D_003FAEE8);
    return fd;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int sceSifResetIop(char *arg, int mode)
{
    SifDmaTransfer dma;
    unsigned int iopaddr;
    int i;

    func_003B79C0(0, 0);
    func_003B79C0(1, 0);
    SifStopDma();
    iopaddr = SifGetReg(0x80000000);
    D_00781BC0.mode = mode;
    for (i = 0; arg[i] != 0; i++)
        D_00781BC0.arg[i] = arg[i];
    D_00781BC0.dest = 0;
    D_00781BC0.arglen = i;
    D_00781BC0.fcode = 0x80000003;
    D_00781BC0.dsize = 0;
    D_00781BC0.psize = 0x68;
    dma.src = &D_00781BC0;
    dma.dest = (void *)iopaddr;
    dma.size = 0x68;
    dma.attr = 0x44;
    func_003B2850(&D_00781BC0, 0x68);
    SifSetReg(4, 0x40000);
    if (SifSetDma(&dma, 1) != 0) {
        SifSetReg(4, 0x10000);
        SifSetReg(4, 0x20000);
        SifSetReg(0x80000002, 0);
        SifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int sceSifSyncIop(void) {
    if (SifGetReg(4) & 0x40000) {
        Obj0000_Set_D_003FAE30_Field_10_Zero();
        func_003B79C0(1, 1);
        func_003B79C0(0, 1);
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void InitTLBFunctions(void) {
    unsigned int i;
    func_003B7B30(D_003FC240[0], D_003FC240[1]);
    func_003B7AD8(0x80075000, (int)&D_003FBEC0, 0x330);
    FlushCache(0);
    FlushCache(2);
    func_003B7B30(D_003FC240[2], D_003FC240[3]);
    func_003B7B30(D_003FC240[4], D_003FC240[5]);
    for (i = 3; i < 8; i++) {
        int r = func_003B7B20(D_003FC240[i * 2]);
        func_003B7B30(D_003FC240[i * 2], r);
    }
    D_003FC238 = func_003B7B20(3);
}

// cc: ee-gcc2.9-991111 -O2 -G0
int func_003B7C18(void)
{
    if (GetMemorySize() == 0x2000000) {
        return func_003B7C58();
    }
    return InitTLB();
}

// cc: ee-gcc2.9-991111 -O2 -G0
int *kFindAddress(int *a0, int *a1, int a2) {
    for (;;) {
        if (*a0 == a2) break;
        if (a0 >= a1) break;
        a0++;
    }
    return a0 < a1 ? a0 : 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void InitSystemCallTableAddress(void)
{
    char *p;
    char *q;
    char *a;
    char *b;

    func_003B6600(D_003FAF08[0], D_003FAF08[1]);
    func_003B6600(D_003FAF08[2], D_003FAF08[3]);
    p = (char *)FindAddress((void *)0x80000000, (void *)0x80080000, (void *)kFindAddress);
    q = (char *)FindAddress((void *)0x80000000, (void *)0x80080000, (void *)func_003B6470);
    a = p - 0x20C;
    b = q - 0x168;
    while (a != b) {
        if (a < b) {
            p = (char *)FindAddress(p + 4, (void *)0x80080000, (void *)kFindAddress);
            a = p - 0x20C;
        } else {
            q = (char *)FindAddress(q + 4, (void *)0x80080000, (void *)func_003B6470);
            b = q - 0x168;
        }
    }
    D_003FAF00 = a;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void _InitSys(void)
{
    supplement_crt0();
    InitSystemCallTableAddress();
    InitAlarm();
    InitTimer(2);
    StartTimerSystemTime();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
    sceSifInitRebootNotify();
}

// cc: ee-gcc2.9-991111 -O2 -G0
int PatchIsNeeded(void)
{
    int old;
    int cur;

    GetOsdConfigParam(&old);
    cur = (old & 0xFFFF1FFF) | 0x2000;
    SetOsdConfigParam(&cur);
    GetOsdConfigParam(&cur);
    SetOsdConfigParam(&old);
    return (((unsigned int)cur >> 13) & 7) == 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void InitExecPS2(void)
{
    int *t;
    int *p;
    unsigned int i;

    if (PatchIsNeeded()) {
        i = 2;
        t = D_003FB6C8;
        func_003B6668(t[0], t[1]);
        func_003B6678(0x80074000, D_003FAF20, 0x7A8);
        FlushCache(0);
        FlushCache(2);
        func_003B6668(t[2], t[3]);
        p = t + 4;
        for (; i < 3; i++) {
            int r = func_003B66C0(p[0]);
            func_003B6668(p[0], r);
            p = p + 2;
        }
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void *func_003B67E8(void *a0, void *a1, unsigned a2) {
    unsigned char *d = (unsigned char *)a0, *s = (unsigned char *)a1;
    unsigned i = 0;
    if (a2 != 0) {
        do {
            unsigned char b = *s;
            i++;
            s++;
            *d = b;
            d++;
        } while (i < a2);
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
static void func_0002D458(int handle)
{
    func_00027070(handle);
    func_00026E38(handle);
}

// cc: ee-gcc2.9-991111 -O2 -G0
void InitAlarm(void) {
    unsigned int i;
    int *p;
    if ((*(volatile int *)0x10001810 & 0x100) != 0)
        return;
    func_003B6850(D_003FBE50[0], D_003FBE50[1]);
    func_003B6860(0x80076000, &D_003FB6E8, 0x740);
    func_003B6860(0x82000, &D_003FBE28, 0x28);
    FlushCache(0);
    FlushCache(2);
    func_003B6850(D_003FBE50[2], D_003FBE50[3]);
    p = &D_003FBE50[4];
    i = 2;
    do {
        int r = func_003B68A8(*p);
        func_003B6850(*p, r);
        p += 2;
        i++;
    } while (i < 8);
}

// cc: ee-gcc2.9-991111 -O2 -G0
int InitTimer(int mode)
{
    int i;
    int hid;
    int intr;
    u_int m;

    if (D_003FBE90.hid >= 0) {
        return 0x80008001;
    }
    D_003FBE90.ovf = 0;
    D_003FBE90.f10 = 0;
    func_003A52F0(D_00781C40, 0, 0x2000);
    D_003FBE90.free = D_00781C40;
    for (i = 0; i < 128; i++) {
        D_00781C40[i].next = &D_00781C40[i + 1];
    }
    D_00781C40[127].next = 0;
    _InitAlarm();
    hid = AddIntcHandler2(0xB, cbTimerHandler, 0, 0);
    if (hid < 0) {
        return 0x80009021;
    }
    D_003FBE90.hid = hid;
    intr = DIntr();
    m = T2_MODE;
    m = (m & 0xFFFFFFFC) | mode;
    m |= 0x300;
    if (!(m & 0x80)) {
        SetT2_B0001000_3B6A00(0);
        m |= 0xC80;
        SetT2_B0001020_3B6A20(0xFFFF);
    }
    SetT2_B0001010_3B6A10(m);
    func_003B0740(0xB);
    if (intr) EIntr();
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int StartTimerSystemTime(void)
{
    int state;
    int mode;

    state = DIntr();
    mode = *(volatile int *)0x10001010;
    if (mode & 0x80) {
        if (state != 0) {
            EIntr();
        }
        return 1;
    }
    SetT2_B0001010_3B6A10((mode & 0xFFFFF3FF) | 0x80);
    SetNextComp(iGetTimerSystemTime());
    if (state != 0) {
        EIntr();
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void SetNextComp(u_long now)
{
    Alarm *a;
    u_long t0;
    u_long t1;
    u_int mode;

    a = D_003FBE90.head;
    if (D_003FBE90.handling >= 0)
        return;
    mode = T2_MODE;
    if (a == 0) {
        SetT2_B0001020_3B6A20(0);
        SetT2_B0001010_3B6A10(mode & ~0x800);
        return;
    }
    t0 = a->schedule + a->base_count - a->base_time;
    for (a = a->next; a != 0; a = a->next) {
        t1 = a->schedule + a->base_count - a->base_time;
        if (t1 < t0 + 0x7333)
            t0 = t1;
        else
            break;
    }
    if ((long)(t0 - now) < 0x7333) {
        SetT2_B0001020_3B6A20(T2_COUNT + (int)(0x7333UL >> ((mode & 3) << 2)));
        SetT2_B0001010_3B6A10(mode & ~0x800);
        return;
    }
    SetT2_B0001010_3B6A10(mode & ~0x800);
    SetT2_B0001020_3B6A20((int)(t0 >> ((mode & 3) << 2)));
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceMc2SifCallback(void)
{
    iSignalSema(D_00518A04);
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}
