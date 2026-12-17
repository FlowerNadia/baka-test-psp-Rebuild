extern void (*title_state_handlers[])(void),(*title_draw_handlers[])(void);
extern u8 title_scene_state[],system_save_live[],game_runtime_flags[],options_scene_state[];
extern s32 options_selected_voice_index(void),audio_channel_is_fading(s32),options_have_changed(void);
extern void audio_stop_channel_immediate(s32),libc_copy_bytes(void*,void*,s32);
void scene_2_tick(void){title_state_handlers[title_scene_state[0xb4]]();title_draw_handlers[title_scene_state[0xb5]]();}
s32 options_selected_voice_enabled(void){s32 n=options_selected_voice_index();if(n<13)return system_save_live[0x1600+n]!=0;return 0;}
void options_commit_changes(void){s32 n=audio_channel_is_fading(0)==0;n+=audio_channel_is_fading(1)==0;if(n>=2){if(options_have_changed()){game_runtime_flags[0x44]=1;libc_copy_bytes(game_runtime_flags+0x18,system_save_live+0x15f4,0x28);}game_runtime_flags[0x45]=0;*(s32*)(options_scene_state+0xd0)=1;}}
void options_stop_muted_slots(void){if(!system_save_live[0x15f4])audio_stop_channel_immediate(0);if(!system_save_live[0x15fe])audio_stop_channel_immediate(1);options_scene_state[0xb0]++;}
