typedef struct {u32 a,b;u32 *commands;} Gu;
extern Gu *D_08AE9C88;
static inline void emit(u32 cmd,u32 val){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|val;D_08AE9C88->commands=p;}
void gu_set_depth_mask(u32 a){emit(0xe7,a);}