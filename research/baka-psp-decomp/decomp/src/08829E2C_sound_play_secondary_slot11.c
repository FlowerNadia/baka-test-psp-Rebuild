typedef struct {s32 handle;char p[0x30];u16 a,b;char q[8];u8 flag;char pad[3];} Slot29;
typedef struct {Slot29 slots[12];char gap[8];volatile s32 enabled;char tail[0x104];u8 cursor0,cursor1;} State29;
extern State29 audio_manager;
extern void audio_play_resident_id(u16,u8,s32,s32);
extern s32 audio_channel_is_idle(u8);
extern void acs_api_sound_set_fade_out_duration(s32,s32),acs_stop_sound(s32);
void sound_play_secondary_slot11(u16 id){if(audio_manager.enabled)audio_play_resident_id(id,11,1,0);}
void audio_stop_channel(u8 id){s32 active;volatile Slot29*p;if(id<12){active=audio_channel_is_idle(id);p=&audio_manager.slots[id];if(active)acs_api_sound_set_fade_out_duration(p->handle,0);acs_stop_sound(p->handle);p->b=0xffff;p->a=0xffff;p->flag=1;}}
void sound_play_secondary_rotating_effect(u16 id){u8 n;volatile State29*p=&audio_manager;if(p->enabled){if(p->cursor1<8||p->cursor1>=11)p->cursor1=8;audio_play_resident_id(id,p->cursor1,1,0);n=p->cursor1+1;p->cursor1=n;if(n>=11)p->cursor1=8;}}
void sound_play_rotating_effect_voice_volume(u16 id){u8 n;volatile State29*p=&audio_manager;if(p->cursor0<4||p->cursor0>=7)p->cursor0=4;audio_play_resident_id(id,p->cursor0,0,1);n=p->cursor0+1;p->cursor0=n;if(n>=7)p->cursor0=4;}