typedef struct ObjCC ObjCC;
typedef struct {void *a,*b,*c;void(*destroy)(ObjCC*);} VTCC;
struct ObjCC{VTCC *vt;};
typedef struct {u8 p[0x48];ObjCC *obj;} SubCC;
typedef struct {
s32 active;u8 p4[0x58];s32 kind;u8 p60[0x20];s32 mpeg;u8 ring[0x84];ObjCC*obj108;s32 stream10c,stream110,buf114;u8 p118[0x90];s32 event,thread;void *obj1b0;u8 p1b4[0x124];ObjCC*obj2d8;u8 p2dc[0x18];s32 thread2f4;u8 p2f8[4];SubCC*sub2fc;u8 p300[0x1c];void*obj31c;
} HandleCC;
extern volatile s32 movie_player_count;extern s32 movie_use_decode_server;extern char D_08950AC4[];
extern s32 movie_get_status(HandleCC*);
extern void movie_report_error(char*,...);
extern void sceMpegFreeAvcEsBuf(void*,s32),sceMpegUnRegistStream(void*,s32),sceMpegDelete(void*),sceMpegRingbufferDestruct(void*);
extern void sceKernelDeleteEventFlag(s32),sceKernelDeleteThread(s32);
extern void movie_audio_destroy_sync(SubCC*),movie_reader_destroy(void*),lsc_stop(void*),lsc_destroy(void*);
void movie_destroy(HandleCC*p){
s32 state;
--movie_player_count;
if(movie_player_count==0){
state=movie_get_status(p);
if(state!=0){if(__builtin_expect(state!=3,1)){movie_report_error(D_08950AC4,movie_get_status(p));return;}}
{
p->active=0;
if(p->kind==1){if(p->sub2fc->obj)p->sub2fc->obj->vt->destroy(p->sub2fc->obj);movie_audio_destroy_sync(p->sub2fc);sceKernelDeleteThread(p->thread2f4);}
if(p->buf114)sceMpegFreeAvcEsBuf(&p->mpeg,p->buf114);
if(p->stream10c)sceMpegUnRegistStream(&p->mpeg,p->stream10c);
if(p->kind==1){if(p->stream110)sceMpegUnRegistStream(&p->mpeg,p->stream110);}
sceMpegDelete(&p->mpeg);sceMpegRingbufferDestruct(p->ring);
if(movie_use_decode_server==0){sceKernelDeleteEventFlag(p->event);sceKernelDeleteThread(p->thread);}
if(p->obj2d8)p->obj2d8->vt->destroy(p->obj2d8);
if(p->obj31c){lsc_stop(p->obj31c);lsc_destroy(p->obj31c);}
if(p->obj1b0)movie_reader_destroy(p->obj1b0);
if(p->obj108)p->obj108->vt->destroy(p->obj108);
}
}
}