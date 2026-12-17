extern void (*scene_api[])(void);
extern void (*D_0893C00C[])(void*,void*);
extern u8 asset_load_state[];
s32 asset_decode_slice_step(u32 *arg0,u8 *arg1,s32 arg2){
s32 count;u32 off;s32 next;
off=arg0[asset_load_state[5]+1];count=arg0[0];
count &=255;
scene_api[7]();
D_0893C00C[7]((u8*)arg0+off,arg1+asset_load_state[5]*arg2);
next=asset_load_state[5]+1;asset_load_state[5]=next;
if((next&255)>=count){asset_load_state[5]=0;scene_api[6]();return 1;}
scene_api[7]();return 0;
}