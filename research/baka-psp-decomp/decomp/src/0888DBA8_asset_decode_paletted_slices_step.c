extern void (*scene_api[])(void);
extern void (*D_0893C00C[])(void*,void*);
extern u8 asset_load_state[];
extern void *libc_copy_bytes(void*,void*,s32);
s32 asset_decode_paletted_slices_step(u8 *a,s32 off,u8 *out,s32 stride){
 u32 *header; s32 count;u32 offset;s32 next;
 header=(u32*)(a+off+1024);
 offset=header[asset_load_state[2]+1];count=header[0];count &=255;
 scene_api[7]();
 D_0893C00C[7]((u8*)header+offset,out+asset_load_state[2]*stride+1024);
 next=asset_load_state[2]+1;asset_load_state[2]=next;
 if((next&255)>=count){asset_load_state[2]=0;libc_copy_bytes(out,a+off,1024);scene_api[6]();return 1;}
 scene_api[7]();return 0;
}