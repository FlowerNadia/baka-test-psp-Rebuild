extern void memset(void*,s32,s32);
extern s32 adxt_peak_pool_refcount;extern char adxt_peak_pool[];
void adxt_peak_pool_init(void){if(!adxt_peak_pool_refcount)memset(adxt_peak_pool,0,0x300);adxt_peak_pool_refcount++;}
typedef struct {void (*fn)(s32);s32 arg;} CB;
extern volatile CB D_08AE57D0;extern CB D_08AE57C8;
extern volatile s32 D_08AE57BC,D_08AE57C0;extern char D_0894C86C[];
extern void svm_report_errorf(char*,s32,s32,...);
void svm_unlock_type_3(void){if(D_08AE57D0.fn){D_08AE57BC--;if(D_08AE57BC==0){if(D_08AE57C0!=3)svm_report_errorf(D_0894C86C,D_08AE57C0,3);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}
void svm_unlock_type_2(void){if(D_08AE57D0.fn){D_08AE57BC--;if(D_08AE57BC==0){if(D_08AE57C0!=2)svm_report_errorf(D_0894C86C,D_08AE57C0,2);D_08AE57C0=0;}D_08AE57D0.fn(D_08AE57D0.arg);}}
void svm_lock_type_1000(void){if(D_08AE57C8.fn){D_08AE57C8.fn(D_08AE57C8.arg);if(!D_08AE57BC)D_08AE57C0=1000;D_08AE57BC++;}}
