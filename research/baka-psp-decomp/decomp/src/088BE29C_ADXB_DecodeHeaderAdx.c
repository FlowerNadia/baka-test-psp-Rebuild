typedef struct {
s16 f0,state;s32 f4;void *decoder;s8 format,bits,channels,frame;
s32 block,rate,data;s16 mode;u8 pad1e[2];s32 f20;s16 f24,f26;s32 f28,f2c,f30,f34,f38,f3c,f40,f44;u8 pad48[8];s32 saved[6];u8 pad68[32];s32 f88,f8c;u8 pad90[8];s16 f98;u8 pad9a[30];s32 ahx;u8 padbc[8];s32 fc4;u8 fc8[16];s16 fd8,fda;u8 paddc[2];u8 fde,fdf;
} Decoder6;
extern s32 adxb_allow_unaligned_header;
extern void (*adxb_ahx_header_key_callback)(s32,s16*);
extern char D_0894DD98[],D_0894DDB8[],D_0894DDD8[],D_0894DDFC[];
extern void adx_report_error_pair(char*,char*);
extern s32 adx_parse_base_header(s32,s32,s16*,s8*,s8*,s8*,s8*,s32*,s32*,s32*);
extern s32 adx_read_version_bytes(s32,s32,u8*,u8*),adxb_resolve_decode_key(Decoder6*,s32,s16*,s16*,s16*),adx_read_highpass_frequency(s32,s32,s16*),adx_read_predictor_history(s32,s32,void*,void*);
extern void adx_decode_job_set_key(void*,s16,s16,s16),adx_decode_job_set_filter(void*,s32,s16),adx_decode_job_set_history(void*,void*,void*);
extern void adx_parse_loop_record(s32,s32,s32*,s16*,s16*,s32*,s32*,s32*,s32*),adx_parse_ainf_chunk(s32,s32,s32*,void*,s16*,s16*);
s16 ADXB_DecodeHeaderAdx(Decoder6 *p,s32 a,s32 b){
struct {s16 header;u8 pad2[14];s32 loop0[4],loop1[4];s16 normal[3];u8 pad36[10];s16 ahx[4];} loc;
s16 result;
if((a&1)&&!adxb_allow_unaligned_header){adx_report_error_pair(D_0894DD98,D_0894DDFC);return -1;}
p->state=1;
if(adx_parse_base_header(a,b,&loc.header,&p->format,&p->bits,&p->frame,&p->channels,&p->rate,&p->data,&p->block)<0)return 0;
if(p->format>=5){
if(!p->ahx){adx_report_error_pair(D_0894DDB8,D_0894DDD8);return -1;}
p->bits=8;p->frame=p->channels*192;p->block=96;p->f98=10;
p->mode=0;p->f24=0;p->f26=0;p->f20=0;p->f28=0;p->f2c=0;p->f30=0;p->f34=0;p->f88=0;
if(adx_read_version_bytes(a,b,&p->fde,&p->fdf)<0)return 0;
loc.ahx[0]=0;
if(adxb_resolve_decode_key(p,p->data,&loc.ahx[1],&loc.ahx[2],&loc.ahx[3])<0)return -1;
if(adxb_ahx_header_key_callback)adxb_ahx_header_key_callback(p->ahx,loc.ahx);
}else{
if(adx_read_version_bytes(a,b,&p->fde,&p->fdf)<0)return 0;
if(adxb_resolve_decode_key(p,p->data,&loc.normal[0],&loc.normal[1],&loc.normal[2])<0)return -1;
adx_decode_job_set_key(p->decoder,loc.normal[0],loc.normal[1],loc.normal[2]);
if(adx_read_highpass_frequency(a,b,&p->mode)<0)return 0;
if(adx_read_predictor_history(a,b,loc.loop0,loc.loop1)<0)return 0;
adx_decode_job_set_filter(p->decoder,p->rate,p->mode);
adx_decode_job_set_history(p->decoder,loc.loop0,loc.loop1);
adx_parse_loop_record(a,b,&p->f20,&p->f24,&p->f26,&p->f28,&p->f2c,&p->f30,&p->f34);
adx_parse_ainf_chunk(a,b,&p->fc4,p->fc8,&p->fd8,&p->fda);
p->f98=0;
}
p->saved[0]=p->channels;p->saved[1]=p->frame;p->saved[2]=p->block;p->saved[3]=p->f3c;p->saved[4]=p->f40;p->saved[5]=p->f44;p->f8c=0;
return loc.header;
}