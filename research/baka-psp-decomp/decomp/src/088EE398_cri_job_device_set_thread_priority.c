typedef struct {s32 (*fn)(void*); void *arg; char data[1];} Job;
typedef struct {char pad[8];Job *job;} Entry;
typedef struct {void *a;char pad4[0x50];void *b;char pad58[4];void *queue;s32 x,status;char pad68[0x6c];void *c;} Obj;
extern Entry *cri_job_queue_pop(void*);
extern void cri_job_queue_requeue(void*,void*,s32);
extern void *memset(void*,s32,u32);
extern void *cri_cs_create_lwmutex(void*,s32),*cri_job_list_init(void*);
extern void cri_worker_set_priority(void*),cri_job_list_clear(void*),cri_cs_destroy_lwmutex(void*);
void cri_job_queue_destroy(Obj*);
s32 cri_job_device_run_one(Obj *p){Entry *e=cri_job_queue_pop(p->queue);if(e){Job *j=e->job;s32 r=j->fn(j->arg);switch(r){case 0:cri_job_queue_requeue(p->queue,j->data,0);break;case 1:cri_job_queue_requeue(p->queue,j->data,1);break;}return 1;}return 0;}
void cri_job_device_set_thread_priority(Obj*p){if(p->status==1)cri_worker_set_priority(p->c);}
Obj *cri_job_queue_init(Obj*p){memset(p,0,0x5c);p->a=cri_cs_create_lwmutex((char*)p+4,0x48);if(p->a){p->b=cri_job_list_init((char*)p+0x4c);if(p->b)return p;}cri_job_queue_destroy(p);return 0;}
void cri_job_queue_destroy(Obj*p){if(p->b){cri_job_list_clear(p->b);p->b=0;}if(p->a){cri_cs_destroy_lwmutex(p->a);p->a=0;}memset(p,0,0x5c);}
