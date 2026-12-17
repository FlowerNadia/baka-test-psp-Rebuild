extern u8 *asset_shared_scratch; extern s32 font18_bitmap_base; typedef struct {u8 pad[0x6c0];s32 value;} Info2; extern Info2 sprite_resource_table; extern u8 D_0004801C[],D_00048000[],D_0001081C[],D_0004881C[];
extern s32 setup_lookup_help_text(s32,s32);
extern u16 *glyph_copy_measure(void*,void*,s32,s32,s32);
extern void font_render_to_texture(void*,s32,s32,s32,void*,s32,s32,s32);
extern void memset(void*,s32,u32);
extern void sceKernelDcacheWritebackRange(void*,u32);
void setup_render_turn_order_prompt(void) {
 u8 *a,*b;u16 *p;
 b=asset_shared_scratch+(u32)D_0004801C;
 memset(asset_shared_scratch+(u32)D_00048000,0,(u32)D_0001081C);
 a=asset_shared_scratch+(u32)D_00048000;
 p=glyph_copy_measure(a,b,setup_lookup_help_text(3,0),100,0);
 *p++=0xfffe;*p=0xffff;
 font_render_to_texture(asset_shared_scratch+(u32)D_0004801C,sprite_resource_table.value,0,0,asset_shared_scratch+(u32)D_0004881C,font18_bitmap_base,18,0);
 sceKernelDcacheWritebackRange(asset_shared_scratch+(u32)D_0004881C,0x10000);
}