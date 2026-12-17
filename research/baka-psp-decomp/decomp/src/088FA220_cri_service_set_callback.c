extern s32 D_08AE7AC8,D_08AE7A5C,D_08AE7A14,D_08AE7ACC;
typedef struct {s32 pad[8];s32 busy; s32 slots[8];} AsyncState;
extern AsyncState D_08AE7A18;
extern s32 cri_service_is_initialized(void);
extern void cri_service_run_callbacks(void),cri_worker_wake(s32),cri_cs_enter(s32),cri_cs_leave(s32),cri_thread_delay_ms(s32);
void cri_service_process_or_wake(void) __attribute__((noinline));
s32 cri_service_get_model(void){return D_08AE7AC8;}
s32 cri_service_get_worker(void){s32 r=0;if(cri_service_is_initialized())r=D_08AE7A5C;return r;}
void cri_service_set_callback(s32 a,s32 index){cri_cs_enter(D_08AE7ACC);AsyncState *state=&D_08AE7A18;u8*p=(u8*)state;p-=index*(-4);((AsyncState*)p)->slots[0]=a;state->busy=1;cri_cs_leave(D_08AE7ACC);if(__builtin_expect(a==0,0)){for(;;){cri_service_process_or_wake();if(!D_08AE7A18.busy)break;cri_thread_delay_ms(10);}}}
void cri_service_process_or_wake(void){if(D_08AE7A14){s32 p=D_08AE7A5C;if(!p)cri_service_run_callbacks();else cri_worker_wake(p);}}