struct EndState {u8 pad[0xC6];s16 alpha;};
extern u8 options_scene_state[],game_runtime_flags[],system_save_live[],D_00022000[];
typedef struct {u8 pad[0xC0];void *a;u8 gap[0x4C];void *b;} Resources;extern Resources sprite_resource_table; extern u8 *asset_shared_scratch;
void libc_copy_bytes(void*,void*,s32); void anim_counter_load_preset(void*,s32,s32);
void asset_reset_load_steps(void);void options_reset_sublist_layout(void);
s32 asset_load_group6_step(s32,void*);s32 options_pack_get_offset(s32);
s32 asset_decode_slice_step(void*,void*,s32);
void texture_upload_palette(void*,void*);void texture_upload_region(void*,void*);
s32 title_load_step(void) {
u8 *p=options_scene_state; u8 *b;u8 *b2; s16 a; s32 off;
switch((s32)p[0xB1]) {
case 0:
libc_copy_bytes(game_runtime_flags+0x18,system_save_live+0x15F4,0x28);
anim_counter_load_preset(p+0xE4,8,1);asset_reset_load_steps();p[0xB1]++;break;
case 1:
if(asset_load_group6_step(2,asset_shared_scratch+(u32)D_00022000)){
b=asset_shared_scratch+(u32)D_00022000;b+=options_pack_get_offset(0);texture_upload_palette(sprite_resource_table.b,b);
b2=asset_shared_scratch+(u32)D_00022000;b2+=options_pack_get_offset(1);texture_upload_palette(sprite_resource_table.a,b2);
asset_reset_load_steps();p[0xB1]++;}break;
case 2:
b=asset_shared_scratch+(u32)D_00022000;
if(asset_decode_slice_step(b+options_pack_get_offset(3),asset_shared_scratch,0x8000)){
texture_upload_region(sprite_resource_table.a,asset_shared_scratch);asset_reset_load_steps();p[0xB1]++;}break;
case 3:
b=asset_shared_scratch+(u32)D_00022000;
if(asset_decode_slice_step(b+options_pack_get_offset(2),asset_shared_scratch,0x8800)){
texture_upload_region(sprite_resource_table.b,asset_shared_scratch);asset_reset_load_steps();p[0xB1]++;}break;
case 4:asset_reset_load_steps();p[0xB1]++;break;
default:
options_reset_sublist_layout();p[0xB4]=0;p[0xB5]=0;p[0xB1]=0;
a=255;if(game_runtime_flags[0x45])a=0;((struct EndState*)p)->alpha=a;return 1;

}return 0;
}