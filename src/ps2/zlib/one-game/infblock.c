/* infblock: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -Wall
#define ZALLOC(strm, items, size) \
    (strm)->opaque; \
    (strm)->opaque = (char *)((strm)->opaque) + (items) * (size);
#define ZFREE(strm, addr)

int inflate_blocks_free(s, z)
inflate_blocks_statef *s;
z_streamp z;
{
  inflate_blocks_reset(s, z, Z_NULL);
  ZFREE(z, s->window);
  ZFREE(z, s->hufts);
  ZFREE(z, s);
  return Z_OK;
}

// cc: ee-gcc2.96 -O2 -Wall -Wextra
#define ZALLOC(strm, items, size) \
    (strm)->opaque; \
    (strm)->opaque = (char *)((strm)->opaque) + (items) * (size);
#define ZFREE

inflate_blocks_statef *inflate_blocks_new(z, c, w)
z_streamp z;
check_func c;
uInt w;
{
  inflate_blocks_statef *s;

  s = (inflate_blocks_statef *)ZALLOC(z,1,sizeof(struct inflate_blocks_state));
  s->hufts = (inflate_huft *)ZALLOC(z, sizeof(inflate_huft), MANY);
  s->window = (Bytef *)ZALLOC(z, 1, w);
  s->end = s->window + w;
  s->checkfn = c;
  s->mode = TYPE;
  inflate_blocks_reset(s, z, Z_NULL);
  return s;
}
