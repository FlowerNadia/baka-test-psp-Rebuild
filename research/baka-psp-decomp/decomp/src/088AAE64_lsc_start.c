typedef struct{s8 x0,state,flag,pad;char p4[24];s32 x1c,x20,x24,stream,x2c,x30,x34;} LSC;
extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void),lsc_report_error(char*),adxstmf_stop_sync(s32);
extern char D_0894B4D4[];
static inline void stop7(LSC*p){lsc_entry_hook_noop();if(p->stream){adxstmf_stop_sync(p->stream);p->flag=0;}if(p->state){p->state=0;p->x2c=0;lsc_entry_hook_noop();if(!p->state){p->x1c=0;p->x20=0;p->x24=0;}lsc_exit_hook_noop();p->x34=0;}lsc_exit_hook_noop();}
void lsc_start(LSC*p){lsc_entry_hook_noop();if(!p)lsc_report_error(D_0894B4D4);else {if(p->state)stop7(p);if(p->x24>0)p->state=2;else p->state=1;}lsc_exit_hook_noop();}
