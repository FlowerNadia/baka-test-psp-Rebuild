/* identical to runtime_bad_exception_copy_ctor (matched), with its names changed by decompdecomp */
typedef struct Frame {struct Frame *prev; u8 tag; u8 pad[3]; void *data; void *object; u8 pad2[4]; u16 state; u8 tail[0x5a];} Frame;
extern Frame *runtime_exception_frame_head;
extern u16 runtime_cleanup_index;
extern u8 D_0895516C[],D_08963020[],runtime_bad_typeid_vtable[],D_08963164[];
extern void runtime_exception_base_copy_ctor(void*,s32);
extern Frame *runtime_exception_get_frame(void);
extern s32 D_08962FA8;
void *runtime_exception_message(void){Frame *p=*(Frame *volatile *)&runtime_exception_frame_head;void *r=D_0895516C;runtime_exception_frame_head=p;return r;}
void **runtime_exception_base_ctor(void **a){Frame f; f.prev=runtime_exception_frame_head; runtime_exception_frame_head=&f; f.tag=2; f.data=0; *a=D_08963164; runtime_exception_frame_head=f.prev; return a;}
void **runtime_bad_typeid_copy_ctor(void **a,s32 b){void *obj;Frame f,g;f.prev=runtime_exception_frame_head;runtime_exception_frame_head=&f;f.tag=2;f.data=0;g.prev=runtime_exception_frame_head;runtime_exception_frame_head=&g;g.tag=1;g.data=D_08963020;g.object=&obj;g.state=runtime_cleanup_index;runtime_cleanup_index=0xffff;runtime_exception_base_copy_ctor(a,b);runtime_cleanup_index=0;obj=a;*a=runtime_bad_typeid_vtable;runtime_cleanup_index=g.state;runtime_exception_frame_head=f.prev;return a;}
s32 runtime_exception_active(void){s32 r; Frame *p=runtime_exception_get_frame();r=D_08962FA8;r=r!=0;while(!r&&p){if(p->tag!=3)goto next;r=1;next:p=p->prev;}return r;}
