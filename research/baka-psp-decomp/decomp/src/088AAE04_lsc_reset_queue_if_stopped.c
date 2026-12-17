extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void),lsc_report_error(const char*,...),adxstmf_stop_sync(s32),memset(void*,s32,s32);
extern char D_0894B47C[],D_0894B4A8[],D_0894B5B0[],D_0894B5DC[];
extern void (*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
typedef struct {s32 value;char pad[28];} Entry;
typedef struct {u8 pad[32];s32 first,count;u8 pad2[16];Entry entries[16];} Queue;
static inline s32 get_entry(Queue*p,s32 no){s32 r;if(no>=0&&no<p->count)r=p->entries[(p->first+no)%16].value;else {lsc_report_error(D_0894B5DC,no);r=-1;}return r;}
s32 lsc_get_stream_id_at(Queue*p,s32 no){s32 r=-1;lsc_entry_hook_noop();if(p)r=get_entry(p,no);else lsc_report_error(D_0894B5B0);lsc_exit_hook_noop();return r;}
typedef struct {char pad[96];s32(*retry)(s32,s32,s64);} RetryVT;
typedef struct {RetryVT*vt;s32 handle;} RetryFile;
s32 cvfs_is_retry_available(RetryFile*p){s32 r=1;if(p){if(p->vt->retry)r=p->vt->retry(p->handle,400,0LL);return r;}if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B47C,0);return 0;}
typedef struct{s8 active,state,flag,pad;char p4[24];s32 x1c,x20,x24,stream,x2c,x30,x34;} LSC;
void lsc_destroy(LSC*p){lsc_entry_hook_noop();if(p){lsc_entry_hook_noop();if(p->stream){adxstmf_stop_sync(p->stream);p->flag=0;}if(p->state){p->state=0;p->x2c=0;lsc_entry_hook_noop();if(!p->state){p->x1c=0;p->x20=0;p->x24=0;}lsc_exit_hook_noop();p->x34=0;}lsc_exit_hook_noop();p->active=0;memset(p,0,0x238);}lsc_exit_hook_noop();}
void lsc_reset_queue_if_stopped(LSC*p){lsc_entry_hook_noop();if(p){if(!p->state){p->x1c=0;p->x20=0;p->x24=0;}}else lsc_report_error(D_0894B4A8);lsc_exit_hook_noop();}
