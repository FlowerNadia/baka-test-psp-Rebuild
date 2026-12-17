extern s32 cri_stdio_pool;
extern void handle_manager_get_stats(s32,s32,s32,s32);
s32 cri_stdio_get_pool_stats(s32 a,s32 b,s32 c){handle_manager_get_stats(cri_stdio_pool,a,b,c);return 0;}
extern u8 D_08AE7B1C[];
extern s32 cri_service_init_with_work(void*,void*,s32);
s32 cri_service_init(void *a){return cri_service_init_with_work(a,D_08AE7B1C,0x90);}
typedef struct {u8 pad[0x44];s32 h1,h2;u8 pad4c[0x58];f32 rate;s32 status,flag;} AState;
extern volatile s32 D_08AE7A14;
extern AState D_08AE7A18;
extern f32 D_08957274;
extern void cri_cond_destroy(s32),cri_worker_stop(s32),cri_service_destroy_lock(void);
void cri_service_shutdown(void){if(D_08AE7A14==1){if(D_08AE7A18.h1){cri_worker_stop(D_08AE7A18.h1);D_08AE7A18.h1=0;}if(D_08AE7A18.h2 && !D_08AE7A18.flag){cri_cond_destroy(D_08AE7A18.h2);D_08AE7A18.h2=0;}cri_service_destroy_lock();D_08AE7A18.status=0;D_08AE7A18.rate=D_08957274;}--D_08AE7A14;}
s32 cri_service_is_rate_configured(void){s32 r=0;if(D_08AE7A14)r=D_08AE7A18.status;return r;}