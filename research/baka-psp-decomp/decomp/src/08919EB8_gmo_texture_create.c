typedef struct {u32 pad[4];void *handle;s32 flag,other;} Obj;
extern void *gmo_alloc_pool0(s32);
extern void gmo_init_owner_links(void*),gmo_texture_release(void*);
extern s32 gmo_texture_load_chunks(void*,s32);
Obj *gmo_texture_create(s32 a){Obj *p=gmo_alloc_pool0(28);if(!p)return 0;gmo_init_owner_links(p);p->flag=1;p->handle=0;p->other=0;if(__builtin_expect(a!=0,1)){if(__builtin_expect(!gmo_texture_load_chunks(p,a),0)){gmo_texture_release(p);return 0;}}return p;}