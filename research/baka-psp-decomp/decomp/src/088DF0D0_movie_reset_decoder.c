typedef struct Obj2 Obj2;
typedef struct {u32 pad[5];void (*reset)(Obj2*);u32 pad18[2];void (*put)(Obj2*,s32,void*);} VT2;
struct Obj2 {VT2 *vt;};
typedef struct {u8 pad[8];s32 f8;u8 padc[32];s32 f2c;u8 pad30[44];s32 f5c;u8 pad60[32];u8 mpeg[132];s32 f104;Obj2 *f108;u8 pad10c[156];s32 event;u8 pad1ac[264];s32 f2b4,f2b8,f2bc,f2c0,f2c4,count,f2cc;u8 *data;s32 f2d4;Obj2 *obj; s32 f2dc,f2e0,f2e4,f2e8,f2ec,f2f0,f2f4,f2f8;void *f2fc;s32 f300;} Sound2;
extern char D_08951298[],D_089512CC[];
extern s32 movie_use_decode_server;
extern s32 sceMpegFlushAllStream(void*),sceMpegAvcDecodeFlush(void*);
extern void movie_report_error(char*,s32),movie_audio_set_paused(void*,s32),movie_audio_reset(void*);
extern s32 sceKernelSetEventFlag(s32,u32);
void movie_reset_decoder(Sound2 *p){
s32 ret,i,state;
struct {void *data;s32 size;} chunk;
void *mpeg=p->mpeg;
ret=sceMpegFlushAllStream(mpeg);
if(ret){movie_report_error(D_08951298,ret);return;}
ret=sceMpegAvcDecodeFlush(mpeg);
if(ret){movie_report_error(D_089512CC,ret);return;}
p->f108->vt->reset(p->f108);
p->obj->vt->reset(p->obj);
for(i=0;i<p->count;i++){
chunk.data=p->data+(i<<5);chunk.size=32;
p->obj->vt->put(p->obj,0,&chunk);
}
p->f2d4=0;p->f2e4=0;p->f2e8=0;
if(!movie_use_decode_server)sceKernelSetEventFlag(p->event,0);
state=p->f5c;
p->f2c=0;
if(state==1){movie_audio_set_paused(p->f2fc,0);movie_audio_reset(p->f2fc);p->f300=state;}
p->f2bc=0xfffff;p->f2b4=0;p->f2b8=0;p->f8=0;
}