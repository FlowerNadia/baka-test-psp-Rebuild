typedef struct HeapNode {u32 unk; struct HeapNode *next; u32 value,lo,hi;} HeapNode;
extern char D_08954198[],D_089541BC[],D_089541F0[];
extern s32 cri_report_error(s32,char*);
u32 cri_align_up_u32(u32,u32) __attribute__((noinline));
HeapNode *cri_heap_create_internal(HeapNode *p,u32 size,s32 mode){
u32 end=(u32)p+size-1;
if(!p){cri_report_error(0,D_08954198);return 0;}
if(end<(u32)p+0x34){
if(mode==1)cri_report_error(1,D_089541BC);
else if(mode!=2)cri_report_error(0,D_089541F0);
return 0;
}
p->unk=0;p->next=0;
p->value=cri_align_up_u32((u32)(p+1),32);
p->hi=end;p->lo=(u32)p;
return p;
}
u32 cri_align_up_u32(u32 a,u32 b){u32 r=a%b;u32 out=a;if(r)out=a+(b-r);return out;}
extern s32 cpk_checksum_enabled;
void cpk_set_checksum_enabled(s32 a){cpk_checksum_enabled=a;}
s32 cpk_get_checksum_enabled(void){return cpk_checksum_enabled;}