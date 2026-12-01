/* SLUS_006_28: PS1 zlib functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-4.5
s32 huft_build(u32 *b, u32 n, u32 s, u16 *d, u16 *e, Huft **t, s32 *m)
{
  u32 x[17];
  u32 c[17];
  u32 v[288];
  Huft r;
  Huft *u[16];
  u32 a;
  u32 f;
  s32 g;
  s32 h;
  u32 i;
  u32 j;
  s32 k;
  s32 l;
  u32 *p;
  Huft *q;
  s32 w;
  u32 *xp;
  s32 y;
  u32 z;

  {
    u32 *cp = c;
    s32 cn = 17;
    do
    {
      *cp++ = 0;
    }
    while (--cn);
  }
  p = b;
  i = n;
  do
  {
    c[*p]++;
    p++;
  }
  while (--i);
  if (c[0] == n)
  {
    *t = 0;
    *m = 0;
    return 0;
  }
  l = *m;
  for (j = 1; j <= 16; j++)
  {
    if (c[j])
    {
      break;
    }
  }
  k = j;
  if ((u32) l < j)
  {
    l = j;
  }
  for (i = 16; i; i--)
  {
    if (c[i])
    {
      break;
    }
  }
  g = i;
  if ((u32) l > i)
  {
    l = i;
  }
  *m = l;
  for (y = 1 << j; j < i; j++, y <<= 1)
  {
    y -= c[j];
  }
  y -= c[i];
  c[i] += y;
  x[1] = j = 0;
  p = c + 1;
  xp = x + 2;
  while (--i)
  {
    *xp++ = (j += *p++);
  }
  p = b;
  i = 0;
  do
  {
    if ((j = *p++) != 0)
    {
      v[x[j]++] = i;
    }
  }
  while (++i < n);
  x[0] = i = 0;
  p = v;
  h = -1;
  w = -l;
  u[0] = 0;
  q = 0;
  z = 0;
  for (; k <= g; k++)
  {
    a = c[k];
    while (a--)
    {
      while (k > w + l)
      {
        h++;
        w += l;
        z = (z = g - w) > (u32) l ? l : z;
        if ((f = 1 << (j = k - w)) > a + 1)
        {
          f -= a + 1;
          xp = c + k;
          while (++j < z)
          {
            if ((f <<= 1) <= *++xp)
            {
              break;
            }
            f -= *xp;
          }
        }
        z = 1 << j;
        {
          Huft *hp = (Huft *) g_HuftPoolNext;
          g_HuftPoolNext = (s32 *) (hp + (s32) (z + 1));
          q = hp;
        }
        g_Hufts += z + 1;
        *t = q + 1;
        *(t = &q->v.t) = 0;
        u[h] = ++q;
        if (h)
        {
          x[h] = i;
          r.b = l;
          r.e = 16 + j;
          r.v.t = q;
          j = i >> (w - l);
          u[h - 1][j] = r;
        }
      }
      r.b = k - w;
      if (p >= v + n)
      {
        r.e = 99;
      }
      else if (*p < s)
      {
        r.e = (*p < 256) ? 16 : 15;
        r.v.n = *p;
        p++;
      }
      else
      {
        r.e = e[*p - s];
        r.v.n = d[*p++ - s];
      }
      f = 1 << (k - w);
      for (j = i >> w; j < z; j += f)
      {
        q[j] = r;
      }
      for (j = 1 << (k - 1); i & j; j >>= 1)
      {
        i ^= j;
      }
      i ^= j;
      while ((i & ((1 << w) - 1)) != x[h])
      {
        h--;
        w -= l;
      }
    }
  }
  return (y != 0) && (g != 1);
}

// cc: psyq-4.5
s32 huft_pool_reset(void *t) {
    g_HuftPoolNext = (s32 *)g_HuftPool;
    return 0;
}

// cc: psyq-4.5
s32 inflate_block_dynamic(void)
{
    s32 i;
    u32 j;
    u32 l;
    u32 m;
    u32 n;
    Huft *tl;
    Huft *td;
    s32 bl;
    s32 bd;
    u32 nb;
    u32 nl;
    u32 nd;
    u32 ll[286 + 30];
    u32 b;
    u32 k;
    s32 e;

    b = g_Bb;
    k = g_Bk;
    if (k < 1) {
        b |= (u32) *g_InflateInput++ << k;
        k += 16;
    }
    e = (s32)b & 1;
    b >>= 1;
    k -= 1;
    if (k < 2) {
        b |= (u32) *g_InflateInput++ << k;
        k += 16;
    }
    b >>= 2;
    k -= 2;
    if (k < 5) {
        b |= (u32) *g_InflateInput++ << k;
        k += 16;
    }
    nl = 257 + (b & 0x1f);
    b >>= 5;
    k -= 5;
    if (k < 5) {
        b |= (u32) *g_InflateInput++ << k;
        k += 16;
    }
    nd = 1 + (b & 0x1f);
    b >>= 5;
    k -= 5;
    if (k < 4) {
        b |= (u32) *g_InflateInput++ << k;
        k += 16;
    }
    nb = 4 + (b & 0xf);
    b >>= 4;
    k -= 4;
    for (j = 0; j < nb; j++) {
        if (k < 3) {
            b |= (u32) *g_InflateInput++ << k;
            k += 16;
        }
        ll[g_Border[j]] = b & 7;
        b >>= 3;
        k -= 3;
    }
    for (; j < 19; j++)
        ll[g_Border[j]] = 0;
    bl = 7;
    huft_build(ll, 19, 19, 0, 0, &tl, &bl);
    n = nl + nd;
    m = g_MaskBits[bl];
    i = l = 0;
    while ((u32)i < n) {
        if (k < (u32)bl) {
            b |= (u32) *g_InflateInput++ << k;
            k += 16;
        }
        j = (td = tl + (b & m))->b;
        b >>= j;
        k -= j;
        j = td->v.n;
        if (j < 16)
            ll[i++] = l = j;
        else if (j == 16) {
            if (k < 2) {
                b |= (u32) *g_InflateInput++ << k;
                k += 16;
            }
            j = 3 + (b & 3);
            b >>= 2;
            k -= 2;
            while (j--)
                ll[i++] = l;
        } else if (j == 17) {
            if (k < 3) {
                b |= (u32) *g_InflateInput++ << k;
                k += 16;
            }
            j = 3 + (b & 7);
            b >>= 3;
            k -= 3;
            while (j--)
                ll[i++] = 0;
            l = 0;
        } else {
            if (k < 7) {
                b |= (u32) *g_InflateInput++ << k;
                k += 16;
            }
            j = 11 + (b & 0x7f);
            b >>= 7;
            k -= 7;
            while (j--)
                ll[i++] = 0;
            l = 0;
        }
    }
    huft_pool_reset(tl);
    g_Bb = b;
    g_Bk = k;
    bl = g_Lbits;
    huft_build(ll, nl, 257, g_Cplens, g_Cplext, &tl, &bl);
    bd = g_Dbits;
    huft_build(ll + nl, nd, 0, g_Cpdist, g_Cpdext, &td, &bd);
    inflate_codes(tl, td, bl, bd);
    huft_pool_reset(tl);
    huft_pool_reset(td);
    return e;
}

// cc: psyq-4.5
s32 inflate_buffer(s32 source, s32 destination) {
    g_Bb = 0;
    g_Bk = 0;
    g_Wp = 0;
    g_HuftPoolNext = (s32 *) g_HuftPool;
    g_InflateInput = (u16 *) source;
    g_InflateWindow = destination;
loop_1:
    if (inflate_block_dynamic() == 0) {
        g_Hufts = 0;
        goto loop_1;
    }
    return (g_InflateWindow - destination) + g_Wp;
}

// cc: psyq-4.5
s32 inflate_codes(Huft *tl, Huft *td, s32 bl, s32 bd)
{
  u32 e;
  u32 n, d;
  u32 w;
  Huft *t;
  u32 ml, md;
  u32 b;
  u32 k;

#define WSIZE 0x8000
#define NEEDBITS(n) if (k < (n)) { b |= (u32) *g_InflateInput++ << k; k += 16; }
#define DUMPBITS(n) { b >>= (n); k -= (n); }
#define FLUSH(w) { g_Wp = (w); g_InflateWindow += g_Wp; }

  b = g_Bb;
  k = g_Bk;
  w = g_Wp;

  ml = g_MaskBits[bl];
  md = g_MaskBits[bd];
  for (;;) {
    NEEDBITS((u32) bl)
    if ((e = (t = tl + (b & ml))->e) > 16)
      do {
        DUMPBITS(t->b)
        e -= 16;
        NEEDBITS(e)
      } while ((e = (t = t->v.t + (b & g_MaskBits[e]))->e) > 16);
    DUMPBITS(t->b)
    if (e == 16) {
      ((u8 *) g_InflateWindow)[w++] = (u8) t->v.n;
      if (w == WSIZE) {
        FLUSH(w)
        w = 0;
      }
    } else {
      if (e == 15)
        break;
      NEEDBITS(e)
      n = t->v.n + (b & g_MaskBits[e]);
      DUMPBITS(e)
      NEEDBITS((u32) bd)
      if ((e = (t = td + (b & md))->e) > 16)
        do {
          DUMPBITS(t->b)
          e -= 16;
          NEEDBITS(e)
        } while ((e = (t = t->v.t + (b & g_MaskBits[e]))->e) > 16);
      DUMPBITS(t->b)
      NEEDBITS(e)
      d = w - t->v.n - (b & g_MaskBits[e]);
      DUMPBITS(e)
      do {
        n -= (e = (e = WSIZE - ((d &= WSIZE - 1) > w ? d : w)) > n ? n : e);
        if (w - d >= e) {
          if ((s32) (w - d) >= 0)
            inflate_copy((u8 *) g_InflateWindow + w, (u8 *) g_InflateWindow + d, e);
          else
            inflate_copy((u8 *) g_InflateWindow + w, (u8 *) g_InflateWindow + d - WSIZE, e);
          w += e;
          d += e;
        } else
          do {
            ((u8 *) g_InflateWindow)[w++] = ((u8 *) g_InflateWindow)[d++];
          } while (--e);
        if (w == WSIZE) {
          FLUSH(w)
          w = 0;
        }
      } while (n);
    }
  }

  g_Wp = w;
  g_Bb = b;
  g_Bk = k;
  return 0;

#undef WSIZE
#undef NEEDBITS
#undef DUMPBITS
#undef FLUSH
}

// cc: psyq-4.5
static inline void inflate_copy(u8 *dst, u8 *src, u32 n)
{
  /* The inflate's memcpy(): gzip's inflate_codes calls the C library
   * here; this build carries its own byte loop, expanded inline at both
   * call sites in inflate_codes. */
  while (n != 0) {
    *dst++ = *src++;
    n--;
  }
}
