extern volatile s32 D_08AE5798,pspmout_thread_id;extern u8 pspm_resamplers[],pspmout_mutex[];extern char D_0894C280[];
extern void rcv_finish(void),rcv_init(void);extern void *memset(void*,s32,u32);
extern void pspmout_submit_stereo_block(void*),pspm_report_error(char*);
extern s32 sceKernelLockLwMutex(void*,s32,void*),sceKernelUnlockLwMutex(void*,s32),sceKernelStartThread(s32,s32,void*);
extern void audio_set_channel_config(s32,s32),audio_set_channel_data_length(s32,s32);
void pspm_resampler_shutdown(void){D_08AE5798--;if(!D_08AE5798){rcv_finish();memset(pspm_resamplers,0,0x500);}}
void pspm_resampler_init(void){if(!D_08AE5798){rcv_init();memset(pspm_resamplers,0,0x500);}D_08AE5798++;}
void pspmout_update(s8*p){if(p&&p[1]==1){sceKernelLockLwMutex(pspmout_mutex,1,0);pspmout_submit_stereo_block(p);sceKernelUnlockLwMutex(pspmout_mutex,1);}}
void pspmout_start(s8*p){if(p){if(p[1])p[1]=0;audio_set_channel_config(p[3],0);audio_set_channel_data_length(p[3],0x100);if(pspmout_thread_id>=0){if(sceKernelStartThread(pspmout_thread_id,0,0))pspm_report_error(D_0894C280);}p[1]=1;}}