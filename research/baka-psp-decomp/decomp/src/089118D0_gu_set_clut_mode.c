typedef struct {u32 a,b;u32 *commands;u8 pad[0xe4];u32 f0,f4;} Gu;
extern Gu *D_08AE9C88;
typedef union {u32 word;struct{u32 low:24,high:4,top:4;}p;struct{u32 low:24,top:8;}c;} Addr;
static inline u32 hi(u32 x){Addr a;a.word=x;return a.p.high<<16;}
static inline u32 lo(u32 x){Addr a;a.word=x;a.c.top=0;return a.word;}
static inline void emit(u32 cmd,u32 val){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|val;D_08AE9C88->commands=p;}
void gu_set_clut_mode(s32 a,s32 b,s32 c,s32 d){emit(0xc5,(d<<16)|(c<<8)|(b<<2)|a);}
void gu_copy_and_load_clut(s32 n,const u32*src){Gu*g=D_08AE9C88;u32*p=g->commands;u32 base=(((u32)p+7)|15)+1;u32 end=base+(n<<5);s32 i;p[1]=lo(end)|0x08000000;p[0]=hi(end)|0x10000000;g->commands=(u32*)end;for(i=0;i<n*8;i++)((u32*)base)[i]=src[i];p=g->commands;*p++=hi(base)|0xb1000000;g->commands=p;*p++=lo(base)|0xb0000000;*p++=n|0xc4000000;g->commands=p;}
void gu_set_texture_projection_mode(s32 a){a&=3;D_08AE9C88->f0=a;emit(0xc0,(a<<8)|D_08AE9C88->f4);}
void gu_set_texture_map_mode(s32 a,s32 b,s32 c){a&=3;D_08AE9C88->f4=a;emit(0xc0,(D_08AE9C88->f0<<8)|a);emit(0xc1,(c<<8)|b);}