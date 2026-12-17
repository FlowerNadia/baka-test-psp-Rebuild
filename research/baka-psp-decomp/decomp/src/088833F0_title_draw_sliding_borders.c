void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);void title_tile_horizontal(u16,u16,s16,s16,s32,s32,s32);
extern struct{u8 pad[0xAC];s16 y;}title_scene_state;
extern struct{u8 pad[0x120];u8*p;}sprite_resource_table;
extern struct{u16 a,b;s16 x,y;}title_border_strips[6];
void title_draw_sliding_borders(void){
 s16 y=title_scene_state.y;
 sprite_set_active_resource(18);texture_bind_with_offsets(sprite_resource_table.p+12,0,0);
title_tile_horizontal(title_border_strips[0].a,title_border_strips[0].b,title_border_strips[0].x,(s16)(title_border_strips[0].y-y),8,232,-1);
title_tile_horizontal(title_border_strips[1].a,title_border_strips[1].b,title_border_strips[1].x,(s16)(title_border_strips[1].y-y),8,8,-1);
title_tile_horizontal(title_border_strips[2].a,title_border_strips[2].b,title_border_strips[2].x,(s16)(title_border_strips[2].y-y),8,232,-1);
title_tile_horizontal(title_border_strips[3].a,title_border_strips[3].b,title_border_strips[3].x,(s16)(title_border_strips[3].y+y),8,232,-1);
title_tile_horizontal(title_border_strips[4].a,title_border_strips[4].b,title_border_strips[4].x,(s16)(title_border_strips[4].y+y),8,8,-1);
title_tile_horizontal(title_border_strips[5].a,title_border_strips[5].b,title_border_strips[5].x,(s16)(title_border_strips[5].y+y),8,232,-1);
}