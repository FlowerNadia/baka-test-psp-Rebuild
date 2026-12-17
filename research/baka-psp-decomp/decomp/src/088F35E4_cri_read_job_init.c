#define F(p,t,o) (*(volatile t*)((char*)(p)+(o)))
#define V(p,t,o) (*(volatile t*)((char*)(p)+(o)))
extern char D_08953C10[];
extern s32 cri_read_job_default_chunk_size;
extern void cri_report_error(s32,char*);
extern void cri_read_job_request_cancel(void*);
extern void cri_read_job_step(void*);
extern void memset(void*,s32,u32);
void cri_read_job_restart(void*p,s32 a,s32 b,s32 unused,s32 c,s32 d){V(p,s32,12)=1;V(p,s32,32)=a;V(p,s32,4)=b;V(p,s32,48)=c;V(p,s32,52)=d;V(p,s8,90)=0;V(p,s32,68)=0;V(p,s32,72)=0;V(p,s32,16)=0;V(p,s32,20)=0;V(p,s8,84)=0;V(p,s32,24)=0;}
void cri_read_job_get_failure(void*p,s32*a,s32*b){if(a)*a=F(p,s32,20);if(b)*b=F(p,s32,24);}
void cri_read_job_cancel_and_drain(void*p){if((u32)(F(p,u32,12)-1)<5){cri_report_error(1,D_08953C10);while(F(p,s32,12)){cri_read_job_request_cancel(p);cri_read_job_step(p);}}}
void *cri_read_job_init(void*p){memset(p,0,0x68);F(p,s32,60)=cri_read_job_default_chunk_size;return p;}