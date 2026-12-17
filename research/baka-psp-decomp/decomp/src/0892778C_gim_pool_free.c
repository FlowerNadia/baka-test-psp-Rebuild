/* identical to gmo_pool_free (matched), with its names changed by decompdecomp */
typedef struct PoolBlock {struct PoolBlock *next;u16 refs,mask;u8 *end,*cursor;} PoolBlock;
extern PoolBlock *D_08AEBA34[3];
extern void (*D_0896305C[3])(void*);
void gim_pool_free(s32 pool,void *p){PoolBlock *n,*prev;if(!p)return;prev=0;for(n=D_08AEBA34[pool];n;n=n->next){if((u32)p>=(u32)n && (u32)p<(u32)n->end){n->refs--;if(n->refs==0){if(prev)prev->next=n->next;else D_08AEBA34[pool]=n->next;D_0896305C[pool](n);}return;}prev=n;}D_0896305C[pool](p);}
typedef struct {u32 pad[4];void *handle;u32 flag,other;} Obj;
extern void *gmo_alloc_pool0(s32);
extern void gmo_init_owner_links(void*),gmo_texture_release(void*);
extern s32 gmo_texture_load_chunks(void*,s32),gim_texture_prepare_draw_data(void*,s32);
extern void gim_texture_discard_draw_data(void*,s32);
Obj *gmo_texture_create(s32 a){Obj *p=gmo_alloc_pool0(28),*r=0;if(p){gmo_init_owner_links(p);p->flag=1;p->handle=0;p->other=0;if(a==0||gmo_texture_load_chunks(p,a))r=p;else{gmo_texture_release(p);r=0;}}return r;}
s32 gmo_texture_prepare_draw_resources(Obj*p,u32 f){s32 v=(f>>1)&1;v=(f&8)?v|2:v;return p?gim_texture_prepare_draw_data(p->handle,v):0;}
void gmo_texture_unprepare_draw_resources(Obj*p,u32 f){s32 v=(f>>1)&1;v=(f&8)?v|2:v;if(p)gim_texture_discard_draw_data(p->handle,v);}