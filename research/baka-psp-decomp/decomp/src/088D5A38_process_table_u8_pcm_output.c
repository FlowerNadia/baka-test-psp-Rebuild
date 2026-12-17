typedef struct AD {s32 x,state; void *decoder; u8 pad0[2]; s8 channels; u8 pad1[0x39]; u8 *input; s32 limit; u8 pad2[12]; u16 *output; s32 capacity,stride,pos,available,extra; u8 pad3[4]; s32 (*get)(void*,s32*,s32*,s32*); void *getarg; void (*put)(void*,s32,s32); void *putarg; u8 pad4[8]; s32 count,bytes;} AD;
extern s32 adx_decode_job_get_state(void*);
extern u16 D_08962AB4[];
void process_table_u8_pcm_output(AD *a) {
u8 *input=a->input;
if(a->state==1){if(adx_decode_job_get_state(a->decoder)==0){
s32 n,i;u16 *left,*right;
a->get(a->getarg,&a->pos,&a->available,&a->extra);
n=a->capacity-a->pos;n=n>a->available?a->available:n;n=n>a->limit?a->limit:n;
left=a->output+a->pos;
if(a->channels==2){right=a->output+(a->stride+a->pos);
for(i=0;i<n;i++){left[i]=D_08962AB4[input[i*2]];right[i]=D_08962AB4[input[i*2+1]];}
}else{for(i=0;i<n;i++)left[i]=D_08962AB4[input[i]];}
a->state=2;a->bytes=n*a->channels;a->count=n;
}}
if(a->state==2){a->put(a->putarg,a->bytes,a->count);a->state=3;}
}