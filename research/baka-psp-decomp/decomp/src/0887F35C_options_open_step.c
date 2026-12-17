typedef struct {u8 pad[0x60];u8 toggle,a,b,state;u32 pad64,pad68; s32 ready;} State;
extern State sprite_dialog_state;extern void sound_play_rotating_effect(s32,...);extern s32 sprite_dialog_allows_choice(u8);
s32 sprite_dialog_confirm(void){s32 r=1;if(!sprite_dialog_allows_choice(sprite_dialog_state.state))return 1;sound_play_rotating_effect(0);switch(sprite_dialog_state.toggle){default:r=2;break;case 0:r=1;break;}return r;}
extern u8 system_save_live[];extern void options_adjust_value(u8*,s32,s32,s32);extern void voice_play_group_for_character(s32,s32);
s32 options_adjust_reveal_counter_speed(void){options_adjust_value(system_save_live+0x15fa,3,0,0);if(system_save_live[0x15fa]==0)voice_play_group_for_character(0x5b,255);else if(system_save_live[0x15fa]==3)voice_play_group_for_character(0x5a,255);else voice_play_group_for_character(255,255);return 1;}
s32 options_apply_text_speed(void){options_adjust_value(system_save_live+0x15f9,3,0,0);if(system_save_live[0x15f9]==0)voice_play_group_for_character(0x5b,255);else if(system_save_live[0x15f9]==3)voice_play_group_for_character(0x5a,255);else voice_play_group_for_character(255,255);return 1;}
typedef struct{u8 pad[0xb0];u8 count;u8 padb1[19];s16 current,previous;} Input;
extern Input options_scene_state;extern u8 game_runtime_flags[];
extern s32 (*fade_api[])(s32);extern s32 (*D_0893C00C[])(void*,s32,s32);
void options_open_step(void){if(game_runtime_flags[0x45]){if(D_0893C00C[18](&options_scene_state.current,16,255))options_scene_state.count++;options_scene_state.previous=options_scene_state.current;}else if(fade_api[8](8))options_scene_state.count++;}