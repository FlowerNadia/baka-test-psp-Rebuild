typedef struct Node Node; struct Node{Node *next;Node **owner;};
void gmo_link_unlink_from_list(Node **,Node*) __attribute__((noinline));
void gmo_link_init(s32*a){if(a){a[1]=0;a[0]=0;}}
void gmo_owner_list_clear(Node **head){Node *p,*n;if(head){p=*head;if(p){do{n=p->next;p->owner=0;p=n;}while(n);}*head=0;}}
void gmo_link_move_to_list(Node **head,Node *p){if(p){Node **old=p->owner;if(old!=head){gmo_link_unlink_from_list(old,p);p->owner=head;if(head){p->next=*head;*head=p;}}}}
void gmo_link_unlink_from_list(Node **head,Node *p){Node *cur,*prev;if((head==0)|(p==0))return;cur=*head;prev=0;if(cur){do{if(cur==p){Node *next=cur->next;if(prev)prev->next=next;else *head=next;p->owner=0;return;}prev=cur;cur=cur->next;}while(cur);}}