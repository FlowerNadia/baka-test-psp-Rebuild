typedef struct GU{u32 x[2];u32*commands;}GU;extern GU*D_08AE9C88;
static inline void emit(u32 cmd,u32 v){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|v;D_08AE9C88->commands=p;}
void sceGuPixelMask(u32 a){u32 b=__builtin_allegrex_ins(a,0,24,8);emit(0xE8,b);emit(0xE9,a>>24);}
s32 libc_io_stub_dispatch(s32 a,...){s32 r=0;if(a)r=-1;return r;}
extern s32 psp_libc_low_level_exit(void);
s32 libc_exit_trampoline(void){return psp_libc_low_level_exit();}
extern s32 psp_write_mapped_fd(s32,s32,s32);
s32 libc_write_fd(s32 a,s32 b,s32 c){if(a==2||a==1)return psp_write_mapped_fd(a,b,c);return libc_io_stub_dispatch(5,a,b,c);}
