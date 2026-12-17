typedef struct {u32 a,b;u32 *list;} GuState;extern GuState *D_08AE9C88;
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->list;*p++=(cmd<<24)|a;D_08AE9C88->list=p;}
void gu_signal_return(void){emit(0x0E,0x120000);emit(0x0C,0);}