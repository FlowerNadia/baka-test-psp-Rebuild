typedef union { struct { f32 x; f32 y; f32 z; }; u32 w[3]; } V;
extern void vfpu_vec3_cross(V *, V *, V *);
extern f64 soft_extend_f32_to_f64(f32);
extern f64 sqrt(f64);
extern f32 soft_truncate_f64_to_f32(f64);
inline static f32 inv(f32 x) { if (x <= 0.f) return 0.f; return 1.f / x; }
inline static V sub(V *out, const V *a, const V *b)
{
  V v;
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  v.x = x; v.y = y; v.z = z;
  *out = v;
  return v;
}
inline static V sub2(const V *a, const V *b)
{
  V v;
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  v.x = x; v.y = y; v.z = z;
  return v;
}
void vec3_triangle_normal(V *out, const V *a, const V *b, u32 c_address)
{
  V u, v;
  f32 k;
  sub(&u, b, a);
  v = sub2((const V *)c_address, b);
  vfpu_vec3_cross(out, &u, &v);
  k = inv(soft_truncate_f64_to_f32(sqrt(soft_extend_f32_to_f64(out->x * out->x + out->y * out->y + out->z * out->z))));
  out->x *= k;
  out->y *= k;
  out->z *= k;
}