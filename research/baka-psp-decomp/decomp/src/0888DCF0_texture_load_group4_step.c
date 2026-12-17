typedef struct { void (*f[8])(void); } Hooks;
typedef struct { s32 pad; void *(*alloc)(s32,s32); s32 pad8; void (*free)(void*); } Alloc;
typedef struct { char pad[28]; void (*decode)(void*,void*); } Codec;
typedef struct { s32 size,stride; char pad[28]; u16 format; char tail[10]; } Info;
typedef struct { char pad[7]; u8 type,index,state; char padA[2]; char *input,*output; } State;
typedef struct { char pad[36]; u16 format; } Obj;
extern Hooks scene_api;
extern Alloc game_heap_api;
extern Codec D_0893C00C;
extern Info asset_group4_descriptors[];
extern State asset_load_state;
extern s32 asset_group_sector_count(s32,s32);
extern s32 asset_read_and_check_step(s32,void*,s32,s32);
extern void texture_upload_palette(void*,void*);
extern void texture_upload_region(void*,void*);
extern void *libc_copy_bytes(void*,void*,s32);
extern void sceKernelDcacheWritebackRange(void*,s32);
s32 texture_load_group4_step(s32 arg0, Obj *arg1, void *arg2) {
 s32 id=arg0&65535;
 char *p,*out,*base; s32 n,off,entry; u32 size; u16 fmt;
 scene_api.f[7]();
 s32 state=asset_load_state.state;
 if(state==0) {
 asset_load_state.input=game_heap_api.alloc(asset_group_sector_count(1,id)<<11,1);
 out=arg2;
 if(!arg2) out=game_heap_api.alloc(asset_group4_descriptors[asset_load_state.type].size,1);
 asset_load_state.output=out; asset_load_state.state=1;
 goto done;
 } {
 p=asset_load_state.input;
 if(state==1) {
 if(asset_read_and_check_step(4,p,asset_group_sector_count(1,id),id)) {
 asset_load_state.state=2; asset_load_state.index=0;
 fmt=arg1->format;
 if(fmt) {
 if(!arg2) texture_upload_palette(arg1,asset_load_state.input);
 else if(fmt==2) { libc_copy_bytes(arg2,asset_load_state.input,64); asset_load_state.output+=64; }
 else if(fmt==32) { libc_copy_bytes(arg2,asset_load_state.input,1024); asset_load_state.output+=1024; }
 }
 }
 } else {
 fmt=arg1->format;
 base=p;
 if(fmt) { off=64; if(fmt==32) off=1024; base=(char*)((s32)p+off); }
 base+=0x1400;
 entry=((s32*)(base+4))[asset_load_state.index];
 n=*(s32*)base&255;
 D_0893C00C.decode(base+entry,asset_load_state.output+asset_load_state.index*asset_group4_descriptors[asset_load_state.type].stride);
 if(++asset_load_state.index>=n) {
 n=1;
 if(!arg2) { texture_upload_region(arg1,asset_load_state.output); if(asset_load_state.output) { game_heap_api.free(asset_load_state.output); asset_load_state.output=0; } }
 else { s32 off2; size=asset_group4_descriptors[asset_load_state.type].size; fmt=arg1->format; if(fmt) { off2=64; if(fmt==32) off2=1024; size+=off2; } sceKernelDcacheWritebackRange(arg2,size); asset_load_state.output=0; }
 if(asset_load_state.input) { game_heap_api.free(asset_load_state.input); asset_load_state.input=0; }
 asset_load_state.state=0; asset_load_state.index=0; scene_api.f[6](); return n;
 }
 }
 }
 done: scene_api.f[7](); return 0;
}