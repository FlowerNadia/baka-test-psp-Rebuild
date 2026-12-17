extern u8 extras_menu_state[];
extern struct { u8 pad[0x160]; u8 *p160; u8 p164[0x1c]; u8 *p180; u8 p184[0x5c]; u8 *p1e0; } sprite_resource_table;
void ui_counter_step_wrap_or_bounce(void*);
void extras_get_menu_colors(s32,s32*,s32*,s32*);
void render_set_vertex_depth(s32);
void sprite_set_active_resource(s32);
void texture_bind_with_offsets(void*,s32,s32);
void texture_draw_strip_480_tinted(s32);
void extras_draw_ending_list(s32);
void sprite_draw_id_at(u16,u16,u16,u16,s32);
void ui_draw_two_digits_at(s32,s32,s32,s32,s32,s32);
void extras_draw_ending_menu(void) {
 s32 a,b,c; s32 value; s32 color;
 ui_counter_step_wrap_or_bounce(extras_menu_state+0x2A8);
 extras_get_menu_colors(2,&a,&b,&c);
 render_set_vertex_depth(2); sprite_set_active_resource(0x16);
 texture_bind_with_offsets(sprite_resource_table.p160+12,0,0);
 texture_draw_strip_480_tinted(-1); render_set_vertex_depth(3); sprite_set_active_resource(0x18);
 texture_bind_with_offsets(sprite_resource_table.p180+12,0,0);
 extras_draw_ending_list(a); sprite_set_active_resource(0x1E);
 texture_bind_with_offsets(sprite_resource_table.p1e0+12,0,0);
 sprite_draw_id_at(0x87,0x4C,0,0xFFFF,-1);
 sprite_draw_id_at(0x88,0x4C,0x88,0xFFFF,-1);
 sprite_draw_id_at(*(s32*)(extras_menu_state+0x2A8)+0x7C,0x50,0x7A,0xFFFF,a);
 color=a; value=extras_menu_state[0x2DA]&255;
 sprite_draw_id_at(0x84,0x1A8,0xD8,0xFFFF,color);
 if(value==100){
 sprite_draw_id_at(0x81,0x1B0,0xF6,0xFFFF,color);
 sprite_draw_id_at(0x83,0x194,0xC4,0xFFFF,color);
 }else ui_draw_two_digits_at(0x16,value,0x1B4,0xF6,color,2);
}