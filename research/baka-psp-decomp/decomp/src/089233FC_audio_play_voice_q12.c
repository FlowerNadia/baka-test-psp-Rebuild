typedef struct {s32 active;u32 pad;u32 x,y;u32 pad10[2];u32 flags;s32 busy;u32 a20,a24,a28,a2c;u16 a30,a32;u32 tail[3];} Audio;
extern Audio audio_mixer_voices[],audio_pending_voices[];
extern s32 audio_mixer_event_id;
s32 sceKernelSetEventFlag(s32,u32);
static __inline__ s32 check_active(u32 id){Audio *p=&audio_mixer_voices[id];if(!p->active && !(p->flags&0x400))return 0x80440006;return 0;}
s32 audio_play_voice_q12(u32 id,u32 x,u32 y){
 Audio *a,*b;
 if(id>=8) return 0x80440005;
 if(x>4096) return 0x8044000A;
 if(y>4096) return 0x8044000A;
 if(check_active(id)!=0) return 0x80440006;
 a=&audio_mixer_voices[id];
 if(a->busy){
  b=&audio_pending_voices[id];
  b->x=x;
  b->y=y;
  b->a2c=0;
  b->a20=0;
  b->a30=0;
  b->a32=0;
  b->a28=0;
  b->busy=1;
  a->flags|=0x110000;
 }else{
  a->x=x;
  a->y=y;
  a->a2c=0;
  a->a20=0;
  a->a30=0;
  a->a32=0;
  a->a28=0;
  a->busy=1;
  sceKernelSetEventFlag(audio_mixer_event_id,1);
 }
 return 0;
}