extern s32 pspm_output_handle[],D_08AE4584,D_08AE458C,D_0895E458;
extern volatile s32 D_08AE4580;
extern char pspm_players[];
extern void pspmout_start(s32),pspmout_stop(s32),pspm_set_channel_volume(void*,s32,s32),pspm_common_init(s32),pspmout_init(void),pspmmix_init(void),pspm_resampler_init(void),pspm_buffer_pool_init(void),pspm_create_output_mixer(s32),memset(void*,s32,s32);
void pspm_start_output(s32 a){pspmout_start(pspm_output_handle[a]);}
void pspm_set_active_channels(void *p,s32 a){s32 *q; s32 i;s8 n;if(p){if(a>=0 && (n=*((s8*)p+2),n>=a)){if(!*((s8*)p+1)){*((s8*)p+3)=a;i=0;if(n>0){q=(s32*)((char*)p+0x38);do{pspm_set_channel_volume(p,i,*q);i++;q++;}while(i<*((s8*)p+2));}}}}}
void pspm_init(void){if(!D_08AE4580){pspm_common_init(D_0895E458);pspmout_init();pspmmix_init();pspm_resampler_init();pspm_buffer_pool_init();pspm_create_output_mixer(0);pspmout_start(pspm_output_handle[D_08AE4584]);memset(pspm_players,0,0xA00);}D_08AE4580++;}
void pspm_set_output_paused(s32 a){if(a!=D_08AE458C){D_08AE458C=a;if(a==1)pspmout_stop(pspm_output_handle[0]);else pspmout_start(pspm_output_handle[0]);}}