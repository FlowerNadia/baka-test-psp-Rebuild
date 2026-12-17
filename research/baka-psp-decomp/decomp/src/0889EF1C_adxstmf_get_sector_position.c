extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void);
s32 adxstmf_get_sector_position(s32 *arg){s32 r=0;adxstmf_enter_noop();if(arg[2])r=arg[23];adxstmf_leave_noop();return r;}
