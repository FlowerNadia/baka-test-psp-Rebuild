/* identical to ahx_decoder_init (matched), with its names changed by decompdecomp */
extern s32 ahx_synthesis_refcount,ahx_scale_table,ahx_aligned_synthesis_matrix,ahx_aligned_synthesis_window;
void ahx_align_synthesis_tables(void);void memset(void*,s32,s32);void ahx_synthesis_clear(void*);
void *ahx_synthesis_create(void*,s32,s32) __attribute__((noinline));
#define W(p,n) (*(s32*)((u8*)(p)+(n)))
void ahx_synthesis_init(void){if(!ahx_synthesis_refcount)ahx_align_synthesis_tables();ahx_synthesis_refcount++;}
void ahx_decoder_destroy(void*p){s32 t=W(p,0x1B4);if(t){W(p,0x1B4)=0;ahx_synthesis_clear((void*)t);}memset(p,0,0xA2C);}
void *ahx_synthesis_create(void*p,s32 size,s32 unused){memset(p,0,size);W(p,4)=64;W(p,16)=ahx_aligned_synthesis_window;W(p,12)=ahx_aligned_synthesis_matrix;*(u8*)p=1;W(p,8)=64;return p;}
void *ahx_init_decoder_work(void*p,u32 end){u32 base=__builtin_allegrex_ins((u32)p+7,0,0,3);u32 sub=__builtin_allegrex_ins(base+0xA33,0,0,3);void*r=0;memset((void*)base,0,0xA2C);if(sub+0x81C>=end){s32 t=(s32)ahx_synthesis_create((void*)sub,0x81C,0);W(p,0x1B4)=t;if(t){W(p,0x1E8)=0;W(p,0x1EC)=0;W(p,0)=__builtin_allegrex_ins((u32)p+0x23,0,0,5);W(p,0x1A4)=ahx_scale_table;((u8*)p)[0x1AB]=16;((u8*)p)[0x1A8]=1;r=p;}}return r;}
