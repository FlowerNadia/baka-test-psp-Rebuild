static inline void clear_small(u32 *d,u32 n){if(n>=20){*d++=0;*d++=0;if(n>=28){*d++=0;*d++=0;if(n>=36){*d++=0;*d++=0;}}}*d++=0;*d++=0;*d++=0;}
typedef struct {u32 prev,size;} Chunk;
extern u32 *libc_malloc_r(void*,s32); extern void memset(void*,s32,u32);
u32 *libc_calloc_r(void *ctx,s32 b,s32 c){
u32 *p=libc_malloc_r(ctx,(u32)c*(u32)b), *d;u32 n;
if(!p)return 0;
n=(((Chunk*)((u32)p-8))->size&~3U)-4;d=p;
if(n<37){clear_small(d,n);}
else memset(p,0,n);
return p;}