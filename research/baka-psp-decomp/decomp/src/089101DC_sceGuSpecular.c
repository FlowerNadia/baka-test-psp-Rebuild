typedef struct{u32 a,b;u32*p;}GuState;extern GuState*D_08AE9C88;
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->p;*p++=(cmd<<24)|a;D_08AE9C88->p=p;}
void sceGuSpecular(f32 a){union{f32 f;u32 u;}b;b.f=a;emit(0x5b,b.u>>8);}