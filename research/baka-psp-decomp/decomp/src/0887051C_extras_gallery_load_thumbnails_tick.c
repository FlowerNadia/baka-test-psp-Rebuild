typedef struct {u8 pad[0x5cc];u8 *buffer;u8 pad2[11];u8 state;} Work;
typedef struct {s32 id; s32 rest[3];} Entry;
extern u8 D_00018000[];
extern Work extras_menu_state; extern s32 asset_shared_scratch; extern Entry sprite_resource_table[];
extern s32 asset_load_group6_step(s32,s32),gallery_thumbnail_pack_get_offset(u16),asset_decode_slice_step(s32,u8*,s32);
extern void asset_reset_load_steps(void),texture_upload_region(s32,u8*),texture_upload_palette(s32,s32);
s32 extras_gallery_load_thumbnails_tick(void){
s32 n=extras_menu_state.state-1;
if(extras_menu_state.state==0){if(asset_load_group6_step(6,asset_shared_scratch)){extras_menu_state.state=1;asset_reset_load_steps();} }
else if((u32)n<1){s32 base=asset_shared_scratch; s32 offset; s32 idx;
s32 address=base+gallery_thumbnail_pack_get_offset((u16)(n+1));
offset=n*(s32)D_00018000;
if(asset_decode_slice_step(address,extras_menu_state.buffer+0x400+offset,0x6000)){
idx=n+0x22;{u8 *dst=extras_menu_state.buffer+0x400; dst+=offset;texture_upload_region(sprite_resource_table[idx].id,dst);}
base=asset_shared_scratch;address=base+gallery_thumbnail_pack_get_offset((u16)n);
texture_upload_palette(*(s32 *)((u8 *)((idx<<4)+(u32)sprite_resource_table)),address);
extras_menu_state.state++;asset_reset_load_steps();}
} else {extras_menu_state.state=0;return 1;}return 0;}