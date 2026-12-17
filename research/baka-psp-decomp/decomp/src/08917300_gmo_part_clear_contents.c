void gmo_bone_set_pivot(s32*p,s32*q){if(p){p[28]=q[0];p[6]|=128;p[29]=q[1];p[30]=q[2];p[31]=q[3];}}
typedef struct {u16 refs;} Shared;
typedef struct {s32 base[4];Shared *shared;s32 refs;s32 a,b;void **items;void *data;s32 count,capacity;} Resource;
extern Resource *gmo_alloc_pool0(s32);extern void gmo_init_owner_links(Resource*);extern s32 gmo_part_load_chunks(Resource*,void*);extern void gmo_part_release(Resource*);
Resource*gmo_part_create(void*a){Resource*p=gmo_alloc_pool0(48);if(!p)return 0;gmo_init_owner_links(p);p->refs=1;p->shared=0;p->a=0;p->b=0;p->items=0;p->data=0;p->count=0;p->capacity=0;if(a&&!gmo_part_load_chunks(p,a)){gmo_part_release(p);return 0;}return p;}
Resource*gmo_part_retain(Resource*p){Resource*r=0;if(p){r=p;p->refs++;}return r;}
extern void gmo_mesh_release(void*),gmo_free_pool0(void*),gmo_free_pool1(void*),gmo_part_unprepare_draw_resources(Resource*,u32);
void gmo_part_clear_contents(Resource*p){s32 i;if(p){for(i=0;i<p->count;i++)gmo_mesh_release(p->items[i]);gmo_free_pool0(p->items);gmo_free_pool0(p->data);p->items=0;p->data=0;p->count=0;p->capacity=0;gmo_part_unprepare_draw_resources(p,65535);if(p->shared){if(--p->shared->refs==0)gmo_free_pool1(p->shared);p->shared=0;}}}
