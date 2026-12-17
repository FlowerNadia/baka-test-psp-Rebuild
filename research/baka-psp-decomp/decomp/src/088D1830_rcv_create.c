typedef struct PoolSlot { s32 used; s32 pad[8]; s32 limit; s32 rest[3]; s32 rate1,rate2; s32 tail[2]; } PoolSlot;
extern PoolSlot rcv_converter_pool[];
extern s32 rcv_default_sample_rate;
PoolSlot *rcv_create(void) {
s32 i;
PoolSlot *base=rcv_converter_pool; i=0; PoolSlot *p=base;
for(;i<32;){
if(!p->used)break; p++; i++;
if(!p->used)break; p++; i++;
if(!p->used)break; p++; i++;
if(!p->used)break; p++; i++;
if(!p->used)break; p++; i++;
if(!p->used)break; p++; i++;
if(!p->used)break; p++; i++;
if(!p->used)break; p++; i++;
}
if(i==32)return 0;
{s32 rate=rcv_default_sample_rate; s32 limit=0x7fffffff;volatile PoolSlot *q=(PoolSlot*)(i*68+(u32)base);q->used=1;q->rate2=rate;q->limit=limit;q->rate1=rate;return (PoolSlot*)q;}
}
