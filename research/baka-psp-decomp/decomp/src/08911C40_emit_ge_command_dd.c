typedef struct{u32 a,b;u32*p;}GuState;extern GuState*D_08AE9C88;
static inline void emit(u32 cmd,u32 val){u32*p=D_08AE9C88->p;*p++=(cmd<<24)|val;D_08AE9C88->p=p;}
void emit_ge_command_dd(s32 a,s32 b,s32 c){emit(0xdd,(c<<16)|(b<<8)|a);}