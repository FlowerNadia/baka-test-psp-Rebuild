typedef struct {f32 x,y,z,w;} V4;
typedef struct {f32 m0,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,m13,m14,m15;} M4;
extern f32 D_08956E88;
extern void gmo_color_pack_rgba(f32 *,f32,f32,f32,f32);
void gmo_color_pack_rgba_array(f32*a,const f32*b){gmo_color_pack_rgba(a,b[0],b[1],b[2],b[3]);}
M4 *gmo_mat4_scale_basis(M4 *a,const M4 *b,const V4 *v){f32 x=v->x,y=v->y,z=v->z;
a->m0=b->m0*x;a->m1=b->m1*x;a->m2=b->m2*x;
a->m4=b->m4*y;a->m5=b->m5*y;a->m6=b->m6*y;
a->m8=b->m8*z;a->m9=b->m9*z;a->m10=b->m10*z;
if(a!=b){a->m3=b->m3;a->m7=b->m7;a->m11=b->m11;a->m12=b->m12;a->m13=b->m13;a->m14=b->m14;a->m15=b->m15;}return a;}
M4 *gmo_mat4_from_quaternion(M4*a,const V4*q){f32 y=q->y,x=q->x,z=q->z;f32 y2=2.0f*y,x2=2.0f*x,z2=2.0f*z;
f32 yy=y2*y,w2=2.0f*q->w,wx=w2*x,wy=w2*y,yz=y2*z,zx=z2*x;
f32 one=D_08956E88,xx1=one-x2*x,zz=z2*z,xy=x2*y,wz=w2*z;
a->m0=(one-yy)-zz;a->m1=xy+wz;a->m2=zx-wy;
a->m4=xy-wz;a->m5=xx1-zz;a->m6=yz+wx;
a->m8=zx+wy;a->m9=yz-wx;a->m10=xx1-yy;a->m15=one;
a->m3=0;a->m7=0;a->m11=0;a->m12=0;a->m13=0;a->m14=0;return a;}
typedef struct {f32 x,y;} V2;
V2 *gmo_vec2_multiply(V2*a,const V2*b,const V2*c){a->x=b->x*c->x;a->y=b->y*c->y;return a;}