typedef struct St4 {u8 p0[6];s16 alpha;u8 p8[5];u8 enabled;s16 fade;u8 p10[4];u8 sub[1];} St4;
extern u8 D_00FFFFFF[];extern s32 sprite_resource_table[];
void sprite_set_active_resource(s32);void texture_bind_with_offsets(s32,s32,s32);
void sprite_draw_id_at(s32,s32,s32,s32,u32);
void sprite_draw_x_advance_at(s32,s32,s32,s32,s32,u32);
void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,u32);
void text_block_draw_all(void*,s32,s32,u32);
void card_use_draw_tile_prompt(St4 *a,u32 color){
 u32 c; s32 rgb,alpha;
 if(a->enabled){
 rgb=color&(u32)D_00FFFFFF;
 alpha=((a->fade*a->alpha/255)&0xffff)<<24;c=alpha|rgb;
 sprite_set_active_resource(0x37);
 texture_bind_with_offsets(sprite_resource_table[0xdc]+12,0,0);
 sprite_draw_x_advance_at(0xb0,0x1e0,0,0,0xffff,c);
 sprite_draw_x_advance_at(0xb1,0x1e0,0,0xca,0xffff,c);
 sprite_draw_horizontal_strip_at(3,0x64,0xa,0x108,0xffff,c);
 sprite_draw_horizontal_strip_at(0x73,0x10e,0xd7,0x5c,0xffff,c);
 sprite_draw_id_at(0x1e,0x120,0xd8,0xffff,c);
 sprite_draw_id_at(0x53,0x148,0xdc,0xffff,c);
 sprite_draw_horizontal_strip_at(0x73,0xfc,0xe9,0x6e,0xffff,c);
 sprite_draw_id_at(0x1f,0x10b,0xea,0xffff,c);
 sprite_draw_id_at(0x18,0x140,0xee,0xffff,c);
 text_block_draw_all(a->sub,0,0,c);
 }
}