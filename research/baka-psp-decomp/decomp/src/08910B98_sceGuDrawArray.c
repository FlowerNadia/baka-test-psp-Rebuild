typedef struct {u32 a,b;u32 *commands;} GuList;extern GuList *D_08AE9C88;extern s32 gu_update_list_stall(void);
static inline void emit(GuList*c,u32 x){u32*p=c->commands;*p++=x;c->commands=p;}
void sceGuDrawArray(u32 prim,u32 vtype,u32 count,u32 indices,u32 vertices){
GuList*c=D_08AE9C88;
if(__builtin_expect(vtype!=0,1)){vtype &=0xFFFFFF;emit(c,vtype|0x12000000);}
if(__builtin_expect(indices!=0,1)){u32 ibase=((indices>>24&15)<<16)|0x10000000;indices &=0xFFFFFF;emit(c,ibase);emit(c,indices|0x02000000);}
if(__builtin_expect(vertices!=0,1)){u32 vbase=((vertices>>24&15)<<16)|0x10000000;vertices &=0xFFFFFF;emit(c,vbase);emit(c,vertices|0x01000000);}
emit(c,(((prim&7)<<16)|count)|0x04000000);gu_update_list_stall();}