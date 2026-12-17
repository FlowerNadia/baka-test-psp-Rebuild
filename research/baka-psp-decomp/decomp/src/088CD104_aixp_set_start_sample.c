typedef struct{u8 pad[0x1c4];s32 reset;u8 pad2[0xbc];s32 sample;f32 time;}Audio;
extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_report_error(char*);
extern char D_0894EE54[],D_0894EE7C[],D_0894EEA4[],D_0894EDFC[],D_0894EE24[],D_0894EED4[];
extern f32 D_08956FD8;
f32 aixp_get_start_time(Audio*p){volatile f32 r;volatile f32 v;aixp_enter_noop();if(p)v=p->time;else{aixp_report_error(D_0894EE54);v=D_08956FD8;}r=v;aixp_leave_noop();return r;}
void aixp_set_start_sample(volatile Audio*p,s32 a){aixp_enter_noop();if(!p)aixp_report_error(D_0894EE7C);else if(a<0)aixp_report_error(D_0894EEA4);else{p->sample=a;*(volatile u32*)&p->time=0;p->reset=0;}aixp_leave_noop();}
void aixp_set_start_time(volatile Audio*p,volatile f32 a){volatile f32 v;aixp_enter_noop();v=a;if(!p)aixp_report_error(D_0894EDFC);else {f32 t=v;if(t<0.0f)aixp_report_error(D_0894EE24);else{p->time=t;p->reset=0;p->sample=0;}}aixp_leave_noop();}
s32 aixp_get_start_sample(Audio*p){s32 r=-1;aixp_enter_noop();if(p)r=p->sample;else aixp_report_error(D_0894EED4);aixp_leave_noop();return r;}