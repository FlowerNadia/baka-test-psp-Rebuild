extern s32 board_tile_pixel_x(u8);
extern s32 board_tile_pixel_y(u8);
extern void board_camera_pan_to(s32,s32,s16);
extern u8 *items_get_or_default(void*,u8);
extern u8 board_player_table[];
extern s32 board_camera_pan_tick(void);
extern s32 board_event_overlay_tick(void);
extern void sound_play_rotating_effect(s32);
extern void board_event_overlay_begin(s32,s32,s32);
extern void board_set_tile_owner(u8,u8);
s32 board_round_event_swap_tiles_tick(u8 *p) {
s32 x;
switch(p[7]) {
case 0: x=board_tile_pixel_x(p[4]); board_camera_pan_to(30,x,(s16)(board_tile_pixel_y(p[4])-100)); p[9]=items_get_or_default(board_player_table,p[3])[9]; p[7]=1; break;
case 1: if(board_camera_pan_tick())p[7]=2; break;
case 2: p[8]=0;p[7]=3;break;
case 3: sound_play_rotating_effect(30);board_event_overlay_begin(7,0,0);p[7]=4;break;
case 4: if(board_event_overlay_tick())p[7]=5;break;
case 5: board_set_tile_owner(p[4],p[3]);x=board_tile_pixel_x(p[5]);board_camera_pan_to(30,x,(s16)(board_tile_pixel_y(p[5])-100));p[7]=6;break;
case 6: if(board_camera_pan_tick())p[7]=7;break;
case 7: p[8]=0;p[7]=8;break;
case 8: sound_play_rotating_effect(29);board_event_overlay_begin(7,0,0);p[7]=9;break;
case 9: if(board_event_overlay_tick())p[7]=10;break;
case 10: board_set_tile_owner(p[5],p[2]);p[7]=11;break;
default:p[7]=0;return 1;
}return 0;
}