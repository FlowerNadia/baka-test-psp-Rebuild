/* identical to runtime_set_terminate_handler (matched), with its names changed by decompdecomp */
extern volatile s32 runtime_exception_frame_head,D_08962FA4;
extern s32 D_08962FA8,D_08962F88;
s32 runtime_set_unexpected_handler(s32 a){s32 t=D_08962FA4;D_08962FA4=a;runtime_exception_frame_head=runtime_exception_frame_head;return t;}
extern void runtime_terminate(void),libc_abort(void);
void runtime_mark_terminating_and_terminate(void){D_08962FA8=1;runtime_terminate();libc_abort();for(;;){}}
extern void runtime_destroy_array_internal(s32,s32,s32,s32,s32,s32,s32,s32);
void runtime_delete_array_with_deallocator(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){runtime_destroy_array_internal(a,b,c,d,1,e,f,D_08962F88);}
void runtime_destroy_array(s32 a,s32 b,s32 c,s32 d,s32 e){runtime_destroy_array_internal(a,b,c,d,e,0,0,D_08962F88);}