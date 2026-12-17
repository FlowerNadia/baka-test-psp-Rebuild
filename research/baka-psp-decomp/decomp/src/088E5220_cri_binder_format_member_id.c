extern char D_08951E2C[],D_08951E78[];
extern void cri_report_error(int,char*);
extern char* criFormatIdDecimal(int,int,char*);
int cri_binder_format_member_id(int a,u16 b,int c){if(!a){cri_report_error(0,D_08951E2C);return 0;}if(!criFormatIdDecimal(b,10000,(char*)c)){cri_report_error(0,D_08951E78);return 0;}return c;}