extern volatile s32 adx_output_config[6];extern s32 adxstmf_retry_limit;
extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void),adx_enter_noop(void),adx_leave_noop(void);
void adx_set_output_config(s32 *p) { if(p) { adx_output_config[0]=p[0]; adx_output_config[1]=p[1]; adx_output_config[2]=p[2]; adx_output_config[3]=p[3]; adx_output_config[4]=p[4]; adx_output_config[5]=p[5]; } else { adx_output_config[0]=0; adx_output_config[1]=16; adx_output_config[2]=1; adx_output_config[3]=17; adx_output_config[5]=0; adx_output_config[4]=0; } }
s8 adxstmf_get_state(s8 *p){s8 v;adxstmf_enter_noop();v=p[1];adxstmf_leave_noop();return v;}
void adxstmf_set_base_sector(s32 *p,s32 v){s32 n;adxstmf_enter_noop();p[3]=v;adxstmf_enter_noop();n=p[6];p[23]=0;if(n<0)p[23]=n;adxstmf_leave_noop();adxstmf_leave_noop();}
void adxstmf_set_retry_limit(s32 v){adx_enter_noop();adxstmf_retry_limit=v;adx_leave_noop();}
