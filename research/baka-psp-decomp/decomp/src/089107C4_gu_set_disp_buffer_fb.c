typedef struct {u32 x[2];u32 *cmd;u32 pad[36];u32 mode,fb0,fb1;u32 rest[21];} GC;
typedef struct {u32 x[18];GC *ctx;} GS;
extern GS D_08AE9C40;extern void (*D_08AEA184)(void);
static inline void emit(u32 cmd,u32 val){GC*g=D_08AE9C40.ctx;u32*p=g->cmd;*p++=(cmd<<24)|val;g->cmd=p;}
void gu_set_disp_buffer_fb(u32 a,u32 b,u32 c){
 GC*g;
 if(D_08AEA184)D_08AEA184();
 g=D_08AE9C40.ctx;
 {u32 x=D_08AE9C40.x[15],y=D_08AE9C40.x[16];g->mode=a;g->fb0=x;g->fb1=y;}
 emit(0xd2,a);
 {
  u32 hi=(((b>>24)&15)<<16)|0x9d000000;
  b&=0xffffff;
  emit(0,hi|c);
  emit(0x9c,b);
 }
}