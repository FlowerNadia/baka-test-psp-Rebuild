typedef struct {void(*volatile cb)(u16,void*);void(*cb2)(u16,void*);u16 ids[16];s32 count,event;} Event8;
s32 sceKernelSetEventFlag(s32,u32);
void gu_ge_signal_callback(u16 a,Event8*p,void*x){s32 n=p->count;void(*cb)(u16,void*)=p->cb;p->ids[n%16]=a;p->count=n+1;if(__builtin_expect(cb==0,1))goto signal;cb(a,x);signal:sceKernelSetEventFlag(p->event,1);}
typedef struct {u32 a,b;u32* list;} GuState;
extern GuState *D_08AE9C88;
typedef union {u32 u;f32 f;struct{u32 data:24;u32 cmd:8;}b;} Cmd;
static __inline u32 mask24(u32 v){Cmd c;c.u=v;c.b.cmd=0;return c.u;}
extern const f32 D_08956820;
void gu_emit_fog_params(u32 a,f32 x,f32 y){f32 d=y-x;GuState *state=D_08AE9C88;Cmd r,t;f32 reciprocal=0.0f;u32*p,*q;if(d>0.0f)reciprocal=D_08956820/d;else if(d<0.0f)reciprocal=D_08956820/d;r.f=reciprocal;t.f=y;p=state->list;q=p+1;*p=mask24(a)|0xCF000000;state->list=q+2;q[0]=(t.u>>8)|0xCD000000;q[1]=(r.u>>8)|0xCE000000;}
void gu_set_texture_image(u32 level,u32 width,u32 height,u32 stride,u32 address){u32*p=D_08AE9C88->list;u32*q=p+1;*p=((level+0xA8)<<24)|(((address>>24)&15)<<16)|stride;D_08AE9C88->list=q+3;q[0]=((level+0xA0)<<24)|mask24(address);q[1]=((level+0xB8)<<24)|((31-__builtin_clz(height))<<8)|(31-__builtin_clz(width));q[2]=0xCB000000;}
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->list;*p++=(cmd<<24)|a;D_08AE9C88->list=p;}
void gu_texture_sync(void){emit(0xCC,0);}