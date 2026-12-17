typedef struct ResBlock {u16 type,flag; s32 next,size,data;} ResBlock;
typedef struct ImageRes {u16 a,flag;u32 b;u16 width,height;u8 padC[12];s32 table;u8 pad1C[14];u16 countA;u16 pad2C;u16 countB;} ImageRes;
typedef struct ResOwner {u8 pad[12];ImageRes *image,*palette;u8 pad14[64];void **items;s32 count;} ResOwner;
extern void gim_texture_clear_resources(ResOwner*);
extern s32 gim_count_children(void*,s32);
extern void *gim_alloc_object(s32);
extern void *gim_alloc_resource(s32);
extern void libc_copy_bytes(void*,void*,s32);
extern void sceKernelDcacheWritebackAll(void);
extern void gim_texture_refresh_layout(ResOwner*);
static __inline__ __attribute__((always_inline)) void relocate_entry(u32 *q,void *p){*q+=(u32)p;}
static __inline__ __attribute__((always_inline)) s32 init_resource(ImageRes*p,s32 palette){s32 count;u32*q;{s32 a=p->countA,b=p->countB;count=a*b;}q=(u32*)((u8*)p+p->table);
while(count>0){count--;relocate_entry(q++,p);} if(palette){if(p->width>256)return 0;}else {if(p->width>512)return 0;if(p->height>512)return 0;}return 1;}
s32 gim_texture_load_picture(ResOwner *o,u8 *data) {
ResBlock *b;u8 *end; s32 n;
if(!o)return 0;if(!data)return 0;
gim_texture_clear_resources(o);
n=gim_count_children(data,6);
if(n>0){o->items=gim_alloc_object(n*4);if(!o->items)return 0;}
end=data+*(s32*)(data+4);b=(ResBlock*)(data+*(s32*)(data+8));
while((u8*)b<end){
s32 size=b->size-b->data;void *source=(u8*)b+b->data;ImageRes *p;
switch(b->type){
case 4:
if(!o->image){s32 count;u32 *q;
p=gim_alloc_resource(size);if(!p)return 0;o->image=p;
libc_copy_bytes(p,source,size);
p->flag=1;if(!init_resource(p,0))return 0;
}break;
case 6:p=gim_alloc_object(size);if(!p){return 0;}
o->items[o->count++]=p;libc_copy_bytes(p,source,size);p->flag=1;break;
case 5:
if(!o->palette){s32 count;u32 *q;
p=gim_alloc_resource(size);if(!p){return 0;}o->palette=p;libc_copy_bytes(p,source,size);
p->flag=1;if(!init_resource(p,1))return 0;
}break;
}
next:b=(ResBlock*)((u8*)b+b->next);
}
sceKernelDcacheWritebackAll();gim_texture_refresh_layout(o);return 1;
}