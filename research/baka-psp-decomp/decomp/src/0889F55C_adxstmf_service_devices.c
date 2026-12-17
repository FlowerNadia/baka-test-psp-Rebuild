extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void),cvfs_service_devices(void);
void adxstmf_service_devices(void){adxstmf_enter_noop();cvfs_service_devices();adxstmf_leave_noop();}
s32 adxstmf_query_sector_position(s32 *p,s32 *out){s32 r;adxstmf_enter_noop();r=0;adxstmf_enter_noop();if(p[2])r=p[23];adxstmf_leave_noop();*out=r;adxstmf_leave_noop();return 1;}
s32 adxstmf_get_refill_limits(s32 *p,s32 *a,s32 *b){adxstmf_enter_noop();*a=p[8];*b=p[7];adxstmf_leave_noop();return 1;}
s32 adxstmf_get_sj(s32 *p){s32 r;adxstmf_enter_noop();r=p[1];adxstmf_leave_noop();return r;}