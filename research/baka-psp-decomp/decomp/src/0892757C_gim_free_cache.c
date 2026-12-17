/* identical to gmo_free_pool2 (matched), with its names changed by decompdecomp */
extern void gim_pool_free(s32,void*);
void gim_free_cache(void*a){if(a)gim_pool_free(2,a);}
typedef struct {u32 x,y;u32*commands;} GU;
extern GU*D_08AE9C88;
static inline void emit(u32 c,u32 v){u32*p=D_08AE9C88->commands;*p++=(c<<24)|v;D_08AE9C88->commands=p;}
void sceGuTexScale(f32 a,f32 b){union{f32 f;u32 u;}x,y;x.f=a;y.f=b;emit(0x48,x.u>>8);emit(0x49,y.u>>8);}
void sceGuSpecular(f32 a){union{f32 f;u32 u;}x;x.f=a;emit(0x5b,x.u>>8);}
void gu_set_color_material(s32 a){emit(0x53,a&7);}
