typedef struct {s32 handle; u8 pad[52]; s16 level; u8 p[2]; u8 setting; u8 q[7];} Slot;
extern volatile Slot audio_manager[];
extern s16 audio_alt_volume_table[];
extern s32 audio_lookup_channel_volume(u8,s32);
extern void acs_set_output_volume(s32,s32);
extern void acs_api_sound_set_fade_out_duration(s32,s32);

void audio_set_fade_out_duration(u8 n,u16 v){if(n<12 && v<600){volatile Slot *base=audio_manager;acs_api_sound_set_fade_out_duration(base[n].handle,v);}}
void audio_lookup_current_volume(u8 n){volatile Slot *base=audio_manager;audio_lookup_channel_volume(n,base[n].setting);}
s32 audio_lookup_alt_volume(u8 n,s32 v){s32 r=-960;if(n<12 && v<11)r=audio_alt_volume_table[v];return r;}
static inline void setlevel(u8 n,s16 v){if(n<12 && v>=-960 && v<=0){volatile Slot*base=audio_manager;acs_set_output_volume(base[n].handle,v);}}
void audio_set_channel_volume_step(u8 n,s32 v){if(n<12 && v<11){volatile Slot*base=audio_manager;volatile Slot*p=&base[n];p->setting=v;p->level=audio_lookup_channel_volume(n,v);setlevel(n,p->level);}}
