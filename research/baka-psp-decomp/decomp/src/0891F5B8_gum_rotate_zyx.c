typedef struct { f32 m0,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,m13,m14,m15; } Mat;
typedef struct { f32 x, y, z, w; } Vec;
extern f32 math_cos_f32(f32);
extern f32 math_sin_f32(f32);
const f32 D_08956F5C = 1.0f;
extern s32 gum_current_mode;
extern Mat *gum_current_matrix;
extern s32 gum_matrix_dirty_flags[];

void gum_rotate_zyx(Vec *v) {
    Mat m; Vec ss, cc; Mat out; Mat *a;
    f32 t;
    ss.x = math_sin_f32(v->x); cc.x = math_cos_f32(v->x);
    ss.y = math_sin_f32(v->y); cc.y = math_cos_f32(v->y);
    ss.z = math_sin_f32(v->z); cc.z = math_cos_f32(v->z);

    m.m0 = cc.y * cc.z;
    m.m1 = cc.y * ss.z;
    m.m2 = -ss.y;
    m.m3 = 0.0f;
    m.m4 = ss.x * ss.y * cc.z - cc.x * ss.z;
    m.m5 = cc.x * cc.z + ss.x * ss.y * ss.z;
    m.m6 = ss.x * cc.y;
    m.m7 = 0.0f;
    m.m8 = ss.x * ss.z + cc.x * ss.y * cc.z;
    t = ss.x * cc.z;
    m.m9 = cc.x * ss.y * ss.z - t;
    m.m10 = cc.x * cc.y;
    m.m11 = 0.0f;
    m.m12 = 0.0f; m.m13 = 0.0f; m.m14 = 0.0f; m.m15 = 1.0f;

    a = gum_current_matrix;
    out.m0 = a->m0*m.m0 + a->m4*m.m1 + a->m8*m.m2 + a->m12*m.m3;
    out.m1 = a->m1*m.m0 + a->m5*m.m1 + a->m9*m.m2 + a->m13*m.m3;
    out.m2 = a->m2*m.m0 + a->m6*m.m1 + a->m10*m.m2 + a->m14*m.m3;
    out.m3 = a->m3*m.m0 + a->m7*m.m1 + a->m11*m.m2 + a->m15*m.m3;
    out.m4 = a->m0*m.m4 + a->m4*m.m5 + a->m8*m.m6 + a->m12*m.m7;
    out.m5 = a->m1*m.m4 + a->m5*m.m5 + a->m9*m.m6 + a->m13*m.m7;
    out.m6 = a->m2*m.m4 + a->m6*m.m5 + a->m10*m.m6 + a->m14*m.m7;
    out.m7 = a->m3*m.m4 + a->m7*m.m5 + a->m11*m.m6 + a->m15*m.m7;
    out.m8 = a->m0*m.m8 + a->m4*m.m9 + a->m8*m.m10 + a->m12*m.m11;
    out.m9 = a->m1*m.m8 + a->m5*m.m9 + a->m9*m.m10 + a->m13*m.m11;
    out.m10 = a->m2*m.m8 + a->m6*m.m9 + a->m10*m.m10 + a->m14*m.m11;
    out.m11 = a->m3*m.m8 + a->m7*m.m9 + a->m11*m.m10 + a->m15*m.m11;
    out.m12 = a->m0*m.m12 + a->m4*m.m13 + a->m8*m.m14 + a->m12*m.m15;
    out.m13 = a->m1*m.m12 + a->m5*m.m13 + a->m9*m.m14 + a->m13*m.m15;
    out.m14 = a->m2*m.m12 + a->m6*m.m13 + a->m10*m.m14 + a->m14*m.m15;
    t = a->m15*m.m15;
    out.m15 = a->m3*m.m12 + a->m7*m.m13 + a->m11*m.m14 + t;
    *a = out;
    gum_matrix_dirty_flags[gum_current_mode] = 1;
}