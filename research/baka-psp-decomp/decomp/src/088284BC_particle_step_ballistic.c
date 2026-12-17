typedef union {struct { f32 x,y,z; };f32 v[3];} V3;
typedef struct {s32 life,pad;V3 pos,vel,origin;s32 pad2,start,time;} Motion;
extern s32 libc_abs_s32(s32);
static inline V3 mul3_set(V3 *dst,const V3 *a,f32 t){V3 r;r.x=a->x*t;r.y=a->y*t;r.z=a->z*t;*dst=r;return r;}
static inline V3 add3_set(V3 *dst,const V3 *a,const V3 *b){V3 r;f32 x=a->x+b->x;f32 y=a->y+b->y;f32 z=a->z+b->z;r.x=x;r.y=y;r.z=z;*dst=r;return r;}
s32 particle_step_ballistic(Motion *a){f32 t;a->time++;a->life--;if(a->life>0){V3 v;t=(f32)libc_abs_s32(a->time-a->start)/60.0f;(void)add3_set(&a->pos,((void)mul3_set(&v,&a->vel,t).z,&v),&a->origin).v;a->pos.y-=t*t*1.9f;if(a->pos.y<a->origin.y){a->life=0;return 0;}goto alive;}else{a->life=0;return 0;}alive:return 1;}