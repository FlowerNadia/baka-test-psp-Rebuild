typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad9[0x87];
    struct {
        u8 f00;
        u8 f01;
        u8 pad2[3];
        u8 f05;
        u8 f06;
        u8 pad7[0x541];
        u8 f548[0x14];
        u8 f55C[0x14];
        u8 f570[0xC];
    } sub;
} State_08B13178;

extern State_08B13178 setup_scene_state;
extern void memset(void *, s32, u32);
extern void setup_render_stage_info(void);
extern void anim_counter_load_preset(void *, s32, s32);
extern void choice_anim_set_amplitude(s32);
extern void choice_items_init_wave(void *, s32, s32, s32, s32);

void setup_init_stage_panel(void) {
    memset(&setup_scene_state.sub, 0, sizeof(setup_scene_state.sub));
    setup_scene_state.sub.f01 = setup_scene_state.f08;
    setup_scene_state.sub.f05 = 8;
    setup_scene_state.sub.f06 = (((setup_scene_state.sub.f05 + 7) / 8) * 8) / 8;
    setup_render_stage_info();
    anim_counter_load_preset(setup_scene_state.sub.f548, 15, 1);
    anim_counter_load_preset(setup_scene_state.sub.f55C, 5, 1);
    choice_anim_set_amplitude(240);
    choice_items_init_wave(setup_scene_state.sub.f570, 1, 0, 0, 0);
}
