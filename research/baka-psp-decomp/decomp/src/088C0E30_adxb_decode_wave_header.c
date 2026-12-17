typedef struct {s16 pad0,state;u8 pad4[8];s8 c,d,e,f;s32 rate,x14,x18;s16 x1c,p1e;s32 x20;s16 x24,x26;s32 x28,x2c,x30,x34,x38,x3c,x40,x44,x48,x4c,x50,x54,x58,x5c,x60,x64;u8 p68[0x20];s32 x88,x8c;u8 p90[8];s16 x98,p9a;s32 x9c;} Decode;
extern s32 wave_parse_pcm_chunks(s32,s32,s16*,void*,void*,void*,void*,void*,void*,void*,void*);
s32 adxb_decode_wave_header(Decode*p,s32 a,s32 b){s16 out;s32 r;p->state=1;r=wave_parse_pcm_chunks(a,b,&out,&p->c,&p->d,&p->f,&p->e,&p->x14,&p->x18,&p->rate,&p->x9c);if(r<0)return r;
p->x98=1;p->x1c=0;p->x26=0;p->x24=0;p->x30=0;p->x2c=0;p->x28=0;p->x20=0;
p->x50=p->e;p->x54=p->f;p->x58=p->rate;p->x5c=p->x3c;p->x60=p->x40;p->x64=p->x44;p->x8c=0;p->x88=0;p->x34=0;return out;}