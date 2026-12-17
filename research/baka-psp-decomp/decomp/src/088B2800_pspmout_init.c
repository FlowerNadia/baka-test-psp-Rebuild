extern s32 D_08AE5784;extern volatile s32 pspmout_thread_id;
extern s32 D_0895E45C;
extern u8 pspmout_instance[],pspmout_mutex[];
extern char D_0894C1D0[],D_0894C1E0[],D_0894C210[],D_0894C220[];
void pspm_common_init(void);void pspm_report_error(char*);
void memset(void*,s32,s32);
s32 pspmout_thread_main(s32,void*);
void pspmout_lock_callback(void);void pspmout_unlock_callback(void);
s32 sceKernelCreateThread(char*,s32(*)(s32,void*),s32,s32,s32,void*);
s32 sceKernelCreateLwMutex(void*,char*,s32,s32,void*);
void adxsjd_set_service_callbacks(void(*)(void),void*,void(*)(void),void*);
void pspmout_init(void){
 pspmout_thread_id=0;
 if(D_08AE5784==0){
 pspm_common_init();
 memset(pspmout_instance,0,0x1100);
 pspmout_thread_id=sceKernelCreateThread(D_0894C1D0,pspmout_thread_main,D_0895E45C,0x4000,0,0);
 if(pspmout_thread_id<0)pspm_report_error(D_0894C1E0);
 if(sceKernelCreateLwMutex(pspmout_mutex,D_0894C210,256,0,0)!=0)pspm_report_error(D_0894C220);
 adxsjd_set_service_callbacks(pspmout_lock_callback,0,pspmout_unlock_callback,0);
 }
 D_08AE5784++;
}