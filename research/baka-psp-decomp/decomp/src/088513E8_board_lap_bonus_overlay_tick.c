typedef struct {u8 state,pad[5];s16 timer;u8 body[0x29c];u8 anim[100];} State513;
typedef struct {u8 pad[0x46];u8 id;u8 pad2[0x35];s32 handle;} Global513;
typedef struct {u8 pad[0x48];s32(*a)(void*,s32,s32);s32(*b)(void*,s32,s32);} Table513;
extern State513 lap_bonus_screen;
extern Global513 board_scene_state;
extern Table513 D_0893C00C;
extern u8 board_event_overlay_state[8],board_player_table[];
extern void board_build_lap_bonus_notice(void),lap_bonus_screen_reset(void),choice_anim_set_amplitude(s32),sound_play_rotating_effect(s32);
extern void choice_items_init_wave(void*,s32,s32,s32,s32);
extern u8*board_get_turn_info(void);
extern s32 items_get_or_default(void*,u8);
extern void board_player_set_visual_state(s32,s32),board_info_panel_set_visible(s32,s32);
extern s32 wave_items_step(void*,s32),blc_entry_has_anim_result(u8);
s32 board_lap_bonus_overlay_tick(void){
State513*state=&lap_bonus_screen;
switch(state->state){
case 0:{
u8*p;
board_event_overlay_state[1]=1;board_build_lap_bonus_notice();
choice_anim_set_amplitude(64);choice_items_init_wave(state->anim,6,12,0,0);sound_play_rotating_effect(14);
p=board_get_turn_info();board_player_set_visual_state(items_get_or_default(board_player_table,p[2]),5);
board_info_panel_set_visible(board_scene_state.handle,0);
state->state++;break;}
case 1:if(wave_items_step(state->anim,0))state->state++;break;
case 2:if(D_0893C00C.a((u8*)state+4,8,128))state->state++;break;
case 3:if(D_0893C00C.b((u8*)state+4,8,0))state->state++;break;
case 4:if(blc_entry_has_anim_result(board_scene_state.id))state->state++;break;
case 5:state->state=6;break;
case 6:if(++state->timer>=90){state->timer=0;state->state=7;}break;
case 7:board_event_overlay_state[1]=0;state->state=8;break;
default:
board_player_set_visual_state(items_get_or_default(board_player_table,board_scene_state.id),0);
board_info_panel_set_visible(board_scene_state.handle,1);lap_bonus_screen_reset();return 1;
}return 0;
}