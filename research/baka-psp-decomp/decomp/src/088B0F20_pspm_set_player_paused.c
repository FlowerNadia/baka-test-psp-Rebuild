extern s32 pspm_output_handle[];
extern void pspmout_stop(s32),pspm_stop_player(void*),pspm_enter_critical(void),pspm_leave_critical(void),pspm_resampler_start(s32),pspm_resampler_set_paused(s32,s32);
void pspm_stop_output(s32 a){pspmout_stop(pspm_output_handle[a]);}
void pspm_start_player(void*a){s32*p; s32 i,t;if(a){pspm_enter_critical();if(*((s8*)a+1)!=1){pspm_stop_player(a);i=0;if(*((s8*)a+3)>0){p=(s32*)((char*)a+4);do{t=*p;i++;p++;pspm_resampler_start(t);}while(i<*((s8*)a+3));}*((s8*)a+1)=1;}pspm_leave_critical();}}
void pspm_set_player_paused(void*a,s32 b){s32*p,i;if(a){i=0;pspm_enter_critical();p=(s32*)((char*)a+4);if(*((s8*)a+3)>0){do{i++;pspm_resampler_set_paused(*p,b);p++;}while(i<*((s8*)a+3));}pspm_leave_critical();}}
s32 pspm_get_channel_volume(void*a,u32 b){s32 r=-1;if(a && b<2)r=*(s32*)((char*)a+b*4+0x38);return r;}