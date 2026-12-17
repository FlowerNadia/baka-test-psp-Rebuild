extern u8 boot_sequence_state[4],D_0896ABF0[12],game_runtime_flags[];
extern void (*scene_api[22])();
extern void (*D_08957E68[8])(void);
extern void (*font_dispatch[8])(s32);
typedef struct {void*p[19];s32(*write)(void*,s32,s32);} S179;
extern S179 D_0893C00C;
extern void scenario_clear_modes_and_free_work(void),snapshot_clear_skip_flag(void),choice_anim_set_amplitude(s32),wave_items_set_phase_step(s32),scene24_draw_prompt(void);
void boot_reset_request_progress(void){boot_sequence_state[1]=0;boot_sequence_state[3]=0;scene_api[10]();}
void game_reset_scenario_and_font(void){scenario_clear_modes_and_free_work();game_runtime_flags[0x47]=0;font_dispatch[5](0);snapshot_clear_skip_flag();choice_anim_set_amplitude(0x94);wave_items_set_phase_step(6);}
void scene_24_tick(void){D_08957E68[D_0896ABF0[0]]();if(D_0896ABF0[5]){scene_api[16](24);if(D_0896ABF0[2])scene_api[5](8);else scene_api[5](17);}else scene24_draw_prompt();}
void scene24_dim_selection(void){if(D_0893C00C.write(D_0896ABF0+10,8,0))D_0896ABF0[3]=0;}