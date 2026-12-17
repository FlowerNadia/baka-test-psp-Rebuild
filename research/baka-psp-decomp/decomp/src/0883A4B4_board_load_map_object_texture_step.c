typedef struct {u8 pad[12]; u8 *buffer; u8 pad2;u8 state;} St;
typedef struct {u8 pad[0xC];u8 *data;u8 pad2[0x10];u8 *header;} Resource;
typedef struct {u8 pad[0x630];Resource *resource;} Resources;
extern St board_scene_state;
extern Resources sprite_resource_table;
extern struct {u8 pad[0xDA0];u16 index;} scenario_session;
extern u8 *asset_shared_scratch,*D_08AEF004;
extern void asset_reset_load_steps(void);
extern s32 asset_load_group6_step(s32,void*);
extern s32 asset_decode_slice_step(void*,void*,s32);
extern s32 board_map_animation_pack_offset(u16);
extern void libc_copy_bytes(void*,void*,s32);
extern void sceKernelDcacheWritebackRange(void*,s32);
s32 board_load_map_object_texture_step(void) {
u8 *base,*dest; St *p=&board_scene_state;
switch(p->state) {
case 0: if(asset_load_group6_step(15,asset_shared_scratch)) {asset_reset_load_steps();p->state++;} break;
case 1: base=asset_shared_scratch;
if(asset_decode_slice_step(base+board_map_animation_pack_offset(scenario_session.index+8),D_08AEF004,0x8000)){
dest=p->buffer; base=asset_shared_scratch;
libc_copy_bytes(dest,base+board_map_animation_pack_offset(scenario_session.index),0x400);
sprite_resource_table.resource->header=p->buffer;
sceKernelDcacheWritebackRange(p->buffer,0x400);
libc_copy_bytes(p->buffer+0x400,D_08AEF004,0x40000);
sprite_resource_table.resource->data=p->buffer+0x400;
sceKernelDcacheWritebackRange(p->buffer+0x400,0x40000);
p->state++;
} break;
default:asset_reset_load_steps();p->state=0;return 1;
}return 0;
}