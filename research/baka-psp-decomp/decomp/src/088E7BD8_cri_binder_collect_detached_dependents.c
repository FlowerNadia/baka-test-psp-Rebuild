typedef struct ENode ENode;
struct ENode { ENode *parent,*next,*child; s32 xC,x10,x14,type,x1C,active; char pad[24]; ENode *info; };
extern void cri_binder_queue_release(ENode*,s32);
extern void cri_binder_queue_release_tree(ENode*,s32);
extern s32 cri_binder_invalidate_detached_file_entries(ENode*);
extern ENode *cri_binder_lookup_bind_id(s32);
s32 cri_binder_collect_detached_dependents(ENode *p,s32 arg1) {
s32 result=0,count=0; ENode *cur,*ref;
if(p) { if(p->active) {
do { cur=p; ref=0; p=p->next;
if(!cur->active) break;
if(cur->child) count+=cri_binder_collect_detached_dependents(cur->child,arg1);
switch(cur->type) {
case 4: ref=cri_binder_lookup_bind_id(cur->info->x1C); goto check;
case 5: count+=cri_binder_invalidate_detached_file_entries(cur);
check: if(ref && !ref->active) {count++;cri_binder_queue_release_tree(cur->child,arg1);cri_binder_queue_release(cur,arg1);} break;
}
}while(p);
result=count;
}} return result;
}