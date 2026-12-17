typedef struct Ref {
    s32 pad[2];
    struct Ref *value;
} Ref;

static inline Ref *canonical(Ref *p) {
    switch ((u32)p->value) {
        default:
            return p->value;
        case 0:
            return p;
    }
}

s32 runtime_type_info_before(Ref *a, Ref *b) {
    Ref *x = a;
    Ref *y = b;
    x = canonical(x);
    y = canonical(y);
    return (u32)x < (u32)y;
}
