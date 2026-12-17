extern volatile f32 D_08956F60;
typedef struct {f32 x, y, z, w;} ScePspFVector4;
typedef struct {ScePspFVector4 x, y, z, w;} ScePspFMatrix4;
extern f32 math_sin_f32(f32);
extern f32 math_cos_f32(f32);
extern s32 gum_current_mode;
extern ScePspFMatrix4 *gum_current_matrix;
extern s32 gum_matrix_dirty_flags[4];
static inline void gumMultMatrix(ScePspFMatrix4 *result, const ScePspFMatrix4 *a, const ScePspFMatrix4 *b) {
    ScePspFMatrix4 t;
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
    *result = t;
}
void gum_perspective(f32 fovy, f32 aspect, f32 near, f32 far) {
    ScePspFMatrix4 t;
    f32 angle = fovy * D_08956F60;
    f32 dz;
    angle = math_cos_f32(angle) / math_sin_f32(angle); fovy = angle;
    dz = 1.0f / (near - far);
    t.x.x = fovy * (1.0f / aspect); t.x.y = 0.0f; t.x.z = 0.0f; t.x.w = 0.0f;
    t.y.x = 0.0f; t.y.y = fovy; t.y.z = 0.0f; t.y.w = 0.0f;
    t.z.x = 0.0f; t.z.y = 0.0f; t.z.z = dz * (near + far); t.z.w = -1.0f;
    t.w.x = 0.0f; t.w.y = 0.0f; t.w.z = (near + near) * far * dz; t.w.w = 0.0f;
    gumMultMatrix(gum_current_matrix, gum_current_matrix, &t);
    gum_matrix_dirty_flags[gum_current_mode] = 1;
}
