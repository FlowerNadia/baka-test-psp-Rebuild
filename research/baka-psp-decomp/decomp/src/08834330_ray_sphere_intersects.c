typedef union {struct {f32 x,y,z;} f; s32 words[3];} Vec343;
extern f32 vfpu_vec3_dot(Vec343*,Vec343*);
extern f64 soft_extend_f32_to_f64(f32),sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
static inline Vec343 make343(f32 x,f32 y,f32 z){Vec343 v;v.f.z=z;v.f.y=y;v.f.x=x;return v;}
static inline s32 setWords343(Vec343*p,s32 x,s32 z,s32 y){p->words[2]=z;p->words[0]=x;return y;}
s32 ray_sphere_intersects(Vec343*start,Vec343*end,Vec343*dir,f32 radius){
Vec343 v;v.words[1]=setWords343(&v,dir->words[0],dir->words[2],dir->words[1]);Vec343 delta;Vec343 copy;Vec343 tmp;
f32 a,b,c,d,t;
copy=make343(end->f.x-start->f.x,end->f.y-start->f.y,end->f.z-start->f.z);
delta=copy;
a=v.f.x*v.f.x+v.f.y*v.f.y+v.f.z*v.f.z;
b=2.0f*vfpu_vec3_dot(dir,&delta);
c=delta.f.x*delta.f.x+delta.f.y*delta.f.y+delta.f.z*delta.f.z;
d=b*b-(a*4.0f)*(c-radius*radius);
if(d<0.0f)goto fail;
b=-b;
t=(b-soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(d))))/(a*2.0f);
if(t<0.0f){
if(soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(delta.f.x*delta.f.x+delta.f.y*delta.f.y+delta.f.z*delta.f.z)))<=radius)return 1;
goto fail;
}goto positive;
fail:return 0;
positive:return 1;
}
