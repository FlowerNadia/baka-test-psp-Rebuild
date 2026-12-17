typedef struct Matrix6 {s32 v[16];} Matrix6;
typedef struct Object6 {
    u8 pad[0x18];
    u32 flags;
    u8 gap[0xd4];
    Matrix6 matrix;
    Matrix6 other;
} Object6;

extern void gmo_mat4_scale_basis(Matrix6 *, Matrix6 *, Matrix6 *);

Matrix6 *gmo_bone_get_world_matrix(Object6 *p) {
    Matrix6 *r;
    u32 f;
    if (!p) {
        return 0;
    }
    f = p->flags;
    r = &p->matrix;
    if ((s32)f < 0) {
        f = __builtin_allegrex_ins(f, 0, 31, 1);
        p->flags = f;
        gmo_mat4_scale_basis(r, r, &p->other);
    }
    return r;
}
