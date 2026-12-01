/* render: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.7.2
void AddPrimToOT(unsigned int prim) {
  register int *slot asm("$3");
  register unsigned char *tail asm("$1");

  OPAQUE_COPY(slot, &g_pOtActiveDepthSlot);
  slot = *(int **)slot;
  tail = (unsigned char *)slot[0];
  slot[0] = prim;
  if (tail != 0) {
    *(unsigned short *)tail = prim;
    prim >>= 16;
    tail[2] = prim;
    goto *ra;
  }
  slot[1] = prim;
}
