typedef struct {char p0[0x5c];void *a;s32 x,status;char p68[0x20];void*b;} Obj7;
extern void cri_job_worker_signal(void*),cri_job_device_run_one(Obj7*);
void cri_job_device_service(Obj7*p){if(p->status==1)cri_job_worker_signal(p->b);else if(p->status==0)cri_job_device_run_one(p);}