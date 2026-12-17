typedef struct {s32 enabled,a,b,c,d,e; s32 f; long g; s32 h;} __attribute__((may_alias)) ObjConfig;
typedef struct {s32 x[4];} Block;
typedef struct Obj {u8 pad[0x5c];void*base;s32 reserved;ObjConfig cfg;void*mem;u8 storage[0x48];void*handle;} Obj;
typedef struct {void(*cb0)(void);void*user;void(*cb1)(void);void*mem0;void(*cb2)(void);void*mem1;s32 a,b,c,d,e,h;} CallConfig;
extern void *memset(void*,s32,s32);extern s32 cri_job_device_destroy(Obj*);
extern void *cri_job_queue_init(Obj*),*cri_cond_create(void*,s32),*cri_worker_create(s32,s32,CallConfig*);
extern void cri_job_worker_poll(void),cri_job_worker_wait(void),cri_job_worker_signal(void);
Obj *cri_job_device_create(Obj*p,ObjConfig*q){CallConfig c;memset(p,0,0xd8);p->base=cri_job_queue_init(p);if(p->base==NULL){cri_job_device_destroy(p);return NULL;}*(ObjConfig* __attribute__((may_alias)))&p->cfg=*q;if(!p->cfg.enabled)return p;p->mem=cri_cond_create(p->storage,0x48);if(!p->mem)goto fail;c.cb0=cri_job_worker_poll;c.user=p;c.cb2=cri_job_worker_signal;c.cb1=cri_job_worker_wait;c.mem1=p->mem;c.mem0=p->mem;c.a=p->cfg.a;c.b=p->cfg.b;c.c=p->cfg.c;c.d=p->cfg.d;c.e=p->cfg.e;c.h=p->cfg.h;p->handle=cri_worker_create(p->cfg.f,p->cfg.g,&c);if(p->handle)return p;fail:cri_job_device_destroy(p);return NULL;}
