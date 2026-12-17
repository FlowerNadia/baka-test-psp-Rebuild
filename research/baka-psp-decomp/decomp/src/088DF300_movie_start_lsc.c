typedef struct {s32 u0;volatile s32 state;u8 pad8[0x18];s32 start,current;u8 pad28[0x34];s32 mode;u8 pad60[0x14C];s32 thread;u8 pad1b0[0x124];s32 u2d4;u8 pad2d8[0xC];s32 u2e4,u2e8;u8 pad2ec[8];s32 thread2;u8 pad2f8[4];s32 sub;u8 pad300[0xC];s32 u30c;volatile s32 u310;u8 pad314[4];s32 u318,handle,u320,u324;} Playback;
extern s32 movie_get_status(void*);
extern void movie_report_error(const char*,s32);
extern char D_08951300[];
extern s32 movie_use_decode_server;
extern void lsc_start(s32),lsc_set_paused(s32,s32),movie_audio_reset(s32);
extern s32 sceKernelStartThread(s32,u32,void*);
void movie_start_lsc(Playback *p){
s32 status=movie_get_status(p);
if((status!=0)&(status!=3)){movie_report_error(D_08951300,status);return;}
p->u320=1;p->u324=0;
lsc_start(p->handle);lsc_set_paused(p->handle,0);
if(p->mode==1){movie_audio_reset(p->sub);sceKernelStartThread(p->thread2,4,&p->sub);}
if(!movie_use_decode_server)sceKernelStartThread(p->thread,4,&p);
p->state=1;p->u2d4=0;p->u2e4=0;p->u2e8=0;p->u30c=0;p->current=p->start;p->u318=p->start;p->u310=1;
}