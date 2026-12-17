typedef struct FObj {void *owner;u8 pad[0x8c];void *handle;u8 gap[0x20];s8 flagB4;u8 p2[2];s8 flagB7;} FObj;
extern void cri_loader_cancel_and_wait(void);
extern void cri_loader_wait_for_completion(FObj*);
extern s32 cri_loader_read_range(FObj*,s64,s32,s32,s32,s64);
extern void cri_read_job_cancel_and_drain(void*);
extern s32 cri_read_job_get_io_handle(void*);
extern void cri_report_error_code(s32,char*,s32);
extern void handle_manager_free(void*,FObj*);
extern char D_08953754[];
s32 cri_loader_destroy(FObj*p){switch(p!=0){default:cri_loader_cancel_and_wait();if(p->handle){if(p->flagB4==0 && p->flagB7!=0){if(__builtin_expect(cri_read_job_get_io_handle(p->handle)!=0,1))cri_loader_read_range(p,0LL,0,0,0,0LL);cri_loader_wait_for_completion(p);}cri_read_job_cancel_and_drain(p->handle);p->handle=0;}if(__builtin_expect(p->owner!=0,1))handle_manager_free(p->owner,p);return 0;case 0:cri_report_error_code(0,D_08953754,-2);return -2;}}