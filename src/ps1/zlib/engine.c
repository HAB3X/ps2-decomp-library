/* engine: PS1 zlib functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.95.2
s32 inflate(ZStream *z, s32 f) {
    s32 r;
    u32 b;

    if (z == NULL || z->state == NULL || z->nextIn == NULL) {
        return Z_STREAM_ERROR;
    }
    f = f == Z_FINISH ? Z_BUF_ERROR : Z_OK;
    r = Z_BUF_ERROR;
    while (1) {
        switch (z->state->mode) {
        case INFLATE_METHOD:
            NEEDBYTE
            if (((z->state->sub.method = NEXTBYTE) & 0xF) != Z_DEFLATED) {
                z->state->mode = INFLATE_BAD;
                z->msg = "unknown compression method";
                z->state->sub.marker = SYNC_IMPOSSIBLE;
                break;
            }
            if ((z->state->sub.method >> 4) + 8 > z->state->wbits) {
                z->state->mode = INFLATE_BAD;
                z->msg = "invalid window size";
                z->state->sub.marker = SYNC_IMPOSSIBLE;
                break;
            }
            z->state->mode = INFLATE_FLAG;
        case INFLATE_FLAG:
            NEEDBYTE
            b = NEXTBYTE;
            /* the method and flag bytes, as a 16-bit number, are a multiple of 31 */
            if (((z->state->sub.method << 8) + b) % 31) {
                z->state->mode = INFLATE_BAD;
                z->msg = "incorrect header check";
                z->state->sub.marker = SYNC_IMPOSSIBLE;
                break;
            }
            if (!(b & PRESET_DICT)) {
                z->state->mode = INFLATE_BLOCKS;
                break;
            }
            z->state->mode = INFLATE_DICT4;
        case INFLATE_DICT4:
            NEEDBYTE
            z->state->sub.check.need = (u32)NEXTBYTE << 24;
            z->state->mode = INFLATE_DICT3;
        case INFLATE_DICT3:
            NEEDBYTE
            z->state->sub.check.need += (u32)NEXTBYTE << 16;
            z->state->mode = INFLATE_DICT2;
        case INFLATE_DICT2:
            NEEDBYTE
            z->state->sub.check.need += (u32)NEXTBYTE << 8;
            z->state->mode = INFLATE_DICT1;
        case INFLATE_DICT1:
            NEEDBYTE
            z->state->sub.check.need += (u32)NEXTBYTE;
            z->adler = z->state->sub.check.need;
            z->state->mode = INFLATE_DICT0;
            return Z_NEED_DICT;
        case INFLATE_DICT0:
            z->state->mode = INFLATE_BAD;
            z->msg = "need dictionary";
            z->state->sub.marker = 0; /* inflateSync can try */
            return Z_STREAM_ERROR;
        case INFLATE_BLOCKS:
            r = inflate_blocks(z->state->blocks, z, r);
            if (r == Z_DATA_ERROR) {
                z->state->mode = INFLATE_BAD;
                z->state->sub.marker = 0; /* inflateSync can try */
                break;
            }
            if (r == Z_OK) {
                r = f;
            }
            if (r != Z_STREAM_END) {
                return r;
            }
            r = f;
            inflate_blocks_reset(z->state->blocks, z, &z->state->sub.check.was);
            if (z->state->nowrap) {
                z->state->mode = INFLATE_DONE;
                break;
            }
            z->state->mode = INFLATE_CHECK4;
        case INFLATE_CHECK4:
            NEEDBYTE
            z->state->sub.check.need = (u32)NEXTBYTE << 24;
            z->state->mode = INFLATE_CHECK3;
        case INFLATE_CHECK3:
            NEEDBYTE
            z->state->sub.check.need += (u32)NEXTBYTE << 16;
            z->state->mode = INFLATE_CHECK2;
        case INFLATE_CHECK2:
            NEEDBYTE
            z->state->sub.check.need += (u32)NEXTBYTE << 8;
            z->state->mode = INFLATE_CHECK1;
        case INFLATE_CHECK1:
            NEEDBYTE
            z->state->sub.check.need += (u32)NEXTBYTE;
            if (z->state->sub.check.was != z->state->sub.check.need) {
                z->state->mode = INFLATE_BAD;
                z->msg = "incorrect data check";
                z->state->sub.marker = SYNC_IMPOSSIBLE;
                break;
            }
            z->state->mode = INFLATE_DONE;
        case INFLATE_DONE:
            return Z_STREAM_END;
        case INFLATE_BAD:
            return Z_DATA_ERROR;
        default:
            return Z_STREAM_ERROR;
        }
    }
}

