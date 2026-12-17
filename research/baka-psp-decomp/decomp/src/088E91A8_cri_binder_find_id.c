typedef struct Node {struct Node *parent,*next,*child;} Node;
extern s32 cri_binder_lookup_in_node(Node*,s32);
Node *cri_binder_search_forest(Node*p,s32 b){Node*r;while(p){if(cri_binder_lookup_in_node(p,b))return p;if(p->child){r=cri_binder_search_forest(p->child,b);if(r)return r;}p=p->next;}return 0;}
extern void cri_binder_clear_file_info(void*);
extern s32 cri_binder_check_initialized(void),cri_binder_lookup_id_internal(void*,s32,void*,s32,s32*,s32);
s32 cri_binder_find_id(void*a,u16 b,void*c,s32*d){s32 r;if(d)*d=0;if(c)cri_binder_clear_file_info(c);if(cri_binder_check_initialized())return -1;return cri_binder_lookup_id_internal(a,b,c,0,d,0);}
extern s32 cri_binder_path_equals(s32,s32);
typedef struct {s32 a,b,c,d,e;} Payload;typedef struct {s32 head,skip;Payload payload;s32 tail;} Info;
s32 cri_binder_match_file_entry(Info*a,s32 b,s32 c,Info*d){s32 r;if(d)cri_binder_clear_file_info(d);r=0;if(cri_binder_path_equals(b,c)==1){if(d==0)r=1;else{d->tail=a->tail;d->head=a->head;d->payload=a->payload;r=1;}}return r;}
extern void *cri_binder_lookup_bind_id(void);
extern void cri_binder_set_forest_status(void*,s32),cri_binder_visit_forest(void*,void(*)(void)),cri_binder_step_close(void);
extern s32 cri_cs_enter(s32,char*),cri_cs_leave(s32),cri_report_error(s32,char*);
extern char D_089521D8[],D_0895221C[];extern s32 cri_binder_bind_unbind_lock;
s32 cri_binder_begin_async_unbind(void){s32 r;char*msg;void*p=cri_binder_lookup_bind_id();msg=D_089521D8;if(p){msg=D_0895221C;if(*(s32*)((char*)p+24)!=2){cri_cs_enter(cri_binder_bind_unbind_lock,msg);cri_binder_set_forest_status(p,3);cri_binder_visit_forest(p,cri_binder_step_close);cri_cs_leave(cri_binder_bind_unbind_lock);r=0;}else{cri_report_error(0,msg);r=-1;}}else{cri_report_error(1,msg);r=-2;}return r;}