
typedef struct { u8 p0[0x16]; s16 timer; u8 p18[3]; u8 flag1b; u8 p1c[13]; u8 mode; u8 state; u8 p2b; u8 age; u8 p2d[13]; s16 count; u8 p3c[10]; u8 index, rounds; u8 p48[8]; void *h50; u8 p54[4]; void *h58; u8 p5c[32]; void *h7c; u8 p80[72]; void *hc8; u8 pcc[96]; void *h12c; } BattleState;
extern BattleState board_scene_state;
extern u8 board_player_table[],board_turn_tile_scores[];
extern s32 (*D_0893C00C[])(void*,s32,s32);
extern u8 *items_get_or_default(void*,s32);
extern u8 *board_get_card_record(s32);
extern u8 select_first_byte_excluding(void*,s32);
extern s32 board_players_next_active(void*,s32),board_player_has_any_flags(void*,s32);
extern void board_player_update_flags(void*,s32,s32),board_player_set_card(void*,s32);
extern s32 board_try_turn_start_reaction(void),board_turn_notice_tick(void),board_dialogue_tick(void),board_command_poll(void),board_turn_action_tick(void),board_landing_tick(void),board_match_should_end(void),board_match_end_event_tick(void);
extern void board_delegation_cancel_tick(void),board_minimap_update(void*),board_play_turn_start_voice(void*,s32),board_tile_scores_build(void*,void*),board_advance_turn_player(void),board_dialogue_teardown(void),board_cpu_turn_init(s32);
extern s32 board_sidebar_step(void*,s32),board_info_panel_step_alpha(void*,s32);
extern s32 install_read_warning_tick(void);
extern void card_use_begin(void*,s32,s32),voice_play_group_for_character(s32,s32),board_landing_reset(s32),board_round_event_reset_work(void*),board_export_ranked_results(void),board_camera_pan_to_player(void*);
extern s32 board_motion_step(void*),board_round_event_is_enabled(void*),board_round_event_tick(void*);
static inline s32 ready(void) { if(install_read_warning_tick() & 255) return 1; return 0; }
u8 board_turn_loop_tick(void) {
u8 id=board_scene_state.index;
u8 *p=items_get_or_default(board_player_table,id);
s32 v,b; u8 n,other; s16 count;
board_delegation_cancel_tick();
board_minimap_update(board_scene_state.h7c);
switch(board_scene_state.state){
case 0:
 if(!board_player_has_any_flags(p,2) && !board_try_turn_start_reaction()) board_play_turn_start_voice(board_scene_state.h50,p[9]);
 board_scene_state.state=1;
done: return 0;
case 1:
 board_scene_state.flag1b=0;
 if(board_turn_notice_tick()){
 board_scene_state.count=0;
 board_tile_scores_build(board_turn_tile_scores,p);
 board_scene_state.mode=0;
 board_scene_state.state=3;
 if(board_player_has_any_flags(p,2)){board_player_update_flags(p,2,0);board_advance_turn_player();board_scene_state.state=7;}
 else if(board_try_turn_start_reaction()) board_scene_state.state=2;
 } goto done;
case 2:
 if(board_dialogue_tick()){board_dialogue_teardown();board_scene_state.state=3;} goto done;
case 3: {
 s32 readyResult;
 n=D_0893C00C[18](&board_scene_state.timer,16,255);
 n+=board_sidebar_step(board_scene_state.hc8,1);
 n+=board_info_panel_step_alpha(board_scene_state.h7c,1);
 if(n>=3){
 switch(install_read_warning_tick() & 255) {default: readyResult=1;break; case 0: readyResult=0;break;}
 if(readyResult)board_scene_state.state=4;
 board_cpu_turn_init(id);
 } goto done;
} case 4:
 if(board_command_poll()){
 if(board_scene_state.mode==1)card_use_begin(board_scene_state.h12c,id,p[14]);
 board_scene_state.state=5;
 }
 if((s16)++board_scene_state.count>=600){
 board_scene_state.count=0;
 other=select_first_byte_excluding(board_player_table,255);
 if(other==board_scene_state.index)voice_play_group_for_character(65,items_get_or_default(board_player_table,other)[9]);
 else voice_play_group_for_character(66,items_get_or_default(board_player_table,other)[9]);
 }goto done;
case 5: {
 s32 result=board_turn_action_tick();
 if(board_scene_state.age<25)return 1;
 if(result==1){
 if(board_scene_state.mode==3)board_scene_state.state=3;
 else if(board_scene_state.mode==1){
 if(board_get_card_record(p[14])[4]==3){
 board_scene_state.timer=0;board_landing_reset(p[5]);board_scene_state.state=6;
 }else board_scene_state.state=3;
 board_player_set_card(p,255);
 }else {board_advance_turn_player();board_scene_state.state=7;}
 }else if(result==2)board_scene_state.state=3;
 goto done;
} case 6: if(board_landing_tick()){board_advance_turn_player();board_scene_state.state=7;}goto done;
case 7: if(board_motion_step((u8*)&board_scene_state+0xa8))board_scene_state.state=8;goto done;
case 8:
 id=board_scene_state.index;
 if(id==board_players_next_active(board_player_table,255)){
 board_scene_state.rounds++;
 if(board_round_event_is_enabled(board_scene_state.h58)){board_round_event_reset_work(board_scene_state.h58);board_scene_state.state=10;}
 else board_scene_state.state=0;
 }else board_scene_state.state=0;
 if(board_match_should_end())board_scene_state.state=9;goto done;
case 9: if(board_match_end_event_tick()){board_export_ranked_results();board_scene_state.state=12;}goto done;
case 10: if(board_round_event_tick(board_scene_state.h58)==1){board_scene_state.state=11;board_camera_pan_to_player(items_get_or_default(board_player_table,board_scene_state.index));}goto done;
case 11: if(board_motion_step((u8*)&board_scene_state+0xa8))board_scene_state.state=0;goto done;
default:return 1;
}
}