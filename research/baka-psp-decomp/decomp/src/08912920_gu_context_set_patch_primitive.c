typedef struct{u32 x[2];u32*commands;}GuState;
static inline void emit(GuState*c,u32 cmd,u32 v){u32*p=c->commands;*p++=(cmd<<24)|v;c->commands=p;}
void gu_context_set_patch_primitive(GuState*c,s32 a){switch(a){case 4:emit(c,0x37,0);break;case 2:emit(c,0x37,1);break;case 0:emit(c,0x37,2);break;}}
