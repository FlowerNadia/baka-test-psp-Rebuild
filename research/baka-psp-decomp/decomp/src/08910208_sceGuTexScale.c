typedef struct{u32 a,b;u32 *p;}GuState;extern GuState *D_08AE9C88;
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->p;*p++=(cmd<<24)|a;D_08AE9C88->p=p;}
static inline u32 bits(f32 x){union{f32 f;u32 u;}v;v.f=x;return v.u;}
void sceGuTexScale(f32 a,f32 b){emit(0x48,bits(a)>>8);emit(0x49,bits(b)>>8);}