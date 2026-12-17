extern void adx_enter_noop(void),adx_leave_noop(void);
extern s32 lsc_enqueue_file_range(s32,char*,s32,s32,s32);
extern void adx_report_error(char*),adx_report_error_pair(char*,char*);
extern char D_08949C9C[],D_08949CCC[];
void adxt_enqueue_file_range(void*p,char*name,s32 a,s32 b){s32 h;adx_enter_noop();h=*(s32*)((char*)p+0x94);if(!p)adx_report_error(D_08949C9C);else if(lsc_enqueue_file_range(h,name,0,a,b)<0)adx_report_error_pair(D_08949CCC,name);adx_leave_noop();}