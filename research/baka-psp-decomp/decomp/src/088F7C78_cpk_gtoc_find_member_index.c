typedef s32 __attribute__((may_alias)) alias_s32;
typedef struct Scan {
    s32 f0, f4, handle, fC, f10, f14, f18, f1C, current, first;
    u8 pad[4];
    u16 record;
    u16 pad2;
    s32 more, offset;
    alias_s32 size;
    u8 name[4];
} Scan;
typedef struct Callback {
    s32 (*fn)(s32, s32, Scan *, s32, s32);
    s32 user;
} Callback;
extern s32 cpk_gtoc_stack_depth;
s32 cpk_gtoc_find_attribute(Scan *, s32, s32 *, s32 *);
s32 cpk_gtoc_resolve_group_path(Scan *, void *, s32);
s32 cpk_gtoc_next_group(Scan *, s32, s32 *);
s32 cpk_gtoc_read_file_record(Scan *, void *, s32);
s32 cpk_gtoc_matches_attribute(void *, s32);
s32 cri_utf_get_s32(s32, s32, s32);

s32 cpk_gtoc_find_member_index(Scan *p, s32 a, s32 b, s32 c, Callback *cb) {
    s32 out, out2, index;
    s32 total;
    s32 next, i, more, ret;
    cpk_gtoc_stack_depth = 0;
    ret = cpk_gtoc_find_attribute(p, b, &out, &out2);
    total = 0;
    if (!ret) return -1;
    next = cpk_gtoc_resolve_group_path(p, p->name, a);
    if (next < 0) return -1;
    p->first = next;
    p->current = next;
    do {
        next = cpk_gtoc_next_group(p, next, &index);
        if (next < -1) return -1;
        if (index >= 0) {
            i = index;
            do {
                cpk_gtoc_read_file_record(p, &p->record, i);
                b = -p->offset;
                ret = cpk_gtoc_matches_attribute(&p->record, out);
                i++;
                more = p->more;
                if (ret == 1) {
                    ret = cb->fn(b, b + p->size - 1, p, c, cb->user);
                    if (ret > 0) return total + cri_utf_get_s32(p->handle, ret, 3) - b;
                    total += p->size;
                }
            } while (more > 0);
        }
    } while (next > 0 && p->first != next);
    return -1;
}
