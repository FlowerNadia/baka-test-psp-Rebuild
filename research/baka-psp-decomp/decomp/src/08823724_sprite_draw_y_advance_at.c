/* identical to sprite_draw_x_advance_at (matched), with its names changed by decompdecomp */
typedef struct{void*a,*b;s32*items;u32 count;} Entry;
extern Entry sprite_resource_table[];
extern s32 sprite_active_resource,sprite_draw_state,sprite_stretch_descriptor;
extern void sprite_prepare_y_advance(u32,s32);
extern void sprite_set_pos_color(s32,s32,s32,s32);
extern void draw_textured_tile(void*,void*,s32,s32);
void sprite_draw_y_advance_at(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){u32 index=(u16)a;s32 x=(s16)c,y=(s16)d;if(index<sprite_resource_table[sprite_active_resource].count){sprite_prepare_y_advance(index,(u16)b);sprite_draw_state=sprite_resource_table[sprite_active_resource].items[index];sprite_set_pos_color(x,y,e,f);draw_textured_tile(&sprite_draw_state,&sprite_stretch_descriptor,0,0);}}