typedef struct {s32 a,b,c,d,e;s8 f;u8 pad[3];s32 g,h,i,j;} AudioParams;
typedef struct {AudioParams params;u8 index,mode,pad[2];} AudioConfig;
typedef struct {s32 handle;AudioParams params;s32 buffer,aux;u16 a,b,c,pad;u8 index,active,zero,mode;s32 tail;} AudioSlot;
typedef s32 (*AllocAudio)(s32,s32);
extern AudioSlot audio_manager[];extern volatile AudioConfig audio_channel_configs[];extern AllocAudio game_heap_api[];
extern void memset(void*,s32,s32),mute_audio_slot_voices(s32),audio_reset_channel_fades(s32),adxt_set_amplitude_work(s32,s32,s32),acs_set_output_volume(s32,s32),acs_api_sound_attach_ahx(s32);
extern s32 acs_calc_sound_work_size(AudioParams*),acs_create_sound(AudioParams*,s32,s32),adxt_calc_amplitude_work_size(s32),acs_api_sound_get_adxt(s32,s32);
extern s16 audio_lookup_channel_volume(s32,u8);
void audio_setup_channel(s32 a,s32 b){
s32 id=a&255,flag=b&255,size;AudioSlot *p;AudioParams *q;volatile AudioConfig *cfg;
if(id<12){
{AudioSlot *base=audio_manager;p=(AudioSlot*)((u32)base+id*68);}q=&p->params;memset(q,0,40);
cfg=&audio_channel_configs[id];
p->params.a=cfg->params.a;p->params.b=cfg->params.b;p->params.c=cfg->params.c;p->params.d=cfg->params.d;p->params.e=cfg->params.e;p->params.f=cfg->params.f;p->params.g=cfg->params.g;p->params.i=cfg->params.i;p->params.h=cfg->params.h;p->params.j=cfg->params.j;
size=acs_calc_sound_work_size(q);
if(flag==0)p->buffer=game_heap_api[1](size,0);
p->handle=acs_create_sound(q,p->buffer,size);
if(id==2){size=adxt_calc_amplitude_work_size(1);if(flag==0)p->aux=game_heap_api[1](size,0);adxt_set_amplitude_work(acs_api_sound_get_adxt(p->handle,0),p->aux,size);}
if(p->params.i==1)acs_api_sound_attach_ahx(p->handle);
if(flag==0){p->a=65535;p->b=65535;p->index=cfg->index;p->c=audio_lookup_channel_volume(id,cfg->index);p->active=1;p->zero=0;p->mode=cfg->mode;}
mute_audio_slot_voices(id);
{ s32 temp=id&255;if(temp<12)acs_set_output_volume(((AudioSlot*)((u32)audio_manager+temp*68))->handle,-960);}
audio_reset_channel_fades(id);
}
}