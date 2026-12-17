typedef struct CB {s32 pad;void(*cb)(s32);s32 ctx; s32 padc[3];s32 started,done;} CB;
extern u32 cri_thread_read_fcsr(void);
extern void cri_thread_exchange_fcsr(u32);
s32 cri_thread_entry(s32 unused,CB **p){CB *s=*p;u32 x=cri_thread_read_fcsr();x=__builtin_allegrex_ins(x,0,7,5);cri_thread_exchange_fcsr(x);s->started=1;if(s->cb)s->cb(s->ctx);s->done=1;return 0;}