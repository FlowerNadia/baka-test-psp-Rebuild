typedef struct {char pad[20];u32 flags;char pad2[68];s32 value;f32 scale;} ObjScale;
extern f32 D_089568D0;
void gmo_set_patch_division_scale(ObjScale *p,f32 f){if(p){p->scale=f;if(f!=D_089568D0)p->flags|=16;else p->flags&=~16;}}
s32 gmo_unprepare_draw_resources(void*,s32);s32 gmo_unprepare_all_draw_resources(void *p){return gmo_unprepare_draw_resources(p,65535);}
typedef struct {char pad[0x18];void *a18,*a1c,*a20,*a24;void *a28;s32 n2c,n30,n34,n38;} Collection;
s32 gmo_grow_pointer_table(void**,s32,s32);s32 gmo_replace_part(Collection*,s32,s32,s32);s32 gmo_replace_material(Collection*,s32,s32,s32);

s32 gmo_resize_part_table(Collection *p,s32 n){s32 old,i;if(!p||n<0)return 0; old=p->n30;for(i=n;i<old;i++)gmo_replace_part(p,i,0,0);if(!gmo_grow_pointer_table(&p->a1c,old,n))return 0;p->n30=n;return 1;}
s32 gmo_resize_material_table(Collection *p,s32 n){s32 old,i;if(!p||n<0)return 0; old=p->n34;for(i=n;i<old;i++)gmo_replace_material(p,i,0,0);if(!gmo_grow_pointer_table(&p->a20,old,n))return 0;p->n34=n;return 1;}
typedef struct {char pad[0x20];void *data;char pad2[0xC];s32 count;} Buffer;
s32 gmo_replace_array(void**,s32);void *libc_copy_bytes(void*,const void*,u32);
s32 gmo_bone_store_morph_weights(Buffer *p,void *src,s32 n){n=n<8?n:8;if(p->count<n){if(!gmo_replace_array(&p->data,n*4)){p->count=0;return 0;}p->count=n;}if(src)libc_copy_bytes(p->data,src,n*4);return 1;}
s32 gmo_pool_alloc(s32,s32);s32 gmo_alloc_pool0(s32 a){s32 r=0;if(a)r=gmo_pool_alloc(0,a);return r;}
s32 gmo_end_pool(s32);void gmo_end_pool2(void){gmo_end_pool(2);}