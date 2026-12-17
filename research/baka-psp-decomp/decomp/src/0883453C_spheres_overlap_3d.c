typedef struct { union { struct { f32 x,y,z; }; u32 w[3]; }; } V;
extern f64 soft_extend_f32_to_f64(f32);
extern f64 sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
static inline V sub_v(V *out,const V*a,const V*b) {
f32 x=a->x-b->x,y=a->y-b->y,z=a->z-b->z; V v; v.x=x;v.y=y;v.z=z;return v;
}
static inline V* copy_v(V* d,const V* s){*d=*s;return d;}
static inline f32 len_v(const V*v){return soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(v->x*v->x+v->y*v->y+v->z*v->z)));}
s32 spheres_overlap_3d(const V*a,const V*b,f32 r,f32 s){union {V d; union {V v;u32 w[3];} e;} u; u.e.v=sub_v(&u.d,a,b);V* ep=&u.e.v;do{if(len_v(ep)<r+s)break;return 0;}while(0);return 1;}
