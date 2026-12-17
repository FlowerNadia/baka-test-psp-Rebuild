typedef struct Frame {
    struct Frame *prev;
    u8 tag;
} Frame;

extern Frame *runtime_exception_get_frame(void);
extern void *D_08962FA8;

u8 runtime_exception_active(void) {
    Frame *p = runtime_exception_get_frame();
    u8 r = (D_08962FA8 != NULL);
    for (; !r && p != NULL; p = p->prev) {
        if (p->tag == 3) {
            r = 1;
        }
    }
    return r;
}
