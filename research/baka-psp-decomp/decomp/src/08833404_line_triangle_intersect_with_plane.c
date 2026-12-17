typedef struct {
    union {
        struct { f32 x, y, z; };
        u32 w[3];
    };
} V;

extern f32 vfpu_vec3_dot(const V *, const V *);
extern void vfpu_vec3_cross(V *, const V *, const V *);

static inline V mul_s(const V *a, f32 s) {
    V v;
    f32 x = a->x * s, y = a->y * s, z = a->z * s;
    v.x = x; v.y = y; v.z = z;
    return v;
}

static inline V *add_eq(V *a, const V *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
    return a;
}

static inline V sub2(const V *a, const V *b) {
    V v;
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    v.x = x; v.y = y; v.z = z;
    return v;
}

s32 line_triangle_intersect_with_plane(V *out, const V *normal, const V *origin, const V *dir, V *v0, V *v1, V *v2, s32 flip, f32 d) {
    V e0, e1, e2, hitPos, cross;
    f32 num, den, sign, t;

    num = -(vfpu_vec3_dot(normal, origin) + d);
    den = vfpu_vec3_dot(normal, dir);
    if (__builtin_allegrex_abs_s(den) < 0.0001f) {
        return 0;
    }
    if (flip != 0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    t = num / den;
    hitPos = mul_s(dir, t);
    add_eq(&hitPos, origin);
    e0 = sub2(v0, &hitPos);
    e1 = sub2(v1, &hitPos);
    e2 = sub2(v2, &hitPos);

    vfpu_vec3_cross(&cross, &e0, &e1);
    if (vfpu_vec3_dot(&cross, normal) * sign < 0.0f) {
        return 0;
    }
    vfpu_vec3_cross(&cross, &e1, &e2);
    if (vfpu_vec3_dot(&cross, normal) * sign < 0.0f) {
        return 0;
    }
    vfpu_vec3_cross(&cross, &e2, &e0);
    if (vfpu_vec3_dot(&cross, normal) * sign < 0.0f) {
        return 0;
    }
    if (out != NULL) {
        *out = hitPos;
    }
    return 1;
}