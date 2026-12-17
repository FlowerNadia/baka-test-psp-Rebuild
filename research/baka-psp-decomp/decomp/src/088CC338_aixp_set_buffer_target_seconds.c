typedef struct {s8 pad0,status;u8 pad2[10];s32 handle;u8 pad10[0x10C];s32 total;u8 pad120[0xCC];f32 scale;} Player;
extern void aixp_enter_noop(void),aixp_lock(void),aixp_unlock(void),aixp_leave_noop(void);
extern void aixp_report_error(const char*);
extern char D_0894E99C[];
extern s32 AIXP_GetByteRate(Player*);
extern s32 adxstmf_set_refill_limits(s32,s32,s32);
void aixp_set_buffer_target_seconds(Player*p,volatile f32 scale){volatile f32 copy;s32 state,n;aixp_enter_noop();copy=scale;p->scale=copy;aixp_lock();if(p)state=p->status;else{aixp_report_error(D_0894E99C);state=-1;}if(state==2){if(__builtin_expect(p->scale==0.0f,0))adxstmf_set_refill_limits(p->handle,p->total/2,p->total);else adxstmf_set_refill_limits(p->handle,(s32)((f32)AIXP_GetByteRate(p)*p->scale),p->total);}aixp_unlock();aixp_leave_noop();}