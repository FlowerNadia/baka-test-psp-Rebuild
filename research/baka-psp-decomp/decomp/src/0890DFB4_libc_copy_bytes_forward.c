typedef struct {u32 x[2];u32 *commands;} GuCtx;extern GuCtx *D_08AE9C88;
void gu_set_texture_image(u32 a,u32 w,u32 h,u32 stride,u32 addr){u32*p=D_08AE9C88->commands;u32 first=((a+0xa8)<<24)|(__builtin_allegrex_ext(addr,24,4)<<16)|stride;u32 height=31-__builtin_allegrex_clz(h);u32 width=31-__builtin_allegrex_clz(w);*p++=first;addr=__builtin_allegrex_ins(addr,0,24,8);D_08AE9C88->commands=p+3;p[0]=((a+0xa0)<<24)|addr;p[1]=((a+0xb8)<<24)|(height<<8)|width;p[2]=0xcb000000;}
void libc_copy_bytes_forward(s8*a,const s8*b,s32 n){s8*p=a;while(n--){*p++=*b++;}}
extern f64 __floatsidf(s32),__adddf3(f64,f64);
f64 ultodp(u32 x){union{u64 bits;f64 d;}k;f64 r=__floatsidf((s32)x);k.bits=0x41f0000000000000ULL;if((s32)x<0)return __adddf3(r,k.d);return r;}