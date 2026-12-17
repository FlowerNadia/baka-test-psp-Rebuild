typedef struct {s32 a,b;u32*commands;} Gu;
extern Gu *D_08AE9C88;
extern s32 gu_update_list_stall(void);
static inline void emit(u32 command,u32 value){u32*p=D_08AE9C88->commands;*p++=(command<<24)|value;D_08AE9C88->commands=p;}
s32 gu_signal_call_list(u32 a){s32 r;emit(0xe,__builtin_allegrex_ext(a,16,12)|0x110000);emit(0xc,a&0xffff);r=gu_update_list_stall();return r<0?r:0;}