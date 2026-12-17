extern s32 adxt_init_refcount,runtime_heap_lock_depth,runtime_heap_saved_intr_state;
void ADXT_Finish(void);void adxt_init(void);
void adxt_reinitialize(void){while(adxt_init_refcount>0)ADXT_Finish();adxt_init();}
s32 sceKernelCpuSuspendIntr(void);void sceKernelCpuResumeIntr(s32);
void runtime_heap_unlock(void){if(--runtime_heap_lock_depth==0)sceKernelCpuResumeIntr(runtime_heap_saved_intr_state);}
void runtime_heap_lock(void){s32 r=sceKernelCpuSuspendIntr();if(runtime_heap_lock_depth==0)runtime_heap_saved_intr_state=r;runtime_heap_lock_depth++;}
extern volatile s32 adxstmf_primary_slot_count;
void adxstmf_set_primary_slot_count(s32 a){adxstmf_primary_slot_count=a;}