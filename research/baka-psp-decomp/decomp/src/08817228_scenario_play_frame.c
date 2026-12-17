typedef struct {u8 p[12];s32(*c)(s32);s32(*a)(s32);s32(*b)(s32);} InputFns;
typedef struct {u8 p[0x12];u8 f12;u8 q[0x2d];s32 a,b,c;u16 mode,state;u8 r[0xa4];u8 flag;u8 s[0x811];u8 f906;u8 t[0x355];u8 result;} InputState;
typedef struct{u8 p[2];u8 flag,state;} Mode;
typedef struct{u8 p[12];u16 mode;u8 q[0x15];u8 toggle;u8 r[0x23];u8 busy;} UI;
typedef struct{u8 p[0x15ff];u8 toggle;} Config;
extern InputFns pad_api;extern InputState dialogue_script_state;extern Mode scenario_modes;extern UI game_runtime_flags;extern Config system_save_live;extern s32(*scenario_play_handlers[])(s32);
extern s32 voice_poll_stop_fades(void),msg_can_start_skip(void),backlog_open(void),snapshot_shortcut_pressed(void);
extern void sound_play_rotating_effect(s32),msg_restore_auto_mode(void),dialogue_reset_after_scenario(void),dialogue_draw_slot_sprites(void),scenario_open_system_menu(void),scenario_save_session_state(void),scenario_save_for_snapshot_menu(void),snapshot_menu_init(s32,s32,s32),scenario_draw_frame(void);
s32 scenario_play_frame(void){s32 n;u16 mode;
dialogue_script_state.a=pad_api.a(0);dialogue_script_state.b=pad_api.c(0);dialogue_script_state.c=pad_api.b(0);
if(!voice_poll_stop_fades()){
n=scenario_play_handlers[scenario_modes.state](0);
if(n){dialogue_script_state.a=0;dialogue_script_state.b=0;dialogue_script_state.c=0;
if(n==1)dialogue_script_state.result=3;else if(n==3)dialogue_script_state.result=14;else if(scenario_modes.flag)dialogue_script_state.result=11;else scenario_modes.state=0;
}else if(msg_can_start_skip()&&dialogue_script_state.state!=2){
if(dialogue_script_state.a&0x8000){sound_play_rotating_effect(0);system_save_live.toggle^=1;game_runtime_flags.toggle=system_save_live.toggle;msg_restore_auto_mode();}
if(!game_runtime_flags.busy){mode=game_runtime_flags.mode;
if(mode!=1&&((dialogue_script_state.flag==1&&dialogue_script_state.f12==1)||dialogue_script_state.mode==1)){
if(dialogue_script_state.a&0x1000){if(!backlog_open())sound_play_rotating_effect(3);else{dialogue_reset_after_scenario();sound_play_rotating_effect(0);dialogue_script_state.f906=0;dialogue_draw_slot_sprites();scenario_modes.state=1;}}
else if(dialogue_script_state.a&8){dialogue_reset_after_scenario();sound_play_rotating_effect(4);scenario_open_system_menu();scenario_save_session_state();scenario_modes.state=2;}
else if(mode==0&&snapshot_shortcut_pressed()){dialogue_reset_after_scenario();sound_play_rotating_effect(4);scenario_save_for_snapshot_menu();snapshot_menu_init(12,dialogue_script_state.a==0x200,0);scenario_modes.state=3;}
}}}}scenario_draw_frame();return 0;}