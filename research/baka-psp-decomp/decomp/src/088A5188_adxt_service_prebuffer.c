typedef struct {void *data;s32 size;s32 pad[2];} Chunk7;
typedef struct Channel7 Channel7;
typedef struct {u8 pad[0x18];void (*get)(Channel7*,s32,s32,Chunk7*);void *unused;void (*put)(Channel7*,s32,Chunk7*);} VT7;
struct Channel7 {VT7 *vt;};
typedef struct {u8 a;s8 state;u8 pad2[2];s32 dev;u8 pad8[4];void *handle;u8 pad10[8];Channel7 *ch[12];s32 amount;u8 pad4c[0x24];s8 active,pending,stop;u8 pad73[0x29];s32 zero,stamp;} Obj7;
extern s32 adxt_tick_count;
extern s32 adx_output_get_buffered_samples(void*),adx_output_get_free_samples(void*),adxsjd_get_samples_per_block(s32),adxsjd_get_state(s32),adxt_GetNumChan(Obj7*);
extern void adx_output_set_silence_fill_mode(void*,s32);
extern void *memset(void*,int,unsigned int);
void adxt_service_prebuffer(Obj7 *p){
 void *handle=p->handle;s32 dev=p->dev; s32 n,end,need,count,bytes,i;Chunk7 chunk;Channel7 *ch;
 n=adx_output_get_buffered_samples(handle);end=adx_output_get_free_samples(handle);
 need=p->amount<8192?p->amount:8192;
 if(n>=need||adxsjd_get_samples_per_block(dev)>=end||adxsjd_get_state(p->dev)==3){
  if(!p->active){
   if(!p->stop){adx_output_set_silence_fill_mode(handle,1);p->zero=0;p->stamp=adxt_tick_count;}
   p->state=3;
  }
  p->pending=1;
 }
 if(adxsjd_get_state(p->dev)!=3)return;
 count=adxt_GetNumChan(p);bytes=p->amount*count*2;
 for(i=0;i<count;i++){
  ch=p->ch[i];ch->vt->get(ch,0,bytes,&chunk);memset(chunk.data,0,chunk.size);ch->vt->put(ch,1,&chunk);
 }
}