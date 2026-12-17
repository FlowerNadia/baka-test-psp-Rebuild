typedef struct {s32 p;u32 size;s32 a,b,c,d,flags,e,f,g,h,i;s16 j,k;s32 l,m,n;} Audio;
extern Audio audio_mixer_voices[];s32 audio_get_voice_active(u32);
s32 audio_configure_voice(u32 id,s32 p,u32 size,s32 flags){
volatile Audio *a;
if(id>=8)return 0x80440005;
if(size>0x1800000)return 0x80440007;
if(audio_get_voice_active(id))return 0x80440009;
if(!(flags&0x400)){
if(!p)return 0x80440006;
if(!size)return 0x80440007;
a=(Audio*)((id<<6)+(u32)audio_mixer_voices);
a->p=p;a->size=size;a->flags=flags;a->b=0x1000;a->m=0x70;a->n=0;a->f=0;a->e=0;a->a=0x1000;a->j=0;a->k=0;a->h=0;a->i=0;a->g=0;a->c=0;a->d=0;
}else{
if(p)return 0x80440006;
if(size)return 0x80440007;
a=(Audio*)((id<<6)+(u32)audio_mixer_voices);
a->flags=flags;a->b=0x1000;a->m=0x70;a->n=0;a->p=0;a->size=0;a->f=0;a->e=0;a->a=0x1000;a->j=0;a->k=0;a->h=0;a->i=0;a->g=0;a->c=0;a->d=0;
}
return 0;
}
