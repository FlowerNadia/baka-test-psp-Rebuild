typedef s32 alias32 __attribute__((may_alias));
typedef s16 alias16 __attribute__((may_alias));
typedef u16 aliasu16 __attribute__((may_alias));
extern s32 cpk_gtoc_stack_depth;

typedef struct {
    u8 pad[0x18];
} S_Entry;

typedef struct {
    alias32 x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24;
    alias16 x28, x2A;
    aliasu16 x2C, x2E;
    alias32 x30, x34, x38, x3C, x40, x44;
} S_R;

typedef struct {
    alias32 x0, x4;
} S_Out;

typedef struct {
    alias32 x0, x4, x8;
    S_Entry *xC;
    alias32 x10;
} S_In;

extern s32 cpk_gtoc_find_attribute(S_R *, s32, alias32 *, alias32 *);
extern s32 cpk_gtoc_resolve_group_path(S_R *, void *, s32);
extern s32 cpk_gtoc_read_group(S_R *, void *, s32);
extern s32 cpk_gtoc_next_group(S_R *, s32, alias32 *);
extern s32 cpk_gtoc_read_file_record(S_R *, void *, s32);
extern s32 cpk_gtoc_matches_attribute(void *, s32);
extern s32 cpk_gtoc_layout_member(S_R *, S_Out *, S_Entry *, s32, S_In *, alias32 *, u16, s32, s32);

s32 cpk_gtoc_build_layout(S_R *p, S_Out *out, S_In *in, s32 arg) {
    alias32 pair[2];
    alias32 a, b, c;
    s32 ret;
    s32 count = 0;
    S_Entry *prev_ptr = 0;
    s32 prev_n = 0;
    s32 max = -1;

    *(volatile s32 *)&cpk_gtoc_stack_depth = 0;
    if (p->x4 == 0) {
        return -1;
    }
    if (cpk_gtoc_find_attribute(p, in->x4, &a, &b) == 0) {
        return -1;
    }
    ret = cpk_gtoc_resolve_group_path(p, &p->x3C, in->x0);
    if (ret < 0) {
        return -1;
    }
    p->x24 = ret;
    p->x20 = ret;
    cpk_gtoc_read_group(p, &p->x3C, ret);
    p->x2A = (u32)p->x44 >> 31;
    out->x0 = out->x4;

    do {
        ret = cpk_gtoc_next_group(p, ret, &c);
        if (ret < -1) {
            break;
        }
        if (c >= 0) {
            s32 i;
            s32 outer;
            for (i = c; ; i++) {
                s32 offset;
                cpk_gtoc_read_file_record(p, &p->x2C, i);
                outer = p->x30;
                offset = -p->x34;
                do {
                    cpk_gtoc_read_file_record(p, &p->x2C, offset);
                    if (cpk_gtoc_matches_attribute(&p->x2C, a) == 1) {
                        s32 r;
                        if (in->xC != 0) {
                            S_Entry *ptr = &in->xC[count];
                            if (count >= in->x10) {
                                return -1;
                            }
                            pair[0] = (s32)ptr;
                            pair[1] = -1;
                            r = cpk_gtoc_layout_member(p, out, prev_ptr, prev_n, in, pair, p->x2C, b, arg);
                            if (r == 2) {
                                return 1;
                            }
                            prev_ptr = &in->xC[count];
                            prev_n = p->x34;
                        } else {
                            pair[0] = 0;
                            pair[1] = -1;
                            r = cpk_gtoc_layout_member(p, out, 0, 0, in, pair, p->x2C, b, arg);
                            if (r == 2) {
                                return 1;
                            }
                        }
                        max = (max < pair[1]) ? pair[1] : max;
                        if (r != 0) {
                            count++;
                        }
                    }
                    offset = p->x30;
                } while (offset > 0);
                if (outer <= 0) {
                    break;
                }
            }
        }
    } while (ret > 0 && p->x24 != ret);

    if (max > 0) {
        out->x0 += max;
    }
    return count;
}
