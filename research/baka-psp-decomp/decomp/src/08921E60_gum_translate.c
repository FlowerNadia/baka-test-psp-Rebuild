typedef struct { f32 x, y, z; } V3;
typedef struct { f32 x, y, z, w; } V4;
typedef struct { V4 x, y, z, w; } M4;
extern M4 *gum_current_matrix;
extern s32 gum_current_mode;
extern s32 gum_matrix_dirty_flags[];
void gum_translate(const V3 *v) {
    M4 *m = gum_current_matrix;
    V4 t;
    t.x = m->x.x * v->x + m->y.x * v->y + m->z.x * v->z;
    t.y = m->x.y * v->x + m->y.y * v->y + m->z.y * v->z;
    t.z = m->x.z * v->x + m->y.z * v->y + m->z.z * v->z;
    t.w = m->x.w * v->x + m->y.w * v->y + m->z.w * v->z;
    m->w.x += t.x;
    m->w.y += t.y;
    m->w.z += t.z;
    m->w.w += t.w;
    gum_matrix_dirty_flags[gum_current_mode] = 1;
}
