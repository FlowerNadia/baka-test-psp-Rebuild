typedef struct {void (*fn)(s32);s32 arg;} CB;
extern volatile CB D_08AE57D0; extern volatile s32 D_08AE57BC,D_08AE57C0;extern char D_0894C86C[];
extern void svm_report_errorf(char*,s32,s32,...);
void svm_unlock_type_1000(void){if(D_08AE57D0.fn){D_08AE57BC--;if(D_08AE57BC==0){if(D_08AE57C0!=1000)svm_report_errorf(D_0894C86C,D_08AE57C0,1000);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}
void svm_unlock_type_5(void){if(D_08AE57D0.fn){D_08AE57BC--;if(D_08AE57BC==0){if(D_08AE57C0!=5)svm_report_errorf(D_0894C86C,D_08AE57C0,5);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}
void svm_unlock_type_4(void){if(D_08AE57D0.fn){D_08AE57BC--;if(D_08AE57BC==0){if(D_08AE57C0!=4)svm_report_errorf(D_0894C86C,D_08AE57C0,4);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}
typedef struct {void (*fn)(s32,char*);s32 arg;} LogCB; extern LogCB D_08AE5A58;extern char D_08B21DB0[];extern void crw_strncpy_ignoring_capacity(char*,s32,const char*,s32);
void svm_report_error(const char*a){char *p=0;if(a){crw_strncpy_ignoring_capacity(D_08B21DB0,256,a,255);if(!D_08AE5A58.fn)return;p=D_08B21DB0;}D_08AE5A58.fn(D_08AE5A58.arg,p);}