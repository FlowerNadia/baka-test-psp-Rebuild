typedef struct {s8 active,flag;u8 count,other;void *handle;void *owner;void *items[8];s32 a2c,a30,a34,limit,index,a40,a44,a48,a4c;u8 pad50[8];s32 a58,a5c;u8 pad60[64];s32 aA0;u8 padA4[4];s32 aA8,aAC;u8 padB0[4];}Slot7;
extern Slot7 adxsjd_handle_pool[16];extern s32 sjrbf_get_buffer_base(void*);extern s32 sjrbf_get_capacity(void*);extern s32 sjrbf_get_mirror_size(void*);extern void *adxb_create(s32,s32,s32,s32);extern void adxsjd_acquire_output_chunks(void);extern void adxb_set_acquire_output_callback(void*,void(*)(void),Slot7*);
Slot7 *adxsjd_create(void *owner,s32 count,void **items){s32 i,j,rem;void **out;Slot7 *slot;Slot7 *base=adxsjd_handle_pool;void *first=items[0];s32 kind,a,b;
for(i=0;i<16;i++)if(base[i].active==0)break;
if(i==16)return 0;slot=(Slot7*)(i*180+(u32)base);kind=sjrbf_get_buffer_base(first);a=sjrbf_get_capacity(first)/2;b=sjrbf_get_mirror_size(first)/2;slot->handle=adxb_create(count,kind,a,a+b);if(slot->handle==0)return 0;adxb_set_acquire_output_callback(slot->handle,adxsjd_acquire_output_chunks,slot);slot->owner=owner;slot->count=count;
j=0;if(count>0){out=slot->items;for(;j<count;j++)out[j]=items[j];}
slot->limit=0x7fffffff;slot->index=-1;slot->active=1;slot->flag=0;slot->aA0=0;slot->a2c=0;slot->a30=0;slot->a34=0;slot->a40=0;slot->a44=0;slot->other=0;slot->aA8=0;slot->aAC=0;slot->a48=0;slot->a4c=0;slot->a58=0;slot->a5c=0;return slot;
}