typedef struct{s32 handle;u8 pad[64];} SoundSlot;
typedef struct{u8 pad[20];s8 kind;u8 tail[23];} SoundInfo;
extern SoundSlot audio_manager[];extern SoundInfo audio_channel_configs[];
extern void acs_api_sound_set_fade_out_duration(s32,s32),acs_api_sound_set_fade_in_duration(s32,s32),acs_api_sound_set_fade_hold_duration(s32,s32),acs_set_output_volume(s32,s32),audio_stop_channel(u8);
void audio_set_fade_out_duration(u8 a,u16 b){if(a<12 && b<600)acs_api_sound_set_fade_out_duration(audio_manager[a].handle,b);}
s32 audio_resolve_stream_id(u8 a,u16*p,u16*q){u16 t=*p;if(t>=q[1]){audio_stop_channel(a);return 0;}*p=t+q[0];return 1;}
void audio_reset_channel_fades(u8 a){SoundInfo*i=&audio_channel_configs[a];SoundSlot*s=&audio_manager[a];if(i->kind==1){acs_api_sound_set_fade_out_duration(s->handle,32);acs_api_sound_set_fade_in_duration(s->handle,32);}else if(i->kind==0){acs_api_sound_set_fade_out_duration(s->handle,0);}else{acs_api_sound_set_fade_out_duration(s->handle,8);}acs_api_sound_set_fade_hold_duration(s->handle,0);}
void audio_apply_channel_volume(u8 a,s16 b){s32 n=a&255;s16 v=b;if(n<12&&v>=-960&&v<=0)acs_set_output_volume(audio_manager[n].handle,v);}