typedef struct {void(*fn)(s32);s32 arg;} CB;
extern CB D_08AE57C8;extern volatile CB D_08AE57D0;
extern volatile s32 D_08AE57BC,D_08AE57C0;extern char D_0894C86C[];
void svm_report_errorf(char*,...);void svm_write_server_slot(s32,s32,s32,s32,s32);
static inline void lock(s32 type){if(D_08AE57C8.fn){D_08AE57C8.fn(D_08AE57C8.arg);if(!D_08AE57BC)D_08AE57C0=type;D_08AE57BC++;}}
static inline void unlock(void){if(D_08AE57D0.fn){D_08AE57BC--;if(!D_08AE57BC){if(D_08AE57C0!=1)svm_report_errorf(D_0894C86C,D_08AE57C0,1);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}
void svm_set_named_server_slot(s32 a,s32 b,s32 c,s32 d,s32 e){lock(1);svm_write_server_slot(a,b,c,d,e);unlock();}