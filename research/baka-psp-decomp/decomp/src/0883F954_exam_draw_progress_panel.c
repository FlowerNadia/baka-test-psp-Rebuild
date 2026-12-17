extern void sprite_set_active_resource(s32);
extern void sprite_draw_id_at(s32,s16,s16,s32,s32);
extern void sprite_draw_tile_at(s32,void*,s16,s16,s32,s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void board_draw_panel(s32,s16,s16,s32,s32,s32);
extern void text_block_draw_all(s32,s32,s32,s32);
typedef struct{u8 *data;s32 b,c,d;} DrawResource;
extern DrawResource sprite_resource_table[];extern s32 board_scene_state[];extern u8 D_00FA010E[];
void exam_draw_progress_panel(u8 *a,s16 x,s16 y,s32 p){sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table[55].data+12,0,0);board_draw_panel(3,x,y,112,33,p);sprite_draw_id_at(145,(s16)(x+10),(s16)(y+10),65535,p);sprite_draw_tile_at(146,D_00FA010E+a[2]*20,(s16)(x+14),(s16)(y+14),65535,p);text_block_draw_all(board_scene_state[77],0,0,p);}