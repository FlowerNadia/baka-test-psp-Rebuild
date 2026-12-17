extern char D_08954310[],D_0895431C[],D_08954324[],D_08954350[];
extern void cri_report_error_code(void *,char *,int);
extern void cri_report_error(int,char *);
extern void *memset(void *,int,u32);
extern int sceKernelCreateEventFlag(char *,int,int,void *);
void *cri_cond_create(void *p,u32 n) { int *q; int id; if(!p){cri_report_error_code(p,D_08954310,-2);goto fail;} if(n<12){cri_report_error_code(0,D_08954350,-3);goto fail;} q=(int *)(((u32)p+7)&~7u);memset(p,0,n);id=sceKernelCreateEventFlag(D_0895431C,0,0,0);*q=id;if(id<=0){cri_report_error(0,D_08954324);goto fail;}return q;fail:return 0;}