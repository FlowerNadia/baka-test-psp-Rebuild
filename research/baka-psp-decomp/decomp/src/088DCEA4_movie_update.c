typedef struct InterfaceCE InterfaceCE;
typedef struct VTableCE {void *p[9];s32 (*test)(InterfaceCE*,s32);} VTableCE;
struct InterfaceCE {VTableCE *vt;};
typedef struct ObjCE {s32 active,state,stop;u8 a[80];s32 threaded;u8 b[336];void*stream;u8 c[292];InterfaceCE *interface;u8 d[24];s32 thread;u8 e[4];void*worker;} ObjCE;
extern s32 movie_reader_get_status(void*),movie_reader_is_open(void*),movie_reader_has_error(void*),movie_audio_pending_samples(void*);
extern s32 movie_read_stream_header(ObjCE*),movie_wait_for_preroll(ObjCE*),movie_check_playback_end(ObjCE*);
extern void movie_reset_decoder(ObjCE*),movie_update_noop(void),movie_fill_mpeg_ring(ObjCE*),movie_decode_atrac(ObjCE*),movie_decode_avc(ObjCE*);
extern s32 sceKernelReferThreadStatus(s32,void*);
typedef struct {s32 size;u8 a[36];s32 status;u8 b[64];} ThreadCE;
static inline s32 tryStop(ObjCE *p){ThreadCE ti;
if(movie_reader_get_status(p->stream)==2)return 0;
if(movie_reader_is_open(p->stream)==1)return 0;
if(p->threaded==1){ti.size=108;sceKernelReferThreadStatus(p->thread,&ti);if(ti.status!=16)return 0;}
movie_reset_decoder(p);return 1;
}
void movie_update(ObjCE *p){InterfaceCE *q;s32 *state;
if(!p->active)return;
movie_reader_get_status(p->stream);if(p->stop==1)p->state=6;
state=&p->state;
if(p->state==6){*state=tryStop(p)?0:6;}
switch((u32)p->state){
case 0:case 5:case 6:case 7:break;
case 1:p->state=movie_read_stream_header(p);break;
case 2:p->state=movie_wait_for_preroll(p);break;
case 3:p->state=movie_check_playback_end(p);break;
case 4:{s32 n4;do{
q=p->interface;if(q->vt->test(q,1)!=0){n4=4;break;}
if(p->threaded==1&&movie_audio_pending_samples(p->worker)!=0){n4=4;break;}
if(!tryStop(p)){n4=4;break;}
n4=5;
}while(0);*state=n4;break;}
}
if(movie_reader_has_error(p->stream)==1){p->state=7;}
else{
movie_update_noop();switch((u32)p->state){case 0:case 1:case 5:case 6:case 7:break;case 2:case 3:case 4:movie_fill_mpeg_ring(p);break;}
}
switch((u32)p->state){case 0:case 1:case 5:case 6:case 7:break;case 2:case 3:case 4:movie_decode_atrac(p);movie_decode_avc(p);break;}
}