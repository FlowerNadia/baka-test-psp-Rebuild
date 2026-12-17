/* identical to cri_heap_create (matched), with its names changed by decompdecomp */
extern char D_08954368[]; extern char *cri_runtime_version_string;
void cri_runtime_init_version(void){cri_runtime_version_string=D_08954368;}
typedef struct HeapNode {u32 unk; struct HeapNode *next; u32 value,lo,hi;} HeapNode;
u32 cri_heap_pointer_if_in_bounds(HeapNode *p,u32 v){u32 r=0;if (!((p==0)|(v==0))){r=v;if(v<p->lo || p->hi<v)r=0;}return r;}
extern char D_08954258[],D_08954298[],D_089542C8[];
extern void cri_report_error(s32,char*);
s32 cri_heap_free_last(HeapNode *p,u32 v){
if(!p){cri_report_error(0,D_089542C8);return -1;}
while(p && p->value!=v)p=p->next;
if(!p){cri_report_error(0,D_08954258);return -1;}
if(p->next && p->next->next){cri_report_error(0,D_08954298);return -1;}
p->next=0;p->value=(u32)(p+1);return 0;
}
extern s32 fpl_heap_alloc_with_options(void*,s32,s32);
s32 fpl_heap_alloc(void *p,s32 v){return fpl_heap_alloc_with_options(p,v,0);}