extern u8 dialogue_script_state[],scenario_session[],D_0896ABF0[];
extern void (*scenario_phase_handlers[])(void);extern void (*scene_api[])(void);extern s32 (*pad_api[])(s32);
extern void blc_entry_reset_animation(u8),dialogue_clear_window_text(s32),scenario_init_buffers(void),sound_play_rotating_effect(s32);extern s32 dialogue_upload_window_assets_step(void);
void scenario_scene_tick(void){scenario_phase_handlers[dialogue_script_state[0xc5c]]();}
void scene24_init_prompt(void){blc_entry_reset_animation(scenario_session[0x2d]);D_0896ABF0[6]=0;D_0896ABF0[7]=scenario_session[0x2d];D_0896ABF0[3]=0;D_0896ABF0[0]=1;D_0896ABF0[1]=0;D_0896ABF0[4]=0;}
s32 scenario_reinit_buffers_step(void){if(dialogue_upload_window_assets_step()){scenario_init_buffers();dialogue_clear_window_text(1);dialogue_script_state[0x17]=0;dialogue_script_state[0xc5c]=7;scene_api[8]();}return 0;}
void scene24_handle_prompt_input(void){s32 v=pad_api[4](0);if(v&0x2000){sound_play_rotating_effect(0);if(D_0896ABF0[2]==0){blc_entry_reset_animation(D_0896ABF0[7]);D_0896ABF0[6]=3;}D_0896ABF0[0]=6;return;}if(v&0xa0)D_0896ABF0[2]^=1;}