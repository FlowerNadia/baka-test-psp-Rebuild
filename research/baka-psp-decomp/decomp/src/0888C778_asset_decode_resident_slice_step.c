extern void (*scene_api[])(void);
extern void (*D_0893C00C[])(void*,s32);
extern u32 asset_resident_offsets[];
extern struct{u8 pad[2];u8 index;}asset_load_state;
extern u8 *asset_resident_base;
s32 asset_decode_resident_slice_step(u8 id,s32 dest,s32 stride){
 u8 *base=asset_resident_base+asset_resident_offsets[id];
 struct X {s32 count;s32 offset;};
 s32 offset=((struct X*)((s32*)base+asset_load_state.index))->offset;
 s32 count=(*(s32*)base)&255;
 if(id>=30)return 1;
 {
 scene_api[7]();
 D_0893C00C[7](base+offset,dest+asset_load_state.index*stride);
 {s32 n=asset_load_state.index+1;
 asset_load_state.index=n;
 if((n&255)>=count){
 asset_load_state.index=0;scene_api[6]();return 1;}}
 scene_api[7]();return 0;

 }
 return 1;
}