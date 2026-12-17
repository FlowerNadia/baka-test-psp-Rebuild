extern char D_08953BB0[];
extern s32 cri_report_error_code(s32,char*,s32);
s32 cri_loader_set_checksum_check(s8*p,s32 a){switch(p==0){case 0:break;default:cri_report_error_code(0,D_08953BB0,-2);return -2;}p[0xb8]=a;return 0;}