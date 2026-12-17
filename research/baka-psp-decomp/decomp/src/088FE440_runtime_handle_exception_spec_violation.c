extern u16 runtime_cleanup_index;extern void*runtime_exception_frame_head;extern u8 D_08962FAC[],runtime_bad_exception_type[];
extern void libc_abort(void*);extern void runtime_mark_terminating_and_terminate(void),runtime_unexpected(void),runtime_bad_exception_ctor(s32),runtime_exception_pop_frame(void),runtime_exception_rethrow(void),runtime_exception_end_catch(void),runtime_exception_dispatch(void);
extern s32 runtime_exception_allocate_object(void*,s32,s32),runtime_exception_spec_allows(void*,u8,s32),libc_setjmp(void*);
extern void runtime_exception_get_type_fields(void**,u8*,s32*);
typedef struct {void*prev;u8 flag;u8 pad[15];u16 saved;u8 tail[90];} Outer;
typedef struct {void*prev;u8 flag;u8 pad[95];void*type;s32 zero;u16 id;u8 pad2[2];Outer out;} Frame;
static inline void push_outer(Outer*o){o->prev=runtime_exception_frame_head;runtime_exception_frame_head=o;o->flag=1;o->saved=runtime_cleanup_index;runtime_cleanup_index=0xFFFF;}
static inline void push_inner(Frame*f){f->prev=runtime_exception_frame_head;runtime_exception_frame_head=f;f->flag=0;f->type=D_08962FAC;f->zero=0;f->id=runtime_cleanup_index;}
void runtime_handle_exception_spec_violation(void){Frame x;void *p;u8 b;s32 n;void *cleanup;
push_outer(&x.out);push_inner(&x);
if(!libc_setjmp(x.pad+3)){runtime_unexpected();cleanup=x.prev;}else{runtime_exception_pop_frame();runtime_exception_get_type_fields(&p,&b,&n);if(runtime_exception_spec_allows(p,b,n)){runtime_exception_rethrow();}else{void *q=runtime_bad_exception_type;if(runtime_exception_spec_allows(q,0,0)){runtime_bad_exception_ctor(runtime_exception_allocate_object(q,4,0));runtime_exception_dispatch();}else{runtime_mark_terminating_and_terminate();}}runtime_exception_end_catch();cleanup=x.prev;}
runtime_exception_frame_head=cleanup;libc_abort(cleanup);
{u16 s=x.out.saved;void*pv=x.out.prev;runtime_cleanup_index=s;runtime_exception_frame_head=pv;}
for(;;){}
}
