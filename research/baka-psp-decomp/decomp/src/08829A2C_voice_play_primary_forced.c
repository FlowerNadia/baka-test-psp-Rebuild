typedef struct {s32 handle;u8 pad[0x38];volatile u8 mode;u8 pad2[0x2ff];char text[16][16];s32 index; s32 unk440,previous,current;u8 tail[4];} UIState;
extern volatile UIState audio_manager;
extern char audio_queue_id_format[];
extern s32 audio_play_stream_id(s32,u16,s32);
extern s32 audio_play_stream_from_bank(u8,s32,u16);
extern s32 audio_lookup_channel_volume(s32,u8);
extern s32 audio_reset_channel_fades(s32);
extern s32 adxt_start_queue(s32);
extern s32 adxt_SetSeamlessLp(s32,s32);
extern s32 adxt_SetOutVol(s32,s32);
extern s32 acs_api_sound_get_active_adxt(s32);
extern s32 libc_sprintf(void*,char*,...);
extern s32 adxt_enqueue_file(s32,void*);
void voice_play_primary_forced(u16 id){audio_manager.previous=audio_manager.current;audio_play_stream_id(2,id,1);}
void voice_play_channel3_cue(u16 id,u8 kind){if(kind>0)kind=0;audio_play_stream_from_bank(kind+3,audio_manager.current,id);}
void audio_start_channel0_queue(u8 flag){s32 v;audio_reset_channel_fades(0);adxt_SetSeamlessLp(acs_api_sound_get_active_adxt(audio_manager.handle),flag!=0);adxt_start_queue(acs_api_sound_get_active_adxt(audio_manager.handle));if(audio_manager.mode==0)v=audio_lookup_channel_volume(0,7);else v=audio_lookup_channel_volume(0,audio_manager.mode);adxt_SetOutVol(acs_api_sound_get_active_adxt(audio_manager.handle),v);}
void audio_enqueue_channel0_file(u16 id){char *p=(char*)audio_manager.text[0];libc_sprintf(p+audio_manager.index*16,audio_queue_id_format,id);adxt_enqueue_file(acs_api_sound_get_active_adxt(audio_manager.handle),p+audio_manager.index*16);if(++audio_manager.index>=16)audio_manager.index=0;}