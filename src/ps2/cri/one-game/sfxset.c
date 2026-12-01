/* sfxset: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

s32 SFXSET_GetTblPtn(SFX sfx) {
    return sfx->tbl_ptn;
}

// cc: ee-gcc2.96 -O2 -G0
/*
Decompilation failure:

Failed to evaluate expression MWSFD_FRMPRM_BUF_MAX at compile time; only simple arithmetic is supported for now
*/

/* Decompilation with context failed; here's the decompilation without context: */

void SFXSET_SetTblPtn(SFX sfx, s32 tbl_ptn) {
    sfx->tbl_ptn = tbl_ptn;
}
