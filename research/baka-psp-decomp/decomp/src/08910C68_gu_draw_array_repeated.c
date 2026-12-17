typedef struct {u32 a,b;u32*commands;} GuState;
extern GuState*D_08AE9C88;extern void gu_update_list_stall(void);
static inline void emit(GuState*g,u32 cmd,u32 val){u32*p=g->commands;*p++=(cmd<<24)|val;g->commands=p;}
void gu_draw_array_repeated(u32 prim,u32 type,u32 count,s32 n,u32 indices,u32 vertices){GuState*g=D_08AE9C88;
if(type){type=__builtin_allegrex_ins(type,0,24,8);emit(g,0x12,type);}
if(indices){emit(g,0x10,__builtin_allegrex_ext(indices,24,4)<<16);indices=__builtin_allegrex_ins(indices,0,24,8);emit(g,2,indices);}
if(vertices){emit(g,0x10,__builtin_allegrex_ext(vertices,24,4)<<16);vertices=__builtin_allegrex_ins(vertices,0,24,8);emit(g,1,vertices);}
if(n>0){u32 cmd=((prim&7)<<16)|count|0x04000000;u32*p=g->commands;do{--n;*p++=cmd;}while(n!=0);g->commands=p;}
gu_update_list_stall();}