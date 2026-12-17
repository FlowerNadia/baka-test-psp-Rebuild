#define F(p,t,o) (*(t*)((char*)(p)+(o)))
typedef union{u8 b[320];struct{u8 p[0x50];s32 v50;u8 q[0x28];s32 v7c;u8 z[0x48];s32 vc8;}w;} Config;extern Config board_scene_state;extern u8 board_player_table[];
s32 update_wheel_selection_state(void),board_move_steps_tick(s32),board_current_player_is_cpu(void),board_reaction_try_begin(s32,s32,s32),board_dialogue_tick(void),board_player_check_roll_streak(void*),board_info_panel_step_alpha(s32,s32),board_sidebar_step(s32,s32);
void board_dialogue_teardown(void),board_player_record_roll(void*,s32),board_step_voice_begin(s32,void*,s32);void*items_get_or_default(void*,s32);
u8 board_wheel_and_move_tick(void){void*p=items_get_or_default(board_player_table,board_scene_state.b[0x46]);s32 r,t,state;u8 id,a;
state=board_scene_state.b[0x15];switch(state){
case 0:r=update_wheel_selection_state();if(r==1){board_player_record_roll(p,board_scene_state.b[0x24]);t=board_player_check_roll_streak(p);board_scene_state.b[0x15]=2;if(t==2){id=F(p,u8,9);if(board_reaction_try_begin(id,0x29,board_current_player_is_cpu()))board_scene_state.b[0x15]=1;}else if(t==1){id=F(p,u8,9);if(board_reaction_try_begin(id,0x2a,board_current_player_is_cpu()))board_scene_state.b[0x15]=1;}}
else if(r==2){board_scene_state.b[0x15]=0;return 2;}break;
case 1:if(board_dialogue_tick()){board_dialogue_teardown();board_scene_state.b[0x15]=2;}break;
case 2:a=board_sidebar_step(board_scene_state.w.vc8,1);if((u8)(a+board_info_panel_step_alpha(board_scene_state.w.v7c,1))>=2){board_step_voice_begin(board_scene_state.w.v50,p,board_scene_state.b[0x24]);board_scene_state.b[0x15]=3;}break;
case 3:if(board_move_steps_tick(board_scene_state.b[0x46]))board_scene_state.b[0x15]=4;break;
default:board_scene_state.b[0x15]=0;return 1;}return 0;}