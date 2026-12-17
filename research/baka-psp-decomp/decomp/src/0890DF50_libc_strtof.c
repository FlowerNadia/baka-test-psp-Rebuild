typedef struct {u32 x[2];u32 *commands;} GuCtx;extern GuCtx *D_08AE9C88;
static inline void emit(u32 cmd,u32 v){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|v;D_08AE9C88->commands=p;}
void gu_set_texture_image(u32 level,u32 width,u32 height,u32 stride,u32 address){emit(level+0xa8,(__builtin_allegrex_ext(address,24,4)<<16)|stride);emit(level+0xa0,__builtin_allegrex_ins(address,0,24,8));emit(level+0xb8,((31-__builtin_allegrex_clz(height))<<8)|(31-__builtin_allegrex_clz(width)));emit(0xcb,0);}
void libc_copy_bytes_forward(s8*d,const s8*s,u32 n){while(n--)*d++=*s++;}
extern f64 __floatsidf(s32),__adddf3(f64,f64);
f64 ultodp(u32 x){f64 r=__floatsidf((s32)x);if((s32)x<0)r=__adddf3(r,4294967296.0);return r;}
extern f64 libc_strtod(void);extern void soft_truncate_f64_to_f32(f64);
void libc_strtof(void){soft_truncate_f64_to_f32(libc_strtod());}