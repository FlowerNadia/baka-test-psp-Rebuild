extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_report_error(char*);
extern char D_0894E9C4[],D_0894E9EC[];
s32 aixp_get_track_handle(s32*p,s32 n){s32 r;aixp_enter_noop();if(!p){r=0;aixp_report_error(D_0894E9C4);}else if(n>=32){r=0;aixp_report_error(D_0894E9EC);}else r=p[n+4];aixp_leave_noop();return r;}