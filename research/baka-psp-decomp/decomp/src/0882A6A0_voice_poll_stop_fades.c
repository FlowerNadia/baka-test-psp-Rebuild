typedef struct {s32 handle; char pad[64];} SoundSlot;
typedef struct {SoundSlot slots[12]; char pad[0x118];s32 sound,voice;} SoundState;
extern SoundState audio_manager;
s32 acs_get_sound_status(s32); void acs_pause_sound(s32,s32); s32 audio_poll_channel_stop_fade(s32);
s32 audio_channel_get_status(u8 a){if(a<12){char *p=(char *)&audio_manager; s32 offset=a*0x44; return acs_get_sound_status(*(s32 *)((char*)p+offset));}else{return 0;}}
void audio_pause_channel(u8 a,s32 b){s32 valid=a<12; s32 offset=a*0x44; SoundSlot *p=(SoundSlot *)((char *)&audio_manager+offset); if(!valid){s32 i=0;do{acs_pause_sound(p->handle,0);i++;}while(i<12);return;}acs_pause_sound(p->handle,b);}
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
s32 voice_poll_stop_fades(void){s32 t;if(((volatile u8 *)&audio_manager)[0x443]==0){t=audio_poll_channel_stop_fade(2);if(t+audio_poll_channel_stop_fade(3)!=0)return 1;}return 0;}
extern s32 scene_manager; extern s32 scene_reset_hooks; s32 memset(void*,s32,s32);
void scene_manager_init(void *a){s32 *p;s32 t,i;memset(&scene_manager,0,32);if(a){scene_manager=F(a,s32,0);t=F(a,s32,4);F(&scene_manager,s16,6)=t;F(&scene_manager,s16,4)=t;F(&scene_manager,s16,8)=F(&scene_manager,s16,6);F(&scene_manager,s16,10)=F(a,s32,8);F(&scene_manager,s8,27)=-1;i=0;p=&scene_reset_hooks;do{*p=0;i++;p++;}while(i<1);}F(&scene_manager,s32,12)=16;}