typedef struct {u32 a,b;u32*commands;} Gu;extern Gu*D_08AE9C88;
static inline void emit(u32 cmd,u32 val){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|val;D_08AE9C88->commands=p;}
static inline void pair(u32 a,u32 b){u32*p=D_08AE9C88->commands;D_08AE9C88->commands=p+2;p[1]=b;p[0]=a;}
void gu_set_color_test(u32 a,u32 b,u32 c){b=__builtin_allegrex_ins(b,0,24,8);c=__builtin_allegrex_ins(c,0,24,8);emit(0xd8,a);pair(b|0xd9000000,c|0xda000000);}