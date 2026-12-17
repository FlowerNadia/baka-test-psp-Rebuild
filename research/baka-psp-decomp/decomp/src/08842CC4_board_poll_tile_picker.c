extern s32 (*pad_api[])(s32);
extern u8 board_scene_state[];
void sound_play_rotating_effect(s32),board_pan_from_input(s32),board_tile_popup_step(void*,s32,s32);
s32 board_tile_at_view_center(void),board_motion_step(void*),board_picker_accepts_tile(void*,s32),board_current_player_is_cpu(void);
s32 board_poll_tile_picker(u8 *p) {
 s32 keys=pad_api[4](0);
 s32 index=board_tile_at_view_center(),result=0;
 if(board_current_player_is_cpu()) {
 result=0;
 if(board_motion_step(board_scene_state+168)) {p[5]=p[7];result=1;}
 } else {
 board_pan_from_input(index);
 if(keys&0x2000) {
 if(p[6]==1) {
 if(board_picker_accepts_tile(p+8,index)) {sound_play_rotating_effect(0);p[5]=index;result=1;}
 else sound_play_rotating_effect(3);
 }
 } else if(keys&0x4000) {sound_play_rotating_effect(1);result=2;}
 if(index<64) board_tile_popup_step(p,index,1);
 else board_tile_popup_step(p,index,0);
 }
 return result;
}