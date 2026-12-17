typedef struct Stream Stream;
typedef struct {char pad[24]; void (*get)(Stream*,s32,s32,void*);void (*release)(Stream*,s32,void*);void (*commit)(Stream*,s32,void*);} Vtbl;
struct Stream {Vtbl *ops;};
typedef struct {s32 data; s32 pad; s32 w,h,fmt,pts,dts,x;} Frame;
typedef struct {char pad[0x38];s32 buf;char pad2[0x14];volatile s32 mode;char pad3[0xC4];s32 fmt,pts,dts,x;char pad4[0x1AC];s32 count;Stream *stream;char pad5[0x10];s32 last,step;} Movie;
extern s32 sceMpegAvcDecodeStop(void*,s32,s32*,s32*);
extern s32 sceMpegAvcDecodeStopYCbCr(void*,s32*,s32*);
extern s32 sceMpegAvcDecodeDetail(void*,void*);
extern void movie_report_error(char*,s32);
extern char D_08950C2C[],D_08950C60[],D_08950C98[];
static inline s32 stop(s32 buf,s32*buffer,s32*got,void*mpeg){return sceMpegAvcDecodeStop(mpeg,buf,buffer,got);}
void movie_drain_avc(Movie *p){
 struct {Frame *frame;u32 size; s32 rest[2];} info;
 s32 detail[16];s32 buffer,got,err,mode,pts;char *error;Stream *s=p->stream;Frame *f;
 s->ops->get(s,0,0x7fffffff,&info);
 if(info.size>=32){
 f=info.frame;
 mode=p->mode;buffer=f->data;
 if(mode!=5){
 err=stop(p->buf,&buffer,&got,(char*)p+0x80);
 if(err){goto stop_error;}
 }else{
 s32 y_result=sceMpegAvcDecodeStopYCbCr((char*)p+0x80,&buffer,&got);
 if(y_result){movie_report_error(D_08950C98,y_result);goto done;}
 }
 goto decoded;
stop_error:movie_report_error(D_08950C2C,err);goto done;
decoded: if(got==1){
 s->ops->commit(s,1,&info);p->count++;
 err=sceMpegAvcDecodeDetail((char*)p+0x80,detail);
 if(err){movie_report_error(D_08950C60,err);return;}
 {s32 w=detail[2],h=detail[3];f->fmt=p->fmt;pts=p->pts;f->w=w;f->h=h;}f->pts=pts;
 if(pts==-1)f->pts=p->last+p->step;
 p->last=f->pts;f->dts=p->dts;f->x=p->x;
 return;
 }
 }
done:s->ops->release(s,0,&info);return;
ycbcr_error:movie_report_error(D_08950C98,err);goto done;
}
