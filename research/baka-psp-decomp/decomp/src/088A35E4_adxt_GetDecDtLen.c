/* identical to adxt_GetDecNumSmpl (matched), with its names changed by decompdecomp */
extern void adx_report_error(char*);
extern void adx_enter_noop(void),adx_leave_noop(void);
extern s32 adxsjd_get_consumed_bytes(s32);
extern char D_0894A4D8[],D_0894A50C[],D_0894A5E8[];
s32 adx_forward_cvfs_error(s32 a,s32 b){adx_report_error((char*)b);}
void adxt_SetWaitPlayStart(s8*p,s32 v){adx_enter_noop();if(p)p[0x70]=v;else adx_report_error(D_0894A4D8);adx_leave_noop();}
s32 adxt_IsReadyPlayStart(s8*p){s32 r=-1;adx_enter_noop();if(p)r=p[0x71];else adx_report_error(D_0894A50C);adx_leave_noop();return r;}
s32 adxt_GetDecDtLen(s32*p){s32 r=-1;adx_enter_noop();if(p)r=adxsjd_get_consumed_bytes(p[1]);else adx_report_error(D_0894A5E8);adx_leave_noop();return r;}