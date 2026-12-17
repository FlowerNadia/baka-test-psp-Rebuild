typedef struct{u8 pad[0x90];void*handle;} O;
extern char D_08953BF8[],D_08954844[];
extern void cri_report_error_code(s32,const char*,s32),cri_read_job_set_chunk_size(void*,s32),cri_thread_set_priority(void*,s32);
s32 cri_loader_set_chunk_size(O*p,s64 n){if(!p){cri_report_error_code(0,D_08953BF8,-2);return -2;}cri_read_job_set_chunk_size(p->handle,(s32)n);return 0;}
typedef s32 (*Poll)(s32);typedef void (*CB)(s32);
typedef struct{Poll poll;s32 arg;CB tick;s32 tickarg;CB cb;s32 cbarg;s32 pad18;CB start;s32 startarg;CB finish;s32 finisharg;s32 pad2c;void*thread;s32 active,done,stop;} Task;
void cri_worker_wake(Task*p){CB f=p->cb;if(__builtin_expect(f!=0,0))f(p->cbarg);}
void cri_worker_main(Task*p){CB f,ft,ff;Poll poll;s32 r=0;f=p->start;p->active=1;if(f)goto start;
again: check:if((p->stop|r)!=0)goto stopcheck;ft=p->tick;if(ft)goto tick;
stopcheck:if(p->stop==0)goto pollcheck;ff=p->finish;goto finishcheck;
pollcheck:poll=p->poll;if(!poll)goto check;r=poll(p->arg);goto again;
finishcheck:if(ff)goto finish;done:p->done=1;return;
finish:ff(p->finisharg);goto done;
tick:ft(p->tickarg);goto stopcheck;
start:f(p->startarg);goto check;}
void cri_worker_set_priority(Task*p,s32 arg){if(p)cri_thread_set_priority(p->thread,arg);else cri_report_error_code(0,D_08954844,-2);}