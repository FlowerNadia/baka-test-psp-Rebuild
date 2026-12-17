/* identical to runtime_exception_message (matched), with its names changed by decompdecomp */
extern volatile void *runtime_exception_frame_head;extern s32 D_089551B0;
void *runtime_bad_typeid_message(void){void *p=(void*)runtime_exception_frame_head;runtime_exception_frame_head=p;return &D_089551B0;}