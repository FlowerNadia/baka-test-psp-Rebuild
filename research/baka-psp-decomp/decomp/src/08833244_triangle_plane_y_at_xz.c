typedef union {struct{f32 x,y,z;};u32 raw[3];} V3;
extern u64 soft_extend_f32_to_f64(f32); extern u64 sqrt(u64); extern f32 soft_truncate_f64_to_f32(u64);
extern void vfpu_vec3_cross(V3*,V3*,V3*); extern f32 vfpu_vec3_dot(V3*,V3*);
static inline V3 make3(f32 x,f32 y,f32 z){V3 r;r.x=x;r.y=y;r.z=z;return r;}
static inline V3 sub3(V3 *out,const V3 *a,const V3 *b){V3 r;f32 x=a->x-b->x,y=a->y-b->y,z=a->z-b->z;r.x=x;r.y=y;r.z=z;*out=r;return r;}
static inline V3 sub2(const V3*a,const V3*b){V3 r;f32 x=a->x-b->x,y=a->y-b->y,z=a->z-b->z;r.x=x;r.y=y;r.z=z;return r;}
f32 triangle_plane_y_at_xz(V3 *p,V3 *a,const V3 *b,V3 *c){
V3 n,u,v;f32 len,t,d;
sub3(&u,b,a);v=sub2(c,b);
vfpu_vec3_cross(&n,&u,&v);
len=soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(n.x*n.x+n.y*n.y+n.z*n.z)));
if(!(len<=0.0f))t=1.0f/len;else t=0.0f;
n.y=n.y*t;n.x=n.x*t;n.z=n.z*t;
d=-vfpu_vec3_dot(&n,a);
if(n.y!=0.0f)return -(n.x*p->x+n.z*p->z+d)/n.y;
return 0.0f;
}
