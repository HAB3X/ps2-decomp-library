/* saturn: PS1 libm functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.8.1
static void floor(u8 stage, u8 facing, u32 code)
{
    c_test_zero_words(floor_attrs, COUNT(floor_attrs));
    place(0x40, 0, 1);
    SATURN_TILE_ATTRS = floor_attrs;
    engine_obj.stage = stage;
    beast.unk15 = facing;
    func_8006E920(&beast, TILE_ATTR_VALUE(code));
}
