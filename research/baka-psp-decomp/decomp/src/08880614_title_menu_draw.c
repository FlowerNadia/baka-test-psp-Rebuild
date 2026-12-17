typedef struct{void*first;u8 pad4[0x11C];void*p120;u8 pad124[0x1C];void*p140;}Assets;
typedef struct{u8 pad[0x5C];s16 alpha;u8 pad5E[0x1A];s16 fade;u8 pad7A[0x32];s16 y;u8 padAE[14];u16 flags;}Menu;
extern u8 D_00FFFFFF;
extern Assets sprite_resource_table;extern Menu title_scene_state;
extern void render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_id_at(s32,s32,s16,s32,u32),solid_rect_begin(u32,s32),solid_rect_draw_xywh(s32,s32,s32,s32,s32);
extern void title_draw_variant(void),title_menu_draw_rows(void),title_draw_sliding_borders(void),title_draw_animated_cursor(void),title_draw_start_banner(void);
void title_menu_draw(void){Menu*m=&title_scene_state;u32 white=(u32)&D_00FFFFFF;s32 y;
render_set_vertex_depth(2);sprite_set_active_resource(20);texture_bind_with_offsets((u8*)sprite_resource_table.p140+12,0,0);
sprite_set_active_resource(0);sprite_draw_id_at(20,0,0,65535,-1);
render_set_vertex_depth(3);title_draw_variant();sprite_set_active_resource(18);texture_bind_with_offsets((u8*)sprite_resource_table.p120+12,0,0);
title_menu_draw_rows();sprite_draw_id_at(18,292,24,65535,-1);sprite_draw_id_at(19,292,184,65535,-1);title_draw_sliding_borders();title_draw_animated_cursor();
if(m->alpha){title_draw_start_banner();if(m->alpha && (m->flags&48)){
sprite_set_active_resource(18);texture_bind_with_offsets((u8*)sprite_resource_table.p120+12,0,0);sprite_draw_id_at(0,284,126,65535,(m->alpha<<24)|white);}}
sprite_set_active_resource(0);texture_bind_with_offsets((u8*)sprite_resource_table.first+12,0,0);
sprite_draw_id_at(28,0,252,65535,-1);sprite_draw_id_at(29,256,252,65535,-1);
sprite_set_active_resource(18);texture_bind_with_offsets((u8*)sprite_resource_table.p120+12,0,0);render_set_vertex_depth(3);
y=68;if(m->y<68)y=m->y;sprite_draw_id_at(16,0,(s16)(y+88),65535,-1);
if(m->fade){solid_rect_begin((m->fade<<24)|white,65535);solid_rect_draw_xywh(0,0,480,272,3);}
}