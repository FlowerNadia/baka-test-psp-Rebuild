#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern void adxstmf_enter_noop(void),adxstmf_lock(void),adxstmf_unlock(void),adxstmf_leave_noop(void),adx_enter_noop(void),adx_leave_noop(void);
extern void adxt_GetTime(void*,s32*,s32*);
extern f32 D_08956FA8;
extern char D_0894A0E8[];
extern void adx_report_error(char*);
extern s32 adxsjd_get_total_samples(s32);
s32 adxstmf_start_limited_read(void*a,s32 b){s32 old; s8 state;adxstmf_enter_noop();adxstmf_lock();old=F(a,s32,24);F(a,volatile s32,56)=0;F(a,s32,80)=0;if(!old){F(a,volatile s8,1)=3;}else{F(a,volatile s8,1)=2;}F(a,volatile s8,75)=1;F(a,volatile s32,96)=b;F(a,volatile s8,2)=0;F(a,volatile s32,40)=0;F(a,volatile s32,44)=0;adxstmf_unlock();adxstmf_leave_noop();return 1;}
void adxt_query_time(void*a,s32*b,s32*c){adx_enter_noop();adxt_GetTime(a,b,c);adx_leave_noop();}
s32 adxt_get_centiseconds(void*a){s32 pair[2];s32 r;adx_enter_noop();adxt_GetTime(a,&pair[0],&pair[1]);r=(s32)(((f32)pair[0]/(f32)pair[1])*D_08956FA8);adx_leave_noop();return r;}
s32 adxt_GetNumSmpl(void*a){s32 r=-1;adx_enter_noop();if(a){r=0;if(F(a,s8,1)>=2) r=adxsjd_get_total_samples(F(a,s32,4));}else adx_report_error(D_0894A0E8);adx_leave_noop();return r;}