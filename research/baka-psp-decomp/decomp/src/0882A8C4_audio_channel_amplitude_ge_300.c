typedef struct {s32 handle;char pad[44];s32 active;char tail[16];} Slot;
extern char audio_manager[];
extern s32 acs_get_sound_status(s32),acs_api_sound_get_active_adxt(s32),adxt_query_amplitude2(s32,s32,s32,s32*);
s32 audio_channel_amplitude_ge_300(u8 a){s32 n;if(a<12){volatile s32 *p=(volatile s32 *)((u32)audio_manager+((a<<6)+(a<<2)));if(p[12] && acs_get_sound_status(p[0])==2 && adxt_query_amplitude2(acs_api_sound_get_active_adxt(p[0]),0,0,&n)>=300)return 1;}return 0;}