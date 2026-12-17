typedef struct { f32 x, y, z, w; } V4;
typedef struct { V4 x, y, z, w; } M4;
extern M4 *gum_current_matrix;
extern s32 gum_current_mode;
extern s32 gum_matrix_dirty_flags[];
void gum_load_identity(void) {
    M4 *m = gum_current_matrix;
    f32 *p = (f32 *)m;
    s32 i;
    for (i = 0; i < 16; i++)
        *p++ = 0;
    m->x.x = 1.0f;
    m->y.y = 1.0f;
    m->z.z = 1.0f;
    m->w.w = 1.0f;
    gum_matrix_dirty_flags[gum_current_mode] = 1;
}
