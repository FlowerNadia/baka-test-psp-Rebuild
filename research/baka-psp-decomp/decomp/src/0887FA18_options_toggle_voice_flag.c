extern u8 options_scene_state[],system_save_live[];
extern s32 cursor_step_wrap(void*,s8,s32,s32),asset_verify_listed_file(void),options_selected_voice_index(void);
extern s32 sound_play_rotating_effect(s32),voice_play_group_for_character(s32,s32),audio_stop_channel(s32);
s32 options_move_row(s8 a){if(cursor_step_wrap(options_scene_state+0xB2,(s8)a,9,1)!=2)sound_play_rotating_effect(2);options_scene_state[0xB5]=0;options_scene_state[0xB4]=0;voice_play_group_for_character(255,255);return 0;}
s32 options_install_check(void){if(asset_verify_listed_file()==1){audio_stop_channel(0);audio_stop_channel(1);options_scene_state[0xB3]=1;return 1;}system_save_live[0x15FC]=0;return 0;}
void options_toggle_voice_flag(void){s32 n=options_selected_voice_index();if(n<13){volatile u8*p=system_save_live+n;p[0x1600]=p[0x1600]^1;if(p[0x1600]){voice_play_group_for_character(0x5e,n);}else{voice_play_group_for_character(0x5f,n);}}}
