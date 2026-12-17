typedef struct {u32 a,b; u32 *cur;} List;
typedef struct {u8 p[0x24]; s32 format,width; u32 address; s32 p30; u32 depth; s32 depthwidth,height,mode,p44; List *list; u8 contexts[5][0xFC];} State;
extern State D_08AE9C40;
extern void (*D_08AEA184)(void);
static inline void emit(u32 cmd,u32 value){u32 *p=D_08AE9C40.list->cur; *p++=(cmd<<24)|value; D_08AE9C40.list->cur=p;}
void gu_set_draw_buffer(s32 format,u32 addr,s32 width) {
 u32 *p; s32 i; State *s; u32 address; u32 lo;
 if(D_08AEA184) D_08AEA184();
 emit(0xD2,format);
 {
  u32 hi = (__builtin_allegrex_ext(addr,24,4)<<16) | 0x9D000000;
  address = addr;
  lo=addr & 0x00ffffff;
  p=D_08AE9C40.list->cur;
  p[0]=hi|width;
  p[1]=lo|0x9C000000;
  D_08AE9C40.list->cur=p+2;
 }
 for(i=0;i<5;i++) {
  u8 *c = D_08AE9C40.contexts[i];
  s32 h=D_08AE9C40.height,m=D_08AE9C40.mode;
  *(s32*)(c+0xA0)=h; *(s32*)(c+0xA4)=m; *(s32*)(c+0x9C)=format;
 }
 s=&D_08AE9C40;
 s->format=format; s->address=address; s->width=width;
 i=s->depth; if(!i) {if(s->mode) s->depth=address+s->mode*width*4;}
 s=&D_08AE9C40;
 if(!s->depthwidth) s->depthwidth=width;
}
