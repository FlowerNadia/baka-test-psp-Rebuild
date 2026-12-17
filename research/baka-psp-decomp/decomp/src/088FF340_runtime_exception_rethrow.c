#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern void*runtime_exception_record_head;
void runtime_mark_terminating_and_terminate(void);void runtime_exception_dispatch(void);void runtime_exception_push_record(s32,s32,u8,s32,s32,u8,s32,s32,void*);
void runtime_exception_rethrow(void){void*p=runtime_exception_record_head;while(p){if(F(p,u8,47)&&!F(p,u8,44))break;p=F(p,void*,0);}if(!p)runtime_mark_terminating_and_terminate();runtime_exception_push_record(F(p,s32,4),F(p,s32,8),F(p,u8,12),F(p,s32,16),F(p,s32,20),F(p,u8,50),F(p,s32,24),1,p);runtime_exception_dispatch();}