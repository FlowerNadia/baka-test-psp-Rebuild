typedef struct{u8 pad[0xd0];struct{u8 pad[11];u8 flag;u8 tail[4];} slots[12];u8 rest[12];u8*base;} ResState;
extern ResState blc_cache;extern u8 D_08972968[];extern u8 D_08935770[];
extern s32 blc_entry_busy(s32);extern void sceKernelDcacheWritebackRange(void*,s32);extern void memset(void*,s32,s32);extern void blc_cache_init(s32);
s32 blc_entry_has_anim_result(u16 n){if(blc_cache.slots[n].flag)return 1;return 0;}
void blc_entry_flush(u16 n){if(blc_entry_busy(n)==0){sceKernelDcacheWritebackRange(blc_cache.base+n*0x4000,0x4000);}}
void*blc_lookup_frame_pair(u16 a,u8 b){u8*p=D_08935770;s32 x=a,y=b;if(x<9&&y<8){s32 k=D_08972968[x+4];if(k<9)return p+((k<<5)+(y<<2));}return p;}
void blc_setup(u8 a){s32 i;memset(D_08972968,0,16);blc_cache_init(a);for(i=0;i<12;i++)D_08972968[i+4]=255;}