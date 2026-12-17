typedef struct Blob173 {s32 unk0,size;} Blob173;
typedef struct Obj173 {u8 pad[16];Blob173*data;u8 p[8];void*copy;s32*children;u32*relocs;s32 count,nreloc;} Obj173;
void*gmo_alloc_pool2(s32);void libc_copy_bytes(void*,void*,s32);s32 gmo_mesh_prepare_draw_list(s32,Obj173*,s32);void sceKernelDcacheWritebackRange(void*,s32);
s32 gmo_part_prepare_draw_resources(Obj173*o,s32 flags){s32 ok,i;Blob173*old;void*p;s32 size;u32*r;s32 n,delta;
if(!o)return 0;{ok=1;if(flags&4){old=o->data;if((old!=0)&(o->copy==0)){size=old->size;p=gmo_alloc_pool2(size);if(p){libc_copy_bytes(p,old,size);s32 count=o->nreloc;delta=(u32)p-(u32)old;if(count>0){r=o->relocs;n=count;do{*r+=delta;r++;}while(--n);}if(!__builtin_allegrex_ext((u32)p,30,1))sceKernelDcacheWritebackRange(p,size);o->copy=p;}else ok=0;}}
for(i=0;i<o->count;i++){if(!gmo_mesh_prepare_draw_list(o->children[i],o,flags))ok=0;}}
return ok;}