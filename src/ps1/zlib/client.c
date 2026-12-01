/* client: PS1 zlib functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
static uint32_t adler32(const uint8_t *p, size_t n) {
    uint32_t a = 1, b = 0;
    while (n > 0) {
        size_t k = n < 5552 ? n : 5552;
        n -= k;
        while (k--) {
            a += *p++;
            b += a;
        }
        a %= 65521;
        b %= 65521;
    }
    return b << 16 | a;
}

// cc: ASPSX
static uint32_t crc32_update(uint32_t c, const uint8_t *p, size_t n) {
    if (!crc_table[1]) {
        for (uint32_t k = 0; k < 256; k++) {
            uint32_t v = k;
            for (int j = 0; j < 8; j++) {
                v = (v & 1) ? 0xEDB88320u ^ (v >> 1) : v >> 1;
            }
            crc_table[k] = v;
        }
    }
    for (size_t i = 0; i < n; i++) {
        c = crc_table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    }
    return c;
}

// cc: ASPSX
static uint8_t *zlib_compress(const uint8_t *data, size_t size, size_t *out_size) {
    BitOut o = {0};
    put_byte(&o, 0x78);
    put_byte(&o, 0x9C);
    int32_t *head = (int32_t *)malloc(sizeof(int32_t) << HASH_BITS);
    int32_t *prev = (int32_t *)malloc(sizeof(int32_t) * (size ? size : 1));
    if (!head || !prev) {
        free(head);
        free(prev);
        free(o.buf);
        return NULL;
    }
    for (size_t i = 0; i < ((size_t)1 << HASH_BITS); i++) head[i] = -1;
    put_bits(&o, 1, 1); /* final block */
    put_bits(&o, 1, 2); /* fixed Huffman */
    size_t i = 0;
    while (i < size) {
        int best_len = 0, best_dist = 0;
        if (i + 3 <= size) {
            uint32_t h = hash3(data + i);
            int32_t cand = head[h];
            int chain = MAX_CHAIN;
            size_t max_len = size - i < 258 ? size - i : 258;
            while (cand >= 0 && i - (size_t)cand <= WINDOW && chain--) {
                size_t l = 0;
                while (l < max_len && data[cand + l] == data[i + l]) l++;
                if ((int)l > best_len) {
                    best_len = (int)l;
                    best_dist = (int)(i - (size_t)cand);
                    if (l == max_len) break;
                }
                cand = prev[cand];
            }
            prev[i] = head[h];
            head[h] = (int32_t)i;
        }
        if (best_len >= 3) {
            put_match(&o, best_len, best_dist);
            /* index the skipped positions too */
            for (size_t k = i + 1; k < i + (size_t)best_len && k + 3 <= size; k++) {
                uint32_t h = hash3(data + k);
                prev[k] = head[h];
                head[h] = (int32_t)k;
            }
            i += (size_t)best_len;
        } else {
            put_lit(&o, data[i]);
            i++;
        }
    }
    put_lit(&o, 256);
    if (o.bitcnt > 0) {
        put_bits(&o, 0, 8 - o.bitcnt);
    }
    uint32_t a = adler32(data, size);
    put_byte(&o, (uint8_t)(a >> 24));
    put_byte(&o, (uint8_t)(a >> 16));
    put_byte(&o, (uint8_t)(a >> 8));
    put_byte(&o, (uint8_t)a);
    free(head);
    free(prev);
    *out_size = o.size;
    return o.buf;
}

// cc: ASPSX
static long zlib_inflate(const uint8_t *src, size_t src_size, uint8_t *out, size_t out_size) {
    if (src_size < 2 || (src[0] & 0x0F) != 8 || ((src[0] << 8) | src[1]) % 31 != 0 || (src[1] & 0x20)) {
        return -1;
    }
    Inflate s = {src, src_size, 2, 0, 0, out, out_size, 0, 0};
    int last;
    do {
        last = bits(&s, 1);
        int type = bits(&s, 2);
        if (s.error) {
            return -1;
        }
        int r = type == 0 ? block_stored(&s) : type == 1 ? block_fixed(&s) : type == 2 ? block_dynamic(&s) : -1;
        if (r != 0 || s.error) {
            return -1;
        }
    } while (!last);
    return (long)s.out_pos;
}
