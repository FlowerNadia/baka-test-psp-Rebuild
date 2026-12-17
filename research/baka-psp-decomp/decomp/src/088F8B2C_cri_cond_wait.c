extern char D_08954368[]; extern char *cri_runtime_version_string;
void cri_runtime_init_version(void) { cri_runtime_version_string = D_08954368; }
s32 sceKernelWaitEventFlagCB(s32,u32,u32,u32*,u32*);
void cri_cond_wait(s32 *a) { sceKernelWaitEventFlagCB(*a,1,0x21,0,0); }