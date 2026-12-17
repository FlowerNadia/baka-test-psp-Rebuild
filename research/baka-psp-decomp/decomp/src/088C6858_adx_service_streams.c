/* identical to adxstmf_service_devices (matched), with its names changed by decompdecomp */
extern void adx_enter_noop(void),adx_leave_noop(void),adx_service_streams_internal(void);
void adx_service_streams(void){adx_enter_noop();adx_service_streams_internal();adx_leave_noop();}
s32 adxstmf_query_sector_position(s32 *p,s32 *out){s32 r;adx_enter_noop();r=0;adx_enter_noop();if(p[2])r=p[23];adx_leave_noop();*out=r;adx_leave_noop();return 1;}
s32 adxstmf_get_refill_limits(s32 *p,s32 *a,s32 *b){adx_enter_noop();*a=p[8];*b=p[7];adx_leave_noop();return 1;}
s32 adxstmf_get_sj(s32 *p){s32 r;adx_enter_noop();r=p[1];adx_leave_noop();return r;}