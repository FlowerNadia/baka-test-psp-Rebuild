typedef struct {u8 state,active;s16 alpha;u8 pad4[5];u8 mode,padA[2],tick,count;u16 timer;s16 anim;u8 flag,visible;u16 items[24];} State;
extern State board_intro_state;
extern struct{u8 pad[0x2e];u8 flag,id;}scenario_session;
extern struct{u8 pad[0x130];s32 a,b;}board_scene_state;extern u8 board_player_table[];
extern struct{u8 pad[0x10];s32(*keys)(s32);}pad_api;
extern struct{u8 pad[0x48];s32(*move)(void*,s32,s32);s32(*fade)(void*,s32,s32);}D_0893C00C;
extern void voice_play_group_for_character(s32,u8),sound_play_rotating_effect(s32),board_reset_intro(void),text_block_reset(s32),text_block_init(s32,s32,s32,s32,s32,s32),text_block_append_string(s32,s32,s32,s32,s32),text_block_build_texture(s32);
extern s32 board_intro_reveal_step(void);extern u8*board_get_turn_info(void),*items_get_or_default(void*,u8);
s32 board_intro_tick(void){s32 keys=pad_api.keys(0);s32 state=board_intro_state.state;u8 mode,id;u8 *info; s32 i;u16 *p;
switch(state){case 0:board_intro_state.active=1;board_intro_state.visible=1;board_intro_state.alpha=255;mode=7;if(scenario_session.flag)mode=8;board_intro_state.mode=mode;
text_block_reset(board_scene_state.a);text_block_init(board_scene_state.b,0,14,166,168,61);text_block_append_string(board_scene_state.b,0,81,10,40);text_block_append_string(board_scene_state.b,0,82,10,18);text_block_build_texture(board_scene_state.b);sound_play_rotating_effect(34);
if(scenario_session.flag){info=board_get_turn_info();info=items_get_or_default(board_player_table,info[1]);voice_play_group_for_character(76,info[9]);}else{id=scenario_session.id+77;info=board_get_turn_info();info=items_get_or_default(board_player_table,info[1]);voice_play_group_for_character(id,info[9]);}board_intro_state.state=1;break;
case 1:if(board_intro_reveal_step())board_intro_state.state=2;break;
case 2:if(++board_intro_state.timer>=180||(keys&0x2000)){board_intro_state.timer=0;board_intro_state.state=3;}break;
case 3:if(D_0893C00C.fade(&board_intro_state.alpha,16,0)){board_intro_state.flag=1;board_intro_state.visible=0;if(!scenario_session.flag){info=board_get_turn_info();info=items_get_or_default(board_player_table,info[1]);voice_play_group_for_character(80,info[9]);}board_intro_state.state=4;}break;
case 4:if(D_0893C00C.move(&board_intro_state.anim,4,64)){board_intro_state.count=1;board_intro_state.state=5;}break;
case 5:if(++board_intro_state.timer>=60||(keys&0x2000)){board_intro_state.timer=0;board_intro_state.state=6;}break;
case 6:if(++board_intro_state.tick>=6){board_intro_state.tick=0;if(++board_intro_state.count>=6)board_intro_state.count=6;}for(i=0;i<board_intro_state.count;i++){if(D_0893C00C.move(&board_intro_state.items[i],40,480)&&i==board_intro_state.count-1)board_intro_state.state=7;}break;
default:board_reset_intro();return 1;}return 0;}