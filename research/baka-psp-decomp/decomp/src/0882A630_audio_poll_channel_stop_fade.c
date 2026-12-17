typedef struct { s32 handle; u8 pad[60]; u8 active; u8 tail[3]; } Slot;
extern volatile Slot audio_manager[];
extern s32 acs_api_sound_get_fading_flag(s32);
extern s32 acs_get_sound_status(s32);
s32 audio_channel_is_fading(s32 a);
void voice_set_stop_wait_bypass(s32 a) { ((u8*)audio_manager)[0x443] = (u8)(a & 255); }
s32 audio_poll_channel_stop_fade(s32 a) { volatile Slot *p; a &= 255; p=audio_manager; p+=a; if(p->active) { if(!audio_channel_is_fading(a))p->active=0; return p->active!=0; } return 0; }
s32 audio_channel_is_fading(s32 a) { a &= 255; if(a<12) return acs_api_sound_get_fading_flag(audio_manager[a].handle)!=0; return 0; }
s32 audio_channel_is_idle(s32 a) { s32 v; a &=255; if(a<12) { v=acs_get_sound_status(audio_manager[a].handle); if(v!=0) { if(v==3||v==4)return 1; return 0; } return 1; } return 1; }
