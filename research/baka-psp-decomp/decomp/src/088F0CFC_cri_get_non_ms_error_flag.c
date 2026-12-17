extern s32 cri_non_ms_error_flag;
extern char D_08953BA4[],D_08953BB0[],D_08953BBC[];
extern void cri_report_error_code(s32,char*,s32);
s32 cri_get_non_ms_error_flag(void){return cri_non_ms_error_flag;}
s32 cri_loader_set_auto_close(s8*p,s8 a){s32 r;if(p){p[0xB7]=a;r=0;}else{cri_report_error_code(0,D_08953BA4,-2);r=-2;}return r;}
s32 cri_loader_set_checksum_check(s8*p,s8 a){s32 r;if(p){p[0xB8]=a;r=0;}else{cri_report_error_code(0,D_08953BB0,-2);r=-2;}return r;}
s32 cri_loader_set_existence_check(s8*p,s8 a){s32 r;if(p){p[0xB6]=a;r=0;}else{cri_report_error_code(0,D_08953BBC,-2);r=-2;}return r;}