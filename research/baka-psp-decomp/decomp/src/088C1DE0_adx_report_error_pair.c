extern void (*D_08AE5AB8)(s32,char*);extern s32 D_08AE5ABC;extern char D_08B23130[],D_0894DEA4[];
extern void svm_set_error_callback(s32,s32);extern void svm_report_errorf(char*);
extern void crw_strncpy_ignoring_capacity(char*,s32,char*,s32),crw_strncat_ignoring_capacity(char*,s32,char*,s32);
void adx_set_error_callback(void(*a)(s32,char*),s32 b){D_08AE5AB8=a;D_08AE5ABC=b;svm_set_error_callback((s32)a,b);}
void adx_report_error(char*a){if(a){crw_strncpy_ignoring_capacity(D_08B23130,256,a,255);if(D_08AE5AB8)D_08AE5AB8(D_08AE5ABC,D_08B23130);svm_report_errorf(D_08B23130);}else svm_report_errorf(D_0894DEA4);}
void adx_report_error_pair(char*a,char*b){if((a==0)|(b==0)){svm_report_errorf(D_0894DEA4);return;}crw_strncpy_ignoring_capacity(D_08B23130,256,a,255);crw_strncat_ignoring_capacity(D_08B23130,256,b,255);if(D_08AE5AB8)D_08AE5AB8(D_08AE5ABC,D_08B23130);svm_report_errorf(D_08B23130);}
s32 adx_compute_aligned_span(s32 a,s32 b,s32 c,u32 d){s32 e=c+b+d;if(a==0)return ((u32)(e+33)/d)*d-c;return ((u32)(e+57)/d)*d-c;}
