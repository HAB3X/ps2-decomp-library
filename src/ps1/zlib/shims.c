/* shims: PS1 zlib functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq.
static u32 crc32(u32 c, const u8 *p, int n) {
    if (!crc_tab[1]) for (u32 i = 0; i < 256; i++) { u32 k = i; for (int j = 0; j < 8; j++) k = k & 1 ? 0xEDB88320u ^ (k >> 1) : k >> 1; crc_tab[i] = k; }
    c = ~c; while (n--) c = crc_tab[(c ^ *p++) & 255] ^ (c >> 8); return ~c;
}

// cc: psyq.
static size_t deflate_fixed(const u8 *in, size_t n, u8 *out) {
    static int head[1 << 15];
    static int *prev;
    static size_t prev_cap;
    BitW w = { out, 0, 0, 0 };
    if (n > prev_cap) {
        free(prev);
        prev = malloc(n * sizeof *prev);
        prev_cap = prev ? n : 0;
    }
    for (int i = 0; i < (1 << 15); i++) head[i] = -1;
    putb(&w, 1, 1);
    putb(&w, 1, 2);                 /* final block, fixed Huffman */
    size_t i = 0;
    while (i < n) {
        int best = 0,
            best_dist = 0;
        if (i + 3 <= n && prev) {
            u32 bucket = ((u32)in[i] << 10 ^ (u32)in[i + 1] << 5 ^ in[i + 2]) & 0x7FFF;
            int cand = head[bucket],
                tries = 32;
            while (cand >= 0 && i - (size_t)cand <= 32768 && tries--) {
                int match_len = 0,
                    max = n - i < 258 ? (int)(n - i) : 258;
                while (match_len < max && in[cand + match_len] == in[i + match_len]) match_len++;
                if (match_len > best) {
                    best = match_len;
                    best_dist = (int)(i - cand);
                    if (match_len == max) break;
                }
                cand = prev[cand];
            }
            prev[i] = head[bucket];
            head[bucket] = (int)i;
        }
        if (best >= 3) {
            int len_code = 28;
            while (len_base[len_code] > best) len_code--;
            put_lit(&w, 257 + len_code);
            putb(&w, best - len_base[len_code], len_extra[len_code]);
            int dist_code = 29;
            while (dist_base[dist_code] > best_dist) dist_code--;
            puth(&w, dist_code, 5);
            putb(&w, best_dist - dist_base[dist_code], dist_extra[dist_code]);
            for (int k = 1; k < best; k++) {          /* index the skipped positions too */
                size_t j = i + k;
                if (j + 3 <= n) {
                    u32 bucket = ((u32)in[j] << 10 ^ (u32)in[j + 1] << 5 ^ in[j + 2]) & 0x7FFF;
                    prev[j] = head[bucket];
                    head[bucket] = (int)j;
                }
            }
            i += best;
        } else {
            put_lit(&w, in[i]);
            i++;
        }
    }
    put_lit(&w, 256);
    if (w.nb) putb(&w, 0, 8 - w.nb);
    return w.n;
}

// cc: psyq.
static u8 *inflate_z(const u8 *in, size_t n, size_t outcap, size_t *outn) {
    BitR r = { in + 2, n > 2 ? n - 2 : 0, 0, 0, 0, 0 };
    u8 *dst = malloc(outcap ? outcap : 1);
    size_t dst_len = 0;
    int last;
    if (!dst) return 0;
    do {
        last = getb(&r, 1);
        int type = getb(&r, 2);
        if (type == 0) {
            /* a stored block */
            r.bits = 0;
            r.nb = 0;
            if (r.pos + 4 > r.n) {
                r.err = 1;
                break;
            }
            int len = r.p[r.pos] | r.p[r.pos + 1] << 8;
            r.pos += 4;
            if (r.pos + len > r.n || dst_len + len > outcap) {
                r.err = 1;
                break;
            }
            memcpy(dst + dst_len, r.p + r.pos, len);
            dst_len += len;
            r.pos += len;
            continue;
        }
        Huff lit_huff, dist_huff;
        u8 lens[320];
        if (type == 1) {
            for (int i = 0; i < 288; i++) lens[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
            huff_build(&lit_huff, lens, 288);
            for (int i = 0; i < 30; i++) lens[i] = 5;
            huff_build(&dist_huff, lens, 30);
        } else if (type == 2) {
            /* dynamic Huffman codes: the code-length code first, then the literal and distance code lengths */
            static const u8 ord[19] = { 16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15 };
            int n_lit = getb(&r, 5) + 257,
                n_dist = getb(&r, 5) + 1,
                n_codelen = getb(&r, 4) + 4;
            u8 codelen_lens[19] = { 0 };
            Huff codelen_huff;
            for (int i = 0; i < n_codelen; i++) codelen_lens[ord[i]] = (u8)getb(&r, 3);
            huff_build(&codelen_huff, codelen_lens, 19);
            int i = 0;
            while (i < n_lit + n_dist && !r.err) {
                int s = huff_dec(&r, &codelen_huff);
                if (s < 16)
                    lens[i++] = (u8)s;
                else {
                    int rep = 0;
                    u8 v = 0;
                    if (s == 16) {
                        if (!i) {
                            r.err = 1;
                            break;
                        }
                        v = lens[i - 1];
                        rep = 3 + getb(&r, 2);
                    } else if (s == 17)
                        rep = 3 + getb(&r, 3);
                    else
                        rep = 11 + getb(&r, 7);
                    if (i + rep > n_lit + n_dist) {
                        r.err = 1;
                        break;
                    }
                    while (rep--) lens[i++] = v;
                }
            }
            if (r.err) break;
            huff_build(&lit_huff, lens, n_lit);
            huff_build(&dist_huff, lens + n_lit, n_dist);
        } else {
            r.err = 1;
            break;
        }
        for (;;) {
            int s = huff_dec(&r, &lit_huff);
            if (r.err || s < 0) {
                r.err = 1;
                break;
            }
            if (s < 256) {
                if (dst_len >= outcap) {
                    r.err = 1;
                    break;
                }
                dst[dst_len++] = (u8)s;
                continue;
            }
            if (s == 256) break;
            s -= 257;
            if (s >= 29) {
                r.err = 1;
                break;
            }
            int len = len_base[s] + getb(&r, len_extra[s]);
            int d = huff_dec(&r, &dist_huff);
            if (d < 0 || d >= 30) {
                r.err = 1;
                break;
            }
            size_t dist = dist_base[d] + getb(&r, dist_extra[d]);
            if (dist > dst_len || dst_len + len > outcap) {
                r.err = 1;
                break;
            }
            for (int k = 0; k < len; k++, dst_len++) dst[dst_len] = dst[dst_len - dist];
        }
    } while (!last && !r.err);
    if (r.err) {
        free(dst);
        return 0;
    }
    *outn = dst_len;
    return dst;
}
