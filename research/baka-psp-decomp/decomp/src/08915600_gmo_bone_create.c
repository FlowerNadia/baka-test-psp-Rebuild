typedef struct{u8 pad[0x10];s32 a10,a14,a18,a1c,a20,a24,a28,a2c,a30,a34,a38,a3c,a40;union{s32 i;f32 f;} a44;s32 a48,a4c,a50,a54,a58,a5c,a60,a64;u8 gap[8];f32 v70[4],v80[4],v90[4],va0[4],vb0[16],vf0[16],v130[4];} Obj6;
extern Obj6*gmo_alloc_pool0(s32);extern void gmo_bone_release(Obj6*),gmo_init_owner_links(Obj6*);
extern s32 gmo_bone_load_chunks(Obj6*,s32);
extern f32* gmo_vec3_set(f32*,f32,f32,f32),gmo_quat_set(f32*,f32,f32,f32,f32),gmo_mat4_set_translation_scale(f32*,f32,f32,f32,f32,f32,f32);
extern const f32 D_08956928;extern const s32 D_08956E80;
Obj6*gmo_bone_create(s32 a){Obj6*p=gmo_alloc_pool0(0x140);f32 one,z;if(!p)return 0;
gmo_init_owner_links(p);
p->a10=0;p->a14=1;p->a18=0;p->a1c=0;p->a20=0;p->a24=0;p->a28=0;p->a2c=0;p->a30=0;p->a34=0;p->a38=0;p->a3c=-1;p->a40=0;p->a44.i=0;p->a48=D_08956E80;p->a4c=0;p->a50=0;p->a54=0;p->a58=0;p->a5c=0;p->a60=0;p->a64=0;
z=p->a44.f;gmo_vec3_set(p->v70,z,z,z);
gmo_vec3_set(p->v80,0.0f,0.0f,0.0f);one=D_08956928;
gmo_quat_set(p->v90,0.0f,0.0f,0.0f,one);
gmo_vec3_set(p->va0,one,one,one);
gmo_mat4_set_translation_scale(p->vb0,0.0f,0.0f,0.0f,one,one,one);
gmo_mat4_set_translation_scale(p->vf0,0.0f,0.0f,0.0f,one,one,one);
gmo_vec3_set(p->v130,one,one,one);
if(__builtin_expect(a!=0,1)&&!gmo_bone_load_chunks(p,a)){gmo_bone_release(p);return 0;}return p;
}