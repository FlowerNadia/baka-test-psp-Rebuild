typedef struct {u32 x[2];u32 *cmd;} GC;typedef struct {u32 pad[13];u32 address,bufferwidth;u32 pad2[3];GC*ctx;} GS;extern GS D_08AE9C40;
static inline void emit(GC*g,u32 w){u32*p=g->cmd;*p++=w;g->cmd=p;}
static inline u32 merge(u32 a,u32 b){return a|b;}
void sceGuDepthBuffer(u32 a,u32 b){GC*g=D_08AE9C40.ctx;emit(g,merge(merge((a>>24&15)<<16,0x9f000000),b));emit(g,(a&0xffffff)|0x9e000000);D_08AE9C40.address=a;D_08AE9C40.bufferwidth=b;}