#define W(p,o) (*(s32*)((u8*)(p)+(o)))
#define P(p,o) (*(void**)((u8*)(p)+(o)))
typedef struct Stream Stream;typedef struct SVT{void(*pad[9])(void);u32(*query)(Stream*,s32);}SVT;struct Stream{SVT*vt;};
s32 sceMpegRingbufferAvailableSize(void*);s32 sceKernelSetEventFlag(s32,u32);s32 movie_audio_queued_slots(void*);s32 movie_reader_get_status(void*);extern s32 movie_use_decode_server[];
s32 movie_wait_for_preroll(void*p){Stream*s=P(p,0x2D8);s32 r;s32 n=s->vt->query(s,1)>>5;if(n>0){if(sceMpegRingbufferAvailableSize((u8*)p+0x84)==0||movie_reader_get_status(P(p,0x1B0))==3){if(W(p,0x5C)!=1||movie_audio_queued_slots(P(p,0x2FC))!=0){if(!movie_use_decode_server[0])sceKernelSetEventFlag(W(p,0x1A8),1);r=3;}else r=2;}else r=2;}else r=2;return r;}