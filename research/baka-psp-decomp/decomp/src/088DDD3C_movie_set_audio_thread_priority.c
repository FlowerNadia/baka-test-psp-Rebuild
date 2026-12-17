extern s32 movie_audio_channel_override,movie_audio_priority_override,movie_init_refcount,movie_player;
extern char D_08950F14[],D_08950F68[],D_08950FC4[],D_08950E34[],D_08950E84[],D_08950EDC[];
extern void adx_get_output_config(s32 *);
extern void movie_report_error(const char*,s32);
s32 movie_get_audio_channel(void){s32 opts[8];adx_get_output_config(opts);return movie_audio_channel_override==-1?opts[2]:movie_audio_channel_override;}
s32 movie_get_audio_thread_priority(void){s32 opts[8];adx_get_output_config(opts);return movie_audio_priority_override==-1?opts[3]:movie_audio_priority_override;}
void movie_set_audio_thread_priority(s32 priority){if(movie_init_refcount<=0){movie_report_error(D_08950F14,movie_init_refcount);return;}if(movie_player==1){movie_report_error(D_08950F68,1);return;}if((u32)(priority-16)>=96){movie_report_error(D_08950FC4,priority);return;}movie_audio_priority_override=priority;}
void movie_set_audio_channel(s32 channel){if(movie_init_refcount<=0){movie_report_error(D_08950E34,movie_init_refcount);return;}if(movie_player==1){movie_report_error(D_08950E84,1);return;}if((u32)channel>=3){movie_report_error(D_08950EDC,channel);return;}movie_audio_channel_override=channel;}