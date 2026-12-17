typedef struct HeapNode { struct HeapNode *prev,*next; u8 *cur; u32 unk; u8 *end;} HeapNode;
extern u8 *cri_align_up_u32(u8 *,u32);
extern void cri_report_error(HeapNode *,char *);
extern char D_08954224[];
void *cri_heap_alloc_aligned(HeapNode *heap,u32 size,u32 align){
HeapNode *tail,*node;u8 *start;
if(!heap){cri_report_error(heap,D_08954224);return 0;}
tail=heap;
while(tail->next)tail=tail->next;
start=cri_align_up_u32(tail->cur,align);
node=(HeapNode *)cri_align_up_u32(start+size,32);
if(heap->end<(u8 *)(node+1))return 0;
((volatile HeapNode *)tail)->cur=start;
((volatile HeapNode *)node)->cur=(u8 *)(node+1);
((volatile HeapNode *)tail)->next=node;
((volatile HeapNode *)node)->end=heap->end;
((volatile HeapNode *)node)->prev=tail;
((volatile HeapNode *)node)->next=0;
return ((volatile HeapNode *)tail)->cur;
}