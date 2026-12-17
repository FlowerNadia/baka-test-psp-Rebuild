/* identical to camera_apply_frustum (matched), with its names changed by decompdecomp */
typedef struct {f32 a,b,c,d,e,f;} Vec6;typedef struct {s16 adjust,pad;void(*fn)(void*);} VEntry;typedef struct{char pad[24];Vec6 v;char pad30[0xf0];VEntry *vt;} Obj;
extern void gum_matrix_mode(s32),gum_load_identity(void),gum_ortho(f32,f32,f32,f32,f32,f32),gum_store_matrix(void*),gum_perspective(f32,f32,f32,f32);
void camera_apply_ortho(Obj*p){gum_matrix_mode(0);gum_load_identity();gum_ortho(p->v.c,p->v.d,p->v.b,p->v.a,p->v.e,p->v.f);gum_store_matrix((char*)p+0x30);gum_matrix_mode(2);}
void camera_apply_perspective(Obj*p){gum_matrix_mode(0);gum_load_identity();gum_perspective((p->v.a*3.1415927f)/180.0f,p->v.b,p->v.c,p->v.d);gum_store_matrix((char*)p+0x30);gum_matrix_mode(2);}
void camera_set_frustum_params(Obj*p,Vec6*v){VEntry*e;p->v=*v;e=&p->vt[5];e->fn((char*)p+e->adjust);}
void camera_set_perspective_params(Obj*p,Vec6*v){VEntry*e;p->v=*v;e=&p->vt[3];e->fn((char*)p+e->adjust);}