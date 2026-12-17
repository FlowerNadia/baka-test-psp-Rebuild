typedef struct{u32 a,b;u32*p;}GuState;extern GuState*D_08AE9C88;
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->p;*p++=(cmd<<24)|a;D_08AE9C88->p=p;}
void gu_set_depth_mask(u32 a){emit(0xE7,a);}void gu_set_depth_func(u32 a){emit(0xDE,a);}
