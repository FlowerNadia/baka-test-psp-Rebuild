extern s32 cri_stdio_pool;
extern s32 D_08AE7ACC;
void handle_manager_get_stats(s32, s32, s32, s32);
void cri_thread_delay_ms(s32);
s32 cri_system_time_ms(void);
s32 cri_elapsed_ms(s32, s32);
void cri_cs_destroy_lwmutex(s32);
void cri_timer_release(void);
void cri_report_error_code(void *, void *, s32);
void sceKernelDeleteThread(s32);
extern char D_0895499C[];
typedef struct {char pad[0x94];s32 interval;s32 last;s32 debt;u32 count;} Pace;
s32 cri_stdio_get_pool_stats(s32 a,s32 b,s32 c);
void cri_service_wait_interval(Pace *p){
s32 now=cri_system_time_ms();Pace *new_var;s32 wait;s32 end;s32 elapsed;
elapsed=cri_elapsed_ms(p->last,now);wait=p->interval-elapsed;wait-=p->debt;
if(wait<=0){u32 n=p->count;if(n<5){wait=0;p->count=n+1;goto sleep;}wait=p->interval;}
p->count=0;wait=(wait<1000)?wait:1000;
sleep:cri_thread_delay_ms(wait);
end=cri_system_time_ms();p->last=end;new_var=p;end=cri_elapsed_ms(now,end);
if(wait<end){new_var->debt=end-wait;}else{new_var->debt=0;}}
void cri_service_destroy_lock(void);void cri_thread_join_delete(s32*p);