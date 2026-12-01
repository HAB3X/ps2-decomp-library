/* visuals: PS1 CRI functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.8.1
static void sfx_despawn(void) { SFX(1, 1, 0); }

// cc: gcc-2.8.1
static void sfx_follow_done(void) { SFX(0, 1, fv.unk5C.value = 1); }

// cc: gcc-2.8.1
static void sfx_follows(void) { SFX(0, 1, fv.unk5C.value = 5); }

// cc: gcc-2.8.1
static void sfx_owner_split(void)
{
    SFX(0, 0, fx_owner.state = 2);
}

// cc: gcc-2.8.1
static void sfx_shuffle_done(void) { SFX(0, 0, fv.unk5C.fields.unk5E = 1); }

// cc: gcc-2.8.1
static void sfx_shuffle_left(void) { SFX(0, 0, (fv.unk5C.fields.unk5E = 5, fv.unk5C.value = 0x20)); }

// cc: gcc-2.8.1
static void sfx_shuffle_right(void) { SFX(0, 0, fv.unk5C.fields.unk5E = 5); }
