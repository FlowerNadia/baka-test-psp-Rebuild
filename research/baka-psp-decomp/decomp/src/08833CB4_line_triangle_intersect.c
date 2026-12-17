typedef union { struct { f32 x,y,z; }; u32 w[3]; } V;
extern void vfpu_vec3_cross(V*,V*,V*);
extern f32 vfpu_vec3_dot(V*,V*);
extern f64 soft_extend_f32_to_f64(f32);
extern f64 sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
extern void line_triangle_intersect_with_plane(s32,V*,s32,s32,V*,V*,V*,s32,f32);
static inline f32 inv(f32 x){if(x<=0.f)return 0.f;return 1.f/x;}
static inline V sub(V*out,const V*a,const V*b){ V v; f32 x=a->x-b->x,y=a->y-b->y,z=a->z-b->z; v.x=x;v.y=y;v.z=z; *out=v; return v; }
static inline V sub2(const V*a,const V*b){V v;f32 x=a->x-b->x,y=a->y-b->y,z=a->z-b->z;v.x=x;v.y=y;v.z=z;return v;}
void line_triangle_intersect(s32 a,s32 b,s32 c,V*d,const V*e,V*f,s32 g){
 V n,u,v; f32 len,k;
 sub(&u,e,d);v=sub2(f,e);
 vfpu_vec3_cross(&n,&u,&v);
 len=soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(n.x*n.x+n.y*n.y+n.z*n.z)));
 k=inv(len);
 n.x*=k;n.y*=k;n.z*=k;
 line_triangle_intersect_with_plane(a,&n,b,c,d,e,f,g,-vfpu_vec3_dot(&n,d));
}