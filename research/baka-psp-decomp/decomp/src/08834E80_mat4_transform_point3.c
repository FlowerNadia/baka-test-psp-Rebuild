typedef struct {f32 a,b,c,d,e,f;} Vec6;
typedef struct {s16 adjust,pad;void(*fn)(void*);} VEntry;
typedef struct {char pad[24];Vec6 v;char pad30[0xf0];VEntry *vt;} Obj;
typedef struct {f32 x,y,z;} Vec3;
extern void gum_matrix_mode(s32),gum_load_identity(void),gum_look_at(void*,void*,void*),gum_store_matrix(void*),vfpu_matrix4_identity(void*);
extern s32 vfpu_matrix4_inverse(void*,f32*,void*);
extern void *libc_copy_bytes(void*,void*,u32);
void camera_update_view_and_inverse(char *p) {f32 det;void *m;gum_matrix_mode(1);gum_load_identity();gum_look_at(p,p+12,p+0x114);m=p+0x70;gum_store_matrix(m);p+=0xb0;if(!vfpu_matrix4_inverse(p,&det,m))vfpu_matrix4_identity(p);gum_matrix_mode(2);}
void camera_set_ortho_params(Obj*p,Vec6*v){VEntry*e;p->v=*v;e=&p->vt[7];e->fn((char*)p+e->adjust);}
void camera_copy_inverse_view(char*p,f32*out,u8 flag){libc_copy_bytes(out,p+0xb0,64);if(flag){out[12]=0.f;out[13]=0.f;out[14]=0.f;}}
void mat4_transform_point3(Vec3*out,Vec3*v,f32*m){Vec3 r;r.x=v->x*m[0]+v->y*m[4]+v->z*m[8]+m[12];r.y=v->x*m[1]+v->y*m[5]+v->z*m[9]+m[13];r.z=v->x*m[2]+v->y*m[6]+v->z*m[10]+m[14];*out=r;}