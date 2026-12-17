typedef struct{u8 pad[0x90];void*handle;} O;
extern char D_08953BF8[];
typedef struct {s32 x;} LogCtx; extern void cri_report_error_code(LogCtx,const char*,s32),cri_read_job_set_chunk_size(void*,s32);
s32 cri_loader_set_chunk_size(O*p,s64 n){if(__builtin_expect(!p,0)){cri_report_error_code((LogCtx){0},D_08953BF8,-2);return -2;}cri_read_job_set_chunk_size(p->handle,(s32)n);return 0;}
typedef struct {u8 pad[0x44];s32 h1,h2;u8 pad4c[0x58];f32 rate;s32 status,flag;} AState;
extern volatile s32 D_08AE7A14;
extern volatile AState D_08AE7A18[];
extern f32 D_08957274,D_08957284;
extern void cri_cond_destroy(s32),cri_worker_stop(s32),cri_service_destroy_lock(void);
void cri_service_shutdown(void){AState*p=D_08AE7A18;if(D_08AE7A14==1){if(p->h1){cri_worker_stop(p->h1);p->h1=0;}if(p->h2 && !p->flag){cri_cond_destroy(p->h2);p->h2=0;}cri_service_destroy_lock();p->status=0;p->rate=D_08957274;}--D_08AE7A14;}
s32 cri_service_is_rate_configured(void){s32 r=0;if(D_08AE7A14)r=D_08AE7A18->status;return r;}
f32 cri_service_get_rate(void){if(__builtin_expect(D_08AE7A14!=0,1))return D_08AE7A18->rate;return D_08957284;}