typedef struct{void*a,*b;s32*items;u32 count;} Entry;
extern Entry sprite_resource_table[];extern s32 sprite_active_resource,sprite_draw_state;
extern void sprite_set_pos_color(s32,s32,s32,s32),draw_textured_tile(void*,void*,s32,s32);
void sprite_draw_tile_at(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){u32 index=(u16)a;s32 x=(s16)c,y=(s16)d;if(index<sprite_resource_table[sprite_active_resource].count){sprite_draw_state=b;sprite_set_pos_color(x,y,e,f);draw_textured_tile(&sprite_draw_state,(u8*)sprite_resource_table[sprite_active_resource].b+index*8,0,0);}}