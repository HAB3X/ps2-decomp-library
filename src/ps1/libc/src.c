/* src: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.7.2
static inline void kill(PEDESTRIAN *o)
{
    D_000976C0 = D_000976C0 - 1;
    o->flags = 0;
    o->dir.vz = 0;
    o->dir.vy = 0;
    o->dir.vx = 0;
    D_000C0340[D_000976C0] = o->slot;
    if (o->type == 6) {
        SEATED *q = &D_000976CC[o->idx];
        if (q->index) q->index = 0;
    }
}
