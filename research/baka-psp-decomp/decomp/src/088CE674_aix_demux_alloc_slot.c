typedef struct {s8 active;u8 b1,count,b3,b4,b5,b6;u8 pad7[21];void *owner;u32 items[165];s32 size;void *buffer;u8 data[124];s32 last;} Slot;
extern Slot aix_demux_pool[4];
extern void *memset(void*,s32,u32);
Slot *aix_demux_alloc_slot(s32 count,void *owner,u32 *items){
s32 i,j;Slot *p,*result;Slot *slots=aix_demux_pool;
for(i=0;i<4;i++){if(!slots[i].active)break;}
result=0;if(i!=4){
p=(Slot*)((u32)i*sizeof(Slot)+(u32)slots);memset(p,0,sizeof(Slot));
p->owner=owner;p->b1=0;
for(j=0;j<count;j++){p->items[j]=items[j];}
p->count=count;p->size=4;p->buffer=p->data;p->active=1;p->b4=0;p->b6=0;p->last=0;
result=p;}return result;
}