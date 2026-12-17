extern u8 board_scene_state[],board_player_table[];
extern u8 *items_get_or_default(void*,s32);
extern s32 board_player_has_completed_lap(void*);
extern s32 board_finish_voice_if_ready(void);
extern s32 board_event_overlay_tick(void);
extern void board_play_voice_unless_skipping(s32,s32),board_event_overlay_begin(s32,s32,s32),board_player_set_cash(void*,s32),board_player_clear_checkpoints(void*),board_event_overlay_clear(void);
s32 board_award_lap_bonus_step(s32 arg0) {
u8 *p=items_get_or_default(board_player_table,arg0&255);
s32 n; s32 one;
switch(board_scene_state[0x20]) {
case 0:
n=board_player_has_completed_lap(p);
one=1;
if(n) {
if(p[4]<250) p[4]=(u8)(p[4]+1)&255;
board_play_voice_unless_skipping(38,p[9]);
n=p[4]*100+100;
board_event_overlay_begin(3,0,n);
board_player_set_cash(p,*(s32*)p+n);
board_scene_state[0x20]=one;
}else return one;
break;
case 1:
if(board_event_overlay_tick())board_scene_state[0x20]=2;
break;
default:
if(board_finish_voice_if_ready()){
board_player_clear_checkpoints(p);board_event_overlay_clear();board_scene_state[0x20]=0;return 1;
}break;
}return 0;
}