typedef struct {f32 x,y,z;} Vec3;
typedef struct {Vec3 a,b;char c[24];f32 m0[16],m1[16],m2[16];Vec3 d,e,f,up;void*vt;} Obj;
extern char camera_vtable[];extern void vfpu_matrix4_identity(void*);extern void*memset(void*,s32,u32);
static inline Vec3 vector(f32 x,f32 y,f32 z){Vec3 v;v.x=x;v.y=y;v.z=z;return v;}
Obj*camera_init_base(Obj*p){Vec3 *b,*d,*e,*f,*u;p->vt=camera_vtable;{void *m0=p->m0,*m1=p->m1,*m2=p->m2;b=&p->b;e=&p->e;d=&p->d;f=&p->f;u=&p->up;p->a=vector(0.f,0.f,0.f);*b=vector(0.f,0.f,0.f);*d=vector(0.f,0.f,0.f);*e=vector(0.f,0.f,0.f);*f=vector(0.f,0.f,0.f);*u=vector(0.f,1.f,0.f);vfpu_matrix4_identity(m0);vfpu_matrix4_identity(m1);vfpu_matrix4_identity(m2);}memset(p->c,0,24);return p;}
