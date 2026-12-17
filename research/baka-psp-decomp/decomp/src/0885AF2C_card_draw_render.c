extern void sprite_set_active_resource(s32);
extern void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
extern void board_draw_panel(s32,s32,s32,s32,s32,s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void text_block_draw_all(void*,s32,s32,s32);
extern void card_draw_render_spin(void*);extern void card_draw_render_face(void*);
extern void card_draw_render_wave_banner(void*);extern void card_draw_render_static_banner(void*);
typedef struct{u8 pad[0x370];void *obj;} Global;extern Global sprite_resource_table;
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void card_draw_render(void*p){
if(F(p,u8,0x564)){
if(F(p,u8,0x56c))card_draw_render_spin(p);else card_draw_render_face(p);
if(F(p,u8,0x56d)){
sprite_set_active_resource(55);texture_bind_with_offsets((u8*)sprite_resource_table.obj+12,0,0);
board_draw_panel(0,208,54,172,82,-1);sprite_draw_horizontal_strip_at(65,208,54,172,65535,-1);
if(F(p,u8,0x567))text_block_draw_all((u8*)p+0x2c8,0,0,-1);
}
if(F(p,u8,0x566))text_block_draw_all((u8*)p+0x2c,0,0,-1);
if(F(p,u8,0x570))card_draw_render_wave_banner(p);else if(F(p,u8,0x571))card_draw_render_static_banner(p);
}}