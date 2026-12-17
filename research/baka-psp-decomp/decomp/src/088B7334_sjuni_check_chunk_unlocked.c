extern char *crw_strcpy_ignoring_capacity(char *, s32, char *);
extern char *crw_strcat_ignoring_capacity(char *, s32, char *);
extern void sj_report_error(char *);
extern char D_0894C808[], D_0894C814[], D_0894C6F4[], D_0894C714[];

typedef struct {
    s32 ptr, count;
} Pair7334;

typedef struct {
    s32 a, b, ptr, count;
} Rec7334;

typedef struct {
    s32 a;
    s8 active, mode;
    s16 pad;
    s32 gap[4];
    Rec7334 *r[4];
    void (*error)(s32, s32);
    s32 user;
} Obj7334;

static void copy7334(Rec7334 *r, Pair7334 *p) {
    p->ptr = r->ptr;
    p->count = r->count;
}

static s32 inverse7334(s32 a) {
    return a == 0;
}

static s32 error7334(char *code, char *suffix) {
    char msg[64];
    crw_strcpy_ignoring_capacity(msg, 64, code);
    crw_strcat_ignoring_capacity(msg, 64, suffix);
    sj_report_error(msg);
    return 0;
}

s32 sjuni_check_chunk_unlocked(Obj7334 *a, u32 idx, s32 n, s32 *out) {
    Pair7334 temp;

    if (a == 0) {
        error7334(D_0894C814, D_0894C714);
        return 0;
    }
    if (a->active == 0) {
        error7334(D_0894C808, D_0894C6F4);
        return 0;
    }
    *out = 0;
    if (idx >= 4) {
        if (a->error) {
            a->error(a->user, -3);
        }
        return 0;
    }
    if (((Obj7334 *)((u32)a + (idx << 2)))->r[0] == 0) {
        return 0;
    }
    copy7334(a->r[idx], &temp);
    *out = temp.count;
    if (a->mode == 1) {
        return inverse7334(*out < n);
    }
    return *out == n;
}
