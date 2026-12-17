s32 sceDisplayGetVcount(void); s32 sceDisplayIsVblank(void); void sceDisplayWaitVblankStartCB(void); void sceKernelDelayThreadCB(s32);
void cri_report_error(s32,const char*); void cri_report_error_code(s32,const char*,s32); s32 sceKernelChangeThreadPriority(s32,s32);
extern char D_089549A8[],D_089549B8[];
s32 cri_thread_read_fcsr(void){return 0;}
s32 cri_utf_column_type(void *p,s32 n){return *(s32 *)(*(s32 *)((char*)p+0x34)+n*40);}
s32 cri_wait_for_vcount_advance(s32 a){s32 v=sceDisplayGetVcount();if(a<v){if(sceDisplayIsVblank())sceKernelDelayThreadCB(1000);}else{sceDisplayWaitVblankStartCB();v=sceDisplayGetVcount();sceKernelDelayThreadCB(1000);}return v;}
void cri_thread_set_priority(s32 *p,s32 n){if(((p==0)|(n<16)) || n>=112){cri_report_error_code(0,D_089549A8,-2);return;}if(p[5]!=n){if(sceKernelChangeThreadPriority(p[0],n)==0)p[5]=n;else cri_report_error(0,D_089549B8);}}