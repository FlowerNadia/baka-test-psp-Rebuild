typedef struct {void(*fn)(s32);s32 arg;} CB;
extern CB D_08AE57C8;
extern volatile CB D_08AE57D0;
extern volatile s32 D_08AE57BC,D_08AE57C0;
typedef struct {void(*fn)(s32,char*);s32 arg;} LogCB;
extern LogCB D_08AE5A58;extern char D_0894C86C[];
extern void svm_report_errorf(char*,...);
static inline void lock(s32 type){if(D_08AE57C8.fn){D_08AE57C8.fn(D_08AE57C8.arg);if(!D_08AE57BC)D_08AE57C0=type;D_08AE57BC++;}}
static inline void unlock(void){if(D_08AE57D0.fn){D_08AE57BC--;if(!D_08AE57BC){if(D_08AE57C0!=1)svm_report_errorf(D_0894C86C,D_08AE57C0,1);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}
void svm_set_error_callback(void(*fn)(s32,char*),s32 arg){lock(1);D_08AE5A58.fn=fn;D_08AE5A58.arg=arg;unlock();}