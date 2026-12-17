typedef struct{u32 a,b;u32 *p;}GuState;extern GuState *D_08AE9C88;
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->p;*p++=(cmd<<24)|a;D_08AE9C88->p=p;}
extern s32 D_08AEA590,D_08AEA594; extern f32 D_08956818[];
void gmo_set_aux_callbacks(s32 a,s32 b){D_08AEA590=a;D_08AEA594=b;}
void gu_set_texture_wrap(s32 a,s32 b){emit(0xc7,(b<<8)|a);}
void gu_set_texture_env_color(u32 a){union{u32 w;struct{u32 low:24,top:8;} b;}x;x.w=a;x.b.top=0;emit(0xca,x.w);}
void gu_emit_scaled_s8_command_c8(s32 a,f32 b){s32 n=(s32)(b*D_08956818[1]);n=n < -128 ? -128:n;n=n>=128?127:n;emit(0xc8,((n&255)<<16)|a);}
