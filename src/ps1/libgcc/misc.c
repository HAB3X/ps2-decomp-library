/* misc: PS1 libgcc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void __builtin_delete(SFX_ID param_1)

{
  if (param_1 != 0) {
    Play_Sound2(param_1);
  }
  return;
}

// cc: unknown
void __builtin_delete_a(void)

{
  if (DAT_8004599c != 0) {
    Play_Sound2(DAT_8004599c);
  }
  return;
}
