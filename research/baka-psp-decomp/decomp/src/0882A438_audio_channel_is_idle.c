typedef struct { s32 handle; u8 pad[60]; u8 active; u8 tail[3]; } Slot;
extern struct {Slot slots[12]; u8 pad[288];} audio_manager;
extern s32 acs_get_sound_status(s32);
s32 audio_channel_is_idle(u8 a) { s32 v; if(a<12){v=acs_get_sound_status(*(volatile s32*)((u32)&audio_manager+a*68)); if(v==0)goto yes; goto test;}else { invalid:return 1; } test: if(v==3)goto yes; if(v==4)goto yes; goto no; yes:return 1; no:return 0;}