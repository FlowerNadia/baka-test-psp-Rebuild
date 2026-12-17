typedef struct{u8*cur,*start;} Buf;extern void byte_deque_push_front_grow(void);
void byte_deque_push_front(Buf*p,u8*src){u8*q=p->cur;if(q!=p->start){u8*dst=q-1;if(dst){*dst=*src;q=p->cur;}p->cur=q-1;}else byte_deque_push_front_grow();}
