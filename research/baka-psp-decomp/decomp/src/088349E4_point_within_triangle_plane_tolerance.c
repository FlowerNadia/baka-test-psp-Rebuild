typedef union {struct {f32 x,y,z;} v;u32 words[3];} Vec3;
extern void vfpu_vec3_cross(Vec3*,const Vec3*,const Vec3*);
extern f32 vfpu_vec3_dot(const Vec3*,const Vec3*);
extern u64 soft_extend_f32_to_f64(f32);
extern u64 sqrt(u64);
extern f32 soft_truncate_f64_to_f32(u64);
static inline Vec3 subout(Vec3*out,const Vec3*a,const Vec3*b){Vec3 v;f32 x=a->v.x-b->v.x,y=a->v.y-b->v.y,z=a->v.z-b->v.z;v.v.x=x;v.v.y=y;v.v.z=z;*out=v;return v;}
static inline void edges(Vec3*e1,Vec3*e2,Vec3*copy1,Vec3*copy2,const Vec3*a,const Vec3*b,const Vec3*c){
struct {Vec3 r,unused1,t,unused2;} tmp;
f32 bx=b->v.x,dx=bx-a->v.x,by=b->v.y,dy=by-a->v.y,bz=b->v.z,dz=bz-a->v.z;
tmp.r.v.x=dx;tmp.r.v.y=dy;tmp.r.v.z=dz;*e1=tmp.r;*copy1=tmp.r;
tmp.t.v.x=c->v.x-bx;tmp.t.v.y=c->v.y-by;tmp.t.v.z=c->v.z-bz;*copy2=tmp.t;*e2=tmp.t;
}
s32 point_within_triangle_plane_tolerance(Vec3*point,Vec3*a,Vec3*b,Vec3*c,f32 tolerance){Vec3 n,e1,e2,copy1,copy2;edges(&e1,&e2,&copy1,&copy2,a,b,c);vfpu_vec3_cross(&n,&e1,&e2);f32 len=soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(n.v.x*n.v.x+n.v.y*n.v.y+n.v.z*n.v.z)));f32 scale=len<=0.0f?0.0f:1.0f/len;n.v.x*=scale;n.v.y*=scale;n.v.z*=scale;f32 d=-vfpu_vec3_dot(&n,a);if(__builtin_allegrex_abs_s(vfpu_vec3_dot(&n,point)+d)<=tolerance)goto yes;goto no;yes:return 1;no:return 0;}