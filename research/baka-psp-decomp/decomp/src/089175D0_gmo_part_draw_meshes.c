typedef struct {u16 refs;} Shared;
typedef struct {s32 base[4];Shared *shared;s32 refs;s32 a,b;void **items;void *data;s32 count,capacity;} Resource;
extern void gmo_mesh_draw(void*,s32,void*,Resource*,s32);
void gmo_part_draw_meshes(Resource*p,s32 b,void*c,s32 d){s32 i;if(p){if(p->base[2])b=p->base[2];i=0;if(p->count>0){do{gmo_mesh_draw(p->items[i],b,c,p,d);i++;}while(i<p->count);}}}