#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern char D_08953C10[];extern void cri_report_error(s32,char*),cri_read_job_request_cancel(void*),cri_read_job_step(void*);
void cri_read_job_cancel_and_drain(void*p){if((u32)(F(p,u32,12)-1)<5){cri_report_error(1,D_08953C10);while(F(p,s32,12)){cri_read_job_request_cancel(p);cri_read_job_step(p);}}}
s64 __attribute__((noinline)) cpk_get_toc_size(void*p){return F(p,s64,16);}
void *cpk_toc_work_size(void*a){u8*v=0;if(a)v=(u8*)(u32)cpk_get_toc_size(a);v+=0x1e8;return v;}
extern char D_089544F0[];extern char D_089545E0[];
char*cri_error_code_string(s32 a){s32 i=0,off=0,n;char*base=D_089545E0;char*strings=base+4;if(F(base,s32,4)){again:i++;n=i*8;if(F(base,s32,off)!=a){off=n;if(F(strings,s32,n)==0)return D_089544F0;goto again;}return F(strings,char*,off);}return D_089544F0;}