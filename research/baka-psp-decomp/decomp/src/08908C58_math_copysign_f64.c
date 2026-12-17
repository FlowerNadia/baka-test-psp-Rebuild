extern char D_7FFFFFFF;
typedef union {f32 f;u32 u;} FloatBits;
f32 math_copysign_f32(f32 a,f32 b){FloatBits x,y,z;x.f=a;y.f=b;z.u=(x.u&(u32)&D_7FFFFFFF)|(y.u&0x80000000);return z.f;}
typedef union {f64 d;u32 w[2];} DoubleBits;
f64 math_copysign_f64(f64 a,f64 b){DoubleBits x,y,z;x.d=a;y.d=b;{u32 h=x.w[1],sign=y.w[1];z.d=a;z.w[1]=(h&(u32)&D_7FFFFFFF)|(sign&0x80000000);}return z.d;}
u64 __muldi3(u32 al,s32 ah,u32 bl,s32 bh){u32 cross=ah*(s32)bl+(s32)al*bh;u64 low=(u64)al*bl;return low+((u64)cross<<32);}
typedef struct{s32 a,b;volatile u32*commands;}Gu;extern Gu *D_08AE9C88;
static inline u32*em(s32 c,u32 v){volatile u32*p=D_08AE9C88->commands;*p++=((u32)c<<24)|v;D_08AE9C88->commands=p;return (u32*)p;}
u32*gu_jump_list(u32 a){u32 hi=__builtin_allegrex_ext(a,24,4)<<16;em(0x10,hi);a=__builtin_allegrex_ins(a,0,24,8);return em(8,a);}