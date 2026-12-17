extern s32 sceKernelAllocPartitionMemory(s32,const char*,s32,s32,s32);
extern u32 sceKernelGetBlockHeadAddr(s32);
extern char D_08949514[];
extern s32 D_08958AE8 __attribute__((weak));
extern u32 psp_heap_break,psp_heap_base,psp_heap_limit;
extern s32 psp_heap_partition_id;
void *psp_heap_sbrk(s32 increment) {
 s32 size,id;u32 head,next,previous;
 if(!psp_heap_base) {
  size=0x10000;
  if(&D_08958AE8) {
   if(!D_08958AE8)return (void*)-1;
   size=D_08958AE8<<10;
  }
  if(size) {
   id=sceKernelAllocPartitionMemory(2,D_08949514,3,size,0x1000);
   psp_heap_partition_id=id;
   if(id>0){
    head=sceKernelGetBlockHeadAddr(id);
    psp_heap_limit=head+size;psp_heap_break=head;psp_heap_base=head;
   }
  }
 }
 do {
 if(!psp_heap_base)break;
 previous=psp_heap_break;next=previous+increment;
 if(next<psp_heap_base)break;
 if(psp_heap_limit<next)break;
 psp_heap_break=next;
 return (void*)previous;
 }while(0);
 return (void*)-1;
}
