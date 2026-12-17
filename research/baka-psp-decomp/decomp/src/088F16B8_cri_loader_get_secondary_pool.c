/* identical to cri_loader_get_primary_pool (matched), with its names changed by decompdecomp */
extern s32 cri_loader_secondary_pool,cri_loader_retry_open_errors;
s32 cri_loader_get_secondary_pool(s32*p){*p=cri_loader_secondary_pool;return 0;}
s32 cri_loader_set_open_error_retry(s32 x){switch(x){case 0:cri_loader_retry_open_errors=0;break;case -1:cri_loader_retry_open_errors=1;break;}return 0;}
extern void cri_loader_wait_for_worker(void*),cri_loader_cancel(void*),cri_loader_service(void),cri_thread_delay_ms(s32);
void cri_loader_cancel_and_wait(void*p){if(*(s32*)((u8*)p+0x9c)==1){do{cri_loader_cancel(p);cri_loader_service();cri_thread_delay_ms(10);}while(*(s32*)((u8*)p+0x9c)==1);}cri_loader_wait_for_worker(p);}
void cri_loader_wait_for_completion(void*p){if(*(s32*)((u8*)p+0x9c)==1){do{cri_loader_service();cri_thread_delay_ms(10);}while(*(s32*)((u8*)p+0x9c)==1);}cri_loader_wait_for_worker(p);}