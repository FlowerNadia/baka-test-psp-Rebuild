typedef struct Quat { f32 x,y,z,w; } Quat;
extern const f32 D_08956E94,D_08956E98,D_08956E9C;
f32 math_acos_checked_f32(f32); f32 math_sin_f32(f32);
static inline f32 quatDot(Quat *a,Quat *b) { return a->x*b->x+a->y*b->y+a->z*b->z+a->w*b->w; }
static inline void quatBlend(Quat *o,Quat *a,Quat *b,f32 u,f32 v) {o->x=a->x*u+b->x*v;o->y=a->y*u+b->y*v;o->z=a->z*u+b->z*v;o->w=a->w*u+b->w*v;}
Quat *quat_slerp(Quat *out,Quat *a,Quat *b,f32 t) { f32 dot,u,v,angle,s; if(D_08956E94<=t) {*out=*b;return out;} if(t<=0.0f) {*out=*a;return out;} dot=quatDot(a,b);v=t;u=D_08956E94-t; if(dot<D_08956E98) { if(dot<0.0f) {dot=-dot;v=-v;if(D_08956E94<dot)dot=D_08956E94;} angle=math_acos_checked_f32(dot);s=math_sin_f32(angle);if(D_08956E9C<s) {u=math_sin_f32(u*angle)/s;v=math_sin_f32(v*angle)/s;} } quatBlend(out,a,b,u,v);return out; }
