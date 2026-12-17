typedef struct {u32 a,b;u32*commands;u8 pad[0xe4];u32 f0,f4;} Gu;extern Gu*D_08AE9C88;
static inline void emit(u32 cmd,u32 val){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|val;D_08AE9C88->commands=p;}
void gu_set_patch_division(s32 a,s32 b){emit(0x36,(b<<8)|a);}