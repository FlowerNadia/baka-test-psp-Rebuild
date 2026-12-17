typedef struct Obj5 {u8 pad[0x14];s32 refs;} Obj5;
extern void gmo_bone_clear_contents(Obj5*);extern void gmo_clear_owner_links(void*);extern void gmo_free_pool0(void*);
void gmo_bone_release(Obj5*p){if(p && --p->refs==0){gmo_bone_clear_contents(p);gmo_clear_owner_links(p);gmo_free_pool0(p);}}
extern void gmo_bone_apply_channel(void*,s32,s32,f32*,s32,f32);
extern f32 D_08956960;
void gmo_bone_set_scale_e1(void*p,f32*v){if(p)gmo_bone_apply_channel(p,0xe1,0,v,3,D_08956960);}
typedef struct Matrix6 {s32 v[16];} Matrix6;
typedef struct Object6 {u8 pad[0x18];u32 flags;u8 gap[0xd4];Matrix6 matrix;Matrix6 other;} Object6;
extern void gmo_mat4_scale_basis(Matrix6*,Matrix6*,Matrix6*);
void gmo_bone_set_world_matrix(Object6*p,const Matrix6*q){if(p){p->matrix=*q;p->flags&=0x7fffffff;}}
Matrix6 *gmo_bone_get_world_matrix(Object6*p){Matrix6*r=0;if(p){r=&p->matrix;if((s32)p->flags<0){p->flags&=0x7fffffff;gmo_mat4_scale_basis(r,r,&p->other);}}return r;}