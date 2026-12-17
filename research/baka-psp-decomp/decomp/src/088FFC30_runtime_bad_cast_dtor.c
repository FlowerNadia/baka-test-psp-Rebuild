typedef struct Frame {
    struct Frame *prev;
    u8 tag;
    u8 pad[3];
    void *data;
    void *object;
    u8 pad2[4];
    u16 state;
    u8 tail[0x5a];
} Frame;

extern Frame *runtime_exception_frame_head;
extern u16 runtime_cleanup_index;
extern u8 D_08963008[];
extern u8 runtime_bad_cast_vtable[];
extern void runtime_exception_base_dtor(void *, s32);
extern void game_heap_free_dispatch(void *);

static inline void dtor_impl(void **a, s32 b) {
    void *obj;
    Frame f, g;
    f.prev = runtime_exception_frame_head;
    runtime_exception_frame_head = &f;
    f.tag = 2;
    f.data = 0;
    g.prev = runtime_exception_frame_head;
    runtime_exception_frame_head = &g;
    g.tag = 1;
    g.data = D_08963008;
    g.object = &obj;
    g.state = runtime_cleanup_index;
    runtime_cleanup_index = 0xffff;
    if (a) {
        *a = runtime_bad_cast_vtable;
        obj = a;
        runtime_cleanup_index = 0xffff;
        runtime_exception_base_dtor(a, 0);
        if (b & 1) {
            game_heap_free_dispatch(a);
        }
    }
    runtime_cleanup_index = g.state;
    runtime_exception_frame_head = f.prev;
}

void runtime_bad_cast_dtor(void **a, s32 b) {
    dtor_impl(a, b);
}
