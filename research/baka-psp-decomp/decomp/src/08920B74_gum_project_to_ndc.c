typedef struct { f32 x, y, z, w; } V4;
typedef struct { f32 x, y, z; } V3;
typedef struct { V4 x, y, z, w; } M4;
typedef struct {
    s32 pad0[2];
    const M4 *proj;
    s32 pad1[2];
    const M4 *view;
    s32 pad2[2];
    const M4 *model;
} State;

extern State gum_matrix_stacks;

static inline void mulmat(M4 *out, const M4 *a, const M4 *b) {
    M4 t;
    t.x.x = a->x.x * b->x.x + a->y.x * b->x.y + a->z.x * b->x.z + a->w.x * b->x.w;
    t.x.y = a->x.y * b->x.x + a->y.y * b->x.y + a->z.y * b->x.z + a->w.y * b->x.w;
    t.x.z = a->x.z * b->x.x + a->y.z * b->x.y + a->z.z * b->x.z + a->w.z * b->x.w;
    t.x.w = a->x.w * b->x.x + a->y.w * b->x.y + a->z.w * b->x.z + a->w.w * b->x.w;

    t.y.x = a->x.x * b->y.x + a->y.x * b->y.y + a->z.x * b->y.z + a->w.x * b->y.w;
    t.y.y = a->x.y * b->y.x + a->y.y * b->y.y + a->z.y * b->y.z + a->w.y * b->y.w;
    t.y.z = a->x.z * b->y.x + a->y.z * b->y.y + a->z.z * b->y.z + a->w.z * b->y.w;
    t.y.w = a->x.w * b->y.x + a->y.w * b->y.y + a->z.w * b->y.z + a->w.w * b->y.w;

    t.z.x = a->x.x * b->z.x + a->y.x * b->z.y + a->z.x * b->z.z + a->w.x * b->z.w;
    t.z.y = a->x.y * b->z.x + a->y.y * b->z.y + a->z.y * b->z.z + a->w.y * b->z.w;
    t.z.z = a->x.z * b->z.x + a->y.z * b->z.y + a->z.z * b->z.z + a->w.z * b->z.w;
    t.z.w = a->x.w * b->z.x + a->y.w * b->z.y + a->z.w * b->z.z + a->w.w * b->z.w;

    t.w.x = a->x.x * b->w.x + a->y.x * b->w.y + a->z.x * b->w.z + a->w.x * b->w.w;
    t.w.y = a->x.y * b->w.x + a->y.y * b->w.y + a->z.y * b->w.z + a->w.y * b->w.w;
    t.w.z = a->x.z * b->w.x + a->y.z * b->w.y + a->z.z * b->w.z + a->w.z * b->w.w;
    t.w.w = a->x.w * b->w.x + a->y.w * b->w.y + a->z.w * b->w.z + a->w.w * b->w.w;
    *out = t;
}

static inline void mulvec(V4 *out, const M4 *a, const V3 *b) {
    V4 t;
    t.x = a->x.x * b->x + a->y.x * b->y + a->z.x * b->z + a->w.x;
    t.y = a->x.y * b->x + a->y.y * b->y + a->z.y * b->z + a->w.y;
    t.z = a->x.z * b->x + a->y.z * b->y + a->z.z * b->z + a->w.z;
    t.w = a->x.w * b->x + a->y.w * b->y + a->z.w * b->z + a->w.w;
    *out = t;
}

V4 *gum_project_to_ndc(V4 *out, const V3 *in) {
    M4 m;
    V4 v;
    f32 inv;
    if (gum_matrix_stacks.view) {
        mulmat(&m, gum_matrix_stacks.proj, gum_matrix_stacks.view);
    } else {
        m = *gum_matrix_stacks.proj;
    }
    if (gum_matrix_stacks.model) {
        mulmat(&m, &m, gum_matrix_stacks.model);
    }
    mulvec(&v, &m, in);
    inv = 1.0f / v.w;
    out->x = v.x * inv;
    out->y = v.y * inv;
    out->z = v.z * inv;
    out->w = inv;
    return out;
}
