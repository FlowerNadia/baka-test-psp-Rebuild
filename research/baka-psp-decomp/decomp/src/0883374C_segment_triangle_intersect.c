typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z; } Point3;
typedef union { Vec3 f; u32 w[3]; } V;

extern void vfpu_vec3_cross(V *, V *, V *);
extern f32 vfpu_vec3_dot(V *, const Vec3 *);
extern f64 soft_extend_f32_to_f64(f32);
extern f64 sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
extern s32 line_triangle_intersect_with_plane(void *, V *, Vec3 *, V *, Vec3 *, const Vec3 *, Vec3 *, s32, f32);

static inline f32 inv(f32 x) {
    if (x > 0.0f) return 1.0f / x;
    return 0.0f;
}

static inline V sub(V *out, const Vec3 *a, const Vec3 *b) {
    V v;
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    v.f.x = x;
    v.f.y = y;
    v.f.z = z;
    *out = v;
    return v;
}

static inline V sub2(const Vec3 *a, const Vec3 *b) {
    V v;
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    v.f.x = x;
    v.f.y = y;
    v.f.z = z;
    return v;
}

static inline V sub2_p(Point3 *a, Vec3 *b) {
    V v;
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    v.f.x = x;
    v.f.y = y;
    v.f.z = z;
    return v;
}

static inline void normalize(V *v) {
    f32 len = soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(v->f.x * v->f.x + v->f.y * v->f.y + v->f.z * v->f.z)));
    f32 k = inv(len);
    v->f.x *= k;
    v->f.y *= k;
    v->f.z *= k;
}

static inline void calc_normal(V *n, const Vec3 *a, const Vec3 *b, const Vec3 *c) {
    V u, v;
    sub(&u, b, a);
    v = sub2(c, b);
    vfpu_vec3_cross(n, &u, &v);
    normalize(n);
}

static inline void plane_dist(f32 *out, Vec3 *n, Vec3 *p, f32 d) {
    *out = n->x * p->x + n->y * p->y + n->z * p->z + d;
}

s32 segment_triangle_intersect(void *out, Vec3 *a, Vec3 *b, Vec3 *v0, const Vec3 *v1, Vec3 *v2, s32 flag) {
    V n;
    struct {
        V dir;
        f32 d1, d2;
    } s;
    f32 d;

    calc_normal(&n, v0, v1, v2);
    d = -vfpu_vec3_dot(&n, v0);
    plane_dist(&s.d1, &n.f, a, d);
    plane_dist(&s.d2, &n.f, b, d);
    if (!(s.d1 * s.d2 <= 0.0f)) {
        return 0;
    }
    s.dir = sub2_p((Point3 *)b, a);
    normalize(&s.dir);
    return line_triangle_intersect_with_plane(out, &n, a, &s.dir, v0, v1, v2, flag, d);
}
