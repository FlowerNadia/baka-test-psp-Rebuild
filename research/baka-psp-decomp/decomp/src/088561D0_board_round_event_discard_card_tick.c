extern u8 board_player_table[];
extern u8 *items_get_or_default(void*,s32);
extern s32 blc_entry_has_anim_result(s32),board_camera_pan_tick(void),board_get_focus_player(void);
extern void board_set_focus_player(s32),board_camera_pan_to_player(void*),board_player_set_visual_state(void*,s32),board_player_set_card(void*,s32);
s32 board_round_event_discard_card_tick(u8 *p){
u8 *r=items_get_or_default(board_player_table,p[2]);
switch(p[7]){
case 0:
board_camera_pan_to_player(r);board_set_focus_player(p[2]);p[9]=r[9];
p[0x2b5]=items_get_or_default(board_player_table,p[2])[0x1c];p[7]=1;break;
case 1:if(board_camera_pan_tick())p[7]=2;break;
case 2:if(++p[8]>=30){p[8]=0;p[7]=3;}break;
case 3:board_player_set_visual_state(items_get_or_default(board_player_table,board_get_focus_player()),4);p[7]=4;break;
case 4:if(blc_entry_has_anim_result(board_get_focus_player()))p[7]=5;break;
case 5:board_player_set_card(r,255);p[7]=6;break;
default:
board_player_set_visual_state(items_get_or_default(board_player_table,board_get_focus_player()),p[0x2b5]);p[7]=0;return 1;
}return 0;}