// cc: GCC 2.95.2
s32 inflateEnd(ZStream *z) {
    return inflateEndInline(z);
}

// cc: PsyQ 4.6
static inline s32 inflateEndInline(ZlibStream *z) {
    if (z == NULL || z->state == NULL || z->zfree == NULL) {
        return (-2);
    }
    if (z->state->blocks != NULL) {
        func_8003C378(z->state->blocks, z);
    }
    z->zfree(z->opaque, z->state);
    z->state = NULL;
    return 0;
}

// cc: GCC 2.95.2
s32 inflateInit2_(ZStream *z, s32 w, const u8 *version, s32 streamSize) {
    if (version == NULL || version[0] != ZLIB_VERSION[0] || streamSize != sizeof(ZStream)) {
        return Z_VERSION_ERROR;
    }
    if (z == NULL) {
        return Z_STREAM_ERROR;
    }
    z->msg = NULL;
    if (z->zalloc == NULL) {
        z->zalloc = zcalloc;
        z->opaque = NULL;
    }
    if (z->zfree == NULL) {
        z->zfree = zcfree;
    }
    if ((z->state = ZALLOC(z, 1, sizeof(InflateState))) == NULL) {
        return Z_MEM_ERROR;
    }
    z->state->blocks = NULL;
    z->state->nowrap = 0;
    if (w < 0) {
        w = -w;
        z->state->nowrap = 1;
    }
    if (w < MIN_WBITS || w > MAX_WBITS) {
        inflateEndInline(z);
        return Z_STREAM_ERROR;
    }
    z->state->wbits = w;
    if ((z->state->blocks = inflate_blocks_new(z, z->state->nowrap ? NULL : adler32, 1 << w))
        == NULL) {
        inflateEndInline(z);
        return Z_MEM_ERROR;
    }
    inflateResetInline(z);
    return Z_OK;
}

// cc: GCC 2.95.2
s32 inflateInit_(ZStream *z, const u8 *version, s32 streamSize) {
    return inflateInit2_(z, DEF_WBITS, version, streamSize);
}

// cc: GCC 2.95.2
s32 inflateReset(ZStream *z) {
    return inflateResetInline(z);
}

// cc: PsyQ 4.6
static inline s32 inflateResetInline(ZlibStream *z) {
    if (z == NULL || z->state == NULL) {
        return (-2);
    }
    z->total_in = z->total_out = 0;
    z->msg = NULL;
    z->state->mode = z->state->nowrap ? 7 : 0;
    func_8003C2B8(z->state->blocks, z, NULL);
    return 0;
}

// cc: GCC 2.95.2
s32 inflateSetDictionary(ZStream *z, const u8 *dictionary, u32 dictLength) {
    u32 length = dictLength;

    if (z == NULL || z->state == NULL || z->state->mode != INFLATE_DICT0) {
        return Z_STREAM_ERROR;
    }
    if (adler32(1, dictionary, dictLength) != z->adler) {
        return Z_DATA_ERROR;
    }
    z->adler = 1;
    if (length >= (1U << z->state->wbits)) {
        length = (1 << z->state->wbits) - 1;
        dictionary += dictLength - length;
    }
    inflate_set_dictionary(z->state->blocks, dictionary, length);
    z->state->mode = INFLATE_BLOCKS;
    return Z_OK;
}

