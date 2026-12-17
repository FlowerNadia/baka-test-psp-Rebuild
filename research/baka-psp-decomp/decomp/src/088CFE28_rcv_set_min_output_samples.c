extern void rcv_report_error(char*);extern s32 rcv_get_state(void*);
extern char D_0894F57C[],D_0894F5A0[],D_0894F5C8[],D_0894F614[],D_0894F63C[],D_0894F664[],D_0894F6B0[],D_0894F414[],D_0894F44C[],D_0894F498[];
void rcv_stop(s32*p){if(p){p[16]=0;p[1]=0;p[15]=0;}else rcv_report_error(D_0894F57C);}
void rcv_set_input_sj(s32*p,s32 v){if(!p)rcv_report_error(D_0894F614);else if(!v)rcv_report_error(D_0894F5A0);else if(rcv_get_state(p)==1)rcv_report_error(D_0894F5C8);else p[2]=v;}
void rcv_set_output_sj(s32*p,s32 v){if(!p)rcv_report_error(D_0894F6B0);else if(!v)rcv_report_error(D_0894F63C);else if(rcv_get_state(p)==1)rcv_report_error(D_0894F664);else p[3]=v;}
void rcv_set_min_output_samples(s32*p,s32 v){if(!p)rcv_report_error(D_0894F498);else if(v<0)rcv_report_error(D_0894F414);else if(rcv_get_state(p)==1)rcv_report_error(D_0894F44C);else p[10]=v;}
