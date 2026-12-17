typedef struct {s32 handle; u8 pad[48]; u16 current,previous; s16 volume; u8 pad3A[2]; u8 enabled,active; u8 pad3E[6];} AudioEntry;
typedef struct {u8 pad[10]; u16 count;} AudioLimits;
typedef struct {AudioEntry ent[12]; AudioLimits *limits; s32 data334,data338;} AudioState;
typedef struct {s32 pad[4]; s32 busy; s32 rest[6];} AudioConfig;
extern volatile AudioState audio_manager; extern AudioConfig audio_channel_configs[];
#define F(o,t) (*(t*)((u8*)&audio_manager+(o)))
s32 audio_lookup_channel_volume(s32,u8);
void acs_set_output_volume(s32,s32);
void acs_start_memory_index(s32,s32,s32);
static inline void apply2(s16 vol,s32 channel) {

 if(channel<12 && (s16)vol>=-960 && (s16)vol<=0) acs_set_output_volume(audio_manager.ent[channel].handle,(s16)vol);
}
void audio_play_resident_id(s32 a,s32 b,s32 c,s32 d) {
 s32 id=a&65535, ch=b&255, kind=c&255, flag=d&255; volatile AudioEntry *p; s32 v;
 if(kind==0 && id>=((AudioLimits*)((u8*)audio_manager.limits+ch*4))->count) return;
 if(kind==1 && id>=F(0x442,u8)) return;
 if(ch<4 || ch>=12) return;
 p=&audio_manager.ent[ch];
 if(!p->active) return;
 if(flag==0 && !p->enabled) return;
 if(flag==1 && !F(0xC4,u8)) return;
 if(audio_channel_configs[ch].busy) return;
 if(flag==1) v=audio_lookup_channel_volume(2,F(0xC4,u8));
 else v=audio_lookup_channel_volume(ch,p->enabled);
 p->volume=v;
 apply2(v,ch&255);
 if(kind==1) acs_start_memory_index(p->handle,F(0x338,s32),id);
 else acs_start_memory_index(p->handle,F(0x334,s32),id);
 p->previous=p->current; p->current=id;
}