// cc: GCC 2.95.2
s32 inflateSync(ZStream *z) {
    u32 n;
    u8 *p;
    u32 m;
    u32 r;
    u32 w;

    if (z == NULL || z->state == NULL) {
        return Z_STREAM_ERROR;
    }
    if (z->state->mode != INFLATE_BAD) {
        z->state->mode = INFLATE_BAD;
        z->state->sub.marker = 0;
    }
    if ((n = z->availIn) == 0) {
        return Z_BUF_ERROR;
    }
    p = z->nextIn;
    m = z->state->sub.marker;

    while (n != 0 && m < 4) {
        if (*p == mark[m]) {
            m++;
        } else if (*p != 0) {
            m = 0;
        } else {
            m = 4 - m;
        }
        p++;
        n--;
    }

    z->totalIn += p - z->nextIn;
    z->nextIn = p;
    z->availIn = n;
    z->state->sub.marker = m;
    if (m != 4) {
        return Z_DATA_ERROR;
    }
    r = z->totalIn;
    w = z->totalOut;
    inflateResetInline(z);
    z->totalIn = r;
    z->totalOut = w;
    z->state->mode = INFLATE_BLOCKS;
    return Z_OK;
}

// cc: GCC 2.95.2
s32 inflateSyncPoint(ZStream *z) {
    if (z == NULL || z->state == NULL || z->state->blocks == NULL) {
        return Z_STREAM_ERROR;
    }
    return inflate_blocks_sync_point(z->state->blocks);
}

