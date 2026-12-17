/* identical to cri_loader_get_primary_pool_stats (matched), with its names changed by decompdecomp */
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern s32 cri_loader_secondary_pool;
void handle_manager_get_stats(s32,s32,s32,s32);
void cri_thread_delay_ms(s32);
s32 cri_atomic_exchange_s32(void*,s32,s32);
void cri_report_error_code(s32,void*,s32);
extern char D_08953760[], D_0895376C[];
s32 cri_loader_get_secondary_pool_stats(s32 a,s32 b,s32 c){handle_manager_get_stats(cri_loader_secondary_pool,a,b,c);return 0;}
void cri_loader_wait_for_worker(void *a){if(F(a,s32,0xB0)!=0){do {cri_thread_delay_ms(10);}while(F(a,s32,0xB0)!=0);}}
s32 cri_loader_set_completion_callback(void*a,s32 b,s32 c){void*p=(char*)a+0xAC;s32 r;if(a){if(cri_atomic_exchange_s32(p,1,-2)!=1){F(a,s32,0xC0)=c;F(a,s32,0xBC)=b;cri_atomic_exchange_s32(p,0,-4);r=0;}else{cri_report_error_code(0,D_0895376C,-4);r=-4;}}else{cri_report_error_code(0,D_08953760,-2);r=-2;}return r;}
void cri_loader_invoke_completion_callback(void*a){typedef s32(*CB)(s32,void*);CB cb=F(a,CB,0xC4);if(cb){F(a,s8,0xBA)=1;cb(F(a,s32,0xC8),a);F(a,s8,0xBA)=0;}}
