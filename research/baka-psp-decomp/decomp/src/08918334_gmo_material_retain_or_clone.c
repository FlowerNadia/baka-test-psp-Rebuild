typedef struct CloneObj {u8 pad[16];struct CloneObj*parent;s32 refs;s32 f18;void*items[8];s32 count; s32 f40,f44,f48,f4c,f50,f54,f58,f5c;f32 f60,f64,f68;s32 f6c,f70,f74,f78,f7c,f80;}CloneObj;
extern CloneObj*gmo_material_create(s32);
extern void gmo_material_release(CloneObj*);
extern void*gmo_layer_retain_or_clone(void*,s32);
extern void gmo_copy_owner_link(CloneObj*,CloneObj*);
CloneObj*gmo_material_retain_or_clone(CloneObj*,s32);
static __inline__ __attribute__((always_inline)) void copy_fields(CloneObj*b,CloneObj*a){b->parent=gmo_material_retain_or_clone(a->parent,0);b->f18=a->f18;b->f40=a->f40;b->f44=a->f44;__builtin_memcpy(&b->f48,&a->f48,4);__builtin_memcpy(&b->f4c,&a->f4c,4);__builtin_memcpy(&b->f50,&a->f50,4);__builtin_memcpy(&b->f54,&a->f54,4);__builtin_memcpy(&b->f58,&a->f58,4);__builtin_memcpy(&b->f5c,&a->f5c,4);b->f60=a->f60;b->f64=a->f64;b->f68=a->f68;b->f6c=a->f6c;__builtin_memcpy(&b->f70,&a->f70,4);__builtin_memcpy(&b->f74,&a->f74,4);__builtin_memcpy(&b->f78,&a->f78,4);__builtin_memcpy(&b->f7c,&a->f7c,4);__builtin_memcpy(&b->f80,&a->f80,4);}
CloneObj*gmo_material_retain_or_clone(CloneObj*a,s32 flags){CloneObj*r=0;if(!a)goto done;r=a;if(!(flags&0x301)){a->refs++;goto done;} {CloneObj*b=gmo_material_create(0);r=0;if(b){s32 i;gmo_copy_owner_link(b,a);flags=__builtin_allegrex_ins(flags,0,0,1);flags|=2;for(i=0;i<a->count;i++){void*old=a->items[i];void*copy=gmo_layer_retain_or_clone(old,flags);if((copy==0)&(old!=0)){gmo_material_release(b);r=0;goto done;}b->items[b->count++]=copy;}
copy_fields(b,a);r=b;}}done:return r;}