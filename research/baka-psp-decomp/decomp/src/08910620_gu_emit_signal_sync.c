typedef struct{u32 a;void*start;u32*commands;} GuCtx;extern GuCtx*D_08AE9C88;
typedef struct {u32 a,b,c;} FinishCommands;
static inline void emit(GuCtx*g,u32 v){u32*p=g->commands;*p++=v;g->commands=p;}
static inline volatile FinishCommands*reserve(GuCtx*g){FinishCommands*q=(FinishCommands*)g->commands;g->commands=(u32*)(q+1);return q;}
void gu_emit_signal_sync(void){GuCtx*g=D_08AE9C88;volatile FinishCommands*q;emit(g,0x0e080000);q=reserve(g);q->b=0x0f000000;q->c=0x0c000000;q->a=0x0c000000;}