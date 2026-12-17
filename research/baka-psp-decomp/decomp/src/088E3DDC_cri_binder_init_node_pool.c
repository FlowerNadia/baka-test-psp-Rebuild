typedef struct Node {struct Node *prev,*next;u32 zero;u8 pad[24];void *data;u8 tail[24];} Node;
extern void cri_binder_reset_node_fields(Node*);
#define STEP cur->prev=p;cur->next=cur+1;cur->data=size?data:0;cur->zero=0;data+=size;cri_binder_reset_node_fields(cur);p=cur;cur=cur->next;
s32 cri_binder_init_node_pool(Node *p,s32 count,s32 size){Node *cur=p->next;u8 *data=(u8*)(cur+count);s32 i=0,rem;
if(count>0){i=count;rem=(-count)&3;if(rem){if(__builtin_expect(rem<3,0)){if(rem<2){STEP i--;} STEP i--;} STEP i--;if(!i)goto done;}
do{STEP STEP STEP STEP i-=4;}while(i);done:i=count;}p->next=0;return i;}