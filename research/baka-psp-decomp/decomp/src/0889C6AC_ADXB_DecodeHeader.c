typedef struct Buf {void *data; s32 len; s32 a,b;} Buf;
typedef struct Stream Stream;
typedef struct VT {void *p[6]; void (*get)(Stream*,s32,s32,Buf*); void (*put)(Stream*,s32,Buf*); void (*unget)(Stream*,s32,Buf*);} VT;
struct Stream {VT *vt;};
typedef struct Dec {u8 p[0x98]; u16 fmt,flag;} Dec;
typedef struct Obj {u8 p[4]; Dec *dec; Stream *stream; u8 pad[0x44]; void (*cb)(s32,s32,s32,s32,s32); s32 user; u8 pad2[8]; u8 header[64]; s32 len;} Obj;
extern void sj_split_chunk(Buf*,s32,Buf*,Buf*);
extern s32 adxb_probe_and_decode_header(Dec*,void*,s32);
extern s32 adxb_get_format(Dec*),adxb_get_channel_count(Dec*),adxb_get_sample_rate(Dec*),adxb_get_total_samples(Dec*);
extern void adxb_init_bypass_format(Dec*),adxb_init_format13_defaults(Dec*);
extern s32 adxb_get_allow_unaligned_header(void);
extern void adx_report_error_pair(char*,char*);
extern char D_08949E34[],D_08949E54[];
extern void *libc_copy_bytes(void*,void*,s32);
void ADXB_DecodeHeader(Obj *o) {
 Buf b,t; Stream *s=o->stream; Dec *d=o->dec; s32 n,fmt,a,c,e,f; s32 state; Buf *input=&b;
 s->vt->get(s,1,0xC800,&b);
 if(b.len<=0) {s->vt->put(s,1,&b);return;}
 if(d->flag==0 && (s16)d->fmt!=13) {
 sj_split_chunk(input,0,&t,&b);s->vt->unget(s,0,&t);
 if(b.len<16) {s->vt->put(s,1,&b);return;}
 }
 if((s16)d->flag==0 && (s16)d->fmt!=13) {
 n=adxb_probe_and_decode_header(d,b.data,b.len);if(n==0 || b.len<n){s->vt->put(s,1,&b);return;}
 if(n<0){s->vt->put(s,1,&b);if(!adxb_get_allow_unaligned_header())adx_report_error_pair(D_08949E34,D_08949E54);state=4;goto finish;}
 }else{if((s16)d->fmt!=13)adxb_init_bypass_format(d);else adxb_init_format13_defaults(d);n=0;}
 o->len=n;
 if(o->cb){a=adxb_get_format(d);c=adxb_get_channel_count(d);e=adxb_get_sample_rate(d);f=adxb_get_total_samples(d);o->cb(o->user,a,c,e,f);}
 if(adxb_get_format(d)==4)o->p[3]=1;
 if(adxb_get_format(d)==2){void *dst=o->header;void *src=b.data;s32 len=b.len;libc_copy_bytes(dst,src,len<64?len:64);}
 fmt=adxb_get_format(d);
 if((u32)(fmt-10)<3 || fmt==20 || fmt==15 || fmt==13){s->vt->put(s,1,&b);state=2;goto finish;}
 sj_split_chunk(input,n,input,&t);s->vt->unget(s,0,&b);s->vt->put(s,1,&t);state=2;
finish:o->p[1]=state;
}