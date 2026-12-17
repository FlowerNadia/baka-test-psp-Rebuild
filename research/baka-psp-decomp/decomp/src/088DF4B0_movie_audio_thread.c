typedef struct {s32 audio; s32 pad; s32 event; char gap[0x44]; s32 state;} Worker;
typedef struct {u32 size; char gap[40]; u32 bits; char tail[4];} EventInfo;
extern s32 movie_audio_output_iterations,movie_audio_wait_iterations;
extern s32 sceKernelWaitEventFlag(s32,u32,s32,u32*,void*);
extern s32 sceKernelReferEventFlagStatus(s32,EventInfo*);
extern void sceKernelDelayThread(s32);
extern void sceKernelExitThread(s32);
extern void movie_audio_queue_pcm(Worker*);
extern s32 movie_audio_ready_bytes(Worker*);
extern s32 movie_audio_pending_samples(Worker*);
extern s32 movie_audio_output_chunk(Worker*);
extern s32 audio_get_channel_rest_length(s32);
s32 movie_audio_thread(s32 arg,Worker** ptr) {
 EventInfo info; u32 output[4]; Worker* w=*ptr;
 sceKernelWaitEventFlag(w->event,1,1,output,0);
 for(;;) {
 info.size=52;
 sceKernelReferEventFlagStatus(w->event,&info);
 if((info.bits&3)==3) {
 if(!movie_audio_pending_samples(w) || w->state==1) { for(;;) {
 if(!audio_get_channel_rest_length(w->audio)) {sceKernelExitThread(0);return 0;}
 sceKernelDelayThread(1000);
 }}
 }
 movie_audio_queue_pcm(w);
 if(movie_audio_ready_bytes(w)<512 || w->state!=0) {++movie_audio_wait_iterations;sceKernelDelayThread(500);}
 else {movie_audio_output_chunk(w);++movie_audio_output_iterations;}
 }
}