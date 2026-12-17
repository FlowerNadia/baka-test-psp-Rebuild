extern u8 board_group_change_state[],board_scene_state[];
s32 board_group_focus_x(s32);s32 board_group_focus_y(s32);void board_update_group_tile_bonus(s32);void board_clear_group_changes(void);void board_detect_group_changes(void);void board_motion_set_pixel_xy(void*,s32,s16);void board_event_overlay_begin(s32,s32,u8);s32 board_event_overlay_tick(void);
u8 board_group_change_tick(void){s32 i;s32 kind; s32 one;s32 n;s32 x;void*p;
switch((s32)board_group_change_state[0]){
case 0:if(!board_group_change_state[3]){board_clear_group_changes();return 1;}board_detect_group_changes();board_group_change_state[0]=1;break;
case 1:
for(i=board_group_change_state[2];i<7;i++){if(board_group_change_state[0x14+i]){
kind=board_group_change_state[0x14+i];one=1;n=i&255;if(kind==one)board_event_overlay_begin(9,n,board_group_change_state[4+i]);else board_event_overlay_begin(10,n,board_group_change_state[4+i]);
board_group_change_state[2]=i+1;board_group_change_state[0]=2;board_update_group_tile_bonus(n);p=board_scene_state+0xA8;x=board_group_focus_x(n);board_motion_set_pixel_xy(p,x,(s16)(board_group_focus_y(n)-136));return 0;}}
board_group_change_state[0]=3;break;
case 2:if(board_event_overlay_tick())board_group_change_state[0]=1;break;
default:board_clear_group_changes();return 1;
}return 0;}