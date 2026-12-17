#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern void *runtime_exception_frame_head,*runtime_exception_record_head;
void runtime_exception_push_guard(void){void *p=runtime_exception_record_head;F(p,void*,0x34)=runtime_exception_frame_head;runtime_exception_frame_head=(char*)p+0x34;F(p,u8,0x30)=1;}
typedef void (*Cb)(s32,s32,void*);
void runtime_exception_release_reference(void*a){void*p=a;Cb cb;if(F(a,u8,44))p=F(a,void*,36);if(!F(a,u8,45)){F(a,u8,45)=1;F(p,s32,40)--;}if(!F(p,s32,40)&&!F(p,u8,46)){s32 data=F(p,s32,24);F(p,u8,46)=1;if(F(p,u8,49)&&!(F(p,u8,12)&1)){cb=F(p,Cb,8);if(cb)cb(data,2,(void*)cb);}}}
void runtime_mark_terminating_and_terminate(void);void runtime_exception_dispatch(void);void runtime_exception_push_record(s32,s32,u8,s32,s32,u8,s32,s32,void*);
void runtime_exception_rethrow(void){void*p=runtime_exception_record_head;while(p){if(F(p,u8,47)&&!F(p,u8,44))break;p=F(p,void*,0);}if(!p)runtime_mark_terminating_and_terminate();runtime_exception_push_record(F(p,s32,4),F(p,s32,8),F(p,u8,12),F(p,s32,16),F(p,s32,20),F(p,u8,50),F(p,s32,24),1,p);runtime_exception_dispatch();}
void runtime_exception_stack_free(void*);
void runtime_exception_end_catch(void){void*p;runtime_exception_release_reference(runtime_exception_record_head);while((p=runtime_exception_record_head)&&F(p,u8,45)){void*data=F(p,void*,24);u8 b;runtime_exception_record_head=F(p,void*,0);b=F(p,u8,44);runtime_exception_stack_free(p);if(!b)runtime_exception_stack_free(data);}}