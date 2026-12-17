void adx_enter_noop(void); void adx_leave_noop(void); void adxt_SetAmpWork(s32,s32,s32); s32 adxt_GetAmplitude(s32,s32); s32 adxt_GetAmplitude2(s32,s32,s32,s32);
void adxt_set_amplitude_work(s32 a,s32 b,s32 c){adx_enter_noop();adxt_SetAmpWork(a,b,c);adx_leave_noop();}
s32 adxt_calc_amplitude_work_size(s32 a){return a*0x61580;}
s32 adxt_get_channel_amplitude(s32 a,s32 b){adx_enter_noop();b=adxt_GetAmplitude(a,b);adx_leave_noop();return b;}
s32 adxt_query_amplitude2(s32 a,s32 b,s32 c,s32 d){adx_enter_noop();b=adxt_GetAmplitude2(a,b,c,d);adx_leave_noop();return b;}