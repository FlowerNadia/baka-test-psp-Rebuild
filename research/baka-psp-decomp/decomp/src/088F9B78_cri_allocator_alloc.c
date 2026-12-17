extern s32 cri_read_devices[2];extern char D_08953E18[],D_089547BC[],D_089547EC[],D_08954814[];
extern void cri_report_error_code(s32,char*,s32),cri_report_error(s32,char*);
s32 cri_read_device_get(s32 i){s32 *p=cri_read_devices+(u32)i;if((u32)i<2)return *p;cri_report_error_code(0,D_08953E18,-2);return 0;}
typedef struct{void*(*alloc)(void*,s32);void*actx;void(*free)(void*,void*);void*fctx;s32 count;} Alloc;
void*cri_allocator_alloc(Alloc*p,s32 size){void*(*cb)(void*,s32);if(size<0){cri_report_error(0,D_089547EC);return 0;}cb=p->alloc;p->count++;if(!cb){cri_report_error(0,D_089547BC);return 0;}return cb(p->actx,size);}
void cri_allocator_free(Alloc*p,void*block){if(!p->free)cri_report_error(0,D_08954814);else{p->free(p->fctx,block);p->count--;}}
typedef struct{u8 pad[16];void(*cb)(void*);void*ctx;u8 pad2[24];s32 thread;s32 pad34,done,requested;} Worker;
extern void cri_thread_delay_ms(s32),cri_thread_join_delete(s32),memset(void*,s32,u32);
void cri_worker_stop(Worker*p){for(;;){p->requested=1;if(p->done)break;if(p->cb)p->cb(p->ctx);cri_thread_delay_ms(10);}if(p->thread){cri_thread_join_delete(p->thread);p->thread=0;}memset(p,0,64);}
