typedef struct ExitNode {struct ExitNode *next;void *object;void(*callback)();} ExitNode;
extern ExitNode *D_08AE7BDC;
void runtime_run_exit_callbacks(void){ExitNode*head=D_08AE7BDC;while(head){ExitNode*p=head;void*obj;void(*cb)();head=p->next;obj=p->object;D_08AE7BDC=head;cb=p->callback;if(obj)cb(obj,2);else cb();head=D_08AE7BDC;if(p && p->next)p->next=0;}}