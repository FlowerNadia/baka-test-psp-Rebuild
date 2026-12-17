typedef struct {s32(*fn)(s32);s32 arg;} CB;
extern CB D_08AE57C8;
extern volatile CB D_08AE57D0;
extern volatile s32 D_08AE57BC,D_08AE57C0;
typedef struct {void(*fn)(s32,char*);s32 arg;} LogCB;
extern LogCB D_08AE5A58;
extern char D_08B21DB0[],D_0894C86C[];
extern void *memset(void*,s32,s32); extern s32 crw_vsprintf_ignoring_capacity(char*,s32,char*,void*);
void svm_report_errorf(char*fmt,...){__builtin_va_list ap;__builtin_va_start(ap,fmt);memset(D_08B21DB0,0,256);crw_vsprintf_ignoring_capacity(D_08B21DB0,256,fmt,ap);if(D_08AE5A58.fn)D_08AE5A58.fn(D_08AE5A58.arg,D_08B21DB0);__builtin_va_end(ap);}
void svm_lock_type_1(void){if(D_08AE57C8.fn){D_08AE57C8.fn(D_08AE57C8.arg);if(!D_08AE57BC)D_08AE57C0=1;D_08AE57BC++;}}
void svm_lock_type_2(void){if(D_08AE57C8.fn){D_08AE57C8.fn(D_08AE57C8.arg);if(!D_08AE57BC)D_08AE57C0=2;D_08AE57BC++;}}
void svm_unlock_type_1(void){if(D_08AE57D0.fn){D_08AE57BC--;if(!D_08AE57BC){if(D_08AE57C0!=1)svm_report_errorf(D_0894C86C,D_08AE57C0,1);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}