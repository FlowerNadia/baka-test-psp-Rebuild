typedef s32(*CB3)(void*,s32,s32);typedef s32(*CB1)(s32);
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern s32 title_scene_state[],game_runtime_flags[],fade_api[],D_0893C00C[];extern u8 options_scene_state[];
#define title_scene_state ((u8*)title_scene_state)
#define game_runtime_flags ((u8*)game_runtime_flags)

#define fade_api ((u8*)fade_api)
#define D_0893C00C ((u8*)D_0893C00C)
extern s32 (*options_row_handlers[])(void);
s32 toggle_state_flip(void*),ui_step_slide_tween(void*),title_update_white_fade(void),choice_anim_set_amplitude(s32),choice_items_init_wave(void*,s32,s32,s32,s32),wave_items_step(void*,s32),options_install_toggle(void),sound_play_rotating_effect(s32);
s32 title_slide_closed_tick(void){void*p=title_scene_state+168;if(ui_step_slide_tween(p)){F(title_scene_state,s16,172)=0;F(title_scene_state,s16,120)=76;toggle_state_flip(p);return 1;}title_update_white_fade();return 0;}
s32 title_close_row_animation_tick(void){void*p;choice_anim_set_amplitude(136);p=title_scene_state+156;if(wave_items_step(p,0)){choice_items_init_wave(title_scene_state+144,1,0,0,0);choice_items_init_wave(p,1,0,1,0);return 1;}return 0;}
void options_close_tick(void){s32 v=options_install_toggle();if(game_runtime_flags[69]){if(F(D_0893C00C,CB3,76)(options_scene_state+196,16,0)&&v)options_scene_state[176]=(u8)(options_scene_state[176]+1);}else if(F(fade_api,CB1,36)(8)&&v)options_scene_state[176]=(u8)(options_scene_state[176]+1);}
s32 options_adjust_selected_row(void){if(F(options_scene_state,s16,194)==0){if(options_row_handlers[options_scene_state[178]]())sound_play_rotating_effect(0);}return 0;}