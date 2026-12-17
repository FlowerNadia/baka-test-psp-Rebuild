typedef struct {u8 pad[0x18];s32 *a;u8 gap[0x10];s32 na;} ArrayObj;
extern s32 gmo_bone_retain_or_clone(s32,s32,s32);extern void gmo_bone_release(s32);
s32 gmo_replace_bone(ArrayObj*p,s32 i,s32 a,s32 b){s32 idx=i&4095,original=a;a=0;if(p){if(idx<p->na){s32 old=p->a[idx];s32 v=gmo_bone_retain_or_clone(original,b,0);gmo_bone_release(old);a=v;p->a[idx]=v;}}return a;}
typedef struct {s32 v0,refs,v8,vc,v10,v14,v18,v1c,v20,v24;u32 v28,v2c;f32 vec[4];} RefObj;
extern RefObj *gmo_alloc_pool0(s32);extern void gmo_free_pool0(void*);extern void gmo_mesh_clear_contents(RefObj*);extern s32 gmo_mesh_load_chunks(RefObj*,void*);extern void gmo_vec2_set(f32*,f32,f32);extern const f32 D_08956C14;
void gmo_mesh_release(RefObj *p){if(p){if(--p->refs==0){gmo_mesh_clear_contents(p);gmo_free_pool0(p);}}}
RefObj *gmo_mesh_retain(RefObj *p){RefObj *r=0;if(p){r=p;p->refs++;}return r;}
RefObj *gmo_mesh_create(void *a){RefObj *p=gmo_alloc_pool0(0x40);if(!p)return 0;p->refs=1;p->v28=0xffff0001;p->v10=-1;p->v0=0;p->v8=0;p->vc=0;p->v14=0;p->v18=0;p->v1c=0;p->v20=0;p->v24=0;gmo_vec2_set(p->vec,D_08956C14,D_08956C14);if(a && !gmo_mesh_load_chunks(p,a)){gmo_mesh_release(p);return 0;}return p;}