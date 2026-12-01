/* mains: PS1 CRI functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.8.1
static void sfx_appear(void)
{
    struct EngineObj engine = engine_obj;
    fo_reset(3, 0);
    sigma_final_appear(&fo);
    assert(fo.unk6 == 1 && fo.x_pos.i.hi == 0x567 && fo.y_pos.i.hi == 0x287 && fo.unk17 == 0x18);
    fo_step(0, 1);
    sigma_final_appear(&fo);
    assert(fo.unk6 == 1);
    abc_object.unkC = 0x80;
    abc_object.unk10 = 0;
    fo_step(0, -1);
    sigma_final_appear(&fo);
    assert(fo.unk6 == 2 && (u16)abc_object.unk10 == 0x8032);
    fo.unk6 = 1;
    engine_obj.cur_character = CHARACTER_ZERO;
    fo_step(0, -1);
    sigma_final_appear(&fo);
    assert(fo.unk6 == 2 && (u16)abc_object.unk10 == 0x802D);
    sigma_final_appear(&fo);
    assert(fo.unk6 == 2);
    abc_object.unkC = 0;
    engine_obj.unk36.value = 0;
    fo.ext.main_74.upper_health = 0x10;
    sigma_final_appear(&fo);
    assert(fo.unk6 == 3 && fo.ext.main_74.target == 1 && fo.hp == 0x10 && fo.unk7E == 3 && engine_obj.unk36.value == 1 && FO_IS(fo.attack_box, &D_8010535C));
    D_80173C84 = 0;
    engine_obj.unk36.timer = 2;
    sigma_final_appear(&fo);
    assert(fo.hp == 0x10 && engine_obj.unk36.timer == 1);
    engine_obj.unk36.timer = 0;
    fo.unk7E = 2;
    sigma_final_appear(&fo);
    assert(fo.hp == 0x11 && fo.unk7E == 1);
    sigma_final_appear(&fo);
    assert(fo.hp == 0x12 && fo.unk7E == 3);
    fo.hp = 0x30;
    g_Player.script_state = 1;
    sigma_final_appear(&fo);
    assert(fo.unk5 == 2 && fo.unk6 == 0 && fo.unk17 == 0 && D_8013B8A0 == 0xA && FO_IS(D_8013B8B0, &D_80105368) && g_Player.script_state == 0);
    engine_obj = engine;
}

// cc: gcc-2.8.1
static void sfx_hide_show(void)
{
    u32 i;
    fo_reset(5, 0);
    sigma_final_hide_upper(&fo);
    assert(fo.unk6 == 1 && fo.ext.main_74.unk8C == 3 && fo.unk17 == 0x19);
    fo_step(0, 1);
    sigma_final_hide_upper(&fo);
    assert(fo.unk5 == 5 && fo.x_pos.i.hi == 0x500);
    fo_parts[0].unk5 = 3;
    fo_parts[1].unk5 = 3;
    fo_step(0, 0);
    sigma_final_hide_upper(&fo);
    assert(fo.unk5 == 5 && fo.x_pos.i.hi == 0 && fo.y_pos.i.hi == 0);
    fo_parts[2].unk5 = 3;
    fo.ext.main_74.target = 1;
    sigma_final_hide_upper(&fo);
    assert(fo.unk5 == 2 && fo.unk6 == 0 && fo.ext.main_74.target == 0 && D_8013B8A0 == 0x1E);
    fo.unk5 = 7;
    fo.unk6 = 0;
    sigma_final_hide_lower(&fo);
    assert(fo.unk6 == 1 && fo.ext.main_74.unk8C == 3 && fo.unk17 == 0x1B);
    fo.unk5 = 6;
    fo.unk6 = 0;
    fo.ext.main_74.lower_health = 0x28;
    sigma_final_show_lower(&fo);
    assert(fo.unk6 == 1 && fo.x_pos.i.hi == 0x450 && fo.y_pos.i.hi == 0x2B8 && fo.ext.main_74.target == 2 && fo.hp == 0x28 && fo.unk17 == 0x1A && fo.contact_damage == 9);
    fo_step(0, 1);
    sigma_final_show_lower(&fo);
    assert(fo.unk5 == 6);
    fo_step(0, -1);
    sigma_final_show_lower(&fo);
    assert(fo.unk5 == 2 && fo.unk6 == 0 && D_8013B8A0 == 0xA);
    for (i = 0; i < 3; i++)
        assert(fo_parts[i].unk5 == 3);
}

// cc: gcc-2.8.1
static void sfx_init(void)
{
    static u32 pages[8];
    struct EngineObj engine = engine_obj;
    u32* saved_pages = D_801406A8;
    u32 i;
    test_stage_graphics(pages);
    fo_reset(4, 0);
    fo.state = 0;
    engine_obj.enable_boss = 1;
    sigma_final_update(&fo);
    assert(fo.state == 1 && fo.unk5 == 3 && fo.unk6 == 0 && fo.hp == 0 && fo.contact_damage == 9 && fo.ext.main_74.lower_health == 0x30 && fo.ext.main_74.target == 0);
    assert(engine_obj.boss_ptr == &fo && engine_obj.enable_boss == 0);
    for (i = 0; i < 3; i++)
        assert(FO_IS(fo.ext.main_74.children[i], &shot_objects[i]) && shot_objects[i].id == 0x35 && shot_objects[i].unk2 == i);
    test_stage_graphics(saved_pages);
    fo.unk5 = 1;
    fo.ext.main_74.upper_health = 0x20;
    sigma_final_set_target(&fo, 1);
    fo.hp = 0x1F;
    sigma_final_update(&fo);
    assert(fo.ext.main_74.upper_health == 0x1F && engine_obj.enable_boss == 1 && FO_IS(fo.collision_data, D_80108284));
    sigma_final_set_target(&fo, 2);
    fo.hp = 0x2F;
    sigma_final_update(&fo);
    assert(fo.ext.main_74.lower_health == 0x2F && fo.ext.main_74.upper_health == 0x1F && FO_IS(fo.collision_data, D_80108304));
    sigma_final_set_target(&fo, 0);
    fo.collision_data = NULL;
    sigma_final_update(&fo);
    assert(engine_obj.enable_boss == 0 && fo.collision_data == NULL);
    engine_obj = engine;
}

// cc: gcc-2.8.1
static void sfx_pick(void)
{
    fo_reset(2, 0);
    D_8013B8A0 = 2;
    fo.ext.main_74.target = 1;
    func_8008DAE8(&fo);
    assert(D_8013B8A0 == 1 && fo.unk5 == 2 && fo.ext.main_74.pattern_index == 0);
    fo.ext.main_74.target = 0;
    func_8008DAE8(&fo);
    assert(D_8013B8A0 == 0 && fo.unk5 == 5 && fo.ext.main_74.pattern_index == 1);
    fo.ext.main_74.target = 1;
    func_8008DAE8(&fo);
    assert(fo.unk5 == 8 && fo.ext.main_74.pattern_index == 2);
    func_8008DAE8(&fo);
    assert(fo.unk5 == 6 && fo.ext.main_74.pattern_index == 3);
    cur_random = 1;
    func_8008DAE8(&fo);
    assert(fo.unk5 == 0xC && fo.ext.main_74.pattern_index == 4);
    func_8008DAE8(&fo);
    assert(fo.unk5 == 7 && fo.ext.main_74.pattern_index == 5);
    func_8008DAE8(&fo);
    assert(fo.unk5 == 8 && fo.ext.main_74.pattern_index == 6);
}

// cc: gcc-2.8.1
static u32 sfx_run(u32 row)
{
    sfx_cases[row]();
    return 1;
}

// cc: gcc-2.8.1
static void sfx_waits(void)
{
    fo_reset(8, 1);
    sigma_sequencer = &effect_objects[3];
    effect_objects[3].active = 1;
    sigma_final_summon(&fo);
    assert(fo.unk5 == 8);
    effect_objects[3].active = 0;
    sigma_final_summon(&fo);
    assert(fo.unk5 == 2 && fo.unk6 == 0 && D_8013B8A0 == 0x1E);
    fo_reset(10, 2);
    D_8013B8A8 = (struct ObjectHeader*)&effect_objects[4];
    effect_objects[4].active = 1;
    sigma_final_big_beam(&fo);
    assert(fo.unk6 == 2 && D_8013B8A8 == (struct ObjectHeader*)&effect_objects[4]);
    fo_reset(0xD, 3);
    fo.unk62 = 3;
    fo_step(1, 1);
    sigma_final_grab(&fo);
    assert(fo.unk5 == 0xB && fo.unk6 == 0 && fo.unk62 == 0 && fo.contact_damage == 9 && FO_IS(D_8013B8B0, &D_80105374));
}

// cc: gcc-2.8.1
static void sfx_wind(void)
{
    fo_reset(0xC, 1);
    fo.unk7C = 0x15;
    sigma_final_wind(&fo);
    assert(fo.unk6 == 1 && fo.unk7C == 0x14 && misc_objects[0].id == 0x37 && misc_objects[0].unk2 == 2 && misc_objects[0].ext.misc_55.owner == &fo);
    fo.unk7C = 0x16;
    sigma_final_wind(&fo);
    assert(fo.unk7C == 0x15 && misc_objects[1].active == 0 && D_8013B8B0 == NULL);
    fo.unk7C = 1;
    fo_step(1, 1);
    sigma_final_wind(&fo);
    assert(fo.unk6 == 2 && fo.unk7C == 0x3C && misc_objects[1].id == 0x37 && FO_IS(D_8013B8B0, &D_80105374));
    g_Player.x_pos.i.hi = 0x400;
    fo.unk7C = 0x16;
    sigma_final_wind(&fo);
    assert(fo.unk6 == 2 && fo.unk7C == 0x15 && g_Player.x_pos.i.hi == 0x403 && misc_objects[2].active == 0);
    fo.unk7C = 1;
    sigma_final_wind(&fo);
    assert(fo.unk6 == 3 && fo.unk7C == 0x5A && misc_objects[2].id == 0x37);
    fo.unk7C = 0x16;
    sigma_final_wind(&fo);
    assert(fo.unk6 == 3 && fo.unk7C == 0x15 && g_Player.x_pos.i.hi == 0x40A);
    fo.unk7C = 0xB;
    sigma_final_wind(&fo);
    assert(fo.unk7C == 0xA);
    fo.unk7C = 1;
    sigma_final_wind(&fo);
    assert(fo.unk6 == 4 && fo.unk7C == 0x5A);
    fo.unk7C = 0x16;
    sigma_final_wind(&fo);
    assert(fo.unk6 == 4 && fo.unk7C == 0x15);
    fo.unk7C = 0xB;
    sigma_final_wind(&fo);
    assert(fo.unk7C == 0xA);
    fo.unk7C = 1;
    sigma_final_wind(&fo);
    assert(fo.unk5 == 7 && fo.unk6 == 0);
}
