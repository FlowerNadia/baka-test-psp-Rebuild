typedef struct Buf {void *data;s32 len;s32 a,b;} Buf;
typedef struct Stream Stream;
typedef struct VT {void *p[6];void (*get)(Stream*,s32,s32,Buf*);void (*put)(Stream*,s32,Buf*);void (*unget)(Stream*,s32,Buf*);s32 (*size)(Stream*,s32);} VT;
struct Stream {VT *vt;};
typedef struct Dec {u8 pad[0x98];u16 fmt,flag;} Dec;
typedef struct Obj {s8 state0,state1,state2,flag;Dec *dec;Stream *stream;Stream *output;s32 f10;Buf buf;s32 f24,f28,f2c,f30,total,f38,limit,position,f44;void(*cb)(s32);s32 user;u8 pad50[0x54];s32 trailing;} Obj;
extern s32 adxsjd_get_samples_per_block(Obj*),adxsjd_get_total_samples(Obj*),adxsjd_get_pcm_length_override(Obj*);
extern s32 adxb_get_format(Dec*),adxb_get_channel_count(Dec*),adxb_get_format_bps(Dec*);
extern void adxb_set_input_chunk(Dec*,void*,s32),adxb_request_decode(Dec*);
extern s32 adx_parse_end_marker(void*,s32,s16*);
extern void sj_split_chunk(Buf*,s32,Buf*,Buf*);
extern void adx_report_error_pair(char*,char*);
extern char D_08949E78[],D_08949E9C[];
void adxsjd_decexec_start(Obj *arg0);
static inline u16 swap_header(void*p){s32 v=*(s16*)p;return __builtin_allegrex_ext(v,8,8)|(v<<8);}
void adxsjd_decexec_start(Obj *o){
 s16 header[8];Buf tmp; s32 stop=0; Dec*d=o->dec;Stream*s=o->stream;Buf*b;s32 end,need,fmt,channels,i,len; s8 *data;
 if(o->limit>=0 && o->position>=o->limit && o->cb)o->cb(o->user);
 if(o->flag==1 && s->vt->size(s,1)==0){o->state1=3;return;}
 b=&o->buf;s->vt->get(s,1,0x7fffffff,b);
 if(adxb_get_format(d)==0 && o->buf.len>=4 && swap_header(o->buf.data)==0x8001){
 o->state1=3;
 if(adx_parse_end_marker(o->buf.data,o->buf.len,header)==0){
 if(o->buf.len<header[0]){s->vt->put(s,1,b);return;}
 sj_split_chunk(b,header[0],b,&tmp);s->vt->unget(s,0,b);s->vt->put(s,1,&tmp);
 }
 if(o->trailing){s32 found;do{
 s->vt->get(s,1,0x7fffffff,b);len=o->buf.len;i=0;if(len==0)return;
 while(i<len){if(((s8*)o->buf.data)[i]!=0)break;i++;}found=i<len;
 sj_split_chunk(b,i,b,&tmp);s->vt->unget(s,0,b);s->vt->put(s,1,&tmp);
 }while(!found);}
 return;
 }
 end=adxsjd_get_total_samples(o);
 if(o->total>=end){
 fmt=adxb_get_format(d);
 if(fmt!=1 || adxsjd_get_pcm_length_override(o)!=fmt){o->state1=3;s->vt->put(s,1,b);return;}
 }else if(adxb_get_format(d)==10){
 if(o->total>0 && o->total+0x240>=end)stop=1;
 if(end<=0)stop=1;
 if(stop){o->state1=3;s->vt->put(s,1,b);return;}
 }
 need=adxsjd_get_samples_per_block(o);
 if(o->output->vt->size(o->output,0)/2<need){s->vt->put(s,1,b);return;}
 if(adxsjd_get_pcm_length_override(o)!=1 && adxb_get_format(d)==1){
 if(adxb_get_format_bps(d)==16){
 channels=adxb_get_channel_count(o->dec);need=o->buf.len/channels/2;
 if(end<o->total+need){
 sj_split_chunk(b,(end-o->total)*channels*2,b,&tmp);s->vt->put(s,1,&tmp);
 }
 }else adx_report_error_pair(D_08949E78,D_08949E9C);
 }
 if(adxb_get_format(d)==10)s->vt->put(s,1,b);
 adxb_set_input_chunk(d,o->buf.data,o->buf.len);adxb_request_decode(d);
}