typedef struct IO IO;
typedef struct {void*slots[7];void(*put)(IO*,s32,void*);void(*get)(IO*,s32,void*);} VT;
struct IO{VT*vt;};
typedef struct {s32 a,b;} Chunk;
typedef struct {s32 zero;void*src;IO*in;IO*out[2];Chunk head;Chunk chunks[2];s32 c2C,c30,c34,p38,p3C,c40,c44,p48,p4C,p50,p54;void(*callback)(void*,s32,s32,s32);void*ctx;} S;
extern s32 adxb_get_total_samples(void*),adxb_get_consumed_bytes(void*),adxb_get_decoded_frames(void*),adxb_get_format(void*),adxb_get_channel_count(void*);
extern s32 adxsjd_get_pcm_length_override(S*);
extern void sj_split_chunk(Chunk*,s32,Chunk*,Chunk*);
extern void adxb_acknowledge_decode(void*);
void adxsjd_commit_decode(S*p){
Chunk a,b;void*src=p->src;IO*in=p->in;s32 total=adxb_get_total_samples(src);s32 size=adxb_get_consumed_bytes(src);s32 n=adxb_get_decoded_frames(src);s32 mode=adxb_get_format(src);s32 i;Chunk *chunk;IO **out;
if(mode!=1||adxsjd_get_pcm_length_override(p)!=1){s32 remain=total-p->c34;n=n<remain?n:remain;}
sj_split_chunk(&p->head,size,&a,&b);
i=0;in->vt->get(in,0,&a);in->vt->put(in,1,&b);
out=p->out;chunk=p->chunks;
for(;i<adxb_get_channel_count(p->src);i++){
sj_split_chunk(&p->chunks[i],n*2,&a,&b);
if(p->callback)p->callback(p->ctx,i,a.a,a.b);
(*out)->vt->get(*out,1,&a);(*out)->vt->put(*out,0,&b);out++;
}
p->c2C+=n;p->c30+=size;p->c34+=n;p->c40+=n;p->c44+=size;
adxb_acknowledge_decode(src);
}