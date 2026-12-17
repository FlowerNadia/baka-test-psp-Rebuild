extern char D_7FFFFFFF;
typedef union {f32 f;u32 u;} FloatBits;
f32 math_copysign_f32(f32 a,f32 b){FloatBits x,y,z;x.f=a;y.f=b;z.u=(x.u&(u32)&D_7FFFFFFF)|(y.u&0x80000000);return z.f;}
typedef union {f64 d;u32 w[2];} DoubleBits;
f64 math_copysign_f64(f64 a,f64 b){DoubleBits x,y,z;x.d=a;y.d=b;z.d=a;z.w[1]=(x.w[1]&(u32)&D_7FFFFFFF)|(y.w[1]&0x80000000);return z.d;}
u64 __muldi3(u64 a,u64 b){return a*b;}
typedef struct{s32 a,b;volatile u32*commands;}Gu;extern Gu *D_08AE9C88;
u32*gu_jump_list(u32 a){u32 hi=__builtin_allegrex_ext(a,24,4);volatile u32*p=D_08AE9C88->commands;volatile u32*q=p+1,*end=q+1;a=__builtin_allegrex_ins(a,0,24,8);*p=(hi<<16)|0x10000000;D_08AE9C88->commands=end;*q=a|0x08000000;return (u32*)end;}