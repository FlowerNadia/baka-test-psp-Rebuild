typedef union {u32 word;struct {u32 low:30;u32 uncached:1;u32 high:1;}b;} Bits;
typedef struct Resource {u8 pad[32];s32 size;} Resource;
typedef struct {s32 a;u32 flags;s32 b;Resource *one,*two;void *commands,*resources;} Obj;
void *gim_alloc_resource(s32);void *gim_alloc_cache(s32);s32 gim_copy_relocate_resource(void*,Resource*);s32 gim_emit_image_and_clut(Obj*,u32**,s32*,u32);void libc_copy_bytes(void*,void*,s32);void sceKernelDcacheWritebackRange(void*,s32);
s32 gim_texture_prepare_draw_data(Obj *o,s32 flags){
struct {u32 buf[35];s32 extra;} work;u32 *cursor;
s32 ok,n1,n2,total,n;Resource *a,*b;u32 *p;u8 *dest;void *mem;
if(!o)return 0;ok=1;
if((flags&2)&&!o->resources){
a=o->one;b=o->two;n1=0;
if(a)n1=a->size;
n2=0;if(b)n2=b->size;
total=n1+n2+16;p=gim_alloc_cache(total);
if(p!=0){dest=(u8*)p+16;p[0]=gim_copy_relocate_resource(dest,a);dest+=n1;p[1]=gim_copy_relocate_resource(dest,b);
if(!__builtin_allegrex_ext((u32)p,30,1))sceKernelDcacheWritebackRange(p,total);
o->resources=p;
}else ok=0;
}
if((flags&1)&&!o->commands&&!(o->flags&16)){
cursor=work.buf;gim_emit_image_and_clut(o,&cursor,&work.extra,65535);*cursor++=0x0B000000;n=(u8*)cursor-(u8*)work.buf;
mem=gim_alloc_resource(n);
if(__builtin_expect(mem!=0,1)){libc_copy_bytes(mem,work.buf,n);if(!__builtin_allegrex_ext((u32)mem,30,1))sceKernelDcacheWritebackRange(mem,n);o->commands=mem;}else ok=0;
}
return ok;
}