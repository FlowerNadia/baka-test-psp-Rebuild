typedef struct { s32 handle; u8 pad[60]; u8 active; u8 tail[3]; } Slot;
extern struct {Slot slots[12]; u8 pad[288];} audio_manager;
extern s32 acs_api_sound_get_fading_flag(s32);
extern s32 acs_get_sound_status(s32);
s32 audio_channel_is_fading(u8 a);
void voice_set_stop_wait_bypass(u8 a) { ((volatile u8*)&audio_manager)[0x443] = a; }
s32 audio_poll_channel_stop_fade(u8 a) { Slot *p=(Slot *)((u32)&audio_manager + a * 68); if(p->active) { if(!audio_channel_is_fading(a))p->active=0; return p->active!=0; } return 0; }
s32 audio_channel_is_fading(u8 a) { if(a<12) {if(acs_api_sound_get_fading_flag(*(volatile s32 *)((u32)&audio_manager + a * 68)))return 1;else return 0;} return 0; }
s32 audio_channel_is_idle(u8 a) { s32 v; if(a<12){v=acs_get_sound_status(*(volatile s32*)((u32)&audio_manager+a*68)); if(v==0)goto yes; goto test;}return 1; test: if(v==3||v==4)goto yes;return 0; yes:return 1;}