typedef struct {u8 pad[6];u8 flag;u8 pad7;void *handle;u8 padC[0x1b8];s32 index;u8 pad1C8[0xb8];s32 offset; s32 count; f32 time; s32 total;} CAB;
extern s32 aix_demux_get_phrase_count(void*);
extern void aix_demux_get_phrase_samples_and_rate(void*,s32,s32*,s32*);
extern f32 D_08956FD0;
s32 aixp_resolve_start_phrase(CAB*p) {
 s32 result=-1,i,acc; f32 one;
 struct {f32 t,dt; s32 size,rate;} w;
 if(p->count>0){
 p->offset=p->count;
 for(i=0;i<aix_demux_get_phrase_count(p->handle);i++){
 aix_demux_get_phrase_samples_and_rate(p->handle,i,&w.size,&w.rate);
 if(p->offset<w.size) {
 result=i;p->total+=p->count;break;
 }
 p->offset-=w.size;
 }
 }else{
 f32 t=p->time;
 if(t!=0.0f) {
 one=D_08956FD0;acc=0;w.t=t;
 for(i=0;i<aix_demux_get_phrase_count(p->handle);i++){
 w.dt=0.0f;
 aix_demux_get_phrase_samples_and_rate(p->handle,i,&w.size,&w.rate);
 {f32 tmp=(f32)w.rate; if(w.rate) {f32 inv=one/tmp; w.dt=(f32)w.size*inv; tmp=0.0f;}}
 {t=w.t-w.dt;
 if(w.t<w.dt) {
 result=i;p->offset=(s32)(w.t*(f32)w.rate);
 p->total+=acc+p->offset;break;
 }
 w.t=t;acc+=w.size;}
 }
 }else result=p->index;
 }
done:
 if(p->offset) p->flag=1; else p->flag=0;
 return result;
}