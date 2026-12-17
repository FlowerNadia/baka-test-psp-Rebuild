extern volatile s32 pspmout_thread_id,D_08B1BF24,D_08B1BF28;extern char D_0894C280[],D_0894C2B0[];
extern s32 sceKernelStartThread(s32,s32,void*),sceKernelDeleteThread(s32),sceKernelDelayThread(u32);
extern void pspm_report_error(char*);
void pspmout_delete_thread(void){if(pspmout_thread_id>=0){if(sceKernelStartThread(pspmout_thread_id,0,0)!=0)pspm_report_error(D_0894C280);}D_08B1BF28=0;do{D_08B1BF24=1;sceKernelDelayThread(100);}while(D_08B1BF28!=-1);if(pspmout_thread_id>0){if(sceKernelDeleteThread(pspmout_thread_id)!=0)pspm_report_error(D_0894C2B0);}}