typedef struct{ volatile s32 handle;u8 p0[0x30];u16 current,previous;u8 p1[4];u8 mode,active;u8 p2[2];u8 flag;u8 p3[3];} Slot294;
typedef struct{Slot294 slots[12];u16*volatile config;u8 pad[0x110];volatile s32 bank;s32 pad2,last;} State294;
typedef struct{u8 pad[16];s32 enabled;u8 rest[24];} Info294;
extern State294 audio_manager;
extern Info294 audio_channel_configs[12];
extern char audio_sound_archive_name[],audio_voice_archive_name[];
extern s32 audio_resolve_stream_id(s32,u16*,u16*);
extern void audio_reset_channel_fades(s32),acs_pause_sound(s32,s32),acs_set_output_volume(s32,s32),acssnd_start_by_id(s32,char*,u16);
extern s32 audio_lookup_channel_volume(s32,s32);
static inline void setvolume294(s32 a,s32 b){s32 n=a&255;s16 v=b;if(n<12&&v>=-960&&v<=0){State294*base=&audio_manager;Slot294*slot=&base->slots[n];acs_set_output_volume(slot->handle,v);}}
u8 audio_play_stream_id(s32 arg0,s32 arg1,s32 arg2){
s32 id=arg0&255;
s32 original=arg1&65535;
s32 force=arg2&255;
u16 value=original;
State294*pool=&audio_manager;
Slot294*p=&pool->slots[id];
char*name;
u8 level;
if(!(force||p->mode)||!p->active||audio_channel_configs[id].enabled!=1)goto done;
if(pool->bank!=pool->config[0])goto other;
if(id!=2)goto standard;
if(!audio_resolve_stream_id(id,&value,pool->config+0x24))goto done;
play:
audio_reset_channel_fades(id);acs_pause_sound(p->handle,0);
name=audio_sound_archive_name;
if(pool->bank==pool->config[1])goto voice;
goto submit;
standard:
if(audio_resolve_stream_id(id,&value,pool->config+id*2+4))goto play;
done:return 1;
other:
if(pool->bank==pool->config[1])goto standard2;
if(!audio_resolve_stream_id(id,&value,pool->config+0x26))goto done;
goto play;
standard2:
if(!audio_resolve_stream_id(id,&value,pool->config+id*2+4))goto done;
goto play;
voice:name=audio_voice_archive_name;
submit:
acssnd_start_by_id(p->handle,name,value);
level=7;if(!force)level=p->mode;
setvolume294(id,(s16)audio_lookup_channel_volume(id,level));
p->previous=p->current;p->current=original;p->flag=0;pool->last=pool->config[1];
return 1;
}
