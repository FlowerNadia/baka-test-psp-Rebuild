typedef struct {
    u8 type;
    u8 pad[7];
    union {
        u8 b;
        s8 sb;
        u16 h;
        s16 sh;
        u32 w;
        s32 sw;
        u64 q;
        s64 sq;
        f32 f;
        f64 d;
        char *str;
        u32 words[4];
    } v;
} Value;

extern s32 soft_compare_f64_nan_positive(f64, f64);
extern s32 libc_compare_cstrings(const char *, const char *);

s32 cri_utf_values_equal(Value *a, s32 r) {
    Value *b = (Value *)r;
    s32 y;
    u8 bt = b->type;
    s32 at = a->type;
    r = 0;
    if (at != bt) goto done;
    r = 1;
    switch (at) {
    case 0: at = a->v.b; y = b->v.b; goto compare;
    case 1: at = a->v.sb; y = b->v.sb; goto compare;
    case 2: at = a->v.h; y = b->v.h; goto compare;
    case 3: at = a->v.sh; y = b->v.sh; goto compare;
    case 4:
    case 5: at = a->v.w; y = b->v.w; goto compare;
    case 6:
    case 7:
        if (a->v.words[0] != b->v.words[0]) goto no;
        at = a->v.words[1];
        y = b->v.words[1];
        goto high_test;
    case 8:
        r = 0;
        if (a->v.f != b->v.f) goto done;
        r = 1;
        goto done;
    case 9: {
        s32 c = soft_compare_f64_nan_positive(a->v.d, b->v.d);
        r = 0;
        if (c) goto done;
        r = 1;
        goto done;
    }
    case 10:
        if (!a->v.str || !b->v.str) {
            r = 0;
            if (a->v.str != b->v.str) goto done;
            goto yes;
        }
        {
            s32 c = libc_compare_cstrings(a->v.str, b->v.str);
            r = 0;
            if (c) goto done;
            r = 1;
            goto done;
        }
    case 11:
        r = 0;
        if (a->v.words[0] != b->v.words[0]) goto done;
        at = a->v.words[1];
        y = b->v.words[1];
        goto scalar_test;
    case 12:
        r = 0;
        if (a->v.words[0] != b->v.words[0]) goto done;
        if (a->v.words[1] != b->v.words[1]) goto done;
        if (a->v.words[2] != b->v.words[2]) goto done;
        at = a->v.words[3];
        y = b->v.words[3];
    high_test:
        if (at != y) goto no;
        goto yes;
    }
    goto done;
compare:
    r = 0;
scalar_test:
    if (at != y) goto done;
    r = 1;
    goto done;
yes:
    r = 1;
    goto done;
no:
    r = 0;
done:
    return r;
}
