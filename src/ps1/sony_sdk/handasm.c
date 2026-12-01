/* handasm: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.7.2
void AddPrimToOTSlot(uint32_t p0, uint32_t p1) {
  HaRegs R;
  ha_enter(&R);
  R.r[4] = p0;
  R.r[5] = p1;
  ha_AddPrimToOTSlot(&R, 0x800168a0u);
  ha_leave(&R);
}
