typedef struct {u32 a,b;u32*list;} GuState;
extern GuState *D_08AE9C88;
typedef union {u32 u;f32 f;struct{u32 data:24;u32 cmd:8;}b;} Cmd;
static __inline u32 mask24(u32 v){Cmd c;c.u=v;c.b.cmd=0;return c.u;}
extern const f32 D_08956820;
void gu_emit_fog_params(u32 a,f32 x,f32 y){f32 d=y-x;GuState *state;Cmd r,t;f32 reciprocal=0.0f;u32*p,*q;if(d>0.0f)reciprocal=D_08956820/d;else if(d<0.0f)reciprocal=D_08956820/d;state=D_08AE9C88;r.f=reciprocal;t.f=y;p=state->list;q=p+1;*p=mask24(a)|0xCF000000;state->list=q+2;q[0]=(t.u>>8)|0xCD000000;q[1]=(r.u>>8)|0xCE000000;}
void cvfs_clear_handle(volatile s32*p){p[0]=0;p[1]=0;}
void ahx_stream_set_threshold_callback(volatile s32*p,s32 a,s32 b){p[20]=b;p[19]=a;}