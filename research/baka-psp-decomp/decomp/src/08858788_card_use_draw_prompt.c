typedef struct {u8 p[4];u8 active,flag;s16 alpha;u8 q[3];u8 visible,value;} Obj;
extern u8 *sprite_resource_table[];extern u8 D_00FFFFFF;
void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_id_at(s32,s32,s32,s32,s32);void sprite_draw_tile_at(s32,s32,s32,s32,s32,s32);
void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);void board_draw_panel(s32,s32,s32,s32,s32,s32);
void board_draw_choice_rows(s32,s32,s32,u8,s32);void text_block_draw_all(void*,s32,s32,s32);
void card_use_draw_prompt(Obj *a,s32 arg1) {s32 offset,color;
if(a->active && a->visible) {
offset=0;color=(a->alpha<<24)|(arg1&(s32)&D_00FFFFFF);
sprite_set_active_resource(0x48);texture_bind_with_offsets(sprite_resource_table[0x480/4]+12,0,0);
if(!a->flag)offset=0x920000;
sprite_draw_tile_at(0x140,offset,0x56,0x26,65535,color);
sprite_set_active_resource(0x49);texture_bind_with_offsets(sprite_resource_table[0x490/4]+12,0,0);
sprite_draw_id_at(0x13f,0x60,0x3e,65535,color);
sprite_set_active_resource(0x37);texture_bind_with_offsets(sprite_resource_table[0x370/4]+12,0,0);
board_draw_panel(0,0xd0,0x36,0xac,0x52,color);
sprite_draw_horizontal_strip_at(0x41,0xd0,0x36,0xac,65535,color);
board_draw_panel(0,0x8a,0xc2,0x74,0x22,color);
board_draw_choice_rows(0x10e,0xc2,2,a->value,color);
text_block_draw_all((u8*)a+0x14,0,0,color);
}}