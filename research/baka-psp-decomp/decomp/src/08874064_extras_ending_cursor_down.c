extern s32 audio_output_channel_ids[];extern s32 sceAudioChangeChannelConfig(s32,s32);
s32 audio_set_channel_config(u32 a,s32 b){if(a>=4)return 0x80440010;return sceAudioChangeChannelConfig(audio_output_channel_ids[a],b);}
typedef struct {u8 pad[0x24];u8 f24,f25,f26,f27,f28;u8 pad29[5];u16 v2e;} StateB;
extern u8 extras_menu_state[];
typedef struct{void(*f[8])(void);} Dispatch;
extern Dispatch extras_menu_callbacks[];
void extras_dispatch_submenu_input(void){extras_menu_callbacks[extras_menu_state[0x5dd]].f[1]();}
extern void sound_play_rotating_effect(s32),extras_begin_scroll(s32,s32,s32),extras_step_selection(void*,s32,s32),extras_ending_update_selection(s32,s32),render_opening_character_ending_rows(void);
extern u16 extras_ending_row_offset(u8,u8);extern s32 extras_ending_get_scenario_id(u8,s32);
s32 extras_ending_confirm(void){StateB*p=(StateB*)(extras_menu_state+0x2a8);p->v2e=extras_ending_row_offset(p->f26,p->f27);p->f25=0;if(extras_ending_get_scenario_id(p->f28,p->v2e&255)<0x55){sound_play_rotating_effect(0);return -1;}sound_play_rotating_effect(3);return 0;}
s32 extras_ending_cursor_down(void){u8*p=extras_menu_state;StateB*q=(StateB*)(p+0x2a8);extras_begin_scroll(1,2,12);extras_step_selection(&q->f27,11,1);sound_play_rotating_effect(2);extras_ending_update_selection(0,0);render_opening_character_ending_rows();p[0x2cc]=0;return 0;}