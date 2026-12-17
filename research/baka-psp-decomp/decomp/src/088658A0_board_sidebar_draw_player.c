typedef struct {s32 n; s32 b; u8 c, id; u16 amount; u8 icon; u8 pad[7]; f32 f,g; s32 h,i,j;} Card;
extern u8 board_player_table[],D_00620152[],D_002400C6[],D_000AF5FF[];
extern u8 *sprite_resource_table[];
extern Card *items_get_or_default(void*,s32);
extern s32 board_player_sum_tile_levels(Card*),board_player_has_any_flags(Card*,s32),board_players_level_rank(void*,s32,s32);
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_tile_at(s32,void*,s16,s16,u16,s32),sprite_draw_id_at(u16,s16,s16,u16,s32);
extern void ui_draw_decimal_at(s32,s32,s16,s16,s32,s32,s32);
extern void board_sidebar_draw_checkpoints(s32,u8,s16,s16,s32);
extern void solid_rect_begin(u32,u16),solid_rect_draw_xywh(s16,s16,u16,s32,s32);
void board_sidebar_draw_player(s32 a,u8 id,s16 x,s16 y,s32 color){
Card c=*items_get_or_default(board_player_table,id); s32 x1,x2,y1,y2,n;
sprite_set_active_resource(0x38); texture_bind_with_offsets(sprite_resource_table[0x380/4]+12,0,0);
sprite_draw_tile_at(0x40,(void*)(id*72+0xB40000),x,y,65535,color);
sprite_set_active_resource(0x37); texture_bind_with_offsets(sprite_resource_table[0x370/4]+12,0,0);
n=c.n; x1=x+18; x2=x+36; x1<<=16; y2=y+4; x2<<=16; y1=y+28; y2<<=16;
if(n>0)ui_draw_decimal_at(8,n,x1>>16,y1,color,0,6);else ui_draw_decimal_at(8,0,x1>>16,y1,color,0,6);
ui_draw_decimal_at(8,c.amount,x1>>16,(s16)(y+40),color,0,5);
ui_draw_decimal_at(8,board_player_sum_tile_levels(&c),x1>>16,(s16)(y+56),color,0,3);
if(!board_players_level_rank(board_player_table,id,1)){s16 yy=y+5;sprite_draw_id_at(0x108,x2>>16,yy,65535,color);sprite_draw_id_at(0x109,(s16)(x+60),yy,65535,color);}
sprite_draw_tile_at(0xB6,D_00620152+board_players_level_rank(board_player_table,id,1)*14,(s16)(x+40),y2>>16,65535,color);
board_sidebar_draw_checkpoints(a,id,x2>>16,(s16)(y+18),color);
if(c.icon!=255)sprite_draw_id_at(c.icon+154,(s16)(x+44),(s16)(y+54),65535,color);
sprite_set_active_resource(0x38);texture_bind_with_offsets(sprite_resource_table[0x380/4]+12,0,0);
sprite_draw_tile_at(0x4B,D_002400C6+c.id*32,(s16)(x+4),y2>>16,65535,color);
if(board_player_has_any_flags(&c,1)){solid_rect_begin((((u32)(color&0xFF000000)>>24)<<24)|(u32)D_000AF5FF,65535);solid_rect_draw_xywh(x1>>16,(s16)(y+50),(s32)((c.amount/10000.0f)*48.0f),2,0);}
}
