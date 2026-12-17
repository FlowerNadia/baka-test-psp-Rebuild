typedef struct Node {struct Node *next;} Node;
extern Node *D_08AE7BDC;
extern void func_088FD8BC(Node *);
void runtime_register_exit_node(Node *p) { Node *q=p; Node *next=p->next; if(next || (q=D_08AE7BDC,p==q))func_088FD8BC(q); p->next=D_08AE7BDC;D_08AE7BDC=p;}