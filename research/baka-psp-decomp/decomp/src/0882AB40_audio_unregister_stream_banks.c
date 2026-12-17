extern char audio_sound_archive_name[],audio_voice_archive_name[];
extern s32 audio_manager[];
void asset_unregister_binder_prefix(char*);void asset_register_binder_prefix(s32,char*,s32);
void acs_api_sound_set_volume_ramp_duration(s32,s32);s32 acs_get_sound_status(s32);
void audio_unregister_stream_banks(void){asset_unregister_binder_prefix(audio_sound_archive_name);asset_unregister_binder_prefix(audio_voice_archive_name);}
void audio_register_stream_banks(void){asset_register_binder_prefix(audio_manager[274],audio_sound_archive_name,1);asset_register_binder_prefix(audio_manager[275],audio_voice_archive_name,0);}
void audio_set_volume_ramp_duration(u8 a,s32 b){if(a<12)acs_api_sound_set_volume_ramp_duration(audio_manager[a*17],b);}
s32 audio_channel_get_status(u8 a){if(a<12)return acs_get_sound_status(audio_manager[a*17]);return 0;}