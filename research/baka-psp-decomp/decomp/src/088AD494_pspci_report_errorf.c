extern char D_08B187B8[256], pspci_error_buffer[256], D_0894B874[], D_08B16200[];
extern void (*D_08ADB1C0)(s32,char*);
extern s32 D_08ADB1C4,D_08ADB1C8;
extern char *D_08ADB1CC;
extern void (*pspci_error_callback)(s32,char*,s32);
extern s32 pspci_error_context;
extern s32 crw_vsprintf_ignoring_capacity(char*,s32,const char*,__builtin_va_list);
extern s32 libc_vsprintf(char*,const char*,__builtin_va_list);
extern void lsc_enter_critical(void*),lsc_leave_critical(void*),lsc_set_error_callback(s32,s32),memset(void*,s32,s32);
void lsc_report_error(const char*fmt,...){__builtin_va_list ap;__builtin_va_start(ap,fmt);crw_vsprintf_ignoring_capacity(D_08B187B8,256,fmt,ap);if(D_08ADB1C0)D_08ADB1C0(D_08ADB1C4,D_08B187B8);__builtin_va_end(ap);}
void lsc_init(void){s32 lock[4];D_08ADB1CC=D_0894B874;lsc_enter_critical(lock);if(!D_08ADB1C8){memset(D_08B16200,0,0x25b8);lsc_set_error_callback(0,0);}D_08ADB1C8++;lsc_leave_critical(lock);}
typedef struct {char pad[16];s32 handle;char pad2[24];s8 flag;char pad3[4];s8 mode, ready;} ResetObj;
extern void pspm_stop_player(s32);
void psprna_stop(ResetObj*p){p->mode=0;pspm_stop_player(p->handle);p->ready=1;p->mode=0;p->flag=0;}
s32 pspci_report_errorf(s32 level,const char*fmt,...){__builtin_va_list ap;s32 r;__builtin_va_start(ap,fmt);r=libc_vsprintf(pspci_error_buffer,fmt,ap);if(pspci_error_callback)pspci_error_callback(pspci_error_context,pspci_error_buffer,level);__builtin_va_end(ap);return r;}
