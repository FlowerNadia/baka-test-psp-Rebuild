typedef struct Vec4 {f32 x;volatile f32 y;f32 z;volatile f32 w;} Vec4;
typedef struct RenderCtx {u32 unused[2]; u32 *cursor; u32 end; u8 pad10[8];u32 flags;u8 pad1c[128];Vec4 *a,*b,*c;u8 pada8[36];s32 mode;} RenderCtx;
extern RenderCtx gmo_command_context;extern u32 *gmo_command_cursor;extern Vec4 D_08956E70;
extern Vec4 *gmo_compose_uv_transforms(Vec4*,Vec4*,Vec4*);extern void gmo_emit_texture_matrix(void);
static inline u32 bbits(f32 f){union { f32 f; u32 u; } b; b.f=f; return b.u;}
static inline void emit(Vec4*v){
u32 a=*(u32*)&v->x;f32 y=v->y;
a=(a>>8)|0x4A000000;
f32 w=v->w;u32 b=bbits(y);u32 c=*(u32*)&v->z;
u32*p=gmo_command_cursor; b>>=8;u32 d=bbits(w);
*p=a;c>>=8;d>>=8;p++;
b|=0x4B000000;c|=0x48000000;d|=0x49000000;
gmo_command_cursor=p+3;p[1]=c;p[2]=d;p[0]=b;}
void gmo_emit_uv_transform(void){Vec4 tmp;Vec4 *v;
if(gmo_command_context.mode>=0){gmo_emit_texture_matrix();return;}
if(gmo_command_context.flags&0x800000){v=gmo_command_context.a;
if(gmo_command_context.b){Vec4 *b;if(v)b=gmo_compose_uv_transforms(&tmp,v,gmo_command_context.b);else b=gmo_command_context.b;v=b;}
if(gmo_command_context.c){Vec4 *c;if(v)c=gmo_compose_uv_transforms(&tmp,v,gmo_command_context.c);else c=gmo_command_context.c;v=c;}
if(!v)v=&D_08956E70;
{RenderCtx *g=(RenderCtx*)((u8*)&gmo_command_cursor-8);
if(g->end<(u32)(g->cursor+4)){g->end=0;return;}else{emit(v);}}}}