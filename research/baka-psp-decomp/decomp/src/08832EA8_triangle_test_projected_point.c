typedef union {
    struct { f32 x, y, z; };
    u32 w[3];
} Vec3;
extern u64 soft_extend_f32_to_f64(f32);
extern u64 sqrt(u64);
extern f32 soft_truncate_f64_to_f32(u64);
extern void vfpu_vec3_cross(Vec3*, const Vec3*, const Vec3*);
extern f32 vfpu_vec3_dot(const Vec3*, const Vec3*);

static inline Vec3 sub3(Vec3* out, const Vec3* a, const Vec3* b) {
    Vec3 r;
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    r.x = x; r.y = y; r.z = z;
    *out = r;
    return r;
}
static inline Vec3 sub2(const Vec3* a, const Vec3* b) {
    Vec3 r;
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    r.x = x; r.y = y; r.z = z;
    return r;
}
static inline void normal_vec(Vec3* n, const Vec3* a, const Vec3* b, const Vec3* c) {
    Vec3 ab, bc;
    sub3(&ab, b, a);
    bc = sub2(c, b);
    vfpu_vec3_cross(n, &ab, &bc);
    f32 len = soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(n->x * n->x + n->y * n->y + n->z * n->z)));
    f32 scale;
    if (!(len <= 0.0f)) scale = 1.0f / len; else scale = 0.0f;
    n->x *= scale;
    n->y *= scale;
    n->z *= scale;
}
s32 triangle_test_projected_point(const Vec3* p, Vec3* a, const Vec3* b, Vec3* c, s32 reverse) {
    Vec3 cr0, cr1, cr2, pa, pb, pc, n;
    Vec3 *vn = &n, *vpa = &pa, *vpb = &pb, *vpc = &pc;
    f32 sign = reverse ? -1.0f : 1.0f;
    normal_vec(&n, a, b, c);
    *vpa = sub2(a, p);
    *vpb = sub2(b, p);
    *vpc = sub2(c, p);
    vfpu_vec3_cross(&cr0, vpa, vpb);
    if (vfpu_vec3_dot(&cr0, vn) * sign < 0.0f) goto fail;
    vfpu_vec3_cross(&cr1, vpb, vpc);
    if (vfpu_vec3_dot(&cr1, vn) * sign < 0.0f) goto fail;
    vfpu_vec3_cross(&cr2, vpc, vpa);
    if (vfpu_vec3_dot(&cr2, vn) * sign < 0.0f) goto fail;
    return 1;
fail:
    return 0;
}