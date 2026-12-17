#define W(p,o) (*(s32*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
void movie_audio_get_clock(void*,volatile s32*,volatile s32*);
s32 movie_get_status(void*);void movie_audio_signal_start(void*);void movie_audio_set_paused(void*,s32);
void movie_tick_clock(void*p){volatile s32 a,b;if(!W(p,0))return;if(W(p,0x5C)==1){movie_audio_set_paused(P(p,0x2FC),W(p,0x2C));movie_audio_get_clock(P(p,0x2FC),&a,&b);*(volatile s32*)((u8*)p+0x30C)=a;*(volatile s32*)((u8*)p+0x310)=b;}if(movie_get_status(p)==2){if(W(p,0x2C)==0||W(p,0x24)<-1){W(p,0x24)++;if(W(p,0x5C)==1&&W(p,0x24)==0)movie_audio_signal_start(P(p,0x2FC));}}}