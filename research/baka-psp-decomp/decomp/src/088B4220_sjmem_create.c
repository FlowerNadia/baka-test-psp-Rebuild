typedef struct SlotB {void *vt; s32 used; void *guid; s32 a,b,c,d; void *cb; struct SlotB *self;} SlotB;
extern SlotB sjmem_handles[];extern s32 sjmem_vtable,sjmem_type_id;extern void sjmem_default_error_callback(void),sj_lock(),sj_unlock();
SlotB *sjmem_create(s32 a,s32 b) {s32 i; void *cb; s32 *scan; char unused[128]; SlotB *base; s32 result; s32 *q; SlotB *p;
sj_lock();base=sjmem_handles;i=0;scan=&base->used;
for(;i<32;){
if(!*scan)break;scan+=9;i++;
if(!*scan)break;scan+=9;i++;
if(!*scan)break;scan+=9;i++;
if(!*scan)break;scan+=9;i++;
if(!*scan)break;scan+=9;i++;
if(!*scan)break;scan+=9;i++;
if(!*scan)break;scan+=9;i++;
if(!*scan)break;scan+=9;i++;
}
result=0;if(i!=32){q=(s32*)(i*36+(u32)base);q[1]=1;q[0]=(s32)&sjmem_vtable;q[5]=a;cb=sjmem_default_error_callback;q[2]=(s32)&sjmem_type_id;q[7]=(s32)cb;q[6]=b;q[3]=b;q[8]=(s32)q;q[4]=0;result=(s32)q;}
sj_unlock();return (SlotB*)result;}