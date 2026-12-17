typedef struct {char p0[0x5c];void *a;s32 x,status;char p68[0x20];void*b;char p8c[0x48];void*c;} Obj7;
extern void *memset(void*,s32,u32);extern void cri_worker_stop(void*),cri_cond_destroy(void*),cri_job_queue_destroy(void*);
extern void cri_job_queue_append(void*,char*),cri_job_queue_remove(void*,char*),cri_job_worker_signal(void*),cri_job_device_run_one(Obj7*);
void cri_job_device_destroy(Obj7*p){if(p->c){cri_worker_stop(p->c);p->c=0;}if(p->b){cri_cond_destroy(p->b);p->b=0;}if(p->a){cri_job_queue_destroy(p->a);p->a=0;}memset(p,0,0xd8);}
void cri_job_device_enqueue(Obj7*p,char*a){cri_job_queue_append(p->a,a+8);if(p->status==1)cri_job_worker_signal(p->b);}
void cri_job_device_remove(Obj7*p,char*a){cri_job_queue_remove(p->a,a+8);}
void cri_job_device_service(Obj7*p){if(p->status==1)cri_job_worker_signal(p->b);else if(p->status==0)cri_job_device_run_one(p);}
