typedef union { struct { f32 x,y,z; }; u32 w[3]; } V;
extern void vfpu_vec3_cross(V*,V*,V*);
extern f32 vfpu_vec3_dot(V*,V*);
extern f64 soft_extend_f32_to_f64(f32);
extern f64 sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
extern s32 segment_triangle_intersect_with_plane(s32,s32,s32,V*,V*,V*,V*,s32,f32);
static inline f32 inv(f32 x){if(x<=0.f)return 0.f;return 1.f/x;}
static inline V sub(V*out,const V*a,const V*b){ V v; f32 x=a->x-b->x,y=a->y-b->y,z=a->z-b->z; v.x=x;v.y=y;v.z=z; *out=v; return v; }
static inline V sub2(const V*a,const V*b){V v;f32 x=a->x-b->x,y=a->y-b->y,z=a->z-b->z;v.x=x;v.y=y;v.z=z;return v;}
static inline V subL(V*out,f32 ax,f32 ay,f32 az,f32 bx,f32 by,f32 bz){V v;f32 x=ax-bx,y=ay-by,z=az-bz;v.x=x;v.y=y;v.z=z;*out=v;return v;}
static inline V subR(const V*a,f32 bx,f32 by,f32 bz){V v;f32 x=a->x-bx,y=a->y-by,z=a->z-bz;v.x=x;v.y=y;v.z=z;return v;}
s32 triangle_test_other_edges(V*a,V*b,V*c,s32 d,s32 e,s32 f,s32 g){
V n,u,v;f32 len,k,h;
f32 bx=b->x,ax=a->x,by=b->y,ay=a->y,bz=b->z,az=a->z;subL(&u,bx,by,bz,ax,ay,az);v=subR(c,bx,by,bz);
vfpu_vec3_cross(&n,&u,&v);
len=soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(n.x*n.x+n.y*n.y+n.z*n.z)));
k=inv(len);n.x*=k;n.y*=k;n.z*=k;h=-vfpu_vec3_dot(&n,a);
if(segment_triangle_intersect_with_plane(0,d,e,a,b,c,&n,g,h)==0){
if(segment_triangle_intersect_with_plane(0,d,f,a,b,c,&n,g,h)==0){
switch(segment_triangle_intersect_with_plane(0,e,f,a,b,c,&n,g,h)){case 0:goto fail;default:return 1;}
}return 1;}return 1;fail:return 0;
}