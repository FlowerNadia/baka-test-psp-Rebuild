typedef struct {void*a;char pad[0x50];void*b;} Obj;
extern void *memset(void*,s32,u32);
extern void *cri_cs_create_lwmutex(void*,s32),*cri_job_list_init(void*);
extern void cri_job_queue_destroy(Obj*);
Obj *cri_job_queue_init(Obj*p){memset(p,0,0x5c);p->a=cri_cs_create_lwmutex((char*)p+4,0x48);if(!p->a){cri_job_queue_destroy(p);return 0;}p->b=cri_job_list_init((char*)p+0x4c);if(!p->b){cri_job_queue_destroy(p);return 0;}return p;}