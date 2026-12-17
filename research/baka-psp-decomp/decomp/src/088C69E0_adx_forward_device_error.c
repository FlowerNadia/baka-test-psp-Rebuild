extern void adx_report_error(s32);
s32 adx_forward_device_error(s32 a,s32 b){adx_report_error(b);}
extern void adx_enter_noop(void),adx_leave_noop(s32*);
extern s32 D_08AE5B40;
s32 adx_is_stream_service_active(void){s32 r;adx_enter_noop();r=D_08AE5B40!=0;adx_leave_noop(&D_08AE5B40);return r;}
extern s32 svm_server_dispatch_mode;
extern s32 adx_service_threads_initialized(void);
extern void svm_exec_server_group_0(void),svm_exec_server_group_1(void),svm_exec_server_group_2(void),svm_exec_server_group_3(void),svm_exec_server_group_5(void);
s32 adx_run_secondary_server_groups(void){s32 mode=svm_server_dispatch_mode;if(mode==-1)mode=adx_service_threads_initialized()==1?2:1;switch(mode){case 1:break;case 2:svm_exec_server_group_0();break;case 3:svm_exec_server_group_0();svm_exec_server_group_1();svm_exec_server_group_2();svm_exec_server_group_3();svm_exec_server_group_5();break;}return 0;}
extern void adx_compute_predictor_coefficients(s32,s32,void*,void*);
void adx_decode_job_set_filter(void*a,s32 b,s32 c){adx_compute_predictor_coefficients(c,b,(char*)a+0x30,(char*)a+0x32);}