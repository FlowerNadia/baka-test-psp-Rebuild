extern char D_0895435C[],D_08954310[],D_0895431C[],D_08954324[],D_08954350[];
extern void cri_report_error_code(void *,char *,int);
extern void cri_report_error(int,char *);
extern int sceKernelDeleteEventFlag(int);
extern void *memset(void *,int,u32);
extern int sceKernelCreateEventFlag(char *,int,int,void *);
extern int sceKernelCpuSuspendIntr(void);
extern void sceKernelCpuResumeIntr(int);
extern int libc_copy_cstring_padded(void *,void *,u32);
void cri_cond_destroy(int *p) { if(!p) {cri_report_error_code(p,D_0895435C,-2);return;} if(*p>0){sceKernelDeleteEventFlag(*p);*p=0;} *p=0; }
void *cri_cond_create(void *p,u32 n) { int *q; int id; if(!p){cri_report_error_code(p,D_08954310,-2);return 0;} if(n<12){cri_report_error_code(0,D_08954350,-3);return 0;} q=(int *)(((u32)p+7)&~7);memset(p,0,n);id=sceKernelCreateEventFlag(D_0895431C,0,0,0);*q=id;if(id<=0){cri_report_error(0,D_08954324);return 0;}return q;}
int cri_atomic_exchange_s32(int *p,int v) {int flags=sceKernelCpuSuspendIntr();int old=*p;*p=v;sceKernelCpuResumeIntr(flags);return old;}
int cri_copy_string_if_fits(void *a,u32 n,void *b,u32 size) { int r=0;if(n>=size)r=libc_copy_cstring_padded(a,b,size);return r;}