typedef struct Node {struct Node *parent,*next,*child;s32 a,b,owner,state;u8 pad[16];u8 lock[4];} Node;
extern s32 cri_binder_set_node_base_path(Node*,s32,s32,s32);
extern Node *cri_binder_lookup_bind_id(s32);
extern void cri_binder_service_node(s32,Node*);
extern s32 cri_atomic_exchange_s32(void*,s32);
extern Node *D_08AE6E0C;
s32 cri_binder_set_handle_base_path(Node*p,s32 b,s32 c,s32 d){s32 r=-1;if(__builtin_expect(p->state==2,1))r=cri_binder_set_node_base_path(p,b,c,d);return r;}
void cri_binder_service_forest(Node*p){if(p){do{Node*n=p->next;cri_binder_service_node(p->owner,p);Node*c=p->child;p=n;if(__builtin_expect(c!=0,0))cri_binder_service_forest(c);}while(p);}}
void cri_binder_set_base_path_by_id(s32 a,s32 b,s32 c,s32 d){cri_binder_set_node_base_path(cri_binder_lookup_bind_id(a),b,c,d);}
void cri_binder_service_all(void){void*lock;Node*p=D_08AE6E0C;lock=(u8*)p+0x2c;if(p && p->child){if(cri_atomic_exchange_s32(lock,1)==0){cri_binder_service_forest(p->child);cri_atomic_exchange_s32(lock,0);}}}