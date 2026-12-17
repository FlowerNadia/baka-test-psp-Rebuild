extern s32 audio_output_channel_ids[];extern s32 sceAudioGetChannelRestLength(s32);
s32 audio_get_channel_rest_length(u32 a){if(a>=4)return 0x80440010;return sceAudioGetChannelRestLength(audio_output_channel_ids[a]);}
extern u8 extras_menu_state[];
extern void extras_begin_scroll(s32,s32,s32),extras_step_selection(void*,s32,s32),sound_play_rotating_effect(s32),render_opening_character_ending_rows(void),anim_counter_load_preset(void*,s32,s32);
extern u16 extras_ending_row_offset(u8,u8);
u16 extras_ending_row_index(u8 a,u8 b){s32 t=extras_menu_state[0x2d0]*5;return t+extras_ending_row_offset(a,b);}
void extras_ending_update_selection(s32 a,s32 b){if(a&255)anim_counter_load_preset(extras_menu_state+0x2a8,8,0);*(u16*)(extras_menu_state+0x2d6)=extras_ending_row_index(extras_menu_state[0x2ce],extras_menu_state[0x2cf]);}
s32 extras_ending_cursor_up(void){u8 *p=extras_menu_state;u8*q=p+0x2a8;extras_begin_scroll(-1,2,12);extras_step_selection(q+0x27,11,-1);sound_play_rotating_effect(2);extras_ending_update_selection(0,0);render_opening_character_ending_rows();p[0x2cc]=0;return 0;}