// cc: GCC 2.95.2
s32 inflate_blocks(InflateBlocksState *s, ZStream *z, s32 r) {
    u32 t;
    u32 b;
    u32 k;
    u8 *p;
    u32 n;
    u8 *q;
    u32 m;

    LOAD
    while (1) {
        switch (s->mode) {
        case BLOCKS_TYPE:
            NEEDBITS(3)
            t = (u32)b & 7;
            s->last = t & 1;
            switch (t >> 1) {
            case 0: /* stored */
                DUMPBITS(3)
                t = k & 7; /* go to a byte boundary */
                DUMPBITS(t)
                s->mode = BLOCKS_LENS;
                break;
            case 1: { /* fixed */
                u32 bl;
                u32 bd;
                InflateHuft *tl;
                InflateHuft *td;

                inflate_trees_fixed(&bl, &bd, &tl, &td, z);
                s->sub.decode.codes = inflate_codes_new(bl, bd, tl, td, z);
                if (s->sub.decode.codes == NULL) {
                    r = Z_MEM_ERROR;
                    LEAVE
                }
                DUMPBITS(3)
                s->mode = BLOCKS_CODES;
                break;
            }
            case 2: /* dynamic */
                DUMPBITS(3)
                s->mode = BLOCKS_TABLE;
                break;
            case 3: /* illegal */
                DUMPBITS(3)
                s->mode = BLOCKS_BAD;
                z->msg = "invalid block type";
                r = Z_DATA_ERROR;
                LEAVE
            }
            break;
        case BLOCKS_LENS:
            NEEDBITS(32)
            /* the length, then its complement */
            if ((((~b) >> 16) & 0xFFFF) != (b & 0xFFFF)) {
                s->mode = BLOCKS_BAD;
                z->msg = "invalid stored block lengths";
                r = Z_DATA_ERROR;
                LEAVE
            }
            s->sub.left = (u32)b & 0xFFFF;
            b = k = 0; /* dump the bits */
            s->mode = s->sub.left ? BLOCKS_STORED : (s->last ? BLOCKS_DRY : BLOCKS_TYPE);
            break;
        case BLOCKS_STORED:
            if (n == 0) {
                LEAVE
            }
            NEEDOUT
            t = s->sub.left;
            if (t > n) {
                t = n;
            }
            if (t > m) {
                t = m;
            }
            memcpy(q, p, t);
            p += t;
            n -= t;
            q += t;
            m -= t;
            if ((s->sub.left -= t) != 0) {
                break;
            }
            s->mode = s->last ? BLOCKS_DRY : BLOCKS_TYPE;
            break;
        case BLOCKS_TABLE:
            /* HLIT - 257 (5 bits), HDIST - 1 (5 bits) and HCLEN - 4 (4 bits) */
            NEEDBITS(14)
            s->sub.trees.table = t = (u32)b & 0x3FFF;
            if ((t & 0x1F) > 29 || ((t >> 5) & 0x1F) > 29) {
                s->mode = BLOCKS_BAD;
                z->msg = "too many length or distance symbols";
                r = Z_DATA_ERROR;
                LEAVE
            }
            t = 258 + (t & 0x1F) + ((t >> 5) & 0x1F);
            if ((s->sub.trees.blens = ZALLOC(z, t, sizeof(u32))) == NULL) {
                r = Z_MEM_ERROR;
                LEAVE
            }
            DUMPBITS(14)
            s->sub.trees.index = 0;
            s->mode = BLOCKS_BTREE;
        case BLOCKS_BTREE:
            /* the bit lengths of the code lengths, in border's order */
            while (s->sub.trees.index < 4 + (s->sub.trees.table >> 10)) {
                NEEDBITS(3)
                s->sub.trees.blens[border[s->sub.trees.index++]] = (u32)b & 7;
                DUMPBITS(3)
            }
            while (s->sub.trees.index < 19) {
                s->sub.trees.blens[border[s->sub.trees.index++]] = 0;
            }
            s->sub.trees.bb = 7;
            t = inflate_trees_bits(s->sub.trees.blens, &s->sub.trees.bb, &s->sub.trees.tb, s->hufts, z);
            if (t != Z_OK) {
                ZFREE(z, s->sub.trees.blens);
                r = t;
                if (r == Z_DATA_ERROR) {
                    s->mode = BLOCKS_BAD;
                }
                LEAVE
            }
            s->sub.trees.index = 0;
            s->mode = BLOCKS_DTREE;
        case BLOCKS_DTREE:
            while (t = s->sub.trees.table,
                   s->sub.trees.index < 258 + (t & 0x1F) + ((t >> 5) & 0x1F)) {
                InflateHuft *h;
                u32 i;
                u32 j;
                u32 c;

                t = s->sub.trees.bb;
                NEEDBITS(t)
                h = s->sub.trees.tb + ((u32)b & inflate_mask[t]);
                t = h->bits;
                c = h->base;
                if (c < 16) {
                    DUMPBITS(t)
                    s->sub.trees.blens[s->sub.trees.index++] = c;
                } else { /* 16..18: repeat the last length or a zero */
                    i = c == 18 ? 7 : c - 14;
                    j = c == 18 ? 11 : 3;
                    NEEDBITS(t + i)
                    DUMPBITS(t)
                    j += (u32)b & inflate_mask[i];
                    DUMPBITS(i)
                    i = s->sub.trees.index;
                    t = s->sub.trees.table;
                    if (i + j > 258 + (t & 0x1F) + ((t >> 5) & 0x1F) || (c == 16 && i < 1)) {
                        ZFREE(z, s->sub.trees.blens);
                        s->mode = BLOCKS_BAD;
                        z->msg = "invalid bit length repeat";
                        r = Z_DATA_ERROR;
                        LEAVE
                    }
                    c = c == 16 ? s->sub.trees.blens[i - 1] : 0;
                    do {
                        s->sub.trees.blens[i++] = c;
                    } while (--j);
                    s->sub.trees.index = i;
                }
            }
            s->sub.trees.tb = NULL;
            {
                u32 bl;
                u32 bd;
                InflateHuft *tl;
                InflateHuft *td;
                InflateCodesState *c;

                /* at most 9 bits, which inflate_fast's lookahead needs */
                bl = 9;
                bd = 6;
                t = s->sub.trees.table;
                t = inflate_trees_dynamic(257 + (t & 0x1F), 1 + ((t >> 5) & 0x1F), s->sub.trees.blens,
                                  &bl, &bd, &tl, &td, s->hufts, z);
                ZFREE(z, s->sub.trees.blens);
                if (t != Z_OK) {
                    if (t == (u32)Z_DATA_ERROR) {
                        s->mode = BLOCKS_BAD;
                    }
                    r = t;
                    LEAVE
                }
                if ((c = inflate_codes_new(bl, bd, tl, td, z)) == NULL) {
                    r = Z_MEM_ERROR;
                    LEAVE
                }
                s->sub.decode.codes = c;
            }
            s->mode = BLOCKS_CODES;
        case BLOCKS_CODES:
            UPDATE
            if ((r = inflate_codes(s, z, r)) != Z_STREAM_END) {
                return inflate_flush(s, z, r);
            }
            r = Z_OK;
            inflate_codes_free(s->sub.decode.codes, z);
            LOAD
            if (!s->last) {
                s->mode = BLOCKS_TYPE;
                break;
            }
            s->mode = BLOCKS_DRY;
        case BLOCKS_DRY:
            FLUSH
            if (s->read != s->write) {
                LEAVE
            }
            s->mode = BLOCKS_DONE;
        case BLOCKS_DONE:
            r = Z_STREAM_END;
            LEAVE
        case BLOCKS_BAD:
            r = Z_DATA_ERROR;
            LEAVE
        default:
            r = Z_STREAM_ERROR;
            LEAVE
        }
    }
}

