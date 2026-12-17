typedef struct {s32 kind,sign,exp;u64 fraction;} Unpacked;
extern void __unpack_d(u64*,Unpacked*);
extern u64 soft_pack_f64(Unpacked*);
extern u32 soft_make_f32(s32,s32,s32,u32);
u64 soft_make_f64(s32 a,s32 b,s32 c,u64 fraction){Unpacked n;n.kind=a;n.sign=b;n.exp=c;n.fraction=fraction;return soft_pack_f64(&n);}
u64 __negdf2(u64 bits){Unpacked n;__unpack_d(&bits,&n);n.sign=n.sign==0;return soft_pack_f64(&n);}
u32 soft_truncate_f64_to_f32(u64 bits){Unpacked n;__unpack_d(&bits,&n);return soft_make_f32(n.kind,n.sign,n.exp,(u32)(n.fraction>>30)|((n.fraction&0x3fffffffULL)!=0));}
typedef struct {u32 a,b;u32*commands;} Gu;extern Gu*D_08AE9C88;
static inline void emit(u32 cmd,u32 val){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|val;D_08AE9C88->commands=p;}
static inline void pair(u32 a,u32 b){u32*p=D_08AE9C88->commands;D_08AE9C88->commands=p+2;*p++=a;*p=b;}
void gu_load_clut(u32 count,u32 addr){u32 hi=__builtin_allegrex_ext(addr,24,4)<<16;addr=__builtin_allegrex_ins(addr,0,24,8);emit(0xb1,hi);pair(addr|0xb0000000,count|0xc4000000);}