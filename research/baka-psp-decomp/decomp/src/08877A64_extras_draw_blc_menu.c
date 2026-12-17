extern u8 extras_menu_state[];
typedef struct {u8 pad[0x160];u8 *p160;u8 gap[0xac];u8 *p210;} Res1;
extern Res1 sprite_resource_table;
extern void ui_counter_step_wrap_or_bounce(void*);
extern void extras_get_menu_colors(s32,s32*,s32*,s32*);
extern void render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_draw_strip_480_tinted(s32),extras_blc_draw_arrows(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_id_uv_offset_at(u16,s32,s16,s16,u16,s32);
extern void sprite_draw_id_at(u16,s16,s16,u16,s32);
extern void blc_build_character_frame(u8,u8,s32);
extern void blc_entry_draw_at(u8,s16,s16,u16,s32,s32,s32);
void extras_draw_blc_menu(void){
s32 a,b,c; u8 *p=extras_menu_state+0x3fc;
ui_counter_step_wrap_or_bounce(p); extras_get_menu_colors(3,&a,&b,&c);
render_set_vertex_depth(2);sprite_set_active_resource(0x16);
texture_bind_with_offsets(sprite_resource_table.p160+12,1,1);
texture_draw_strip_480_tinted(-1);render_set_vertex_depth(3);sprite_set_active_resource(0x21);
texture_bind_with_offsets(sprite_resource_table.p210+12,0,0);
sprite_draw_id_uv_offset_at(0xa2,extras_menu_state[0x422]*26,236,188,65535,a);
sprite_draw_id_uv_offset_at(0xa3,(u8)(extras_menu_state[0x423]%5)*50+((u8)(extras_menu_state[0x423]/5)*0x100000),274,188,65535,a);
extras_blc_draw_arrows(a);sprite_draw_id_at(0xa8,250,162,65535,a);
render_set_vertex_depth(3);blc_build_character_frame(p[0x26],p[0x27],1);
blc_entry_draw_at(p[0x26],216,48,65535,a,0,0);
}