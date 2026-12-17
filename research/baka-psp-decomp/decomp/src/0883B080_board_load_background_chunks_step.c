typedef struct {u8 p[0xda0];u16 kind;} G3B080;
typedef struct {u32 p;u8 *buffer,*out;u8 q[5];u8 state;} S3B080;
typedef struct {u8 p[0xc];u8 *texture;u8 q[0x10];u8 *palette;} O3B080;
typedef struct {u8 p[0x4f0];O3B080 *object;} T3B080;
typedef struct {u32 p;u8 *(*alloc)(s32,s32);u32 q;void (*free)(void*);} A3B080;
extern u8 D_00022000[];
extern G3B080 scenario_session;extern S3B080 board_scene_state;extern T3B080 sprite_resource_table;extern A3B080 game_heap_api;
extern s32 (*D_0895AC00[])(u16);extern u8 *asset_shared_scratch;
s32 board_background_tile_count(u16);s32 asset_group6_member_alloc_size(s32);s32 asset_load_group6_step(s32,void*);s32 asset_decode_slice_step(void*,void*,s32);
void asset_reset_load_steps(void);void libc_copy_bytes(void*,void*,s32);void sceKernelDcacheWritebackRange(void*,s32);
s32 board_load_background_chunks_step(void) {
 s32 count=board_background_tile_count(scenario_session.kind);
 s32 resource=(scenario_session.kind+17)&255;
 s32 state=board_scene_state.state;
 switch(state) {
 case 0:
 board_scene_state.buffer=game_heap_api.alloc(asset_group6_member_alloc_size(resource),1);
 board_scene_state.state++;
 break;
 case 1:
 if(asset_load_group6_step(resource,board_scene_state.buffer)) {
  s32 offset; resource=0;T3B080 *table;
  if(resource<count) {s32 (**callbacks)(u16)=D_0895AC00;offset=0;table=&sprite_resource_table;
  do {
   u8 *base=board_scene_state.buffer;
   s32 off=(*(s32 (**)(u16))((u32)(scenario_session.kind*4)+(u32)callbacks))((u16)resource);
   libc_copy_bytes(board_scene_state.out+offset,base+off,1024);
   if(resource+79<113) table->object->palette=board_scene_state.out+offset;
   sceKernelDcacheWritebackRange(board_scene_state.out+offset,1024);
  resource++;offset+=1024;table=(T3B080*)((u8*)table+16);
  } while(resource<count);
  }
  asset_reset_load_steps();board_scene_state.state++;
 }
 break;
 default:
 if(state<count+2) {
  s32 index=(u8)(state-2);u8 *base=board_scene_state.buffer;
  s32 offset=D_0895AC00[scenario_session.kind]((u16)(count+index));
  if(asset_decode_slice_step(base+offset,asset_shared_scratch,0x8800)) {
   s32 off=index*(s32)D_00022000;
   libc_copy_bytes(board_scene_state.out+0x5000+off,asset_shared_scratch,0x22000);
   if(index+79<113) ((T3B080*)((u32)(index*16)+(u32)&sprite_resource_table))->object->texture=board_scene_state.out+0x5000+off;
   sceKernelDcacheWritebackRange(board_scene_state.out+0x5000+off,0x22000);
   board_scene_state.state++;
  }
 } else {
  asset_reset_load_steps();
  if(board_scene_state.buffer) {game_heap_api.free(board_scene_state.buffer);board_scene_state.buffer=0;}
  board_scene_state.state=0;return 1;
 }
 break;
 }
 return 0;
}
