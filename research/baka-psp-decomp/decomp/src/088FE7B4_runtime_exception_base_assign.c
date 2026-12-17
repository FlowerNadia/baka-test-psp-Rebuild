typedef struct Frame {struct Frame *prev;int type;void *data;} Frame;
extern Frame *runtime_exception_frame_head;
void *runtime_exception_base_assign(void *a){Frame f; f.prev=runtime_exception_frame_head;runtime_exception_frame_head=&f;f.type=2;f.data=0;runtime_exception_frame_head=f.prev;return a;}