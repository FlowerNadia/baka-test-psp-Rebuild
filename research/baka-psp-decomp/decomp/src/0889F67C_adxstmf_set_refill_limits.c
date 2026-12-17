extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void);
s32 adxstmf_set_refill_limits(s32*p,s32 a,s32 b){adxstmf_enter_noop();p[8]=a;p[7]=b;adxstmf_leave_noop();return 1;}