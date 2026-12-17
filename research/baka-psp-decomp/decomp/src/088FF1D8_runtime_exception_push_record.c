typedef struct Node Node;
typedef struct Owner Owner;
struct Node {
    Node *next;
    s32 a, b;
    u8 c, pad[3];
    s32 d, e, f, g;
    Owner *owner;
    Node *parent;
    s32 count;
    u8 flag, b2d, b2e, b2f, b30, b31, b32, p33;
    s32 n34;
    u8 n38;
};
struct Owner {
    Owner *next;
    u8 active;
    u8 pad[99];
    s32 busy;
};
extern Node *runtime_exception_record_head;
extern Owner *runtime_exception_frame_head;
extern Node *runtime_exception_stack_alloc(s32);
extern void runtime_exception_release_reference(Node *);

void runtime_exception_push_record(s32 a, s32 b, u8 c, s32 d, s32 e, s32 f, s32 g, s32 flag, Node *parent) {
    Node *n;
    Owner *o;

    n = runtime_exception_stack_alloc(164);
    n->next = runtime_exception_record_head;
    runtime_exception_record_head = n;
    n->a = a;
    n->b = b;
    n->c = c;
    n->d = d;
    n->e = e;
    n->b32 = f;
    n->f = g;
    n->g = 0;
    n->parent = parent;
    n->count = 0;
    if (flag) {
        parent->count++;
    } else {
        n->count++;
    }
    n->flag = flag;
    n->b2e = 0;
    n->b2d = 0;
    n->b2f = 0;
    n->b31 = 0;
    n->b30 = 0;
    n->n34 = 0;
    n->n38 = 3;
    for (o = runtime_exception_frame_head; o; o = o->next) {
        if (!o->active && !o->busy)
            break;
    }
    n->owner = o;
    if (n->next && n->next->owner == o) {
        runtime_exception_release_reference(n);
    }
}