// cc: GCC 2.95.2
s32 inflate_blocks_free(InflateBlocksState *s, ZStream *z) {
    inflate_blocks_reset_inline(s, z, NULL);
    ZFREE(z, s->window);
    ZFREE(z, s->hufts);
    ZFREE(z, s);
    return Z_OK;
}

// cc: GCC 2.95.2
InflateBlocksState *inflate_blocks_new(ZStream *z, CheckFunc c, u32 w) {
    InflateBlocksState *s = ZALLOC(z, 1, sizeof(InflateBlocksState));

    if (s == NULL) {
        return s;
    }
    if ((s->hufts = ZALLOC(z, sizeof(InflateHuft), MANY)) == NULL) {
        ZFREE(z, s);
        return NULL;
    }
    if ((s->window = ZALLOC(z, 1, w)) == NULL) {
        ZFREE(z, s->hufts);
        ZFREE(z, s);
        return NULL;
    }
    s->end = s->window + w;
    s->checkfn = c;
    s->mode = BLOCKS_TYPE;
    inflate_blocks_reset_inline(s, z, NULL);
    return s;
}

// cc: GCC 2.95.2
void inflate_blocks_reset(InflateBlocksState *s, ZStream *z, u32 *c) {
    inflate_blocks_reset_inline(s, z, c);
}

// cc: GCC 2.95.2
static inline void inflate_blocks_reset_inline(InflateBlocksState *s, ZStream *z, u32 *c) {
    if (c != NULL) {
        *c = s->check;
    }
    if (s->mode == BLOCKS_BTREE || s->mode == BLOCKS_DTREE) {
        ZFREE(z, s->sub.trees.blens);
    }
    if (s->mode == BLOCKS_CODES) {
        inflate_codes_free(s->sub.decode.codes, z);
    }
    s->mode = BLOCKS_TYPE;
    s->bitk = 0;
    s->bitb = 0;
    s->read = s->write = s->window;
    if (s->checkfn != NULL) {
        z->adler = s->check = s->checkfn(0, NULL, 0);
    }
}

// cc: GCC 2.95.2
s32 inflate_blocks_sync_point(InflateBlocksState *s) {
    return s->mode == BLOCKS_LENS;
}

// cc: GCC 2.95.2
void inflate_codes_free(InflateCodesState *c, ZStream *z) {
    ZFREE(z, c);
}

// cc: GCC 2.95.2
InflateCodesState *inflate_codes_new(u32 bl, u32 bd, InflateHuft *tl, InflateHuft *td, ZStream *z) {
    InflateCodesState *c = ZALLOC(z, 1, sizeof(InflateCodesState));

    if (c != NULL) {
        c->mode = CODES_START;
        c->lbits = bl;
        c->dbits = bd;
        c->ltree = tl;
        c->dtree = td;
    }
    return c;
}

