typedef struct {u32 a,b;u32 *commands;} Gu;
extern Gu *D_08AE9C88;
static inline void emit(u32 c,u32 v){u32*p=D_08AE9C88->commands;*p++=(c<<24)|v;D_08AE9C88->commands=p;}
void gu_load_clut(u32 count,u32 addr){u32*p;emit(0xb1,__builtin_allegrex_ext(addr,24,4)<<16);addr=__builtin_allegrex_ins(addr,0,24,8);p=D_08AE9C88->commands;p[0]=addr|0xb0000000;p[1]=count|0xc4000000;D_08AE9C88->commands=p+2;}