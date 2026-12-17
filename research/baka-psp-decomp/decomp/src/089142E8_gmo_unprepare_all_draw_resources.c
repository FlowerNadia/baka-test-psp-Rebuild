typedef struct {char pad[20];u32 flags;char pad2[68];s32 value;f32 scale;} ObjScale;
extern f32 D_089568D0;
void gmo_set_patch_division_scale(ObjScale *p,f32 f){if(p){p->scale=f;if(f!=D_089568D0)p->flags|=16;else p->flags&=~16;}}
s32 gmo_unprepare_draw_resources(void*,s32);s32 gmo_unprepare_all_draw_resources(void *p){return gmo_unprepare_draw_resources(p,65535);}
typedef struct {char pad[0x18];void *a18,*a1c,*a20,*a24;void *a28;s32 n2c,n30,n34,n38;} Collection;
s32 gmo_grow_pointer_table(void**,s32,s32);void gmo_replace_part(Collection*,s32,s32,s32);void gmo_replace_material(Collection*,s32,s32,s32);
s32 gmo_resize_part_table(Collection *p,s32 n){s32 r=0;if(p&&n>=0){s32 old=p->n30,i;for(i=n;i<old;i++)gmo_replace_part(p,i,0,0);if(gmo_grow_pointer_table(&p->a1c,old,n)){p->n30=n;r=1;}}return r;}
s32 gmo_resize_material_table(Collection *p,s32 n){s32 r=0;if(p&&n>=0){s32 old=p->n34,i;for(i=n;i<old;i++)gmo_replace_material(p,i,0,0);if(gmo_grow_pointer_table(&p->a20,old,n)){p->n34=n;r=1;}}return r;}