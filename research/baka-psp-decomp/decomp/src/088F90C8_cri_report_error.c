extern s32 D_08AE7900,D_08AE7904,D_08AE7908;extern char D_08954620[],D_0895462C[];void cri_report_error_code(s32,const char*,s32);void cri_error_dispatch(s32,s32,s32,s32,s32);
void cri_error_set_class_one_suppression(s32 a){D_08AE7900=a;}
s32 cri_error_get_count(s32 a){s32 r;if(a){if(a!=1){cri_report_error_code(0,D_08954620,-2);r=0;}else r=D_08AE7908;}else r=D_08AE7904;return r;}
void cri_error_clear_count(s32 a){if(a){if(a!=1)cri_report_error_code(0,D_0895462C,-2);else D_08AE7908=0;}else D_08AE7904=0;}
void cri_report_error(s32 a,s32 b){cri_error_dispatch(a,b,0,0,0);}
