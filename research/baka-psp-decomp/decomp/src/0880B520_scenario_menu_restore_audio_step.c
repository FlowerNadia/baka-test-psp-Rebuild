extern void scenario_refresh_message_hook_flags(s32);extern s32 scenario_use_alternate_menu_params(void);extern void confirm_dialog_open(s32,s32,s32,s32);extern s32 screen_effect_get_tile_alpha_byte(void);
typedef struct{u8 pad[0x954];u8 state,pad1,mode,pad2,flag;} Menu;extern Menu dialogue_script_state;
void scenario_open_system_menu(void){scenario_refresh_message_hook_flags(0);dialogue_script_state.state=5;confirm_dialog_open((scenario_use_alternate_menu_params()!=0)&255,0,12,0x4008);}
s32 scenario_menu_begin_restore(void){scenario_refresh_message_hook_flags(1);dialogue_script_state.state=1;dialogue_script_state.mode=screen_effect_get_tile_alpha_byte();dialogue_script_state.flag=0;return 0;}
typedef struct{u8 pad[0xa0];u16 a;u16 pad2;u16 b;} Save;extern Save scenario_session;
typedef struct{void(*f[22])(void);} Dispatch;extern Dispatch scene_api;
extern s32 script_transition_track_a_step(u16),script_transition_track_b_step(u16,s32);
s32 scenario_menu_restore_audio_step(void){if(script_transition_track_a_step(scenario_session.a)&&script_transition_track_b_step(scenario_session.b,0)){dialogue_script_state.state=4;scene_api.f[8]();}return 0;}
extern s32 script_op_effect_begin(s32,s32,s32);
s32 script_op_effect_wait_end(s32 a,s32 b){if(((a&255)|(b&255))||((u8*)&dialogue_script_state)[0x1c2]){script_op_effect_begin(0,0,0);return 1;}return 0;}