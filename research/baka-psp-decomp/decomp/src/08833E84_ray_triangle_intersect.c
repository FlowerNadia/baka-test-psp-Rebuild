typedef union { struct { f32 x,y,z; } f; s32 i[3]; } V3;
extern f32 vfpu_vec3_dot(V3*, V3*);
extern void vfpu_vec3_cross(V3*, V3*, V3*);
static inline V3 sub(const V3*a,const V3*b){ V3 r; f32 x=a->f.x-b->f.x,y=a->f.y-b->f.y,z=a->f.z-b->f.z;r.f.x=x;r.f.y=y;r.f.z=z;return r;}
static inline V3 mul(const V3*a,f32 b){V3 r;f32 x=a->f.x*b,y=a->f.y*b,z=a->f.z*b;r.f.x=x;r.f.y=y;r.f.z=z;return r;}
static inline V3 add(const V3*a,const V3*b){V3 r;f32 x=a->f.x+b->f.x,y=a->f.y+b->f.y,z=a->f.z+b->f.z;r.f.x=x;r.f.y=y;r.f.z=z;return r;}
static inline V3 sub_branch(const V3*a,const V3*b){ V3 r; const V3 *aa=a,*bb=b; f32 x=aa->f.x-bb->f.x,y=aa->f.y-bb->f.y,z=aa->f.z-bb->f.z;r.f.x=x;r.f.y=y;r.f.z=z;return r;}
s32 ray_triangle_intersect(V3*out,V3*o,V3*d,const V3*a,const V3*b,V3*c,f32*t,f32*u,f32*v){
 V3 e1,e2,p,s,q; f32 det,inv,du,dv;
 e1=sub(b,a); e2=sub(c,a);
 vfpu_vec3_cross(&p,d,&e2);
 det=vfpu_vec3_dot(&e1,&p);
 if(det>0.0f){s=sub_branch(o,a);}else{s=sub_branch(a,o);det=-det;}
 if(det<0.0001f)return 0;
 *u=vfpu_vec3_dot(&s,&p);du=*u;
 if(du<0.0f || !(*u<=det))return 0;
 vfpu_vec3_cross(&q,&s,&e1);
 *v=vfpu_vec3_dot(d,&q);dv=*v;
 if(dv<0.0f || !(*u+dv<=det))return 0;
 *t=vfpu_vec3_dot(&e2,&q);
 inv=1.0f/det;
 *t*=inv;*u*=inv;*v*=inv;
 if(out){V3 m,result;m=mul(d,*t);result=add(o,&m);*out=result;}
 return 1;
}
