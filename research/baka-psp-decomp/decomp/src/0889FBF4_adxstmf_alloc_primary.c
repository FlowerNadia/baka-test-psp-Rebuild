typedef struct Source Source;
typedef struct VTable { u8 pad[36]; s32 (*query)(Source *,s32); } VTable;
struct Source { VTable *vtable; };
typedef struct Entry { s8 active,state,flag2,flag3; Source *source; s32 arg0,arg1; s64 size; s32 blocks,count,end; u8 pad24[12]; s32 unit,blockCount; u8 pad38[12]; s32 limitEnd; u8 flag48; u8 pad49[19]; s32 last,max; u8 pad64[4]; } Entry;
extern s32 adxstmf_primary_slot_start,adxstmf_primary_slot_count;
extern Entry adxstmf_stream_pool[];
extern void adxstmf_lock(void),adxstmf_unlock(void);
Entry *adxstmf_alloc_primary(s32 a,s32 b,s32 size,Source *src) {
s32 ready;Entry *v=0;
s32 i,n;
for(i=0;i<adxstmf_primary_slot_count;i++){v=&adxstmf_stream_pool[adxstmf_primary_slot_start+i];if(!v->active)break;}
if(i==adxstmf_primary_slot_count)return 0;
ready=1;adxstmf_lock();

n=size/2048+(size%2048>0);
v->arg0=a;v->arg1=b;v->size=size;
v->unit=512;v->max=0xfffff;
v->state=ready;v->flag2=0;v->source=src;v->blocks=n;((volatile Entry*)v)->blockCount=n;v->last=0;
if(src){s32 first=src->vtable->query(src,0);s32 total=first+src->vtable->query(src,1);v->limitEnd=total;v->count=total;v->end=total;}
v->flag48=0;v->active=ready;
adxstmf_unlock();
v->flag3=ready;
return v;
}
