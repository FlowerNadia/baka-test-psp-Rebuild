extern s32 D_08962F88;
extern void runtime_construct_array(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
void runtime_copy_construct_array(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){runtime_construct_array(a,b,c,e,d,f,0,0,0,0,0,0);}
void runtime_construct_array_flag11(s32 a,s32 b,s32 c,s32 d,s32 e){runtime_construct_array(a,b,c,0,d,e,0,0,0,0,1,D_08962F88);}
void runtime_construct_array_without_cleanup(s32 a,s32 b,s32 c,s32 d){runtime_construct_array(a,b,c,0,d,0,0,0,0,0,0,D_08962F88);}
typedef struct ExitNode {struct ExitNode *next;void *object;void(*callback)();} ExitNode;
extern ExitNode *D_08AE7BDC;
void runtime_run_exit_callbacks(void){ExitNode*head=D_08AE7BDC;while(head){ExitNode*p=head;void*obj;void(*cb)();D_08AE7BDC=p->next;obj=p->object;cb=p->callback;if(obj)cb(obj,2);else cb();head=D_08AE7BDC;if(p && p->next)p->next=0;}}