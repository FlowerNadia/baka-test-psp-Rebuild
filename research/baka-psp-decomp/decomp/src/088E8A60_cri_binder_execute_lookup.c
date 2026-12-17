typedef struct Node{s32 a,b;s64 zero;s32 pos;volatile s32 id;s32 state,other;u8 pad[4];s32 path,base;u8 pad2[0x10];struct Node* volatile owner;}Node;
typedef Node Info;
typedef struct Entry{Node*n;s32 index;}Entry;
typedef struct State{Info* volatile info;s32 suffix,mode,c,x;u8 pad[0x10];s32 y,limit;Entry items[5];s32 count;}State;
extern s32 cri_binder_critical_section;extern char D_08952284[];
extern u32 libc_cstring_length(s32);
extern void cri_binder_join_paths(char*,s32,s32,s32);
extern s64 cri_binder_query_device_file_size(char*);
extern Node*cri_binder_search_subtree(s32,State*);
extern void cri_binder_adjust_nested_cpk_result(Node*,State*);
extern void cri_cs_enter(s32);extern void cri_cs_leave(s32);
extern void cri_report_error_code(s32,char*,s32);
static inline void setInfo(s32 val,Node*n,volatile Info*p){Node *o;p->zero=0;p->a=0;o=n->owner;p->id=val;p->pos=val;p->state=o->state;p->other=n->id;}
s32 cri_binder_execute_lookup(s32 a,State*s,Node**out,s32*flag){
char buf[256];Node*n,*found;State*e;s32 i;u32 len;s64 r;
if(flag)*flag=0;if(!a)return -2;
if(s->mode==-1&&s->suffix==0){cri_report_error_code(0,D_08952284,-2);return -2;}
i=0;cri_cs_enter(cri_binder_critical_section);found=cri_binder_search_subtree(a,s);cri_cs_leave(cri_binder_critical_section);
if(s->count>0){for(;i<s->count;i++){
len=0;if(s->items[i].index>s->limit)break;
n=s->items[i].n;
if(n){if(n->state==3){
if(n->base)len=libc_cstring_length(n->base);
if(len<256){
buf[0]=0;cri_binder_join_paths(buf,256,n->base,0);
buf[len]=0;cri_binder_join_paths(buf+len,256-len,n->path,s->suffix);
r=cri_binder_query_device_file_size(buf);if(r<=0)continue;
{
found=n;{Info *p=s->info;if(p)setInfo(r,n,p);}
s->x=0;s->y=0;break;}}
}
}
next: ;
}}
if(found)cri_binder_adjust_nested_cpk_result(found,s);
if((flag!=0)&(found!=0))*flag=1;if(out)*out=found;return 0;
}
