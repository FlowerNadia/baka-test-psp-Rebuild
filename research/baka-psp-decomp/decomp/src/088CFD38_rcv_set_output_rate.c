extern void rcv_report_error(char*);extern s32 rcv_get_state(void*);
extern char D_0894F2B0[],D_0894F2E8[],D_0894F334[],D_0894F360[],D_0894F398[],D_0894F3E4[];
void rcv_set_output_rate(s32*p,s32 v){if(!p)rcv_report_error(D_0894F334);else if(v<=0)rcv_report_error(D_0894F2B0);else if(rcv_get_state(p)==1)rcv_report_error(D_0894F2E8);else p[14]=v;}
void rcv_set_max_output_samples(s32*p,s32 v){if(!p)rcv_report_error(D_0894F3E4);else if(v<=0)rcv_report_error(D_0894F360);else if(rcv_get_state(p)==1)rcv_report_error(D_0894F398);else p[9]=v;}
extern void aixp_enter_noop(void),aixp_lock(void),aixp_unlock(void),aixp_leave_noop(void);
extern s32 aixp_create_impl(void*,s32,s32,s32,s32);
s32 aixp_create_mode1_with_handles(s32 a,s32 b,s32 c,s32 d,s32 e){s32 p[3];s32 r;aixp_enter_noop();p[0]=a;p[1]=2;p[2]=1;aixp_lock();r=aixp_create_impl(p,b,c,d,e);aixp_unlock();aixp_leave_noop();return r;}
s32 aixp_create_mode1(s32 a,s32 b,s32 c){s32 p[3];s32 r;aixp_enter_noop();p[0]=a;p[1]=2;p[2]=1;aixp_lock();r=aixp_create_impl(p,b,c,0,0);aixp_unlock();aixp_leave_noop();return r;}
