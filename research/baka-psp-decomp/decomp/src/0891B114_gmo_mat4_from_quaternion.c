typedef struct { f32 x, y, z, w; } V4;
typedef struct { f32 m[4][4]; } M4;

M4 *gmo_mat4_from_quaternion(M4 *a, const V4 *q) {
    f32 x = q->x, y = q->y, z = q->z, w = q->w;
    a->m[0][0] = 1.0f - 2.0f * y * y - 2.0f * z * z;
    a->m[0][1] = 2.0f * x * y + 2.0f * w * z;
    a->m[0][2] = 2.0f * z * x - 2.0f * w * y;
    a->m[1][0] = 2.0f * x * y - 2.0f * w * z;
    a->m[1][1] = 1.0f - 2.0f * x * x - 2.0f * z * z;
    a->m[1][2] = 2.0f * y * z + 2.0f * w * x;
    a->m[2][0] = 2.0f * z * x + 2.0f * w * y;
    a->m[2][1] = 2.0f * y * z - 2.0f * w * x;
    a->m[2][2] = 1.0f - 2.0f * x * x - 2.0f * y * y;
    a->m[3][3] = 1.0f;
    a->m[0][3] = 0.0f;
    a->m[1][3] = 0.0f;
    a->m[2][3] = 0.0f;
    a->m[3][0] = 0.0f;
    a->m[3][1] = 0.0f;
    a->m[3][2] = 0.0f;
    return a;
}