typedef struct { u8 pad[8]; u32 *commands; } GuState;extern GuState *D_08AE9C88;
static inline void emit(s32 cmd,u32 value){u32*p=D_08AE9C88->commands;*p++=((u32)cmd<<24)|value;D_08AE9C88->commands=p;}
static inline void emitf(s32 cmd,f32 f){union{f32 f;u32 u;}v;v.f=f;emit(cmd,v.u>>8);}
void gu_set_viewport(s32 a,s32 b,s32 c,s32 d){emitf(0x42,(f32)c*0.5f);emitf(0x43,(f32)d*-0.5f);emitf(0x45,(f32)a);emitf(0x46,(f32)b);}