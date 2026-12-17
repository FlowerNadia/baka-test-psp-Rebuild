typedef struct{ s16 x,y;} XY7;
extern XY7 board_motion_get_draw_origin(void*);extern u8 board_collect_neighbors(s32,s32,u8*);
extern s32 board_direction_between_tiles(s32,u8);extern void board_get_tile_pixel_position(s32,s16*,s16*),board_scale_position(s16*,s16*);
extern s32 board_point_in_padded_view(s16,s16,s32,s32),board_link_sprite_id(s32,u8);
extern void sprite_tile_set_pos_color(s16,s16,s32,s32),sprite_tile_draw_id(u16,u16,s32);
extern u8 board_scene_state[];extern XY7 board_link_offsets[];extern u32 D_0893C430[];
void board_draw_tile_links(u8 id){XY7 origin,pos;u8 ids[4];u8 count;s32 i,kind;u32 tile;origin=board_motion_get_draw_origin(board_scene_state+0xa8);count=board_collect_neighbors(id,255,ids);for(i=0;i<count;i++){kind=board_direction_between_tiles(id,ids[i]);if(kind!=0&&kind!=3){board_get_tile_pixel_position(id,&pos.x,&pos.y);pos.x+=board_link_offsets[kind].x;pos.y+=board_link_offsets[kind].y;board_scale_position(&pos.x,&pos.y);if(board_point_in_padded_view(pos.x,pos.y,56,30)){tile=D_0893C430[kind];sprite_tile_set_pos_color(pos.x-origin.x,pos.y-origin.y,65535,-1);sprite_tile_draw_id(board_link_sprite_id(id,ids[i]),tile,0);}}}}