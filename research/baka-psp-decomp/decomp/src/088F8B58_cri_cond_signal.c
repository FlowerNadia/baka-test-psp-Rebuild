extern char D_08954368[]; extern char *cri_runtime_version_string;
void cri_runtime_init_version(void) { cri_runtime_version_string = D_08954368; }
s32 libc_copy_cstring(s32,s32); u32 libc_cstring_length(s32);
s32 cri_copy_path_if_fits(s32 a,u32 b,s32 c) { s32 r=0; if(libc_cstring_length(c)<b) r=libc_copy_cstring(a,c); return r; }
s32 sceKernelSetEventFlag(s32,u32);
s32 sceKernelWaitEventFlagCB(s32,u32,u32,u32*,u32*);
void cri_cond_signal(s32 *a) { sceKernelSetEventFlag(*a,1); }
void cri_cond_wait(s32 *a) { sceKernelWaitEventFlagCB(*a,1,0x21,0,0); }