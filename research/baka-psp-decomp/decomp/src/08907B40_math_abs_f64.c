extern s32 D_08AE9C10[];
s32 gu_swap_callback_alt(s32 a,s32 b){s32 r=0;if(a!=1){if(a==4){r=D_08AE9C10[1];D_08AE9C10[1]=b;}}else{r=D_08AE9C10[0];D_08AE9C10[0]=b;}return r;}
typedef union{f32 f;u32 u;} FloatBits;
typedef union{f64 d;struct{u32 lo,hi;}w;} DoubleBits;
u32 math_isnan_f32(f32 a){FloatBits v;v.f=a;return (0x7F800000U-(v.u&0x7FFFFFFF))>>31;}
u32 math_isnan_f64(f64 a){DoubleBits v;u32 l;v.d=a;l=v.w.lo;return(0x7FF00000U-((v.w.hi&0x7FFFFFFF)|((l|-l)>>31)))>>31;}
f64 math_abs_f64(f64 a){DoubleBits in,out;in.d=a;out.d=a;out.w.hi=in.w.hi&0x7FFFFFFF;return out.d;}