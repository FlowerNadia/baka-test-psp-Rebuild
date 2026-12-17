typedef struct {s32 a,b;u32 *commands;} Gu;extern Gu *D_08AE9C88;
static inline u32 *emit_cmd(s32 cmd,u32 arg){u32*p=D_08AE9C88->commands;*p++=((u32)cmd<<24)|arg;D_08AE9C88->commands=p;return p;}
u32*gu_jump_list(u32 a){emit_cmd(0x10,((a>>24)&0xF)<<16);return emit_cmd(8,a&0xFFFFFF);}