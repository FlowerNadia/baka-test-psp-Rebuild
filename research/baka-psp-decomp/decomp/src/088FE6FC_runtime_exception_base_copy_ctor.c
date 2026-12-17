/* identical to runtime_exception_base_ctor (matched), with its names changed by decompdecomp */
typedef struct Frame {struct Frame *prev; u8 tag; u8 pad[3]; void *data; void *object; u8 pad2[4]; u16 state; u8 tail[0x5a];} Frame;
extern Frame *runtime_exception_frame_head;
extern u16 runtime_cleanup_index;
extern u8 D_0895516C[],D_08962FC4[],runtime_bad_exception_vtable[],D_08963164[];
extern void runtime_exception_base_copy_ctor(void*);
extern Frame *runtime_exception_get_frame(void);
extern s32 D_08962FA8;
void *runtime_exception_message(void){runtime_exception_frame_head=*(Frame *volatile *)&runtime_exception_frame_head;return D_0895516C;}
void **runtime_exception_base_copy_ctor(void **a){Frame f; f.prev=runtime_exception_frame_head; runtime_exception_frame_head=&f; f.tag=2; f.data=0; *a=D_08963164; runtime_exception_frame_head=f.prev; return a;}
void **runtime_bad_exception_copy_ctor(void **a){void *obj;Frame f,g;f.prev=runtime_exception_frame_head;runtime_exception_frame_head=&f;f.tag=2;f.data=0;g.prev=runtime_exception_frame_head;runtime_exception_frame_head=&g;g.tag=1;g.data=D_08962FC4;g.object=&obj;g.state=runtime_cleanup_index;runtime_cleanup_index=0xffff;runtime_exception_base_copy_ctor(a);runtime_cleanup_index=0;obj=a;*a=runtime_bad_exception_vtable;runtime_cleanup_index=g.state;runtime_exception_frame_head=f.prev;return a;}
s32 runtime_exception_active(void){s32 r; Frame *p=runtime_exception_get_frame();r=D_08962FA8!=0;while(!r&&p){if(p->tag==3)r=1;p=p->prev;}return r;}