// cc: GCC 2.95.2
s32 inflate_fast(u32 bl, u32 bd, InflateHuft *tl, InflateHuft *td, InflateBlocksState *s,
                  ZStream *z) {
    InflateHuft *t;
    u32 e; /* extra bits or operation */
    u32 b;
    u32 k;
    u8 *p;
    u32 n;
    u8 *q;
    u32 m;
    u32 ml; /* mask for the literal/length tree */
    u32 md; /* mask for the distance tree */
    u32 c; /* bytes to copy */
    u32 d; /* distance back to copy from */
    u8 *r; /* copy source */

    LOAD
    ml = inflate_mask[bl];
    md = inflate_mask[bd];
    do {
        GRABBITS(20) /* the longest literal/length code */
        if ((e = (t = tl + ((u32)b & ml))->exop) == 0) {
            DUMPBITS(t->bits)
            *q++ = (u8)t->base;
            m--;
            continue;
        }
        do {
            DUMPBITS(t->bits)
            if (e & HUFT_EXTRA) {
                e &= HUFT_EXTRA_BITS;
                c = t->base + ((u32)b & inflate_mask[e]);
                DUMPBITS(e)
                GRABBITS(15) /* the longest distance code */
                e = (t = td + ((u32)b & md))->exop;
                do {
                    DUMPBITS(t->bits)
                    if (e & HUFT_EXTRA) {
                        e &= HUFT_EXTRA_BITS;
                        GRABBITS(e)
                        d = t->base + ((u32)b & inflate_mask[e]);
                        DUMPBITS(e)
                        m -= c;
                        if ((u32)(q - s->window) >= d) {
                            /* a match is at least 3 bytes long */
                            r = q - d;
                            *q++ = *r++;
                            c--;
                            *q++ = *r++;
                            c--;
                        } else { /* the source wraps around the window */
                            e = d - (u32)(q - s->window);
                            r = s->end - e;
                            if (c > e) {
                                c -= e;
                                do {
                                    *q++ = *r++;
                                } while (--e);
                                r = s->window;
                            }
                        }
                        do {
                            *q++ = *r++;
                        } while (--c);
                        break;
                    } else if ((e & HUFT_LEAF) == 0) {
                        t += t->base;
                        e = (t += ((u32)b & inflate_mask[e]))->exop;
                    } else {
                        z->msg = STR_INVALID_DISTANCE_CODE;
                        UNGRAB
                        UPDATE
                        return Z_DATA_ERROR;
                    }
                } while (1);
                break;
            }
            if ((e & HUFT_LEAF) == 0) {
                t += t->base;
                if ((e = (t += ((u32)b & inflate_mask[e]))->exop) == 0) {
                    DUMPBITS(t->bits)
                    *q++ = (u8)t->base;
                    m--;
                    break;
                }
            } else if (e & HUFT_END) {
                UNGRAB
                UPDATE
                return Z_STREAM_END;
            } else {
                z->msg = STR_INVALID_LITERAL_LENGTH_CODE;
                UNGRAB
                UPDATE
                return Z_DATA_ERROR;
            }
        } while (1);
    } while (m >= 258 && n >= 10);
    UNGRAB
    UPDATE
    return Z_OK;
}

// cc: GCC 2.95.2
s32 inflate_flush(InflateBlocksState *s, ZStream *z, s32 r) {
    u32 n;
    u8 *p;
    u8 *q;

    p = z->nextOut;
    q = s->read;

    /* as far as the end of the window */
    n = (q <= s->write ? s->write : s->end) - q;
    if (n > z->availOut) {
        n = z->availOut;
    }
    if (n != 0 && r == Z_BUF_ERROR) {
        r = Z_OK;
    }
    z->availOut -= n;
    z->totalOut += n;
    if (s->checkfn != NULL) {
        z->adler = s->check = s->checkfn(s->check, q, n);
    }
    memcpy(p, q, n);
    p += n;
    q += n;

    /* then from the start of the window, when it wrapped */
    if (q == s->end) {
        q = s->window;
        if (s->write == s->end) {
            s->write = s->window;
        }
        n = s->write - q;
        if (n > z->availOut) {
            n = z->availOut;
        }
        if (n != 0 && r == Z_BUF_ERROR) {
            r = Z_OK;
        }
        z->availOut -= n;
        z->totalOut += n;
        if (s->checkfn != NULL) {
            z->adler = s->check = s->checkfn(s->check, q, n);
        }
        memcpy(p, q, n);
        p += n;
        q += n;
    }
    z->nextOut = p;
    s->read = q;
    return r;
}

// cc: GCC 2.95.2
void inflate_set_dictionary(InflateBlocksState *s, const u8 *d, u32 n) {
    memcpy(s->window, d, n);
    s->read = s->write = s->window + n;
}

