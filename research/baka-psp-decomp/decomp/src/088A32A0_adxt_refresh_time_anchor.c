typedef struct{u8 a[12];s32 handle;u8 b[0x62];s8 active;u8 c[0x29];struct{u32 time;s32 stamp;} out;} Movie32;
extern s32 adxt_time_mode,adxt_time_rate_scale,adxt_tick_count;
void adx_enter_noop(void);void adx_leave_noop(void);s32 adx_output_time_update_zero_stub(s32,s32);void adxt_run_server_cycle(void);void adxt_GetTime(Movie32*,s32*,s32*);
static inline void set_time(u32 *out, f32 v) { *out = (u32)v; }
static __attribute__((always_inline)) inline s32 action(Movie32*p,s32 arg){s32 save;s32 a,b;if(!p->active){arg=0;}else{arg=adx_output_time_update_zero_stub(p->handle,arg);adx_enter_noop();adxt_run_server_cycle();adx_leave_noop();save=adxt_time_mode;adxt_time_mode=0;adxt_GetTime(p,&a,&b);{u32 *out=&p->out.time;f32 v=((f32)a/(f32)b)*(f32)adxt_time_rate_scale;s32 stamp=adxt_tick_count;adxt_time_mode=save;set_time(out,v);p->out.stamp=stamp;}}adx_leave_noop();return arg;}
s32 adxt_refresh_time_anchor(Movie32*p,s32 arg){adx_enter_noop();return action(p,arg);}
