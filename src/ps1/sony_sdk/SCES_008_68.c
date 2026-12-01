/* SCES_008_68: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-263
void *GsSetWorkBase(void *base) {
	void *old_base;

	old_base = s_gs_work_base;
	s_gs_work_base = base;
	return old_base;
}

// cc: cc1-psx-263
void SpuInit(void) { _SpuInit(0); }
