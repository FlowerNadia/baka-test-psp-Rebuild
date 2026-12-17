extern volatile s32 sj_runtime_refcount;extern volatile s32 D_08AE5ED8;
void sj_acquire_runtime_ref(void){sj_runtime_refcount++;if(sj_runtime_refcount!=1)return;D_08AE5ED8=0;}