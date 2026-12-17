typedef struct { f32 m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11, m12, m13, m14, m15; } Mat4;
extern s32 gum_current_mode;
extern Mat4 *gum_current_matrix;
extern s32 gum_matrix_dirty_flags[4];

void sceGumMultMatrix(Mat4 *a) {
    Mat4 t;
    Mat4 *b = gum_current_matrix;
    t.m0  = b->m0 * a->m0  + b->m4 * a->m1  + b->m8  * a->m2  + b->m12 * a->m3;
    t.m1  = b->m1 * a->m0  + b->m5 * a->m1  + b->m9  * a->m2  + b->m13 * a->m3;
    t.m2  = b->m2 * a->m0  + b->m6 * a->m1  + b->m10 * a->m2  + b->m14 * a->m3;
    t.m3  = b->m3 * a->m0  + b->m7 * a->m1  + b->m11 * a->m2  + b->m15 * a->m3;
    t.m4  = b->m0 * a->m4  + b->m4 * a->m5  + b->m8  * a->m6  + b->m12 * a->m7;
    t.m5  = b->m1 * a->m4  + b->m5 * a->m5  + b->m9  * a->m6  + b->m13 * a->m7;
    t.m6  = b->m2 * a->m4  + b->m6 * a->m5  + b->m10 * a->m6  + b->m14 * a->m7;
    t.m7  = b->m3 * a->m4  + b->m7 * a->m5  + b->m11 * a->m6  + b->m15 * a->m7;
    t.m8  = b->m0 * a->m8  + b->m4 * a->m9  + b->m8  * a->m10 + b->m12 * a->m11;
    t.m9  = b->m1 * a->m8  + b->m5 * a->m9  + b->m9  * a->m10 + b->m13 * a->m11;
    t.m10 = b->m2 * a->m8  + b->m6 * a->m9  + b->m10 * a->m10 + b->m14 * a->m11;
    t.m11 = b->m3 * a->m8  + b->m7 * a->m9  + b->m11 * a->m10 + b->m15 * a->m11;
    t.m12 = b->m0 * a->m12 + b->m4 * a->m13 + b->m8  * a->m14 + b->m12 * a->m15;
    t.m13 = b->m1 * a->m12 + b->m5 * a->m13 + b->m9  * a->m14 + b->m13 * a->m15;
    t.m14 = b->m2 * a->m12 + b->m6 * a->m13 + b->m10 * a->m14 + b->m14 * a->m15;
    t.m15 = b->m3 * a->m12 + b->m7 * a->m13 + b->m11 * a->m14 + b->m15 * a->m15;
    *b = t;
    gum_matrix_dirty_flags[gum_current_mode] = 1;
}