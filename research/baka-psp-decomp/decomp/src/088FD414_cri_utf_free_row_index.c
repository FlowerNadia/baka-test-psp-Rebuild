extern char D_08954EAC[], D_08954EC8[];
extern void cri_report_error(s32, const char *);
extern void cri_utf_free(void *, void *);

typedef struct {
    void *alloc;
    u8 pad[0x08];
    u8 sub[0x2C];
    struct {
        s32 id;
        void *ptr;
    } tbl[4];
} Utf;

static inline u8 *sub_base(Utf *a) {
    return a->sub;
}

void cri_utf_free_row_index(Utf *a, u32 b) {
    if (b >= 4) {
        cri_report_error(0, D_08954EAC);
    } else {
        u32 n = b * 8;
        u8 *p = (u8 *)(n + (u32)sub_base(a));
        void *v = *(void **)(p + 0x30);
        if (!v) {
            cri_report_error(0, D_08954EC8);
        } else {
            u8 *q;
            if (a->alloc != NULL) {
                cri_utf_free(a->alloc, v);
            }
            *(void **)(p + 0x30) = NULL;
            q = (u8 *)a + n;
            *(s32 *)(q + 0x38) = -1;
        }
    }
}
