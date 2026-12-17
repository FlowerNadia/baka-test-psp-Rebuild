extern s32 cri_io_device_resolver;
extern void cri_job_list_push_front(void*);
typedef struct {char pad[0x54];void *queue,*pending;} QueueOwner;
s32 cri_io_get_device_resolver(void){return cri_io_device_resolver;}
void cri_job_queue_requeue_unlocked(QueueOwner *p,void *job,s32 retain){if(retain && p->pending==0)p->pending=job;else cri_job_list_push_front(p->queue);}
extern s32 cri_allocator_init(s32);
extern void cri_allocator_set_alloc(s32,s32,s32),cri_allocator_set_free(s32,s32,s32);
void cpk_configure_allocator(s32 *p,s32 a,s32 b,s32 c,s32 d){s32 t;if((b==0)|(c==0)){cri_allocator_init(a);*p=0;}else{t=cri_allocator_init(a);*p=t;cri_allocator_set_alloc(t,b,d);cri_allocator_set_free(*p,c,d);}}
extern s32 cpk_has_ready_itoc(void);
extern s32 cpk_gtoc_find_index_by_id(s32,s32,s32,s32);
s32 cpk_mount_find_group_id_index(s32 a,s32 b,s32 c,u16 d){s32 r=-1;if(__builtin_expect(cpk_has_ready_itoc()==1,1))r=cpk_gtoc_find_index_by_id(a+0xc4,b,c,d);return r;}