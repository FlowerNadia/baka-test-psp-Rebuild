typedef struct {u32 a,b;u32* commands;} GuState;extern GuState *D_08AE9C88;
static inline void emit(s32 cmd,u32 v){u32*p=D_08AE9C88->commands;*p++=((u32)cmd<<24)|v;D_08AE9C88->commands=p;}
void gu_set_light_mode(s32 a){emit(0x5E,a&1);}