typedef struct {s32 w[6];char *name;s32 tail[5];} Params;typedef struct {Params p;void *thread;} ThreadWork;
extern void memset(void*,s32,s32);extern void cri_worker_main(void);
extern void *cri_thread_create_start(void*,s32,s32,void(*)(void),void*,char*);
static inline void* setup(ThreadWork*w,Params*p){void*area=(u8*)w+0x40;w->p=*p;return cri_thread_create_start(area,0x48,p->tail[4],cri_worker_main,w,p->name);}
ThreadWork *cri_worker_create(void*buf,s32 n,Params*params){Params p=*params;u32 a;ThreadWork*w;void*t;a=(u32)buf+7;a=__builtin_allegrex_ins(a,0,0,3);w=(ThreadWork*)a;memset(buf,0,n);params=&p;{void*area=(u8*)w+0x40;w->p=*params;t=cri_thread_create_start(area,0x48,params->tail[4],cri_worker_main,w,params->name);}w->thread=t;return t?w:0;}