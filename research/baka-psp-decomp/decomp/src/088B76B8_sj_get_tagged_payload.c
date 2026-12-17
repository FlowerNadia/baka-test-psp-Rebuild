typedef struct {
    s8 *data;
    s32 size;
} Out;

extern s32 D_0895E504[];

static inline s32 hex(s8 *p) {
    s32 n = D_0895E504[p[8]];
    n = (n << 4) + D_0895E504[p[9]];
    n = (n << 4) + D_0895E504[p[10]];
    n = (n << 4) + D_0895E504[p[11]];
    n = (n << 4) + D_0895E504[p[12]];
    n = (n << 4) + D_0895E504[p[13]];
    n = (n << 4) + D_0895E504[p[14]];
    return n;
}

void sj_get_tagged_payload(s8 *p, Out *out) {
    out->data = p + 16;
    out->size = hex(p);
}
