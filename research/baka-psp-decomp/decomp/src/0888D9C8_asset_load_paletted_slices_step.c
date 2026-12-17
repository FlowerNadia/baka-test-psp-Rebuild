typedef struct {u8 pad[20];u8 state,index;u8 pad16[2];u8*buffer;} LoadState;
typedef struct {void(*pad[6])(void);void(*finish)(void);void(*poll)(void);} SyncTable;
typedef struct {void*pad;u8*(*alloc)(s32,s32);void*pad8;void(*free)(void*);} AllocTable;
typedef struct {void*pad[7];void(*copy)(void*,void*);} CopyTable;
extern LoadState asset_load_state;extern SyncTable scene_api;extern AllocTable game_heap_api;extern CopyTable D_0893C00C;
s32 asset_read_and_check_step(s32,void*,u16,u16);void libc_copy_bytes(void*,void*,s32);
s32 asset_load_paletted_slices_step(u8*dst,s32 id,u16 arg2,u16 arg3,s32 stride){
s32 count;u8*data;s32 i;s32 rel;
scene_api.poll();
switch((s32)asset_load_state.state){
case 0:asset_load_state.buffer=game_heap_api.alloc(0x50000,1);asset_load_state.state++;
case 1:if(asset_read_and_check_step(id,asset_load_state.buffer,arg3,arg2)){scene_api.poll();libc_copy_bytes(dst,asset_load_state.buffer,0x400);asset_load_state.state++;}break;
case 2:data=asset_load_state.buffer+0x400;rel=((s32*)(data+4))[asset_load_state.index];count=*(s32*)data&255;
D_0893C00C.copy(data+rel,dst+stride*asset_load_state.index+0x400);
i=asset_load_state.index+1;asset_load_state.index=i;
if((i&255)>=count){
if(asset_load_state.buffer){game_heap_api.free(asset_load_state.buffer);asset_load_state.buffer=0;}
asset_load_state.state=0;asset_load_state.index=0;scene_api.finish();return 1;
}break;
}scene_api.poll();return 0;
}