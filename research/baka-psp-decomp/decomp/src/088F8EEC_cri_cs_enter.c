typedef struct {s32 owner,depth;u8 mutex[32];} CS;
extern s32 sceKernelGetThreadId(void),sceKernelLockLwMutexCB(void*,s32,void*),sceKernelUnlockLwMutex(void*,s32);
extern void cri_report_error(s32,const char*),cri_error_set_module_pointer(void);
extern char D_08954418[],D_08954444[],D_08954470[],D_0895449C[];
extern s32 D_08AE78FC,D_08AE7900;extern char *D_08AE7A0C;
void cri_cs_enter(CS*a){s32 id=sceKernelGetThreadId();if(id!=a->owner){if(sceKernelLockLwMutexCB(a->mutex,1,0)){cri_report_error(0,D_08954418);return;}a->owner=id;}a->depth++;}
void cri_cs_leave(CS*a){a->depth--;if(a->depth==0){a->owner=0;if(sceKernelUnlockLwMutex(a->mutex,1)){cri_report_error(0,D_08954470);return;}}if(a->depth<0)cri_report_error(0,D_08954444);}
void cri_error_set_callback(s32 a){cri_error_set_module_pointer();D_08AE78FC=a;D_08AE7A0C=D_0895449C;}
void cri_error_set_class_one_suppression(s32 a){D_08AE7900=a;}