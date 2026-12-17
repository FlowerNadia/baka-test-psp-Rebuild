// Hypothesis: volatile count and long high preserve corrected load registers but order high store before count.
extern int D_08AE6E0C,D_08AE6E18;extern volatile int D_08AE6E28;extern volatile long D_08AE6E20;
extern char D_08951CD0[],D_08951D24[];
extern void* cri_binder_allocate_child(int);
extern void cri_report_error(int,char*);
void* criBinderAllocHandle(void){int*p;int n;int pool=D_08AE6E0C;
if(D_08AE6E28>=D_08AE6E18){cri_report_error(0,D_08951CD0);return 0;}
p=cri_binder_allocate_child(pool);if(!p){cri_report_error(0,D_08951D24);return 0;}
n=D_08AE6E28+1;{long h=D_08AE6E20;D_08AE6E20=h<n?n:h;}D_08AE6E28=n;p[7]=6;p[6]=2;p[8]=2;p[3]=0;return p;}