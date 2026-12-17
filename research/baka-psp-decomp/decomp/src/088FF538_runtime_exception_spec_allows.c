typedef struct Node {
    struct Node *next;
    u8 kind;
    u8 pad[3];
    s32 handle;
} Node;

extern Node *runtime_exception_frame_head;
extern s32 runtime_exception_match_handler(s32, s32, s32, s32, s32, s32, s32, s32 *);

s32 runtime_exception_spec_allows(s32 a, u8 b, s32 c) {
    s32 r = 0;
    s32 out;
    Node *p = runtime_exception_frame_head;

    if (p != NULL) {
        do {
            if (p->kind == 2) {
                break;
            }
            p = p->next;
        } while (p != NULL);
    }
    if (p->handle != 0) {
        if (runtime_exception_match_handler(p->handle, a, b, c, 0, 0, 0, &out) != 0) {
            r = 1;
        }
    }
    return r;
}