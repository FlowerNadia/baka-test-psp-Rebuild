extern s32 adx_log_mode;
void libc_vsprintf(char*,const char*,void*);void libc_printf(char*);
void adx_output_log_unless_mode_two(const char*fmt,s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g){s32 enabled=adx_log_mode;char buf[128];s32 args[7];args[0]=a;args[1]=b;args[2]=c;args[3]=d;args[4]=e;args[5]=f;args[6]=g;if(enabled!=2){libc_vsprintf(buf,fmt,args);libc_printf(buf);}}
extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void);
extern s32 adxstmf_alloc_primary(s32,s32,s32,void*),adxstmf_alloc_tail(s32,s32,s32,void*);
s32 adxstmf_create(void *a,s32 b){s32 r;adxstmf_enter_noop();if(b<256) r=adxstmf_alloc_primary(0,0,0,a);else r=adxstmf_alloc_tail(0,0,0,a);adxstmf_leave_noop();return r;}
typedef struct{char pad[0x49];s8 a49,a4a,pad4b[2],a4d;} FlagObj;
s32 adxstmf_is_open_ready(FlagObj *a){s32 r=1;if(!a->a4a){r=0;if(!a->a49)r=a->a4d!=0;}return r;}
s32 adxstmf_is_open_or_pending(FlagObj *a){s32 r=0;if(a->a49 || a->a4d)r=1;return r;}