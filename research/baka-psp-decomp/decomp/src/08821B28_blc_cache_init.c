typedef struct {void *buffer;u16 id;u8 pad[18];} LoaderSlot;
typedef struct {u16 id;u8 pad[14];} LoaderAux;
typedef struct {LoaderSlot slots[9];LoaderAux aux[12];u8 *small,*large;u8 tail[3];u8 mode;u32 tail2;} LoaderState;
typedef struct {s32 w[12];} LoadSpec;
typedef struct {s32 w[9];} DrawSpec;
typedef struct {void *unused;void*(*alloc)(s32,u8);u8 pad[32];} AllocTable;
extern LoaderState blc_cache;
extern LoadSpec D_08935710,D_089723D0[12];
extern DrawSpec D_08935740,D_08972610[12];
extern AllocTable game_heap_api;
void memset(void*,s32,s32);
void blc_cache_release(void);
s32 texture_vram_address(s32);
s32 blc_cache_init(u8 mode){
s32 i,one;u8 m;
if(mode>=3)return 0;
memset(&blc_cache,0,424);blc_cache.mode=mode;
blc_cache.large=game_heap_api.alloc(0x30000,1);
if(!blc_cache.large)return 0;
m=blc_cache.mode;
one=1;
if(m==one){
blc_cache.small=game_heap_api.alloc(0x10000,1);
if(!blc_cache.small){blc_cache_release();return 0;}
}
for(i=0;i<9;i++){
if(blc_cache.mode==one){if(!(blc_cache.slots[i].buffer=game_heap_api.alloc(0x40000,1))){blc_cache_release();return 0;}}
blc_cache.slots[i].id=0xFFFF;
}
for(i=0;i<12;i++){
blc_cache.aux[i].id=0xFFFF;
D_089723D0[i]=D_08935710;
D_089723D0[i].w[3]=(s32)(blc_cache.large+i*0x4000);
D_089723D0[i].w[8]=0x8000+i*0x400;
D_08972610[i]=D_08935740;
D_08972610[i].w[0]=D_089723D0[i].w[3];
D_08972610[i].w[5]=texture_vram_address(D_089723D0[i].w[8]);
}
return 1;
}