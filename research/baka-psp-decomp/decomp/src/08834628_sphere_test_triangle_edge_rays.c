typedef union {struct {f32 x,y,z;} f;s32 words[3];} Vec5;
extern f64 soft_extend_f32_to_f64(f32),sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
extern s32 ray_sphere_intersects(Vec5*,Vec5*,Vec5*,f32);
static inline Vec5 sub5(Vec5 *a,Vec5 *b){Vec5 v;f32 x=a->f.x-b->f.x,y=a->f.y-b->f.y,z=a->f.z-b->f.z;v.f.x=x;v.f.y=y;v.f.z=z;return v;}
static inline void norm5(Vec5*v){f32 len=soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(v->f.x*v->f.x+v->f.y*v->f.y+v->f.z*v->f.z)));f32 r;if(!(len<=0.0f))r=1.0f/len;else r=0.0f;v->f.x*=r;v->f.y*=r;v->f.z*=r;}
s32 sphere_test_triangle_edge_rays(Vec5*p,Vec5*a,Vec5*b,Vec5*c,f32 radius){Vec5 dir;
dir=sub5(b,a);norm5(&dir);switch(ray_sphere_intersects(p,a,&dir,radius)){case 0:break;default:return 1;}
dir=sub5(c,a);norm5(&dir);switch(ray_sphere_intersects(p,a,&dir,radius)){case 0:break;default:return 1;}
dir=sub5(c,b);norm5(&dir);switch(ray_sphere_intersects(p,b,&dir,radius)){case 0:return 0;default:return 1;}}
