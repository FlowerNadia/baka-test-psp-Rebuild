extern void sound_play_rotating_effect(s32);
extern void board_update_group_tile_bonus(s32);
extern void board_sell_tile(s32);
extern s32 board_tile_pixel_x(s32);
extern s32 board_tile_pixel_y(s32);
extern s32 board_tile_group(s32);
extern void board_set_focus_player(s32);
extern void board_camera_pan_to(s32,s32,s16);
extern s32 board_camera_pan_tick(void);
extern void board_event_overlay_begin(s32,s32,s32);
extern s32 board_event_overlay_tick(void);
extern u8 *items_get_or_default(void*,s32);
extern u8 board_player_table[];
s32 board_round_event_sell_tile_tick(u8 *p) {
s32 x;
switch(p[7]) {
case 0:
x=board_tile_pixel_x(p[4]);
board_camera_pan_to(30,x,(s16)(board_tile_pixel_y(p[4])-100));
board_set_focus_player(p[2]);
p[9]=items_get_or_default(board_player_table,p[2])[9];
p[7]=1; break;
case 1: if(board_camera_pan_tick())p[7]=2; break;
case 2: p[8]=0; p[7]=3; break;
case 3: sound_play_rotating_effect(30);board_event_overlay_begin(7,0,0);p[7]=4;break;
case 4: if(board_event_overlay_tick())p[7]=5;break;
case 5: board_sell_tile(p[4]);board_update_group_tile_bonus(board_tile_group(p[4]));p[7]=6;break;
default:p[7]=0;return 1;
}return 0;
}