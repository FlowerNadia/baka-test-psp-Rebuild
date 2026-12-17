typedef struct{u32 a,b;u32 *p;}GuState;extern GuState *D_08AE9C88;
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->p;*p++=(cmd<<24)|a;D_08AE9C88->p=p;}
extern f32 D_08956818[];
void gu_set_texture_wrap(s32 a,s32 b){emit(0xc7,(b<<8)|a);}
void gu_set_texture_env_color(u32 a){a=__builtin_allegrex_ins(a,0,24,8);emit(0xca,a);}
void gu_emit_scaled_s8_command_c8(s32 a,f32 b){s32 n=(s32)(b*D_08956818[1]);s32 m=n < -128 ? -128:n;m=n>=128?127:m;u32 *p=D_08AE9C88->p;D_08AE9C88->p=p+1;*p=((m&255)<<16)|a|0xc8000000;}