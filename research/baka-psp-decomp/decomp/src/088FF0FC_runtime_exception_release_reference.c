typedef struct Node Node;
typedef void (*Callback)(void *, s32, void *);
struct Node {
    Node *next;
    s32 a;
    Callback cb;
    u8 flags;
    char pad[3];
    s32 b, c;
    void *data;
    s32 d, e;
    Node *parent;
    s32 count;
    u8 child, done, closed, ready, queued, notify, x;
    Node *link;
};

void runtime_exception_release_reference(Node *a) {
    Node *p = a->child ? a->parent : a;
    Callback cb;
    void *data;

    if (!a->done) {
        a->done = 1;
        p->count = p->count - 1;
    }
    if (!p->count && !p->closed) {
        p->closed = 1;
        data = p->data;
        if (p->notify && !(p->flags & 1)) {
            cb = p->cb;
            if (cb) {
                cb(data, 2, (void *)cb);
            }
        }
    }
}
