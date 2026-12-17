void adx_enter_noop(void);void adx_leave_noop(void);s32 adxt_GetAmplitude2(void*,s32,s32,s32);
s32 adxt_query_amplitude2(void *a,s32 b,s32 c,s32 d){s32 r;adx_enter_noop();r=adxt_GetAmplitude2(a,b,c,d);adx_leave_noop();return r;}
void pspci_set_umd_wait_abort(s32);void sceUmdCancelWaitDriveStat(void);
void adx_cancel_umd_wait(void){pspci_set_umd_wait_abort(1);sceUmdCancelWaitDriveStat();}
s32 pspci_load_preopen_list(s32,s32,s32,s32);
s32 adx_load_psp_preopen_list(s32 *p){s32 r=0;if(p)r=pspci_load_preopen_list(p[1],p[3],p[4],p[2]);else pspci_load_preopen_list(0,0,0,0);return r;}
void adxstmf_lock(void);void adxstmf_unlock(void);void cvfs_file_command_501(s32);
void adxstmf_request_stop(s8 *p){adxstmf_lock();if(p[1]==2)cvfs_file_command_501(*(s32*)(p+8));if((*(u32*)p&0xFFFF00)==0x10200){p[0x4C]=1;if(p[0x4B]==1)p[0x4B]=0;}p[1]=1;adxstmf_unlock();}
