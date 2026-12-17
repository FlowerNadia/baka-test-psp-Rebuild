extern void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(char*);
extern char D_0894A3F8[];
s32 adxt_IsCompleted(s8*p){s32 r=-1;adx_enter_noop();if(p){switch(p[1]){case 1:case 2:case 3:case 4:r=0;break;default:r=1;}}else adx_report_error(D_0894A3F8);adx_leave_noop();return r;}