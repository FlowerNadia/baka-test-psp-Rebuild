typedef struct{s32 id;u8 pad[46];u8 percent;u8 rest[1557];} UI;
typedef struct{u8 pad[0x160];u8 *res16;u8 pad2[60];u8*res1a;}Resources;
extern UI extras_menu_state;extern Resources sprite_resource_table;
extern void ui_counter_step_wrap_or_bounce(UI*),extras_get_menu_colors(s32,s32*,s32*,s32*);
extern void render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),texture_draw_strip_480_tinted(s32),extras_draw_gallery_list(s32);
extern void sprite_draw_id_at(s32,s32,s32,s32,s32),ui_draw_two_digits_at(s32,s32,s32,s32,s32,s32);
void extras_draw_gallery_menu(void){s32 v[3];s32 t,alpha;UI*p=&extras_menu_state;
ui_counter_step_wrap_or_bounce(p);extras_get_menu_colors(0,&v[0],&v[1],&v[2]);
render_set_vertex_depth(2);sprite_set_active_resource(22);texture_bind_with_offsets(sprite_resource_table.res16+12,0,0);texture_draw_strip_480_tinted(-1);
render_set_vertex_depth(3);sprite_set_active_resource(26);texture_bind_with_offsets(sprite_resource_table.res1a+12,0,0);
extras_draw_gallery_list(v[0]);sprite_set_active_resource(26);texture_bind_with_offsets(sprite_resource_table.res1a+12,0,0);
sprite_draw_id_at(54,76,0,65535,v[0]);sprite_draw_id_at(55,76,136,65535,v[0]);
sprite_set_active_resource(26);texture_bind_with_offsets(sprite_resource_table.res1a+12,0,0);render_set_vertex_depth(5);
sprite_draw_id_at((p->id+23)&65535,80,122,65535,v[0]);
alpha=v[0];t=p->percent&255;
sprite_draw_id_at(51,424,216,65535,alpha);
if(t==100){sprite_draw_id_at(50,404,196,65535,alpha);sprite_draw_id_at(80,432,246,65535,alpha);}
else ui_draw_two_digits_at(22,t,432,246,alpha,2);
}