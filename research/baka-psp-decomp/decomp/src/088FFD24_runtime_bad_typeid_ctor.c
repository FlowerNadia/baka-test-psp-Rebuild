/* identical to runtime_bad_exception_ctor (matched), with its names changed by decompdecomp */
typedef struct Frame {struct Frame *prev; u8 tag; u8 pad[3]; void *data; void *object; u8 pad2[4]; u16 state; u8 tail[0x5a];} Frame;
extern Frame *runtime_exception_frame_head;
extern u16 runtime_cleanup_index;
extern u8 D_0895516C[],D_08963014[],runtime_bad_typeid_vtable[],D_08963164[];
void runtime_exception_base_ctor(void*);
void game_heap_free_dispatch(void*);
void *runtime_exception_message(void){runtime_exception_frame_head=*(Frame *volatile *)&runtime_exception_frame_head;return D_0895516C;}
void *runtime_exception_base_assign(void *a){runtime_exception_frame_head=*(Frame *volatile *)&runtime_exception_frame_head;return a;}
void runtime_exception_base_dtor(void **a,s32 b){Frame f;f.prev=runtime_exception_frame_head;runtime_exception_frame_head=&f;f.tag=2;f.data=0;if(a){*a=D_08963164;if(b&1)game_heap_free_dispatch(a);}runtime_exception_frame_head=f.prev;}
void **runtime_bad_typeid_ctor(void **a){void *obj;Frame f,g;f.prev=runtime_exception_frame_head;runtime_exception_frame_head=&f;f.tag=2;f.data=0;g.prev=runtime_exception_frame_head;runtime_exception_frame_head=&g;g.tag=1;g.data=D_08963014;g.object=&obj;g.state=runtime_cleanup_index;runtime_cleanup_index=0xffff;runtime_exception_base_ctor(a);runtime_cleanup_index=0;obj=a;*a=runtime_bad_typeid_vtable;runtime_cleanup_index=g.state;runtime_exception_frame_head=f.prev;return a;}