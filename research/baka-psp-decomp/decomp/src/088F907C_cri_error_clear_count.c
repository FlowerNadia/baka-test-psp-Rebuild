extern s32 D_08AE7904,D_08AE7908;extern char D_08954620[],D_0895462C[];void cri_report_error_code(s32,const char*,s32);
s32 cri_error_get_count(s32 a){switch(a){case 0:return D_08AE7904;case 1:return D_08AE7908;default:cri_report_error_code(0,D_08954620,-2);return 0;}}
void cri_error_clear_count(s32 a){switch(a){case 0:D_08AE7904=0;break;case 1:D_08AE7908=0;break;default:cri_report_error_code(0,D_0895462C,-2);break;}}
