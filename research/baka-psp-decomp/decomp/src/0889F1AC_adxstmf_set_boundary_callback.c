extern void adxstmf_enter_noop(void); extern void adxstmf_leave_noop(void);
void adxstmf_set_boundary_callback(volatile s32 *p,s32 a,s32 b){adxstmf_enter_noop();p[16]=b;p[15]=a;adxstmf_leave_noop();}