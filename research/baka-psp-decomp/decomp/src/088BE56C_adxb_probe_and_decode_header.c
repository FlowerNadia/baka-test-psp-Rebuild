typedef struct {u8 pad[0xc4];s32 a,b,c,d,e;s16 f,g,h;} Obj;
s32 ADXB_DecodeHeaderAdx(Obj*,u8*,s32);s32 adxb_decode_spsd_header(Obj*,u8*,s32);s32 adxb_decode_wave_header(Obj*,u8*,s32);s32 aiff_init_decoder(Obj*,u8*,s32);s32 au_init_decoder(Obj*,u8*,s32);
s32 spsd_has_magic(u8*);s32 wave_has_riff_header(u8*);s32 aiff_probe_header(u8*);s32 au_probe_header(u8*);
s32 adxb_probe_and_decode_header(Obj*p,u8*s,s32 n){
p->a=0;p->f=0;p->g=-128;p->h=-128;p->b=0;p->c=0;p->d=0;p->e=0;
if(((s[0]<<8)|s[1])==0x8000)return ADXB_DecodeHeaderAdx(p,s,n);
if(spsd_has_magic(s))return adxb_decode_spsd_header(p,s,n);
if(wave_has_riff_header(s))return adxb_decode_wave_header(p,s,n);
if(aiff_probe_header(s))return aiff_init_decoder(p,s,n);
if(au_probe_header(s))return au_init_decoder(p,s,n);
return -1;
}