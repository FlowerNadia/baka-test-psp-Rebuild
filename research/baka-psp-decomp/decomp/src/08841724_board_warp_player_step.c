extern u8 board_scene_state[],board_player_table[];
u8 *items_get_or_default(void*,s32);
s32 board_warp_destination(u8),board_camera_pan_tick(void),board_event_overlay_tick(void);
void board_camera_pan_to_player(void*),board_event_overlay_begin(s32,s32,s32),board_player_relocate(void*,s32),board_player_snap_to_tile(void*);
s32 board_warp_player_step(u8 id) {
 u8 *p=items_get_or_default(board_player_table,id);
 u8 *state=board_scene_state+160;
 switch(*state) {
 case 0:
 board_event_overlay_begin(5,0,0);(*state)++;break;
 case 1:
 if(board_event_overlay_tick()) {
 board_player_relocate(p,board_warp_destination(p[5]));
 (*state)++;
 board_player_snap_to_tile(p);
 board_event_overlay_begin(6,0,0);
 board_camera_pan_to_player(p);
 }
 break;
 case 2:
 if(board_camera_pan_tick()) (*state)++;
 break;
 case 3:
 if(board_event_overlay_tick()) {board_event_overlay_begin(0,0,0);(*state)++;}
 break;
 default:
 *state=0;return 1;
 }
 return 0;
}