extern char D_08951824[],D_08951830[];
void cri_report_error_code(s32,char*,...);void cri_report_error(s32,char*,...);
typedef struct{s8 active;char pad[35];s32 state;} HandleE;
s32 crifs_enable_read_service(HandleE*p){if(!p){cri_report_error_code(0,D_08951824,-2);return -1;}if(!p->active){cri_report_error(0,D_08951830);return -1;}p->state=1;return 0;}