// cc: GCC 2.95.2
s32 inflate_trees_bits(u32 *c, u32 *bb, InflateHuft **tb, InflateHuft *hp, ZStream *z) {
    s32 r;
    u32 hn = 0; /* hufts used in hp */
    u32 *v = ZALLOC(z, 19, sizeof(u32)); /* work area for huft_build */

    if (v == NULL) {
        return Z_MEM_ERROR;
    }
    r = huft_build(c, 19, 19, NULL, NULL, tb, bb, hp, &hn, v);
    if (r == Z_DATA_ERROR) {
        z->msg = STR_OVERSUBSCRIBED_BIT_LENGTHS_TREE;
    } else if (r == Z_BUF_ERROR || *bb == 0) {
        z->msg = STR_INCOMPLETE_BIT_LENGTHS_TREE;
        r = Z_DATA_ERROR;
    }
    ZFREE(z, v);
    return r;
}

// cc: GCC 2.95.2
s32 inflate_trees_dynamic(u32 nl, u32 nd, u32 *c, u32 *bl, u32 *bd, InflateHuft **tl, InflateHuft **td,
                  InflateHuft *hp, ZStream *z) {
    s32 r;
    u32 hn = 0; /* hufts used in hp */
    u32 *v; /* work area for huft_build */

    if ((v = ZALLOC(z, 288, sizeof(u32))) == NULL) {
        return Z_MEM_ERROR;
    }
    r = huft_build(c, nl, 257, cplens, cplext, tl, bl, hp, &hn, v);
    if (r != Z_OK || *bl == 0) {
        if (r == Z_DATA_ERROR) {
            z->msg = "oversubscribed literal/length tree";
        } else if (r != Z_MEM_ERROR) {
            z->msg = "incomplete literal/length tree";
            r = Z_DATA_ERROR;
        }
        ZFREE(z, v);
        return r;
    }
    r = huft_build(c + nl, nd, 0, cpdist, cpdext, td, bd, hp, &hn, v);
    if (r != Z_OK || (*bd == 0 && nl > 257)) {
        if (r == Z_DATA_ERROR) {
            z->msg = "oversubscribed distance tree";
        } else if (r == Z_BUF_ERROR) {
            z->msg = "incomplete distance tree";
            r = Z_DATA_ERROR;
        } else if (r != Z_MEM_ERROR) {
            z->msg = "empty distance tree with lengths";
            r = Z_DATA_ERROR;
        }
        ZFREE(z, v);
        return r;
    }
    ZFREE(z, v);
    return Z_OK;
}

// cc: GCC 2.95.2
s32 inflate_trees_fixed(u32 *bl, u32 *bd, InflateHuft **tl, InflateHuft **td, ZStream *z) {
    *bl = fixed_bl;
    *bd = fixed_bd;
    *tl = fixed_tl;
    *td = fixed_td;
    return Z_OK;
}

// cc: GCC 2.95.2
const char *zError(s32 err) {
    return z_errmsg[Z_NEED_DICT - err];
}

// cc: GCC 2.95.2
void *zcalloc(void *opaque, s32 items, s32 size) {
    /* calloc and free were linked to the same break stub, which takes nothing */
    return ((void *(*)(s32, s32))breakForever)(items, size);
}

// cc: GCC 2.95.2
void zcfree(void *opaque, void *ptr) {
    /* calloc and free were linked to the same break stub, which takes nothing */
    ((void (*)(void *))breakForever)(ptr);
}

// cc: GCC 2.95.2
const char *zlibVersion(void) {
    return ZLIB_VERSION;
}

// cc: PsyQ 4.6
static inline void zlib_blocks_reset_local(ZlibBlockState *blocks, ZlibStream *stream, u32 *check) {
    if (check != 0) {
        *check = blocks->check;
    }
    if (blocks->mode == 4 || blocks->mode == 5) {
        stream->zfree(stream->opaque, blocks->sub.trees.blens);
    }
    if (blocks->mode == 6) {
        func_8003CD7C(blocks->sub.decode.codes, stream);
    }
    blocks->mode = 0;
    blocks->bitk = 0;
    blocks->bitb = 0;
    blocks->read = blocks->write = blocks->window;
    if (blocks->checkfn != 0) {
        stream->adler = blocks->check = blocks->checkfn(0, 0, 0);
    }
}
