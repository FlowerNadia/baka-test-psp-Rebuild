extern void crifs_verify_file_hash(void *, s16 *, s32, s32);

void crifs_verify_hash_by_id(void *p, s32 id, s32 a, s32 b) {
    union {
        u64 w;
        struct {
            void *p;
            s32 id;
        } v;
    } args;
    s16 local[8];
    args.v.p = p;
    args.v.id = id;
    local[0] = args.v.id;
    crifs_verify_file_hash(args.v.p, local, a, b);
}
