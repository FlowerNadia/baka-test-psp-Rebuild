typedef struct AudioVoice { void (**vt)(void); } AudioVoice;
typedef struct AudioPlayer { u32 pad0[2]; AudioVoice *voice; u8 padC[0x60]; s32 active; u8 pad70[0x44]; s32 config; u32 padB8[2]; s32 format,rate; } AudioPlayer;
typedef struct AudioRequest { void*p; s8 state,mode; s16 pad; void*stream; } AudioRequest;
extern void acssnd_set_fading_flag(AudioPlayer*,s32);
extern void acsfdr_set_volume(void*,s32);
extern void acsfdr_start_fade(void*,s32,s32,s32,s32);
extern void acsfdr_set_start_callback(void*,void*,void*,s32);
extern void acsfdr_set_end_callback(void*,void*,void*,s32);
extern void acssnd_forward_fade_event(void);
void acssnd_begin_fade_in(AudioPlayer*p,AudioRequest*q,s32 n,s32 mode){
void*stream=q->stream;
acssnd_set_fading_flag(p,1);
((void(*)(void*,s32))p->voice->vt[9])(p->voice,1);
p->active=1;
acsfdr_set_volume(stream,-960);
acsfdr_start_fade(stream,p->rate,p->config,n,p->format);
acsfdr_set_start_callback(stream,acssnd_forward_fade_event,p,1);
acsfdr_set_end_callback(stream,acssnd_forward_fade_event,p,4);
q->mode=mode;q->state=2;
}