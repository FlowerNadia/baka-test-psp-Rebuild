s32 setup_lookup_help_text(s32,s32);
u16 *glyph_copy_measure(void*,void*,s32,s32,s32);
void font_render_to_texture(void*,s32,s32,s32,void*,s32,s32,s32);
void memset(void*,s32,u32);
void sceKernelDcacheWritebackRange(void*,u32);
extern u8 *asset_shared_scratch;
extern s32 font18_bitmap_base;
extern struct {u8 pad[0x6C0]; s32 field;} sprite_resource_table;
extern u8 D_0004801C[],D_00048000[],D_0001081C[],D_0004881C[];
void setup_render_player_count_prompt(void){
 u8 *p=asset_shared_scratch+(u32)D_0004801C;
 u8 *q;
 u16 *r;
 memset(asset_shared_scratch+(u32)D_00048000,0,(u32)D_0001081C);
 q=asset_shared_scratch+(u32)D_00048000;
 r=glyph_copy_measure(q,p,setup_lookup_help_text(0,0),20,0);
 *r++=0xFFFE; *r=0xFFFF;
 font_render_to_texture(asset_shared_scratch+(u32)D_0004801C,sprite_resource_table.field,0,0,asset_shared_scratch+(u32)D_0004881C,font18_bitmap_base,18,0);
 sceKernelDcacheWritebackRange(asset_shared_scratch+(u32)D_0004881C,0x10000);
}