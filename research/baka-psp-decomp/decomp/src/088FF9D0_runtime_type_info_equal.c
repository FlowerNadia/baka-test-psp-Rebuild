typedef struct {
    s32 a;
    s32 b;
    s32 value;
} Item;

static inline s32 same(Item *p, Item *q) {
    s32 a = p->value, b = q->value;
    return a == b && a != 0;
}

s32 runtime_type_info_equal(Item *a, Item *b) {
    Item *p = a;
    s32 r = 0;
    if (p == b || same(p, b)) {
        r = 1;
    }
    return r & 255;
}
