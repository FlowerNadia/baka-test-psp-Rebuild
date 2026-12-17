typedef struct {s32 handle; u8 pad[52]; s16 level; u8 p[2]; u8 setting; u8 q[7];} Slot;
extern Slot audio_manager[];
extern s16 audio_alt_volume_table[];
extern s32 audio_lookup_channel_volume(u8,s32);
extern void acs_set_output_volume(s32,s32);
extern void acs_api_sound_set_fade_out_duration(s32,s32);

void audio_set_fade_out_duration(u8 n,u16 v){if(n<12 && v<600)acs_api_sound_set_fade_out_duration(audio_manager[n].handle,v);}
void audio_lookup_current_volume(u8 n){audio_lookup_channel_volume(n,audio_manager[n].setting);}
s32 audio_lookup_alt_volume(u8 n,s32 v){s32 r=-960;if(n<12 && v<11)r=audio_alt_volume_table[v];return r;}
static void setlevel(u8 n,s16 v){if(n<12 && v>=-960 && v<=0)acs_set_output_volume(audio_manager[n].handle,v);}
void audio_set_channel_volume_step(u8 n,s32 v){if(n<12 && v<11){audio_manager[n].setting=v;audio_manager[n].level=audio_lookup_channel_volume(n,v);setlevel(n,audio_manager[n].level);}}
