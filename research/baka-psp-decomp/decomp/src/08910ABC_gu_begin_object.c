typedef struct {u32 pad[2];u32 *commands;u32 padC;s32 count;u32 list[1];}GuState;
extern GuState *D_08AE9C88;
static inline void emit(GuState*g,u32 cmd,u32 val){u32*p=g->commands;*p++=(cmd<<24)|val;g->commands=p;}
void gu_begin_object(u32 vtype,u32 count,u32 indices,u32 vertices){GuState*g=D_08AE9C88;u32*q;
if(__builtin_expect(vtype!=0,1)){vtype=(vtype & 0x00ffffff);emit(g,0x12,vtype);}
if(__builtin_expect(indices!=0,1)){u32 hi=__builtin_allegrex_ext(indices,24,4)<<16;indices=(indices & 0x00ffffff);emit(g,0x10,hi);emit(g,0x02,indices);}
if(__builtin_expect(vertices!=0,1)){u32 hi=__builtin_allegrex_ext(vertices,24,4)<<16;vertices=(vertices & 0x00ffffff);emit(g,0x10,hi);emit(g,0x01,vertices);}
emit(g,0x07,count);q=g->commands;g->commands=q+2;g->list[g->count++]=(u32)q;q[1]=0x09000000;q[0]=0x10000000;}