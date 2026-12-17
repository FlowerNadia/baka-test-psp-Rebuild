static inline void adx_align_work(void *work,s32 size,u8 **aligned,s32 *remain){u32 a=(u32)work+63;a &= ~63u;*aligned=(u8*)a;*remain=size-(*aligned-(u8*)work);}
typedef struct AdxHandle{
s8 active;u8 a1,a2,channels;
void *player,*stream,*chain,*buffer;s32 status;void *outputs[2];
u8 *work;s32 size,headerSize;u8 *samples;s32 sampleSize,stride,rate;
s16 blocks,threshold,zero40,volume[2],zero46;u8 p48[12];
s32 v54,v58,v5c;s16 v60;u16 pad62;s32 v64;s16 v68,v6a;u8 flag6c,flag6d;u8 p6e[4];u8 flag72;u8 p73[21];s32 v88;u8 p8c[8];void *decoder;u8 p98[20];void *end;u8 pB0[20];
} AdxHandle;
extern AdxHandle adxt_handle_pool[16];extern s32 adxt_default_server_frequency;extern f32 D_08956FB8[];
extern char D_0894A670[],D_0894A6A0[],D_0894A6CC[];
void memset(void*,s32,s32);
void *sjrbf_create(void*,s32,s32);void *adxstmf_create(void*,s32);
void *adxsjd_create(void*,s32,void**);void *adx_output_create(void**,s32);
void *lsc_create(void*);void lsc_set_stream_handle(void*,void*);
void adx_lock_type_1(void);void adx_unlock_type_1(void);void adx_report_error(char*);
void adxt_Destroy(AdxHandle*);void adxt_set_zero_skip_flag(AdxHandle*,s32);void adxt_store_ainf_mix_flag(AdxHandle*,s32);
AdxHandle *adxt_Create(s32 channels,void *work,s32 size){
s32 nullWork=!work;u8 *aligned;s32 remain,rounded; s32 i,j;AdxHandle *h;adx_align_work(work,size,&aligned,&remain);
if(channels<0||nullWork||size<0){adx_report_error(D_0894A6CC);return 0;}
for(i=0;i<16;i++)if(adxt_handle_pool[i].active==0)break;
if(i==16){adx_report_error(D_0894A6A0);return 0;}
h=&adxt_handle_pool[i];memset(h,0,196);
h->channels=channels;
remain-=channels*0x40C0;remain-=0x124;
rounded=remain+((u32)(remain>>31)>>21);rounded &= ~2047u;h->work=aligned+channels*0x40C0;h->size=rounded;
if(h->size<0){adx_report_error(D_0894A670);return 0;}
h->headerSize=36;h->end=h->work+(h->size+h->headerSize);h->samples=aligned;h->sampleSize=8192;h->stride=8288;h->status=0;
h->buffer=sjrbf_create(h->work,h->size,36);if(!h->buffer)goto fail;
h->stream=adxstmf_create(h->buffer,0);if(!h->stream)goto fail;
for(j=0;j<channels;j++){h->outputs[j]=sjrbf_create(h->samples+h->stride*j*2,h->sampleSize*2,(h->stride-h->sampleSize)*2);if(!h->outputs[j])goto fail;}
h->player=adxsjd_create(h->buffer,channels,h->outputs);if(!h->player)goto fail;
h->chain=adx_output_create(h->outputs,channels);if(!h->chain)goto fail;
h->decoder=lsc_create(h->buffer);if(!h->decoder)goto fail;
lsc_set_stream_handle(h->decoder,h->stream);adx_lock_type_1();
h->blocks=h->size/2048;h->threshold=(s16)(s32)(h->blocks*0.85f);h->rate=adxt_default_server_frequency;h->zero40=0;
for(j=0;j<channels;j++)h->volume[j]=-128;
h->zero46=0;h->flag6c=1;h->v54=0;h->v58=0;h->v5c=0;h->v60=0;h->v64=0;h->v68=0;h->v6a=0;h->flag6d=1;h->flag72=0;h->v88=0;
adxt_set_zero_skip_flag(h,0);adxt_store_ainf_mix_flag(h,1);h->active=1;adx_unlock_type_1();return h;
fail:adxt_Destroy(h);return 0;
}
